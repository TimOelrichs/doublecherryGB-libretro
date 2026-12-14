#pragma once
#include <thread>
#include <string_view>
#include <cstring>

#include "inline_variables.h"
#include "../DoubleCherryEngine/libretro.h"

#include "../../extern/libretro-common/include/features/features_cpu.h"
#include "inline_auto_link_cable_config.h"

// Netplay (Netpacket) interface
void handlePlayerJoined();



void set_cart_name(byte* rombuf)
{
    int write_index = 0;

    for (int i = 0; i < 16; i++) {
        byte current_char = rombuf[0x134 + i];

        if (current_char >= 32 && current_char <= 126) {
            cart_name[write_index] = current_char;
            write_index++;
        }
    }

    cart_name[write_index] = '\0';

    log_cb(RETRO_LOG_INFO, cart_name);
}


void display_message(std::string msg_str, unsigned int seconds, bool alt)
{
    seconds %= 10;

if (libretro_msg_interface_version >= 1)
{
    struct retro_message_ext msg = {
       msg_str.data(),
       seconds * 1000,
       1,
       RETRO_LOG_INFO,
       RETRO_MESSAGE_TARGET_OSD,
       alt ? RETRO_MESSAGE_TYPE_NOTIFICATION_ALT : RETRO_MESSAGE_TYPE_NOTIFICATION,
       -1
    };
    environ_cb(RETRO_ENVIRONMENT_SET_MESSAGE_EXT, &msg);
}
else
{
    struct retro_message msg = {
        msg_str.data(),
       seconds * 60
    };
    environ_cb(RETRO_ENVIRONMENT_SET_MESSAGE, &msg);
}
}
void display_message(std::string msg_str) { display_message(msg_str, 5, false); }
void display_message_alt(std::string msg_str) { display_message(msg_str, 5, true); }

char* read_file_to_buffer(const char* filename, size_t* file_size) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Failed to open file: %s\n", filename);
        return NULL;
    }

    // Determine the size of the file
    fseek(file, 0, SEEK_END);
    *file_size = ftell(file);
    rewind(file);

    // Allocate memory for the buffer to hold the file contents
    char* buffer = (char*)malloc(*file_size);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    // Read the file into the buffer
    size_t bytes_read = fread(buffer, 1, *file_size, file);

    // Close the file
    fclose(file);

    if (bytes_read != *file_size) {
        printf("Failed to read the entire file\n");
        free(buffer);
        return NULL;
    }

    return buffer;
}


// To avoid missed frames, see https://bsnes.org/articles/input-latency
void performExtraInputPoll() {
    // 1. Get the highly accurate monotonic time in microseconds
    retro_time_t current_time = cpu_features_get_time_usec();

    // 2. Calculate elapsed time in milliseconds (1 ms = 1000 us)
    long elapsed_ms = (current_time - inputpoll_start_time) / 1000;

    // 3. Check if the polling interval has passed
    if (elapsed_ms >= extra_inputpolling_interval) {
        inputpoll_start_time = current_time;
        input_poll_cb();
    }
}


static void update_multiplayer_geometry() {

    log_cb(RETRO_LOG_INFO, "BEFORE UPDATE GEOMETRY\n");
    int base_w = 160;
    int base_h = 144;

    if (cocktail_mode_vertical && _show_player_screen == 2 && emulated_gbs == 2)
    {
        base_w = 144;
        base_h = 160;
    }

    int screenw = base_w;
    int screenh = base_h;


    auto split_factor = [](int n) {
        if (n < 5)  return 2;
        if (n < 10) return 3;
        return 4;
        };

    if (_screen_4p_split && (_number_of_local_screens == 1 || _show_player_screen == emulated_gbs) && emulated_gbs != 2) {
        int f = split_factor(emulated_gbs);
        screenw *= f;
        screenh *= f;
    }
    else if (emulated_gbs > 1 && _show_player_screen == 2 && _number_of_local_screens == 1) {
        if (_screen_vertical)
            screenh *= emulated_gbs;
        else
            screenw *= emulated_gbs;
    }
    else if (_number_of_local_screens > 1) {
        if (_screen_vertical)
            screenh *= _number_of_local_screens;
        else
            screenw *= _number_of_local_screens;
    }
    else if (_screen_vertical)
        screenh *= emulated_gbs;
    else
        screenw *= emulated_gbs;

    //TODO: Tidy up
    if (!show_all_screens) {
        screenw = base_w;
        screenh = base_h;
    }


    my_av_info.geometry.base_width = screenw;
    my_av_info.geometry.base_height = screenh;
    my_av_info.geometry.aspect_ratio = static_cast<float>(screenw) / screenh;

    already_checked_options = true;
    log_cb(RETRO_LOG_INFO, "BEFORE SET GEOMETRY\n");
    //environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, my_av_info);
    environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, &my_av_info);
    log_cb(RETRO_LOG_INFO, "AFTER SET GEOMETRY\n");

}

#include "inline_options_functions.h"

void check_special_hotkey() {

    mouse_x = input_state_cb(0, RETRO_DEVICE_MOUSE, 0, RETRO_DEVICE_ID_MOUSE_X);
    current_mouse_click = input_state_cb(0, RETRO_DEVICE_MOUSE, 0, RETRO_DEVICE_ID_MOUSE_LEFT);

    int16_t key_state; 
    //check upper numkeys
    for (int i = 0; i < 10; i++)
    {
        key_state = input_state_cb(0, RETRO_DEVICE_KEYBOARD, 0, 48 + i);
        if (key_state)
        {
            dcgb_hotkey_pressed = i;
            return; 
        }
    }
    //check numpad keys
    for (int i = 0; i < 16; i++)
    {
        key_state = input_state_cb(0, RETRO_DEVICE_KEYBOARD, 0, 256 + i);
        if (key_state)
        {   
            dcgb_hotkey_pressed = i < 10 ? i : 256 + i;
            return;
        }
    }

    //check NUMLOCK
    key_state = input_state_cb(0, RETRO_DEVICE_KEYBOARD, 0, RETROK_NUMLOCK);
    if (key_state) {
        dcgb_hotkey_pressed = 300;
        return;
    }

    //check SELECT BUTTON
    key_state = input_state_cb(0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT);
    if (key_state)
    {
        //check if also the start button is pressed
        key_state = input_state_cb(0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START);
        dcgb_hotkey_pressed = key_state ? 0x30 : 0x10;
        return; 
    }

    key_state = input_state_cb(0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L2);
    if (key_state)
    {
        dcgb_hotkey_pressed = key_state ? 0x40 : 0x20;
        return;
    }

    dcgb_hotkey_pressed = -1; 


 
}

void hotkey_handle() {

    if (hotkey_target) {
        check_special_hotkey();
        if (dcgb_hotkey_pressed >= 0 && dcgb_hotkey_pressed != dcgb_last_hotkey_pressed) {
            dcgb_last_hotkey_pressed = dcgb_hotkey_pressed;
            hotkey_target->handle_special_hotkey(dcgb_hotkey_pressed);
            return;
        }
        if (dcgb_hotkey_frame_counter++ >= 60) {
            dcgb_hotkey_frame_counter = 0;
            dcgb_last_hotkey_pressed = -1;
        }
  
    }

}

void check_for_new_players() {

    //check Multiplayer new player
    int16_t key_state;
    //check if also the start button is pressed
    if (emulated_gbs <= 16) {
        key_state = input_state_cb(emulated_gbs, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L);
        if (key_state)
        {
            // struct retro_variable var;
             //var.key = "dcgb_emulated_gameboys";
             //var.value = "3";
            // environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);
            ++emulated_gbs;


            check_variables();

            if (emulated_gbs == 2) {
                _screen_4p_split = false;
                _screen_vertical = false;
            }
            else {
                _screen_4p_split = true;
            }
            _show_player_screen = emulated_gbs;

            auto_link_multiplayer();
            display_message("Player joined");

            update_multiplayer_geometry();
        }
    }
}


void log_save_state(uint8_t* data, size_t size)
{
    if (logging_transfers_to_file_allowed)
    {
        std::string filePath = "./dmg07_savesate_log.bin";
        std::ofstream ofs(filePath.c_str(), std::ios_base::out | std::ios_base::app);

        for (size_t i = 0; i < size; i++)
        {
            ofs << data[i];
        }

        ofs.close();
    }
}

void set_memory_maps() {

    unsigned sramlen = v_gb[0]->get_rom()->get_sram_size();
    const uint64_t vram = RETRO_MEMDESC_VIDEO_RAM;
    const uint64_t rom = RETRO_MEMDESC_CONST;
    const uint64_t mainram = RETRO_MEMDESC_SYSTEM_RAM;
    struct retro_memory_map mmaps;

    struct retro_memory_descriptor descs[10] =
    {
       { mainram, v_gb[0]->get_cpu()->get_ram(),     0, 0xC000,          0, 0, 0x1000, NULL},
       { mainram, v_gb[0]->get_cpu()->get_ram(),     0x1000, 0xD000,          0, 0, 0x1000, NULL },
       { mainram, v_gb[0]->get_cpu()->get_stack() ,     0, 0xFF80,          0, 0, 0x0080, NULL},
       { vram,    v_gb[0]->get_cpu()->get_vram(),         0, 0x8000,          0, 0, 0x2000, NULL},
       {       0, v_gb[0]->get_cpu()->get_oam(),       0, 0xFE00, 0xFFFFFFE0, 0, 0x00A0, NULL},
       {     rom, v_gb[0]->get_rom()->get_rom(),     0, 0x0000,          0, 0, 0x4000, NULL },
       {     rom, v_gb[0]->get_rom()->get_rom(),     0x4000, 0x4000,          0, 0, 0x4000, NULL },
       {       0, v_gb[0]->get_cpu()->get_oam(),   0x100, 0xFF00,          0, 0, 0x0080, NULL },
       {       0, 0,                     0,      0,          0, 0,      0,    0 },
       {       0, 0,                     0,      0,          0, 0,      0,    0 }
    };



    unsigned i = 8;
    if (sramlen)
    {
        descs[i].ptr = v_gb[0]->get_mbc()->get_sram();
        descs[i].start = 0x0000;
        descs[i].select = (size_t)~0x1FFF;
        descs[i].len = sramlen;
        i++;
    }

    if (v_gb[0]->get_rom()->get_info()->cart_type > 1)
    {
        descs[i].flags = mainram;
        descs[i].ptr = v_gb[0]->get_cpu()->get_ram();
        descs[i].start = 0x00000;
        descs[i].select = 0xFFFFA000;
        descs[i].len = 0x6000;
        i++;
    }

    mmaps.descriptors = descs;
    mmaps.num_descriptors = i;
    environ_cb(RETRO_ENVIRONMENT_SET_MEMORY_MAPS, &mmaps);

    bool yes = true;
    environ_cb(RETRO_ENVIRONMENT_SET_SUPPORT_ACHIEVEMENTS, &yes);

}

#include "./services/printer/include/printer_registry.hpp"
#include "./services/printer/include/png_printer.hpp"
#include "./services/printer/include/bmp_printer.hpp"

void init_printer_registry() {
    PrinterRegistry::register_printer("png", std::make_unique<PNGPrinter>());
    PrinterRegistry::register_printer("bmp", std::make_unique<BMPPrinter>());
}

void deinit_printer_registry()
{
    PrinterRegistry::shutdown();
}

void handlePlayerJoined()
{
    auto_link_multiplayer();
    if (emulated_gbs <= 2)
    {
        _screen_4p_split = false;
        //use same save file for both instances
        memcpy(v_gb[1]->get_rom()->get_sram(), v_gb[0]->get_rom()->get_sram(), v_gb[0]->get_rom()->get_sram_size());

    }
    else _screen_4p_split = true;
    if (_show_player_screen > 0)
    update_multiplayer_geometry();
}


static void set_fastforward_override(bool fastforward, float target_ratio)
{
    struct retro_fastforwarding_override ff_override = {};

    if (!libretro_supports_ff_override)
        return;

    ff_override.ratio        = target_ratio;
    ff_override.notification = true;

    if (fastforward)
    {
        ff_override.fastforward    = true;
        ff_override.inhibit_toggle = true;
    }
    else
    {
        ff_override.fastforward    = false;
        ff_override.inhibit_toggle = false;
    }

    environ_cb(RETRO_ENVIRONMENT_SET_FASTFORWARDING_OVERRIDE, &ff_override);
}

static void check_fastforward_override()
{
    // 1. Raw-Wert holen und bereinigen
    int16_t r2_raw = input_state_cb(0, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_BUTTON, RETRO_DEVICE_ID_JOYPAD_R2);
    if (r2_raw < 0) r2_raw = 0;

    // 2. Standardwerte für DIESEN Frame setzen
    float target_ratio = -1.0f;

    // Prüfen, ob die Taste digital ODER analog gedrückt ist
    bool is_pressed = (r2_raw > 500) || input_state_cb(0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R2);
    libretro_ff_enabled = libretro_supports_ff_override && is_pressed;

    // 3. Wenn analoger Druck da ist, berechne die dynamische Ratio
    if (r2_raw > 500)
    {
        float trigger_val = (float)r2_raw / 32767.0f;
        float min_speed = 1.0f;
        float max_speed = 10.0f;

        target_ratio = min_speed + (trigger_val * (max_speed - min_speed));
    }
    // Wenn NUR digital gedrückt (Fallback), nutze den Standardwert des Frontends (-1.0f)
    else if (libretro_ff_enabled)
    {
        target_ratio = -1.0f;
    }

    // 4. Prüfen, ob sich im Vergleich zum LETZTEN Frame etwas geändert hat
    bool ratio_changed = fabsf(libretro_ff_prev_ratio - target_ratio) > 0.01f;
    bool state_changed = libretro_ff_enabled != libretro_ff_enabled_prev;

    if (ratio_changed || state_changed)
    {
        // Update senden
        set_fastforward_override(libretro_ff_enabled, target_ratio);

        // Tracking-Variablen für den nächsten Frame sichern
        libretro_ff_prev_ratio = target_ratio;
        libretro_ff_enabled_prev = libretro_ff_enabled;
    }
}