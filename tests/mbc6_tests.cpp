// Regression tests for the MBC6 mapper and its flash chip (gb_core/mbc6.h).
// Everything runs through the CPU bus or the libretro API, except for the fuzz
// test, which guards the memory around the battery buffer.

#include "gb_core/gb.h"
#include "libretro/DoubleCherryEngine/libretro.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <utility>
#include <vector>

#define CHECK(condition) \
	do { \
		if (!(condition)) { \
			std::fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #condition); \
			std::exit(1); \
		} \
	} while (0)

namespace
{
	typedef std::vector<byte> bytes;

	const int BANK = 0x2000;
	const int SECTOR = 0x20000;
	const byte READY = 0x80;
	const byte READY_PROTECTED = 0x82;

	class test_renderer : public renderer
	{
	public:
		void reset() override {}
		void refresh() override {}
		void render_screen(byte *, int, int, int) override {}
		int check_pad() override { return 0; }
		void update_turbo() override {}
		word map_color(word color) override { return color; }
		word unmap_color(word color) override { return color; }
		byte get_time(int) override { return 0; }
		void set_time(int, byte) override {}
		word get_sensor(bool) override { return 0; }
		void set_bibrate(bool) override {}
	};

	// Every byte holds its 8 KiB bank number. The entry point loops forever.
	bytes make_rom(int size_code = 5)
	{
		bytes rom(0x8000 << size_code);
		for (size_t i = 0; i < rom.size(); i++)
			rom[i] = byte(i / BANK);
		rom[0x100] = 0x18; // JR $0100
		rom[0x101] = 0xFE;
		rom[0x143] = 0x80; // Game Boy Color
		rom[0x147] = 0x20; // MBC6
		rom[0x148] = byte(size_code);
		rom[0x149] = 3; // 32 KiB SRAM
		return rom;
	}

	struct cart
	{
		test_renderer output;
		gb game{&output, true, true};
		cpu *bus = game.get_cpu();

		explicit cart(bytes rom = make_rom(), bytes save = bytes())
		{
			CHECK(load(rom, save));
		}

		bool load(bytes &rom, bytes &save, bool persistent = false)
		{
			return game.load_rom(rom.data(), int(rom.size()), save.empty() ? nullptr : save.data(),
				int(save.size()), persistent);
		}

		byte read(word adr) { return bus->read(adr); }
		void write(word adr, byte dat) { bus->write(adr, dat); }
		byte *battery() { return game.get_rom()->get_sram(); }
		byte *flash() { return battery() + Mbc6::SRAM_SIZE; }

		void map_flash()
		{
			write(0x0C00, 1);
			write(0x2800, 8);
			write(0x3800, 8);
		}

		// Flash bus cycle at a chip address, through window A.
		void flash_write(int offset, byte dat)
		{
			write(0x2000, byte(offset / BANK));
			write(word(0x4000 + offset % BANK), dat);
		}

		byte flash_read(int offset)
		{
			write(0x2000, byte(offset / BANK));
			return read(word(0x4000 + offset % BANK));
		}

		void unlock()
		{
			flash_write(0x5555, 0xAA);
			flash_write(0x2AAA, 0x55);
		}

		void command(byte dat)
		{
			unlock();
			flash_write(0x5555, dat);
		}

		void command(byte first, byte second, int offset = 0x5555)
		{
			command(first);
			unlock();
			flash_write(offset, second);
		}

		void leave() { write(0x4000, 0xF0); }

		void program(int offset, byte dat)
		{
			command(0xA0);
			flash_write(offset, dat);
			flash_write(offset, 0);
			CHECK((read(0x4000) & READY) != 0);
			leave();
		}

		void program_hidden(int offset, byte dat)
		{
			command(0x60, 0xE0);
			flash_write(offset, dat);
			flash_write(offset, 0);
			leave();
		}

		byte read_hidden(int offset)
		{
			command(0x77, 0x77);
			const byte dat = flash_read(offset);
			leave();
			return dat;
		}

		bool is_protected()
		{
			command(0xA0);
			const byte status = read(0x4000);
			leave(); // $F0 is buffer data the first time, and aborts the second time.
			leave();
			CHECK(status == READY || status == READY_PROTECTED);
			return status == READY_PROTECTED;
		}

		bytes save_state()
		{
			bytes state(game.get_state_size());
			game.save_state_mem(state.data());
			return state;
		}
	};

	bool all_erased(const byte *begin, int size)
	{
		return std::all_of(begin, begin + size, [](byte dat) { return dat == 0xFF; });
	}

	//---------------------------------------------
	// Mapper

	void test_rom_windows()
	{
		cart c;
		CHECK(c.game.get_rom()->has_battery());
		CHECK(c.read(0x0000) == 0 && c.read(0x3FFF) == 1);
		CHECK(c.read(0x4000) == 2 && c.read(0x6000) == 3);

		c.write(0x27FF, 0xFF); // only 7 bits
		CHECK(c.read(0x5FFF) == 127 && c.read(0x6000) == 3);
		c.write(0x37FF, 0x80);
		CHECK(c.read(0x4000) == 127 && c.read(0x7FFF) == 0);

		// Only $00 and $08 change the source.
		c.write(0x0C00, 1);
		c.write(0x2FFF, 8);
		CHECK(c.read(0x4000) == 0xFF && c.read(0x6000) == 0);
		c.write(0x2800, 1);
		CHECK(c.read(0x4000) == 0xFF);
		c.write(0x3800, 9);
		CHECK(c.read(0x6000) == 0);
		c.write(0x2800, 0);
		CHECK(c.read(0x4000) == 127);

		// ROM is read only.
		c.write(0x4000, 0x55);
		CHECK(c.read(0x4000) == 127);
	}

	void test_small_rom()
	{
		for (int size_code = 0; size_code < 5; size_code++) {
			// Use the test's exact-size buffer, so that sanitizers catch an overrun.
			bytes rom = make_rom(size_code);
			bytes no_save;
			cart c;
			CHECK(c.load(rom, no_save, true));
			for (int bank = 0; bank < 128; bank++) {
				c.write(0x2000, byte(bank));
				c.write(0x3000, byte(127 - bank));
				CHECK(c.read(0x5FFF) == bank % (4 << size_code));
				CHECK(c.read(0x7FFF) == (127 - bank) % (4 << size_code));
			}
		}
	}

	void test_sram_windows()
	{
		cart c;
		c.write(0xA123, 1);
		CHECK(c.read(0xA123) == 0xFF && c.battery()[0x0123] == 0xFF);

		c.write(0x03FF, 0x0A);
		c.write(0xA123, 2);
		c.write(0xB123, 3);
		CHECK(c.battery()[0x0123] == 2 && c.battery()[0x1123] == 3);

		c.write(0x07FF, 0xFF); // only 3 bits
		c.write(0x0BFF, 0x08);
		c.write(0xAFFF, 7);
		CHECK(c.battery()[0x7FFF] == 7 && c.read(0xB123) == 2);
		c.write(0x0800, 7);
		CHECK(c.read(0xBFFF) == 7);
		CHECK(all_erased(c.flash(), Mbc6::FLASH_SIZE));

		for (byte disable : {0x00, 0x1A}) {
			c.write(0x0000, 0x0A);
			CHECK(c.read(0xBFFF) == 7);
			c.write(0x0000, disable);
			c.write(0xBFFF, 5);
			CHECK(c.read(0xBFFF) == 0xFF && c.battery()[0x7FFF] == 7);
		}
	}

	//---------------------------------------------
	// Flash

	void test_unlock_and_id()
	{
		cart c;
		c.flash()[0] = 0x11;
		c.flash()[SECTOR] = 0x22;

		// Ignored while the chip is disabled.
		c.write(0x2800, 8);
		c.write(0x3800, 8);
		c.command(0x90);
		CHECK(c.read(0x4000) == 0xFF);
		c.write(0x0C00, 1);
		CHECK(c.flash_read(0) == 0x11);

		// A wrong address or value cancels the sequence.
		c.flash_write(0x5555, 0xAA);
		c.flash_write(0x2AAB, 0x55);
		c.flash_write(0x5555, 0x90);
		CHECK(c.flash_read(0) == 0x11);
		c.flash_write(0x5555, 0xAA);
		c.flash_write(0x2AAA, 0x54);
		c.flash_write(0x5555, 0x90);
		CHECK(c.flash_read(0) == 0x11);
		c.unlock();
		c.flash_write(0x5554, 0x90);
		CHECK(c.flash_read(0) == 0x11);

		// Commands only decode A14-A0, and both windows reach the same chip.
		c.write(0x2000, 0x7E);
		c.write(0x3000, 0x7D);
		c.write(0x5555, 0xAA);
		c.write(0x6AAA, 0x55);
		c.write(0x5555, 0x90);
		CHECK(c.flash_read(0x0000) == 0xC2);
		CHECK(c.flash_read(0x0001) == 0x81);
		CHECK(c.flash_read(0x1FFFE) == 0xC2); // sector 0
		CHECK(c.flash_read(0x0003) == 0xFF);
		CHECK(c.flash_read(0x20002) == 0x00); // sector 1
		CHECK(c.flash_read(0xFFFFC) == 0xC2);

		// Only a reset leaves ID mode.
		c.command(0xA0);
		CHECK(c.flash_read(0x0001) == 0x81);
		c.leave();
		CHECK(c.flash_read(0) == 0x11 && c.flash_read(SECTOR) == 0x22);

		// A cancelled two-byte command leaves no trace in the state.
		c.flash_read(0);
		const bytes state = c.save_state();
		c.command(0x80);
		c.leave();
		c.flash_read(0);
		CHECK(c.save_state() == state);
	}

	void test_program()
	{
		cart c;
		c.map_flash();

		// The buffer goes to the page that the committing write addresses.
		c.command(0xA0);
		CHECK(c.read(0x4000) == READY);
		for (int i = 0; i < 128; i++)
			c.flash_write(SECTOR + i, byte(i));
		CHECK(all_erased(c.flash(), Mbc6::FLASH_SIZE));
		c.flash_write(0xFFFFF, 0x55);
		CHECK(c.read(0x4000) == READY);
		c.leave();
		for (int i = 0; i < 128; i++)
			CHECK(c.flash_read(0xFFF80 + i) == i);
		CHECK(all_erased(c.flash(), 0xFFF80));

		// Programming only clears bits, and slots that were not loaded stay.
		c.program(SECTOR + 0x11, 0xF0); // $F0 is data in a new slot
		c.program(SECTOR + 0x11, 0x5F);
		c.program(SECTOR + 0x12, 0x34);
		CHECK(c.flash_read(SECTOR + 0x11) == 0x50);
		CHECK(c.flash_read(SECTOR + 0x12) == 0x34);
		CHECK(c.flash_read(SECTOR + 0x13) == 0xFF);

		// $F0 in a repeated slot aborts.
		c.command(0xA0);
		c.flash_write(SECTOR + 0x11, 0);
		c.flash_write(SECTOR + 0x11, 0xF0);
		CHECK(c.flash_read(SECTOR + 0x11) == 0x50);

		// A slot can be overwritten after another one was written.
		c.command(0xA0);
		c.flash_write(SECTOR + 0x81, 0);
		c.flash_write(SECTOR + 0x82, 0x77);
		c.flash_write(SECTOR + 0x81, 0x66);
		c.flash_write(SECTOR + 0x81, 0);
		c.leave();
		CHECK(c.flash_read(SECTOR + 0x81) == 0x66 && c.flash_read(SECTOR + 0x82) == 0x77);
	}

	void test_erase()
	{
		cart c;
		c.map_flash();
		c.write(0x1000, 1);
		for (int sector = 0; sector < 8; sector++) {
			c.program(sector * SECTOR, byte(sector));
			c.program(sector * SECTOR + SECTOR - 1, byte(sector));
		}

		c.command(0x80, 0x30, 3 * SECTOR - 2); // any address in sector 2
		CHECK(c.read(0x4000) == READY);
		c.leave();
		CHECK(all_erased(c.flash() + 2 * SECTOR, SECTOR));
		CHECK(c.flash_read(2 * SECTOR - 1) == 1 && c.flash_read(3 * SECTOR) == 3);

		c.command(0x80, 0x10, 0x5556); // wrong command address
		CHECK(c.flash_read(3 * SECTOR) == 3);

		c.command(0x80, 0x10);
		CHECK(c.read(0x4000) == READY);
		c.leave();
		CHECK(all_erased(c.flash(), Mbc6::FLASH_SIZE));
	}

	void test_write_enable()
	{
		cart c;
		c.write(0x13FF, 1); // independent of the chip enable
		c.map_flash();
		c.program(0, 0x12);
		CHECK(c.flash_read(0) == 0x12);

		c.write(0x0C00, 0);
		c.write(0x1000, 0);
		c.write(0x1400, 1); // not decoded
		c.write(0x0C00, 1);
		c.program(0, 0);
		c.command(0x80, 0x30, 0);
		CHECK(c.read(0x4000) == READY);
		c.leave();
		c.program(SECTOR, 0x34);
		CHECK(c.flash_read(0) == 0x12 && c.flash_read(SECTOR) == 0x34);
		c.command(0x80, 0x10);
		c.leave();
		CHECK(c.flash_read(0) == 0x12 && c.flash_read(SECTOR) == 0xFF);

		// These commands are ignored and do not enter status mode.
		c.command(0x60, 0x20, 0);
		CHECK(c.flash_read(0) == 0x12);
		c.command(0x60, 0x04);
		CHECK(c.flash_read(0) == 0x12);
		c.command(0x60, 0xE0);
		CHECK(c.flash_read(0) == 0x12);
		CHECK(!c.is_protected());

		// $60 is ignored right away, so the next unlock starts a new command.
		c.command(0x60, 0x90);
		CHECK(c.flash_read(0x0001) == 0x81);
		c.leave();

		// /WP goes low between the two bytes of the command.
		c.write(0x1000, 1);
		c.command(0x60);
		c.write(0x1000, 0);
		c.unlock();
		c.flash_write(0, 0x20);
		CHECK(c.flash_read(0) == 0x12);
		CHECK(!c.is_protected());
	}

	void test_sector0_protection()
	{
		cart c;
		c.map_flash();
		c.write(0x1000, 1);
		c.program(0x1FFFF, 0x12);

		for (int offset : {0x00000, 0x05555, 0x12345, 0x1FFFF}) {
			c.command(0x60, 0x20, offset);
			CHECK(c.read(0x4000) == READY_PROTECTED);
			c.leave();
			CHECK(c.is_protected());

			c.command(0x60, 0x40, SECTOR); // not in sector 0
			CHECK(c.is_protected());

			c.program(0x1FFFF, 0);
			c.program(SECTOR, 0x34);
			c.command(0x80, 0x30, 0);
			c.leave();
			CHECK(c.flash_read(0x1FFFF) == 0x12 && c.flash_read(SECTOR) == 0x34);
			c.command(0x80, 0x10);
			CHECK(c.read(0x4000) == READY_PROTECTED);
			c.leave();
			CHECK(c.flash_read(0x1FFFF) == 0x12 && c.flash_read(SECTOR) == 0xFF);

			c.command(0x60, 0x40, offset);
			CHECK(c.read(0x4000) == READY);
			c.leave();
			CHECK(!c.is_protected());
		}

		c.command(0x80, 0x30, 0);
		c.leave();
		CHECK(c.flash_read(0x1FFFF) == 0xFF);
	}

	void test_hidden_region()
	{
		cart c;
		c.map_flash();
		c.program_hidden(0x82, 0); // write protected
		CHECK(c.read_hidden(0x82) == 0xFF);

		c.write(0x1000, 1);
		c.command(0x60, 0x20, 0); // sector 0 protection does not cover it
		c.leave();
		c.program_hidden(0x02, 0x21);
		c.program_hidden(0x82, 0x42);
		CHECK(c.read_hidden(0x02) == 0x21 && c.read_hidden(0x82) == 0x42);
		CHECK(c.read_hidden(0xFFF82) == 0x42); // repeats every 256 bytes
		CHECK(all_erased(c.flash(), Mbc6::FLASH_SIZE));

		c.command(0x80, 0x10);
		c.leave();
		CHECK(c.read_hidden(0x82) == 0x42);

		c.write(0x1000, 0);
		c.command(0x60, 0x04);
		CHECK(c.read_hidden(0x82) == 0x42);
		c.write(0x1000, 1);
		c.command(0x60, 0x04);
		CHECK((c.read(0x4000) & READY) != 0);
		c.leave();
		CHECK(c.read_hidden(0x02) == 0xFF && c.read_hidden(0x82) == 0xFF);
	}

	//---------------------------------------------
	// Reset, saves and savestates

	// Give a cartridge state in every place that a reset or a load may touch.
	void fill_nonvolatile(cart &c)
	{
		c.write(0x0000, 0x0A);
		c.write(0xA000, 0x99);
		c.map_flash();
		c.write(0x1000, 1);
		c.program(SECTOR, 0x34);
		c.program_hidden(0x82, 0x42);
		c.command(0x60, 0x20, 0);
		c.leave();
	}

	void test_reset_and_load()
	{
		cart c;
		fill_nonvolatile(c);
		c.command(0xA0);
		c.flash_write(SECTOR, 0);

		// A soft reset restores the registers and drops the page buffer.
		c.game.reset();
		CHECK(c.read(0x4000) == 2 && c.read(0x6000) == 3 && c.read(0xA000) == 0xFF);
		c.write(0x2800, 8);
		CHECK(c.read(0x4000) == 0xFF);
		c.map_flash();
		c.flash_write(SECTOR, 0);
		CHECK(c.flash_read(SECTOR) == 0x34);
		c.program_hidden(0x82, 0); // /WP is low again
		CHECK(c.read_hidden(0x82) == 0x42);
		CHECK(c.is_protected());
		CHECK(c.battery()[0] == 0x99);

		// Loading a cartridge starts from an erased chip.
		bytes rom = make_rom();
		bytes no_save;
		CHECK(c.load(rom, no_save));
		c.map_flash();
		CHECK(c.read_hidden(0x82) == 0xFF);
		CHECK(!c.is_protected());
		CHECK(all_erased(c.battery(), Mbc6::BATTERY_SIZE));
	}

	void test_battery_layout()
	{
		CHECK(Mbc6::BATTERY_SIZE == 0x108000);

		cart c;
		fill_nonvolatile(c);
		rom *info = c.game.get_rom();
		CHECK(info->get_sram_size() == 0x8000 && info->get_battery_size() == 0x108000);
		const bytes save(c.battery(), c.battery() + info->get_battery_size());
		CHECK(save[0] == 0x99 && save[0x8000 + SECTOR] == 0x34);

		cart full(make_rom(), save);
		CHECK(std::equal(save.begin(), save.end(), full.battery()));
		full.map_flash();
		CHECK(full.flash_read(SECTOR) == 0x34);

		// An SRAM-only save leaves the flash erased. Extra bytes are ignored.
		cart sram_only(make_rom(), bytes(0x8000, 0x56));
		CHECK(sram_only.battery()[0] == 0x56 && sram_only.battery()[0x7FFF] == 0x56);
		CHECK(all_erased(sram_only.flash(), Mbc6::FLASH_SIZE));
		cart odd(make_rom(), bytes(0x8001, 0x56));
		CHECK(odd.flash()[0] == 0x56 && all_erased(odd.flash() + 1, Mbc6::FLASH_SIZE - 1));
		cart oversized(make_rom(), bytes(0x108000 + 0x1234, 0x56));
		CHECK(oversized.battery()[0x107FFF] == 0x56);

		// A wrong SRAM size in the header does not change the board.
		bytes rom_without_ram = make_rom();
		rom_without_ram[0x149] = 0;
		cart without_ram(rom_without_ram);
		CHECK(without_ram.game.get_rom()->get_sram_size() == 0x8000);
	}

	void test_reload()
	{
		cart c;
		fill_nonvolatile(c);
		byte save[1] = {0};
		bytes rom = make_rom();

		// A rejected load keeps the running cartridge.
		CHECK(!c.game.load_rom(rom.data(), int(rom.size()), save, -1, false));
		CHECK(!c.game.load_rom(rom.data(), int(rom.size()) - 1, nullptr, 0, false));
		CHECK(c.flash_read(SECTOR) == 0x34 && c.read_hidden(0x82) == 0x42);

		// Reloading may switch between a borrowed and an owned ROM buffer.
		bytes no_save;
		for (bool persistent : {true, false, false, true, true, false}) {
			CHECK(c.load(rom, no_save, persistent));
			CHECK((c.game.get_rom()->get_rom() == rom.data()) == persistent);
			CHECK(c.read(0x4000) == 2);
		}
		CHECK(rom == make_rom());
	}

	void test_savestate()
	{
		cart c;
		fill_nonvolatile(c);
		c.write(0x0400, 5);
		c.write(0x3800, 0);
		c.command(0xA0);
		c.flash_write(SECTOR + 0x11, 0x77);
		c.write(0x3000, 9);
		bytes state = c.save_state();

		// The cartridge header belongs to the loaded ROM, not to the state.
		cart restored;
		const rom_info header = *restored.game.get_rom()->get_info();
		bytes corrupt = state;
		std::memset(corrupt.data() + sizeof(gb_regs) + sizeof(gbc_regs), 0xEE, sizeof(rom_info));
		restored.game.restore_state_mem(corrupt.data());
		CHECK(restored.game.get_rom()->get_info()->cart_type == header.cart_type);
		CHECK(restored.game.get_rom()->get_info()->rom_size == header.rom_size);
		CHECK(restored.save_state() == state);

		// Continue in the middle of the page load.
		CHECK(restored.read(0x4000) == READY_PROTECTED && restored.read(0x6000) == 9);
		restored.write(0x4011, 0);
		restored.leave();
		CHECK(restored.flash_read(SECTOR + 0x11) == 0x77 && restored.flash_read(SECTOR) == 0x34);
		CHECK(restored.read_hidden(0x82) == 0x42 && restored.is_protected());
		restored.write(0xA000, 0x65);
		CHECK(restored.battery()[0x5000] == 0x65 && restored.battery()[0] == 0x99);
	}

	// Out-of-range fields must leave a usable mapper, not just a harmless one.
	void test_out_of_range_savestate()
	{
		const bytes rom = make_rom(0);
		bytes battery(Mbc6::BATTERY_SIZE, 0x00);
		battery[0x7000] = 0x77; // SRAM bank 7
		Mbc6 mapper;
		size_t state_size = 0;
		serializer counter(&state_size, serializer::COUNT);
		mapper.serialize(counter);
		bytes state(state_size, 0xFF);
		serializer load(state.data(), serializer::LOAD_BUF);
		mapper.serialize(load);

		CHECK(mapper.read(0xA000, rom.data(), rom.size(), battery.data()) == 0x77);
		CHECK(mapper.read(0x4000, rom.data(), rom.size(), battery.data()) == 0x00); // array mode
		const std::pair<word, byte> read_id[] = {
			{0x2000, 2}, {0x3000, 1}, {0x5555, 0xAA}, {0x6AAA, 0x55}, {0x5555, 0x90}};
		for (auto &cycle : read_id)
			mapper.write(cycle.first, cycle.second, battery.data());
		CHECK(mapper.read(0x4000, rom.data(), rom.size(), battery.data()) == 0xC2);
	}

	// Load corrupt states and use the mapper at random. The guard bytes around the
	// exact-size buffers catch stray writes, and sanitizers catch stray reads.
	void test_corrupt_savestates()
	{
		const size_t GUARD = 0x10000;
		bytes memory(GUARD + Mbc6::BATTERY_SIZE + GUARD, 0xA5);
		byte *battery = memory.data() + GUARD;
		const bytes rom = make_rom(0);
		std::mt19937 random(6);

		Mbc6 mapper;
		size_t state_size = 0;
		serializer counter(&state_size, serializer::COUNT);
		mapper.serialize(counter);
		bytes state(state_size), resaved(state_size), reloaded(state_size);

		for (int round = 0; round < 20000; round++) {
			for (byte &dat : state)
				dat = byte(random());
			serializer load(state.data(), serializer::LOAD_BUF);
			mapper.serialize(load);

			// The sanitized state must be stable.
			serializer save(resaved.data(), serializer::SAVE_BUF);
			mapper.serialize(save);
			serializer load_again(resaved.data(), serializer::LOAD_BUF);
			mapper.serialize(load_again);
			serializer save_again(reloaded.data(), serializer::SAVE_BUF);
			mapper.serialize(save_again);
			CHECK(resaved == reloaded);

			for (int i = 0; i < 32; i++) {
				word adr = word(random() % 0xA000);
				if (adr >= 0x8000)
					adr += 0x2000; // SRAM
				mapper.read(adr, rom.data(), rom.size(), battery);
				if (i == 8) { // make flash commands likely
					mapper.write(0x0C00, 1, battery);
					mapper.write(0x2800, 8, battery);
				}
				if (random() % 4 == 0)
					adr = word(0x4000 | (adr & 0x1FFF));
				const byte dat = byte(random());
				mapper.write(adr, dat, battery);
				if (random() % 4 == 0)
					mapper.write(adr, dat, battery); // commit a page
			}
		}
		CHECK(std::all_of(memory.begin(), memory.begin() + GUARD, [](byte dat) { return dat == 0xA5; }));
		CHECK(std::all_of(memory.end() - GUARD, memory.end(), [](byte dat) { return dat == 0xA5; }));
	}

	//---------------------------------------------
	// CPU and DMA

	void start_vram_dma(cart &c, word src, word dest, byte control)
	{
		c.write(0xFF51, byte(src >> 8));
		c.write(0xFF52, byte(src));
		c.write(0xFF53, byte(dest >> 8));
		c.write(0xFF54, byte(dest));
		c.write(0xFF55, control);
	}

	// Window A = flash with a pattern, window B = ROM bank 9, SRAM bank 7 at $B000.
	void map_dma_sources(cart &c)
	{
		c.map_flash();
		c.write(0x3800, 0);
		c.write(0x2000, 127);
		c.write(0x3000, 9);
		c.write(0x0000, 0x0A);
		c.write(0x0800, 7);
		for (int i = 0; i < BANK; i++)
			c.flash()[127 * BANK + i] = byte(i ^ 0x5A);
		std::memset(c.battery(), 0x44, 0x1000);
		std::memset(c.battery() + 0x7000, 0x77, 0x1000);
	}

	void test_oam_dma()
	{
		cart c;
		map_dma_sources(c);
		const byte *oam = c.bus->get_oam();

		c.write(0xFF46, 0x5F);
		for (int i = 0; i < 0xA0; i++)
			CHECK(oam[i] == byte((0x1F00 + i) ^ 0x5A));
		const std::pair<byte, byte> sources[] = {{0x20, 1}, {0x60, 9}, {0xAF, 0x44}, {0xB0, 0x77}};
		for (auto &source : sources) {
			c.write(0xFF46, source.first);
			CHECK(oam[0] == source.second && oam[0x9F] == source.second);
		}

		c.write(0xC000, 0x31);
		c.write(0xFF46, 0xC0);
		CHECK(oam[0] == 0x31);
	}

	void test_general_dma()
	{
		cart c;
		map_dma_sources(c);
		const byte *vram = c.bus->get_vram();

		// Copy across the boundary of the windows, from flash into ROM.
		start_vram_dma(c, 0x5F80, 0x0100, 0x0F);
		for (int i = 0; i < 0x80; i++)
			CHECK(vram[0x100 + i] == byte((0x1F80 + i) ^ 0x5A) && vram[0x180 + i] == 9);
		CHECK(vram[0x0FF] == 0 && vram[0x200] == 0);

		start_vram_dma(c, 0xAFF0, 0x0400, 0x01);
		CHECK(vram[0x400] == 0x44 && vram[0x40F] == 0x44 && vram[0x410] == 0x77);

		c.write(0xFF4F, 1);
		start_vram_dma(c, 0x6000, 0x0000, 0x00);
		CHECK(vram[0x2000] == 9 && vram[0x200F] == 9 && vram[0x2010] == 0);
	}

	void test_hblank_dma()
	{
		for (bool stepped : {false, true}) {
			for (word src : {0x5FF0, 0xAFF0}) {
				cart c;
				map_dma_sources(c);
				start_vram_dma(c, src, 0x0200, 0x81);
				if (stepped)
					for (int i = 0; i < 3 * 456 / 4; i++)
						c.game.run_step();
				else
					for (int i = 0; i < 2; i++)
						c.game.run();
				const byte *vram = c.bus->get_vram();
				CHECK(vram[0x20F] == (src < 0x8000 ? byte(0x1FFF ^ 0x5A) : 0x44));
				CHECK(vram[0x210] == (src < 0x8000 ? 9 : 0x77));
				CHECK(vram[0x220] == 0);
				CHECK(c.read(0xFF55) == 0xFF); // finished
			}
		}
	}

	// Load a corrupt machine state in the middle of an HBlank DMA. The transfer
	// must go through the mapper, stay inside VRAM and never use stale pointers.
	void test_malformed_hblank_dma_state()
	{
		cart source;
		map_dma_sources(source);
		start_vram_dma(source, 0x5FF0, 0x0200, 0x83);
		bytes state = source.save_state();

		// Layout: rom::serialize, cpu::serialize (starts with the RAM and VRAM bank,
		// ends with the DMA registers), mbc::serialize.
		const int dma[] = {0x5FF0, 0x0200, 4}; // dma_src, dma_dest, dma_rest
		const byte *dma_bytes = reinterpret_cast<const byte *>(dma);
		const auto found = std::search(state.begin(), state.end(), dma_bytes, dma_bytes + sizeof(dma));
		CHECK(found != state.end());
		byte *dma_state = &*found;
		byte *bank_state = state.data() + sizeof(gb_regs) + sizeof(gbc_regs) + sizeof(rom_info) + Mbc6::BATTERY_SIZE;
		byte *dma_first = dma_state + sizeof(dma) + sizeof(int); // after gdma_rest
		byte *mapper_state = dma_first + 1 + 5;                  // after _ff6c to _ff75
		CHECK(*dma_first == 1 && *mapper_state == 127);

		const int bad_banks[] = {-1, -1};
		const int bad_dma[] = {0x7FFF5FF0, -16, -1};
		size_t mapper_size = 0;
		serializer counter(&mapper_size, serializer::COUNT);
		Mbc6().serialize(counter);
		std::memcpy(bank_state, bad_banks, sizeof(bad_banks));
		std::memcpy(dma_state, bad_dma, sizeof(bad_dma));
		std::memset(mapper_state, 0xFF, mapper_size); // both windows on flash bank 127

		for (byte first : {0, 1}) {
			*dma_first = first;
			for (bool stepped : {false, true}) {
				cart c;
				c.game.restore_state_mem(state.data());
				auto run_lines = [&](int lines) {
					for (int i = 0; i < (stepped ? lines * 456 / 4 : lines); i++)
						stepped ? c.game.run_step() : c.game.run();
				};
				run_lines(3);
				const byte *vram = c.bus->get_vram() + 0x2000;
				for (int i = 0; i < 16; i++)
					CHECK(vram[0x1FF0 + i] == byte((0x1FF0 + i) ^ 0x5A) && vram[i] == byte(i ^ 0x5A));
				run_lines(30 * 154); // until the source has covered the whole bus
			}
		}
	}

	void test_code_in_flash()
	{
		cart c;
		c.map_flash();
		// Starts at the end of window A and continues in window B.
		const byte code[] = {
			0x3E, 0x5A,       // LD A,$5A
			0xEA, 0x40, 0xC0, // LD ($C040),A
			0x18, 0xFE        // JR itself
		};
		c.write(0x2000, 16);
		c.write(0x3000, 40);
		std::memcpy(c.flash() + 17 * BANK - 3, code, 3);
		std::memcpy(c.flash() + 40 * BANK, code + 3, sizeof(code) - 3);
		c.bus->get_regs()->PC = 0x5FFD;
		c.bus->exec(100);
		CHECK(c.read(0xC040) == 0x5A);
		CHECK(c.bus->get_regs()->PC >= 0x6002 && c.bus->get_regs()->PC <= 0x6004);
	}

	//---------------------------------------------
	// libretro

	unsigned mapped_sram_size;

	void core_log(enum retro_log_level, const char *, ...) {}

	bool core_environment(unsigned command, void *data)
	{
		if (command == RETRO_ENVIRONMENT_GET_LOG_INTERFACE) {
			static_cast<retro_log_callback *>(data)->log = core_log;
			return true;
		}
		if (command == RETRO_ENVIRONMENT_SET_MEMORY_MAPS) {
			const retro_memory_map *map = static_cast<const retro_memory_map *>(data);
			const void *sram = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
			for (unsigned i = 0; i < map->num_descriptors; i++)
				if (map->descriptors[i].ptr == sram)
					mapped_sram_size = unsigned(map->descriptors[i].len);
			return true;
		}
		return false;
	}

	void core_video(const void *, unsigned, unsigned, size_t) {}
	void core_audio(int16_t, int16_t) {}
	size_t core_audio_batch(const int16_t *, size_t frames) { return frames; }
	void core_input_poll() {}
	int16_t core_input_state(unsigned, unsigned, unsigned, unsigned) { return 0; }

	struct core
	{
		core()
		{
			retro_set_environment(core_environment);
			retro_set_video_refresh(core_video);
			retro_set_audio_sample(core_audio);
			retro_set_audio_sample_batch(core_audio_batch);
			retro_set_input_poll(core_input_poll);
			retro_set_input_state(core_input_state);
			retro_init();
		}

		~core()
		{
			retro_unload_game();
			retro_deinit();
		}
	};

	void test_libretro_save_and_state()
	{
		core session;
		const bytes rom = make_rom();
		retro_game_info info = {};
		info.data = rom.data();
		info.size = rom.size();
		CHECK(retro_load_game(&info));
		CHECK(retro_get_memory_size(RETRO_MEMORY_SAVE_RAM) == 0x108000);
		CHECK(mapped_sram_size == 0x8000); // achievements only see the SRAM

		// The frontend loads a save by writing to this buffer.
		byte *save = static_cast<byte *>(retro_get_memory_data(RETRO_MEMORY_SAVE_RAM));
		CHECK(all_erased(save, 0x108000));
		save[0] = 0x12;
		save[0x107FFF] = 0x34;
		const size_t state_size = retro_serialize_size();
		CHECK(state_size > 0x108000);
		bytes state(state_size);
		CHECK(retro_serialize(state.data(), state.size()));

		save[0] = save[0x107FFF] = 0;
		CHECK(retro_unserialize(state.data(), state.size()));
		CHECK(save[0] == 0x12 && save[0x107FFF] == 0x34);
		retro_run();
	}
}

int main()
{
	const std::pair<const char *, void (*)()> tests[] = {
		{"ROM windows", test_rom_windows},
		{"small ROM", test_small_rom},
		{"SRAM windows", test_sram_windows},
		{"unlock sequence and ID", test_unlock_and_id},
		{"program", test_program},
		{"erase", test_erase},
		{"flash write enable", test_write_enable},
		{"sector 0 protection", test_sector0_protection},
		{"hidden region", test_hidden_region},
		{"reset and load", test_reset_and_load},
		{"battery layout", test_battery_layout},
		{"reload", test_reload},
		{"savestate", test_savestate},
		{"out-of-range savestate", test_out_of_range_savestate},
		{"corrupt savestates", test_corrupt_savestates},
		{"OAM DMA", test_oam_dma},
		{"general purpose DMA", test_general_dma},
		{"HBlank DMA", test_hblank_dma},
		{"malformed HBlank DMA state", test_malformed_hblank_dma_state},
		{"code in flash", test_code_in_flash},
		{"libretro save and state", test_libretro_save_and_state},
	};
	for (auto &test : tests) {
		std::printf("%s\n", test.first);
		std::fflush(stdout);
		test.second();
	}
	std::printf("All MBC6 tests passed\n");
	return 0;
}
