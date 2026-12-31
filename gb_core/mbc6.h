//-------------------------------------------------
// MBC6 mapper and the Macronix MX29F008TC flash chip on its board.
// Only used by "Net de Get: Minigame @ 100".
//
// Registers and flash commands: https://gbdev.io/pandocs/MBC6.html
// Flash page buffer, ID, status and protection (same chip family):
//   https://iceboy.a-singer.de/doc/np_gb_memory.html
//
// Register map (write only)
//   $0000-$03FF  SRAM enable ($0A)
//   $0400-$07FF  4 KiB SRAM bank at $A000 (window A)
//   $0800-$0BFF  4 KiB SRAM bank at $B000 (window B)
//   $0C00-$0FFF  flash chip enable, /CE (bit 0)
//   $1000-$13FF  flash write enable, /WP (bit 0)
//   $2000-$27FF  8 KiB ROM/flash bank at $4000 (window A)
//   $2800-$2FFF  source of window A: $00 = ROM, $08 = flash
//   $3000-$37FF  8 KiB ROM/flash bank at $6000 (window B)
//   $3800-$3FFF  source of window B: $00 = ROM, $08 = flash

#pragma once

#include <stddef.h>

#include "gb_types.h"
#include "serializer.h"

class Mbc6
{
public:
	// The battery buffer (.sav/.srm) is the SRAM followed by the flash array.
	static constexpr int SRAM_SIZE = 0x8000;
	static constexpr int FLASH_SIZE = 0x100000;
	static constexpr int BATTERY_SIZE = SRAM_SIZE + FLASH_SIZE;

	Mbc6();

	// Power-on state of the registers and of the flash command decoder.
	void reset();
	// The chip also keeps a hidden region and a protection flag that have no
	// place in the battery buffer. Savestates hold them; a new cartridge starts
	// with them erased.
	void reset_unsaved_flash();

	// adr is in $0000-$7FFF or $A000-$BFFF. rom_size is a power of two.
	byte read(word adr, const byte *rom, size_t rom_size, const byte *battery) const;
	void write(word adr, byte dat, byte *battery);

	void serialize(serializer &s);

private:
	static constexpr int ERASE_SECTOR_SIZE = 0x20000;
	static constexpr int PROGRAM_PAGE_SIZE = 0x80;
	static constexpr int HIDDEN_REGION_SIZE = 0x100;
	static constexpr byte NO_SLOT = 0xFF;

	// State of the flash command decoder. It decides what a flash read returns
	// and how the next flash write is interpreted.
	enum class Mode : byte
	{
		Array,         // reads return the flash array
		Id,            // reads return the chip ID
		Hidden,        // reads return the hidden region
		Status,        // reads return the status of the finished operation
		ProgramArray,  // writes fill the page buffer for the flash array
		ProgramHidden, // writes fill the page buffer for the hidden region
		Unlock2,       // got $5555=AA, expecting $2AAA=55
		Command,       // unlocked, expecting a command byte
		UnlockAgain,   // got the first byte of a two-byte command, expecting $5555=AA
		Last = UnlockAgain
	};

	int bank_offset(word adr) const; // offset into the ROM or the flash
	int sram_offset(word adr) const;
	bool flash_mapped(word adr) const;
	bool sector0_writable() const { return flash_write_enabled && !sector0_protected; }

	void write_register(word adr, byte dat);
	byte read_flash(int offset, const byte *flash) const;
	void write_flash(int offset, byte dat, byte *flash);
	void execute_command(int offset, byte dat);
	void execute_second_command(byte first, int offset, byte dat, byte *flash);
	void enter_array_mode();
	void start_program(Mode program_mode);
	void write_page_buffer(int offset, byte dat, byte *flash);

	// Index 0 is window A ($4000/$A000), index 1 is window B ($6000/$B000).
	byte rom_bank[2];
	byte sram_bank[2];
	bool flash_selected[2];
	bool sram_enabled;
	bool flash_enabled;
	bool flash_write_enabled;

	Mode mode;
	byte first_command; // first byte of a two-byte command, 0 if there is none
	byte page_buffer[PROGRAM_PAGE_SIZE];
	byte last_slot; // page buffer index of the previous write

	// Nonvolatile, but not part of the battery buffer.
	byte hidden[HIDDEN_REGION_SIZE];
	bool sector0_protected;
};
