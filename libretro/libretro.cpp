#ifndef DISABLE_SOCKETS
    #include "linkcable/include/Mobile_Adapter_GB.hpp"
#endif

#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1 // for fopencookie hack in serialize_size
#endif

#include <stdlib.h>
#include <cstdint>

#include "DoubleCherryEngine/libretro.h"
#include "libretro_core_options.h"
#include "../gb_core/gb.h"
#include "dmy_renderer.h"
#include "serializer.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <time.h>
#include <random>


#include "inline/inline_variables.h"
#include "inline/inline_functions.h"

static void reset_and_apply_core_options_visibility(void);

static void check_variables(void);

void retro_get_system_info(struct retro_system_info *info)
{
    info->library_name = "DoubleCherryGB";
#ifndef GIT_VERSION
#define GIT_VERSION ""
#endif
    info->library_version = "v0.20.0" GIT_VERSION;
    info->need_fullpath = false;
    info->valid_extensions = "gb|dmg|gbc|cgb|sgb";
}

void retro_get_system_av_info(struct retro_system_av_info *info)
{
    gbc_rgbSubpixel_upscale_factor = 1; // Default value

    int base_w = 160 * gbc_rgbSubpixel_upscale_factor;
    int base_h = 144 * gbc_rgbSubpixel_upscale_factor;

   
    int screen_count = 1;
    if (_show_player_screen == emulated_gbs)
        screen_count = emulated_gbs;
    else if (_number_of_local_screens > 1)
        screen_count = _number_of_local_screens;

   
    auto split_factor = [](int n) {
        if (n <= 1) return 1;
        if (n <= 4) return 2;
        if (n <= 9) return 3;
        return 4;
        };

    int w = base_w;
    int h = base_h;

    if (screen_count > 1) {
        if (_screen_4p_split && screen_count > 2) {
            int f = split_factor(screen_count);
            w *= f;
            h *= f;
        }
        else if (_screen_vertical) {
            h *= screen_count;
        }
        else {
            w *= screen_count;
        }
    }

    // Geometriegrenzen setzen

    info->geometry.max_width = base_w * max_gbs;
    info->geometry.max_height = base_h * max_gbs;

    info->timing.fps = 4194304.0 / 70224.0;
    info->timing.sample_rate = 44100;
    info->geometry.base_width = w;
    info->geometry.base_height = h;
    info->geometry.aspect_ratio = float(w) / float(h);
    //*info = my_av_info;

    //memcpy(my_av_info, info, sizeof(*my_av_info));
    memcpy(&my_av_info, info, sizeof(my_av_info));

    check_variables();
}

void retro_init(void)
{

    //my_av_info = (retro_system_av_info*) calloc(1, sizeof(*my_av_info));
    memset(&my_av_info, 0, sizeof(my_av_info));
    unsigned level = 4;
    struct retro_log_callback log;

    if (environ_cb(RETRO_ENVIRONMENT_GET_LOG_INTERFACE, &log))
        log_cb = log.log;
    else
        log_cb = NULL;

   
    if (environ_cb(RETRO_ENVIRONMENT_GET_LED_INTERFACE, &led)) {
        led_state_cb = led.set_led_state;
    }
    else {
        led_state_cb = 0;
    }

 
    if (environ_cb(RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE, &rumble)) {
        rumble_state_cb = rumble.set_rumble_state;
    }
    else {
        rumble_state_cb = 0;
    }

    // Sensor Interface anfordern
    //bool sensors_available = true;
    if (environ_cb(RETRO_ENVIRONMENT_GET_SENSOR_INTERFACE, &sensor_interface)) {
        set_sensor_state = sensor_interface.set_sensor_state;
        get_sensor_input = sensor_interface.get_sensor_input;

        // Sensoren aktivieren (falls verfügbar)
        if (set_sensor_state) {
            set_sensor_state(0, RETRO_SENSOR_ACCELEROMETER_ENABLE, 60); // 60 Hz
            set_sensor_state(0, RETRO_SENSOR_GYROSCOPE_ENABLE, 60);
        }
    }

    environ_cb(RETRO_ENVIRONMENT_SET_PERFORMANCE_LEVEL, &level);

    if (environ_cb(RETRO_ENVIRONMENT_GET_INPUT_BITMASKS, NULL))
        libretro_supports_bitmasks = true;

    retro_pixel_format fmt = RETRO_PIXEL_FORMAT_RGB565;
    if (environ_cb(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt)) {
        rgb565_mode = true;
    } else {
        fmt = RETRO_PIXEL_FORMAT_XRGB8888;
        environ_cb(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt);
        rgb565_mode = false;
    }

    libretro_supports_ff_override = false;
    if (environ_cb(RETRO_ENVIRONMENT_SET_FASTFORWARDING_OVERRIDE, NULL))
        libretro_supports_ff_override = true;
}

void retro_deinit(void)
{
    /*
    if (my_av_info)
    {
        free(my_av_info);
        my_av_info = nullptr;
    }*/
    deinit_printer_registry();
    libretro_supports_bitmasks = false;

    //emulated_gbs increase by joined player by buttonpress should be saved in the settings
    if (player_joined_with_joypad_press)
    {
        emulated_gbs = 1;
        player_joined_with_joypad_press = false;

        struct retro_variable var;
        var.key = "dcgb_emulated_gameboys";
        std::string gbs_str = std::to_string(emulated_gbs_before_playerjoined_bypress);
        var.value =  gbs_str.c_str();
        environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);
    }




}

bool retro_load_game(const struct retro_game_info *info)
{
    log_cb(RETRO_LOG_INFO, "Init BEFORE LOAD ROM\n");
    size_t rom_size = 0;
    byte* rom_data = nullptr;
    const retro_game_info_ext* info_ext = nullptr;

    mode = MODE_SINGLE_GAME;
    v_gb.clear();
    render.clear();

    environ_cb(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, input_desc);
    log_cb(RETRO_LOG_INFO, "SET INPUT DESC\n");

    if (environ_cb(RETRO_ENVIRONMENT_GET_GAME_INFO_EXT, &info_ext) &&
        info_ext->persistent_data)
    {
        rom_data = (byte*)info_ext->data;
        rom_size = info_ext->size;
        libretro_supports_persistent_buffer = true;
    }
    else {
        rom_data = (byte*)info->data;
        rom_size = info->size;
    }


    v_gb.reserve(max_gbs);
    render.reserve(max_gbs);
   // mobile_adapter = new Mobile_Adapter_GB(v_gb[0]);

    log_cb(RETRO_LOG_INFO, "BEFORE INIT GBS\n");
    for (byte i = 0; i < max_gbs; i++) {
        auto r = new dmy_renderer(i);
        auto g = new gb(r, true, true);

        _serialize_size[i] = 0;
        if (!g->load_rom(rom_data, rom_size, nullptr, 0, libretro_supports_persistent_buffer))
            return false;

        render.push_back(std::move(r));
        v_gb.push_back(std::move(g));
    }
    log_cb(RETRO_LOG_INFO, "AFTER INIT GBS\n");
    // Cartridge-Infos
    set_cart_name(rom_data);
    is_gbc_rom = v_gb[0]->get_rom()->get_info()->gb_type == 3 || v_gb[0]->get_rom()->get_info()->gb_type == 4;


    // Multiplayer-Setup
    // environ_cb(RETRO_ENVIRONMENT_SET_VARIABLES, (void *)vars_quad);
    log_cb(RETRO_LOG_INFO, "Checking Variables\n");
    check_variables();
    log_cb(RETRO_LOG_INFO, "Check Variables done\n");
    init_printer_registry();
    log_cb(RETRO_LOG_INFO, "Init Printer Registry done\n");

    //auto_link_multiplayer();
    check_variables();
    is_first_options_check = false;
    set_memory_maps();
    if (master_link)
        v_serializable_devices.push_back(master_link);

    const char* system_dir = nullptr;
    environ_cb(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY, &system_dir);

    std::string config_path = (system_dir && strlen(system_dir) > 0) ? std::string(system_dir) + "/" : "";
    config_path += "mobile_adapter_gb_config.bin";

#ifndef DISABLE_SOCKETS
    mobile_adapter = new Mobile_Adapter_GB(v_gb[0], config_path);

    if (mobile_adapter_enabled) {
        v_gb[0]->set_linked_target(mobile_adapter);
    } else {
        auto_link_multiplayer();
    }
#else
    // Auf Plattformen ohne Netzwerksupport (wie PS2) direkt auf Fallback/1P-Link gehen:
    auto_config_1p_link();
#endif

   return true;

    reset_and_apply_core_options_visibility();
}

bool retro_load_game_special(unsigned type, const struct retro_game_info *info, size_t num_info)
{


   if (type != RETRO_GAME_TYPE_GAMEBOY_LINK_2P) return false; // all other types are unhandled for now


    // implement for 3 - 4 Player


    if (type == RETRO_GAME_TYPE_GAMEBOY_LINK_2P) {


        log_cb(RETRO_LOG_INFO, "Started Local 2 Player Subsystem\n");
        //environ_cb(RETRO_ENVIRONMENT_SET_VARIABLES, (void*)vars_dual);
        unsigned i;

        struct retro_input_descriptor input_desc[] = {
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,  "D-Pad Left" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,    "D-Pad Up" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,  "D-Pad Down" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT, "D-Pad Right" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,     "B" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,     "A" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L,     "Prev Audio Mode" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R,     "Next Audio Mode" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
           { 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START, "Start" },

           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,  "D-Pad Left" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,    "D-Pad Up" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,  "D-Pad Down" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT, "D-Pad Right" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,     "B" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,     "A" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L,     "Prev Audio Mode" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R,     "Next Audio Mode" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START, "Start" },
           { 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },

           { 0 },
        };

        if (!info)
            return false;

        environ_cb(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, input_desc);


        v_gb.clear();
        render.clear();

        log_cb(RETRO_LOG_INFO, "Initializing Game Boys\n");
        for (byte i = 0; i < 2; i++) {
            auto r = new dmy_renderer(i);
            auto g = new gb(r, true, true);

            _serialize_size[i] = 0;
            if (!g->load_rom((byte*)info[i].data, info[i].size, nullptr, 0, false))
                return false;

            render.push_back(std::move(r));
            v_gb.push_back(std::move(g));
        }

        is_gbc_rom = v_gb[0]->get_rom()->get_info()->gb_type == 3 || v_gb[0]->get_rom()->get_info()->gb_type == 4;



        mode = MODE_DUAL_GAME;

        emulated_gbs = 2;


        _show_player_screen = emulated_gbs;

        player_joined_with_joypad_press = true;

        struct retro_variable var;
        var.key = "dcgb_emulated_gameboys";
        std::string gbs_str = std::to_string(emulated_gbs);
        var.value =  gbs_str.c_str();
        environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);
        handlePlayerJoined();

        check_variables();

        log_cb(RETRO_LOG_INFO, "Subsystem initialized\n");
        return true;
    }

return false;
}

void retro_unload_game(void)
{
    for (size_t i = 0; i < v_gb.size(); ++i)
    {
        delete v_gb[i];
        v_gb[i] = nullptr;

        delete render[i];
        render[i] = nullptr;
    }

    v_gb.clear();
    render.clear();
    v_serializable_devices.clear();

#ifndef DISABLE_SOCKETS
    delete mobile_adapter;
    mobile_adapter = nullptr;
#endif

    libretro_supports_persistent_buffer = false;


}

void retro_reset(void)
{
    for (size_t i = 0; i < emulated_gbs; ++i)
    {
        if (v_gb[i])
            v_gb[i]->reset();
    }
    /*
    if (master_link)
        master_link->reset();
        */

    for (size_t i = 0; i < v_serializable_devices.size(); i++)
    {
        v_serializable_devices[i]->reset();
    }
    

}

static bool last_R_Button_state[16] = {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false };
static bool last_L_Button_state[16] = {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false };

void check_palette_change_by_button_press()
{
    for (size_t i = 0; i < emulated_gbs; ++i)
    {
        int16_t key_state;
        key_state = input_state_cb(i, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R);
        if (key_state && !last_R_Button_state[i])
        {
            v_gb[i]->get_paletteManager()->NextPalette();
        }
        last_R_Button_state[i] = key_state;

        key_state = input_state_cb(i, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L);
        if (key_state && !last_L_Button_state[i])
        {
            v_gb[i]->get_paletteManager()->PreviousPalette();
        }
        last_L_Button_state[i] = key_state;

    }
}

void checkForJoinedMultiplayer()
{
    //check Multiplayer new player
    int16_t key_state;
    //check if also the start button is pressed

    if (emulated_gbs_changed_in_options && !player_joined_with_joypad_press)
    {
        handlePlayerJoined();
        emulated_gbs_changed_in_options = false;
        return;
    }

    if (emulated_gbs <= 16) {
        key_state = input_state_cb(emulated_gbs, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L);
        if (key_state)
        {
            if (!player_joined_with_joypad_press)
                emulated_gbs_before_playerjoined_bypress = emulated_gbs;

            ++emulated_gbs;
            show_all_screens = true;
            if (show_all_screens)
                _show_player_screen = emulated_gbs;

            //check_variables();


            player_joined_with_joypad_press = true;
            struct retro_variable var;

            var.key = "dcgb_emulated_gameboys";
            std::string gbs_str = std::to_string(emulated_gbs);
            var.value =  gbs_str.c_str();
            environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);

            display_message("Player Joined");
            handlePlayerJoined();

        }
    }


}

void run_main_loop()
{

#ifndef DISABLE_SOCKETS
    if (mobile_adapter_enabled && mobile_adapter)
        mobile_adapter->update();
#endif

    if (!infrared_lockstep)
    {
        for (int line = 0; line < 154; line++)
        {
            if (extra_inputpolling_enabled) performExtraInputPoll();

            for (size_t i = 0; i < emulated_gbs; i++)
            {
                v_gb[i]->run();
            }
            if (master_link)
                master_link->process();
        }
    }
    else
    {
        const int steps = 70224 / 4; // ≈ 17556
        for (int cycle = 0; cycle < steps; cycle++)
        {

            if (extra_inputpolling_enabled)
                performExtraInputPoll();

            for (size_t i = 0; i < emulated_gbs; i++)
            {
                v_gb[i]->run_step();
            }

            if (master_link)
                master_link->process();
        }

    }
}

void checkAndUpdateVariable()
{
    bool updated = false;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE, &updated) && updated)
        check_variables();
}



inline void check_special_inputs()
{
    hotkey_handle();
    checkForJoinedMultiplayer();
    check_fastforward_override();
    if (!is_gbc_rom)check_palette_change_by_button_press();
}


void retro_run(void)
{

    checkAndUpdateVariable();
    //get_monotonic_time(&inputpoll_start_time);
    inputpoll_start_time = cpu_features_get_time_usec();
    input_poll_cb();
    if (emulated_gbs == 1)
        v_gb[0]->get_renderer()->update_turbo();
    check_special_inputs();
    run_main_loop();

}

void *retro_get_memory_data(unsigned id)
{
    switch (mode)
    {
        case MODE_SINGLE_GAME:
        case MODE_SINGLE_GAME_DUAL:
        {
            switch (id)
            {
                case RETRO_MEMORY_SAVE_RAM:
                    return v_gb[id]->get_rom()->get_sram();
                case RETRO_MEMORY_RTC:
                    if (v_gb[id]->get_rom()->get_info()->cart_type == 0xFE)
                        return &v_gb[id]->get_mbc()->huc3_baseTime; // Direkt der Zeiger auf die 8-Byte Variable
                    else
                        return &(render[id]->fixed_time);
                case RETRO_MEMORY_VIDEO_RAM:
                    return v_gb[id]->get_cpu()->get_vram();
                case RETRO_MEMORY_SYSTEM_RAM:
                    return v_gb[id]->get_cpu()->get_ram();
                default:
                    return NULL;
            }
            break;
        }
        case MODE_DUAL_GAME:
        {
            switch (id)
            {
                case RETRO_MEMORY_GAMEBOY_1_SRAM:
                    return v_gb[0]->get_rom()->get_sram();
                case RETRO_MEMORY_GAMEBOY_1_RTC:
                    if (v_gb[0]->get_rom()->get_info()->cart_type == 0xFE)
                        return &v_gb[0]->get_mbc()->huc3_baseTime;
                    else
                        return &(render[0]->fixed_time);
                case RETRO_MEMORY_GAMEBOY_2_SRAM:
                    return v_gb[1]->get_rom()->get_sram();
                case RETRO_MEMORY_GAMEBOY_2_RTC:
                    if (v_gb[1]->get_rom()->get_info()->cart_type == 0xFE)
                        return &v_gb[1]->get_mbc()->huc3_baseTime;
                    else
                        return &(render[1]->fixed_time);
                default:
                    return NULL;
            }
            break;
        }
    }
    return NULL;
}
size_t retro_get_memory_size(unsigned id)
{
    switch (mode)
    {
    case MODE_SINGLE_GAME:
    case MODE_SINGLE_GAME_DUAL: /* todo: hook this properly */
    {
        switch (id)
        {
        case RETRO_MEMORY_SAVE_RAM:
            return v_gb[id]->get_rom()->get_battery_size();
        case RETRO_MEMORY_RTC:
                if (v_gb[id]->get_rom()->get_info()->cart_type == 0xFE)
                    return sizeof(v_gb[id]->get_mbc()->huc3_baseTime); // Gibt exakt 8 (Byte) zurück
                else
                    return sizeof(render[id]->fixed_time);
        case RETRO_MEMORY_VIDEO_RAM:
            if (v_gb[id]->get_rom()->get_info()->gb_type >= 3)
                return 0x2000 * 2; // sizeof(cpu::vram);
            return 0x2000;
        case RETRO_MEMORY_SYSTEM_RAM:
            if (v_gb[id]->get_rom()->get_info()->gb_type >= 3)
                return 0x2000 * 4; // sizeof(cpu::ram);
            return 0x2000;
        default:
            break;
        }

            break;
    }
    case MODE_DUAL_GAME:
    {
        switch (id)
        {
        case RETRO_MEMORY_GAMEBOY_1_SRAM:
            return v_gb[0]->get_rom()->get_battery_size();
        case RETRO_MEMORY_GAMEBOY_1_RTC:
                if (v_gb[0]->get_rom()->get_info()->cart_type == 0xFE)
                    return sizeof(v_gb[0]->get_mbc()->huc3_baseTime);
                else
                    return sizeof(render[0]->fixed_time);
        case RETRO_MEMORY_GAMEBOY_2_SRAM:
                if (v_gb[1]->get_rom()->get_info()->cart_type == 0xFE)
                    return sizeof(v_gb[1]->get_mbc()->huc3_baseTime);
                else
                    return sizeof(render[1]->fixed_time);
        case RETRO_MEMORY_GAMEBOY_2_RTC:
            return sizeof(render[1]->fixed_time);
        default:
            break;
        }

            break;
    }
    }
    return 0;
}

// question: would saving both gb's into the same file be desirable ever?
// answer: yes, it's most likely needed to sync up netplay and for bsv records.
size_t retro_serialize_size(void)
{
    size_t _all_size = 0;

    for (size_t i = 0; i < emulated_gbs; ++i)
    {
        if (v_gb[i])
        {
            _serialize_size[i] = v_gb[i]->get_state_size();
            _all_size += _serialize_size[i];
        }
    }

	if(master_link) _all_size += master_link->get_state_size();

    /*
    for (int i = 0; i < v_serializable_devices.size(); i++)
    {
        _all_size += v_serializable_devices[i]->get_state_size();
    }*/


    return _all_size + 0xFF00;
}

bool retro_serialize(void *data, size_t size)
{


    // if (size == retro_serialize_size())
    {

        uint8_t *ptr = (uint8_t *)data;


        for (size_t i = 0; i < emulated_gbs; ++i)
        {
            if (v_gb[i])
            {
                v_gb[i]->save_state_mem(ptr);
                ptr += _serialize_size[i];
                if (i == 0)
                {
                    int savestate_context = 0;
                    bool success = environ_cb(RETRO_ENVIRONMENT_GET_SAVESTATE_CONTEXT, &savestate_context);
                    if (success)
                    {
                        if (savestate_context == RETRO_SAVESTATE_CONTEXT_ROLLBACK_NETPLAY )
                        {

                            serializer s(ptr, serializer::SAVE_BUF);
                            s_VAR(emulated_gbs);
                            uint64_t my_random_netplay_id = netplay_manager.get_netplay_id();
                            s_VAR(my_random_netplay_id);
                            ptr += sizeof(emulated_gbs) + sizeof(my_random_netplay_id);

                        if (emulated_gbs == 1){
                            ++emulated_gbs;
                            show_all_screens = false;
                            _show_player_screen = 0;
                            //check_variables();
                            player_joined_with_joypad_press = true;
                            handlePlayerJoined();
                        }
                        }
                    }

                }
            }
        }

		if (master_link) master_link->save_state_mem(ptr);



        /*
        for (int i = 0; i < v_serializable_devices.size(); i++)
        {
            v_serializable_devices[i]->save_state_mem(ptr);
        }*/

        return true;
    }
    return false;
}

bool retro_unserialize(const void *data, size_t size)
{


    // if (size == retro_serialize_size())
    {
        unsigned i;
        uint8_t *ptr = (uint8_t *)data;

        for (i = 0; i < emulated_gbs; ++i)
        {
            if (v_gb[i])
            {
                v_gb[i]->restore_state_mem(ptr);
                ptr += _serialize_size[i];
                if (i == 0)
                {
                    int savestate_context = 0;
                    bool success = environ_cb(RETRO_ENVIRONMENT_GET_SAVESTATE_CONTEXT, &savestate_context);
                    if (success)
                    {

                        if (savestate_context == RETRO_SAVESTATE_CONTEXT_ROLLBACK_NETPLAY)
                        {

                            serializer s(ptr, serializer::LOAD_BUF);

                            s_VAR(emulated_gbs);
                            uint64_t host_random_id = 0;
                            s_VAR(host_random_id);
                            ptr += sizeof(emulated_gbs) + sizeof(host_random_id);

                            if (!netplay_manager.netplay_detected() )
                            {
                                if (emulated_gbs == 2)
                                {
                                    netplay_manager.detect_netplay_2player_role(host_random_id);
                                    show_all_screens = false;
                                    if (netplay_manager.i_am_netplay_host){
                                        _show_player_screen = 0;
                                    }else  _show_player_screen = 1;
                                }
                                else
                                    show_all_screens = true; //can't detect player_number when players >  2
                            }
                        }
                    }

                }
            }
        }

		if (master_link) master_link->restore_state_mem(ptr);
        /*
        for (int i = 0; i < v_serializable_devices.size(); i++)
        {
            v_serializable_devices[i]->restore_state_mem(ptr);
        }*/
        
        return true;
    }
    return false;
}

void retro_cheat_reset(void)
{
    for (size_t i = 0; i < emulated_gbs; ++i)
    {
        if (v_gb[i])
            v_gb[i]->get_cheat()->clear();
    }

}

void retro_cheat_set(unsigned index, bool enabled, const char *code)
{
#if 1 == 0
    if (log_cb)
        log_cb(RETRO_LOG_INFO, "CHEAT:  id=%d, enabled=%d, code='%s'\n", index, enabled, code);
    // FIXME: work in progress.
    // As it stands, it seems TGB Dual only has support for Gameshark codes.
    // Unfortunately, the cheat.xml that ships with bsnes seems to only have
    // Game Genie codes, which are ROM patches rather than RAM.
    // http://nocash.emubase.de/pandocs.htm#gamegeniesharkcheats
    if (false && g_gb[0])
    {
        cheat_dat cdat;
        cheat_dat *tmp = &cdat;

        strncpy(cdat.name, code, sizeof(cdat.name));

        tmp->enable = true;
        tmp->next = NULL;

        while (false)
        { // basically, iterate over code.split('+')
            // TODO: remove all non-alnum chars here
            if (false)
            { // if strlen is 9, game genie
                // game genie format: for "ABCDEFGHI",
                // AB   = New data
                // FCDE = Memory address, XORed by 0F000h
                // GIH  = Check data (can be ignored for our purposes)
                word scramble;
                sscanf(code, "%2hhx%4hx", &tmp->dat, &scramble);
                tmp->code = 1; // TODO: test if this is correct for ROM patching
                tmp->adr = (((scramble & 0xF) << 12) ^ 0xF000) | (scramble >> 4);
            }
            else if (false)
            { // if strlen is 8, gameshark
                // gameshark format for "ABCDEFGH",
                // AB    External RAM bank number
                // CD    New Data
                // GHEF  Memory Address (internal or external RAM, A000-DFFF)
                byte adrlo, adrhi;
                sscanf(code, "%2hhx%2hhx%2hhx%2hhx", &tmp->code, &tmp->dat, &adrlo, &adrhi);
                tmp->adr = (adrhi << 8) | adrlo;
            }
            if (false)
            { // if there are more cheats left in the string
                tmp->next = new cheat_dat;
                tmp = tmp->next;
            }
        }
    }
    g_gb[0].get_cheat().add_cheat(&cdat);
#endif

    std::string code_str(code);

   // replace(code_str.begin(), code_str.end(), '+', ';');

    //if (code_str.find("-") != std::string::npos) 
    {
        v_gb[0]->set_Game_Genie(enabled, code_str);
    }

}

static bool retro_core_options_update_display_cb(void)
{
    bool updated = false;

    bool filter_enabled = true; // Default "1"
    struct retro_variable audio_var = { "dcgb_audio_filter", NULL };

    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &audio_var) && audio_var.value)
        filter_enabled = (atoi(audio_var.value) != 0);

    if (prev_audio_filter_visible != (int)filter_enabled)
    {
        prev_audio_filter_visible = (int)filter_enabled;

        for (const char *key : kAudioSubOptions)
        {
            struct retro_core_option_display display{};
            display.key     = key;
            display.visible = filter_enabled;
            environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY, &display);
        }

        updated = true;
    }

#ifndef DISABLE_SOCKETS
    if (sync_mobile_adapter_options_visibility())
        updated = true;
#endif

    return updated;
}

static void reset_and_apply_core_options_visibility(void)
{
    prev_audio_filter_visible = -1;
#ifndef DISABLE_SOCKETS
    prev_mobile_adapter_enabled = -1;
    prev_relay_server_enabled = -1;
#endif
    retro_core_options_update_display_cb();
}

// start boilerplate

unsigned retro_api_version(void) { return RETRO_API_VERSION; }
unsigned retro_get_region(void) { return RETRO_REGION_NTSC; }

void retro_set_controller_port_device(unsigned port, unsigned device) {}

void retro_set_video_refresh(retro_video_refresh_t cb) { video_cb = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) {}
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { audio_batch_cb = cb; }
void retro_set_input_poll(retro_input_poll_t cb) { input_poll_cb = cb; }
void retro_set_input_state(retro_input_state_t cb) { input_state_cb = cb; }

void retro_set_environment(retro_environment_t cb)
{
    static const struct retro_system_content_info_override content_overrides[] = {
        {
            "gb|dmg|gbc|cgb|sgb", /* extensions */
            false,                /* need_fullpath */
            true                  /* persistent_data */
        },
        {NULL, false, false}};

    environ_cb = cb;
    cb(RETRO_ENVIRONMENT_SET_SUBSYSTEM_INFO, (void*)subsystems);
    /* Set core options
 * An annoyance: retro_set_environment() can be called
 * multiple times, and depending upon the current frontend
 * state various environment callbacks may be disabled.
 * This means the reported 'categories_supported' status
 * may change on subsequent iterations. We therefore have
 * to record whether 'categories_supported' is true on any
 * iteration, and latch the result */
  //  libretro_set_core_options(environ_cb, &option_categories);
    //libretro_supports_option_categories |= option_categories;

    //cb(RETRO_ENVIRONMENT_SET_SUBSYSTEM_INFO, (void *)subsystems);
    /* Request a persistent content data buffer */
    cb(RETRO_ENVIRONMENT_SET_CONTENT_INFO_OVERRIDE,
       (void *)content_overrides);

    struct retro_core_options_v2 options = {
       option_cats_us,
     core_options_us // <-- v2 definitions
     
    };

    environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2, &options);
    prev_audio_filter_visible = -1;

#ifndef DISABLE_SOCKETS
    prev_mobile_adapter_enabled = -1;
    prev_relay_server_enabled = -1;
#endif

    struct retro_core_options_update_display_callback update_display_cb = {
        retro_core_options_update_display_cb
    };
    environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_UPDATE_DISPLAY_CALLBACK, &update_display_cb);
}
