//-------------------------------------------------
// MBC6 mapper and MX29F008TC flash chip. See mbc6.h for the register map.

#include "mbc6.h"

#include <string.h>

namespace
{
	// Flash commands. Every command byte is written to $5555 after the unlock
	// writes $5555=AA, $2AAA=55. Two-byte commands repeat the unlock in between.
	// Exceptions: ERASE_SECTOR goes to any address in the sector to erase, and
	// PROTECT/UNPROTECT go to any address in sector 0.
	enum : byte
	{
		CMD_READ_ID = 0x90,
		CMD_PROGRAM = 0xA0,

		CMD_ERASE = 0x80, // first byte
		CMD_ERASE_SECTOR = 0x30,
		CMD_ERASE_CHIP = 0x10,

		CMD_READ_HIDDEN = 0x77, // first and second byte

		CMD_CONTROL = 0x60, // first byte; ignored as a whole while /WP is low
		CMD_CONTROL_ERASE_HIDDEN = 0x04,
		CMD_CONTROL_PROTECT = 0x20,
		CMD_CONTROL_UNPROTECT = 0x40,
		CMD_CONTROL_PROGRAM_HIDDEN = 0xE0,

		CMD_RESET = 0xF0 // any address, no unlock
	};

	constexpr int UNLOCK_ADR1 = 0x5555;
	constexpr int UNLOCK_ADR2 = 0x2AAA;
	constexpr int COMMAND_ADR_MASK = 0x7FFF; // commands decode only A14-A0

	constexpr byte STATUS_READY = 0x80;     // DQ7
	constexpr byte STATUS_PROTECTED = 0x02; // DQ1

	// A corrupt savestate must not put anything but 0 or 1 into a bool.
	void serialize_bool(serializer &s, bool &flag)
	{
		byte raw = flag ? 1 : 0;
		s_VAR(raw);
		flag = raw != 0;
	}
}

Mbc6::Mbc6()
{
	reset_unsaved_flash();
	reset();
}

void Mbc6::reset()
{
	rom_bank[0] = 2;
	rom_bank[1] = 3;
	sram_bank[0] = 0;
	sram_bank[1] = 1;
	flash_selected[0] = flash_selected[1] = false;
	sram_enabled = false;
	flash_enabled = false;
	flash_write_enabled = false;

	enter_array_mode();
	memset(page_buffer, 0xFF, sizeof(page_buffer));
	last_slot = NO_SLOT;
}

void Mbc6::reset_unsaved_flash()
{
	memset(hidden, 0xFF, sizeof(hidden));
	sector0_protected = false;
}

//-------------------------------------------------
// Memory windows

int Mbc6::bank_offset(word adr) const
{
	return rom_bank[adr >= 0x6000] * 0x2000 + (adr & 0x1FFF);
}

int Mbc6::sram_offset(word adr) const
{
	return sram_bank[adr >= 0xB000] * 0x1000 + (adr & 0x0FFF);
}

bool Mbc6::flash_mapped(word adr) const
{
	return flash_selected[adr >= 0x6000];
}

byte Mbc6::read(word adr, const byte *rom, size_t rom_size, const byte *battery) const
{
	if (adr >= 0x8000)
		return sram_enabled ? battery[sram_offset(adr)] : 0xFF;
	if (adr < 0x4000)
		return rom[adr];
	if (!flash_mapped(adr))
		return rom[bank_offset(adr) & (rom_size - 1)]; // banks repeat on small ROMs
	return flash_enabled ? read_flash(bank_offset(adr), battery + SRAM_SIZE) : 0xFF;
}

void Mbc6::write(word adr, byte dat, byte *battery)
{
	if (adr >= 0x8000) {
		if (sram_enabled)
			battery[sram_offset(adr)] = dat;
	}
	else if (adr < 0x4000)
		write_register(adr, dat);
	else if (flash_mapped(adr) && flash_enabled)
		write_flash(bank_offset(adr), dat, battery + SRAM_SIZE);
}

void Mbc6::write_register(word adr, byte dat)
{
	switch (adr & 0x3C00) { // the registers decode in 1 KiB steps
	case 0x0000:
		// Pan Docs lists only $0A as the enable value. It is not known whether
		// MBC6 ignores the upper nibble like MBC1, so compare all 8 bits.
		sram_enabled = dat == 0x0A;
		break;
	case 0x0400:
		sram_bank[0] = dat & 0x07;
		break;
	case 0x0800:
		sram_bank[1] = dat & 0x07;
		break;
	case 0x0C00:
		flash_enabled = (dat & 1) != 0;
		break;
	case 0x1000:
		// Drives /WP, which guards only sector 0 and the hidden region. It can be
		// changed while the chip is disabled. Pan Docs names just $1000; this
		// decodes 1 KiB like the registers below it.
		flash_write_enabled = (dat & 1) != 0;
		break;
	case 0x2000:
	case 0x2400:
		rom_bank[0] = dat & 0x7F;
		break;
	case 0x3000:
	case 0x3400:
		rom_bank[1] = dat & 0x7F;
		break;
	case 0x2800:
	case 0x2C00:
	case 0x3800:
	case 0x3C00:
		// Only these two values are documented. Others leave the source alone.
		if (dat == 0x00 || dat == 0x08)
			flash_selected[adr >= 0x3000] = dat == 0x08;
		break;
	}
}

//-------------------------------------------------
// Flash chip. offset is the chip address after banking (0-$FFFFF). Operations
// finish immediately, so the status always reports ready.

byte Mbc6::read_flash(int offset, const byte *flash) const
{
	switch (mode) {
	case Mode::Id:
		switch (offset & 3) {
		case 0: return 0xC2; // Macronix
		case 1: return 0x81; // MX29F008TC
		case 2: return offset < ERASE_SECTOR_SIZE ? 0xC2 : 0x00;
		default: return 0xFF;
		}
	case Mode::Hidden:
		return hidden[offset % HIDDEN_REGION_SIZE];
	case Mode::Status:
	case Mode::ProgramArray:
	case Mode::ProgramHidden:
		return STATUS_READY | (sector0_protected ? STATUS_PROTECTED : 0);
	default:
		return flash[offset];
	}
}

void Mbc6::write_flash(int offset, byte dat, byte *flash)
{
	if (mode == Mode::ProgramArray || mode == Mode::ProgramHidden) {
		write_page_buffer(offset, dat, flash); // here $F0 can be data
		return;
	}
	if (dat == CMD_RESET) {
		enter_array_mode();
		return;
	}

	const int command_adr = offset & COMMAND_ADR_MASK;
	switch (mode) {
	case Mode::Array:
	case Mode::Status:
		if (command_adr == UNLOCK_ADR1 && dat == 0xAA) {
			mode = Mode::Unlock2;
			first_command = 0;
		}
		break;
	case Mode::UnlockAgain:
		if (command_adr == UNLOCK_ADR1 && dat == 0xAA)
			mode = Mode::Unlock2;
		else
			enter_array_mode();
		break;
	case Mode::Unlock2:
		if (command_adr == UNLOCK_ADR2 && dat == 0x55)
			mode = Mode::Command;
		else
			enter_array_mode();
		break;
	case Mode::Command: {
		const byte first = first_command;
		enter_array_mode(); // unless the command below selects another mode
		if (first)
			execute_second_command(first, offset, dat, flash);
		else
			execute_command(offset, dat);
		break;
	}
	default: // Id and Hidden only react to CMD_RESET
		break;
	}
}

void Mbc6::execute_command(int offset, byte dat)
{
	if ((offset & COMMAND_ADR_MASK) != UNLOCK_ADR1)
		return;

	switch (dat) {
	case CMD_READ_ID:
		mode = Mode::Id;
		break;
	case CMD_PROGRAM:
		start_program(Mode::ProgramArray);
		break;
	case CMD_CONTROL:
		if (!flash_write_enabled)
			break;
		[[fallthrough]];
	case CMD_ERASE:
	case CMD_READ_HIDDEN:
		first_command = dat;
		mode = Mode::UnlockAgain;
		break;
	}
}

void Mbc6::execute_second_command(byte first, int offset, byte dat, byte *flash)
{
	const bool at_command_adr = (offset & COMMAND_ADR_MASK) == UNLOCK_ADR1;

	switch (first) {
	case CMD_ERASE:
		if (dat == CMD_ERASE_SECTOR) {
			const int sector = offset - offset % ERASE_SECTOR_SIZE;
			if (sector != 0 || sector0_writable())
				memset(flash + sector, 0xFF, ERASE_SECTOR_SIZE);
			mode = Mode::Status;
		}
		else if (dat == CMD_ERASE_CHIP && at_command_adr) {
			const int start = sector0_writable() ? 0 : ERASE_SECTOR_SIZE;
			memset(flash + start, 0xFF, FLASH_SIZE - start);
			mode = Mode::Status;
		}
		break;

	case CMD_CONTROL:
		if (!flash_write_enabled) // /WP can go low after the first byte
			break;
		if ((dat == CMD_CONTROL_PROTECT || dat == CMD_CONTROL_UNPROTECT) && offset < ERASE_SECTOR_SIZE) {
			sector0_protected = dat == CMD_CONTROL_PROTECT;
			mode = Mode::Status;
		}
		else if (dat == CMD_CONTROL_ERASE_HIDDEN && at_command_adr) {
			memset(hidden, 0xFF, sizeof(hidden));
			mode = Mode::Status;
		}
		else if (dat == CMD_CONTROL_PROGRAM_HIDDEN && at_command_adr)
			start_program(Mode::ProgramHidden);
		break;

	case CMD_READ_HIDDEN:
		if (dat == CMD_READ_HIDDEN && at_command_adr)
			mode = Mode::Hidden;
		break;
	}
}

void Mbc6::enter_array_mode()
{
	mode = Mode::Array;
	first_command = 0;
}

void Mbc6::start_program(Mode program_mode)
{
	mode = program_mode;
	memset(page_buffer, 0xFF, sizeof(page_buffer));
	last_slot = NO_SLOT;
}

// Writing the same slot twice in a row ends the load: $F0 aborts, any other
// value programs the buffer into the page that this last write addresses.
void Mbc6::write_page_buffer(int offset, byte dat, byte *flash)
{
	const int slot = offset % PROGRAM_PAGE_SIZE;
	if (slot != last_slot) {
		page_buffer[slot] = dat;
		last_slot = static_cast<byte>(slot);
		return;
	}
	if (dat == CMD_RESET) {
		enter_array_mode();
		return;
	}

	const int page = offset - slot;
	byte *target;
	bool writable;
	if (mode == Mode::ProgramHidden) {
		target = hidden + page % HIDDEN_REGION_SIZE;
		writable = flash_write_enabled;
	}
	else {
		target = flash + page;
		writable = page >= ERASE_SECTOR_SIZE || sector0_writable();
	}
	if (writable) {
		for (int i = 0; i < PROGRAM_PAGE_SIZE; i++)
			target[i] &= page_buffer[i]; // only an erase can set bits again
	}
	mode = Mode::Status;
}

//-------------------------------------------------

void Mbc6::serialize(serializer &s)
{
	s_ARRAY(rom_bank);
	s_ARRAY(sram_bank);
	serialize_bool(s, flash_selected[0]);
	serialize_bool(s, flash_selected[1]);
	serialize_bool(s, sram_enabled);
	serialize_bool(s, flash_enabled);
	serialize_bool(s, flash_write_enabled);
	s_VAR(mode);
	s_VAR(first_command);
	s_ARRAY(page_buffer);
	s_VAR(last_slot);
	s_ARRAY(hidden);
	serialize_bool(s, sector0_protected);

	// These index memory or select a mode, so force them into range in case the
	// savestate is corrupt. Valid values are unchanged.
	for (int i = 0; i < 2; i++) {
		rom_bank[i] &= 0x7F;
		sram_bank[i] &= 0x07;
	}
	if (mode > Mode::Last)
		enter_array_mode();
	if (last_slot >= PROGRAM_PAGE_SIZE)
		last_slot = NO_SLOT;
}
