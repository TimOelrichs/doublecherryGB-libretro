#pragma once

static void update_audio_options_visibility(bool visible)
{
    for (const char *key : kAudioSubOptions)
    {
        retro_core_option_display display{};
        display.key     = key;
        display.visible = visible;
        if (environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY, &display))
        {
            core_options_display_updated = true;
        }
    }
}


#ifndef DISABLE_SOCKETS
static bool sync_mobile_adapter_options_visibility(void)
{
    bool updated = false;

    bool adapter_enabled = false; // Default "0"
    struct retro_variable adapter_var = { "dcgb_mobile_adatper_enabled", NULL };
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &adapter_var) && adapter_var.value)
        adapter_enabled = (atoi(adapter_var.value) != 0);

    bool relay_enabled = false; // Default "0"
    struct retro_variable relay_var = { "dcgb_mobile_adatper_use_relay_server", NULL };
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &relay_var) && relay_var.value)
        relay_enabled = (atoi(relay_var.value) != 0);

    if (prev_mobile_adapter_enabled != (int)adapter_enabled)
    {
        prev_mobile_adapter_enabled = (int)adapter_enabled;

        for (const char *key : kMobileAdapterBaseSubOptions)
        {
            struct retro_core_option_display display{};
            display.key     = key;
            display.visible = adapter_enabled;
            environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY, &display);
        }

        // Bei deaktiviertem Mobile Adapter Relay-Felder immer ausblenden;
        // bei aktiviertem Adapter auf aktuellen Relay-Status setzen.
        bool show_relay = adapter_enabled && relay_enabled;
        prev_relay_server_enabled = (int)show_relay;

        for (const char *key : kMobileAdapterRelaySubOptions)
        {
            struct retro_core_option_display display{};
            display.key     = key;
            display.visible = show_relay;
            environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY, &display);
        }

        updated = true;
    }
    else if (adapter_enabled && prev_relay_server_enabled != (int)relay_enabled)
    {
        prev_relay_server_enabled = (int)relay_enabled;

        for (const char *key : kMobileAdapterRelaySubOptions)
        {
            struct retro_core_option_display display{};
            display.key     = key;
            display.visible = relay_enabled;
            environ_cb(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY, &display);
        }

        updated = true;
    }

    return updated;
}
#endif


static void check_variables(void)
{
    // Initialize and query the Libretro message interface version
    libretro_msg_interface_version = 0;
    environ_cb(RETRO_ENVIRONMENT_GET_MESSAGE_INTERFACE_VERSION, &libretro_msg_interface_version);

    // Lambda helper to eliminate repetitive Libretro environment variable lookups
    auto get_var = [](const char* key) -> const char* {
        struct retro_variable var;
        var.key = key;
        var.value = nullptr;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value) {
            return var.value;
        }
        return nullptr;
    };

    const char* val = nullptr;
    bool geometry_needs_update = false;

    // ----------------------------------------------------
    // 1. Boolean & Basic Integer Core Options
    // ----------------------------------------------------

    // Force Game Boy Color games to be detected as Game Boy Advance
    if ((val = get_var("dcgb_gbc_detect_as_GBA"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (detect_as_gba != newValue) {
            detect_as_gba = newValue;
        }
    }

    if ((val = get_var("dcgb_rtc_use_system_clock"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (use_system_clock != newValue) {
            use_system_clock = newValue;
        }
    }


    // GBC Color Correction Mode (Off / Gambatte Simple / Gambatte Accurate)
    if ((val = get_var("dcgb_gbc_lcdcolor_correction"))) {
        int newValue = atoi(val);
        if (gbc_cc_mode != static_cast<color_correction_mode>(newValue)) {
            gbc_color_correction_enabled = static_cast<bool>(newValue);
            gbc_cc_mode = static_cast<color_correction_mode>(newValue);
        }
    }

    // GBC LCD Interlacing simulation (Off / Fast / Linear)
    if ((val = get_var("dcgb_gbc_lcd_interlacing"))) {
        std::string_view sv(val);
        bool newEnabled = (sv != "Off");
        bool newFast = (sv == "Fast");
        if (gbc_lcd_interlacing_enabled != newEnabled || gbc_lcd_interfacing_fast != newFast) {
            gbc_lcd_interlacing_enabled = newEnabled;
            gbc_lcd_interfacing_fast = newFast;
        }
    }

    // ----------------------------------------------------
    // 2. Scaling & Geometry Settings
    // ----------------------------------------------------

    // RGB Subpixel Simulation upscale factor (requires geometry recalculation)
    if ((val = get_var("dcgb_gbc_RGB_SubPixel_Simulation"))) {
        int newValue = atoi(val);
        if (gbc_rgbSubpixel_upscale_factor != newValue) {
            gbc_rgbSubpixel_upscale_factor = newValue;
            my_av_info.geometry.base_width = 160 * newValue;
            my_av_info.geometry.base_height = 144 * newValue;
            geometry_needs_update = true;
        }
    }

    // Dot Matrix upscale factor for original Game Boy (DMG) mode
    if ((val = get_var("dcgb_gb_dotmatrix_upscale"))) {
        int newValue = atoi(val);
        if (gb_dotMarix_upscale_factor != newValue) {
            gb_dotMarix_upscale_factor = newValue;
            my_av_info.geometry.base_width = 160 * newValue;
            my_av_info.geometry.base_height = 144 * newValue;
            geometry_needs_update = true;
        }
    }

    // ----------------------------------------------------
    // 3. Video Effects & System Modes
    // ----------------------------------------------------

    // Toggle GBC LCD motion blur emulation
    if ((val = get_var("dcgb_gbc_LCD_blur"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (gbc_lcd_blur_effect_enabled != newValue) {
            gbc_lcd_blur_effect_enabled = newValue;
        }
    }

    // Force original Game Boy (DMG) games to use the GBC LCD color profile
    if ((val = get_var("dcgb_gb_use_gbc_lcd"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (useGbcLCDforDmG != newValue) {
            useGbcLCDforDmG = newValue;
        }
    }

    // Cocktail Table Mode (splits/rotates screen for specific arcade setups)
    if ((val = get_var("dcgb_cocktailtable_mode"))) {
        int newValue = atoi(val);
        bool newEnabled = static_cast<bool>(newValue);
        bool newVertical = (newValue == 1);
        if (cocktail_mode_enabled != newEnabled || cocktail_mode_vertical != newVertical) {
            cocktail_mode_enabled = newEnabled;
            cocktail_mode_vertical = newVertical;
            geometry_needs_update = true;
        }
    }

    // DMG LCD Ghosting simulation (Palette Blend / RGB565 Blend)
    if ((val = get_var("dcgb_gb_lcd_ghosting"))) {
        int newValue = atoi(val);
        if (useDmgGhosting != static_cast<bool>(newValue)) {
            useDmgGhosting = static_cast<bool>(newValue);
            GhostingMode mode = (newValue == 2) ? GhostingMode::RGB565_BLEND : GhostingMode::PALETTE_BLEND;

            if (newValue == 1 || newValue == 2) {
                for (auto &i : v_gb) {
                    i->get_renderer()->ghosting_mode = mode;
                }
            }
        }
    }

    // Adjust screen light color temperature
    if ((val = get_var("dcgb_light_temperature"))) {
        double newValue = atof(val);
        if (light_temperature != newValue) {
            light_temperature = newValue;
            // NOTE: If color palette refresh is required, trigger v_gb[i]->refresh_pal() here
        }
    }

    // Adjust raw brightness level for the interlacing effect
    if ((val = get_var("dcgb_gbc_lcd_interlacing_brightnesss"))) {
        float newValue = (100.0f + static_cast<float>(atoi(val))) / 100.0f;
        if (gbc_lcd_interlacing_brightness != newValue) {
            gbc_lcd_interlacing_brightness = newValue;
        }
    }

    // ----------------------------------------------------
    // Input Options
    // ----------------------------------------------------

    // Extra input polling rate configuration (>60Hz optimization)
    if ((val = get_var("dcgb_input_polling_rate"))) {
        int value = atoi(val);
        bool newEnabled = (value > 60);
        int newInterval = (value == 200) ? 5 : 8;
        if (extra_inputpolling_enabled != newEnabled || (newEnabled && extra_inputpolling_interval != newInterval)) {
            extra_inputpolling_enabled = newEnabled;
            if (extra_inputpolling_enabled) extra_inputpolling_interval = newInterval;
        }
    }

    if ((val = get_var("dcgb_motion_tilt_offset"))) {
        float newValue = static_cast<float>(atoi(val));
        if (gyro_motion_tilt_deg != newValue) {
            gyro_motion_tilt_deg = newValue;
        }
    }

    if ((val = get_var("dcgb_motion_orientation"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (gyro_motion_landscape_mode != newValue) {
            gyro_motion_landscape_mode = newValue;
        }
    }

    // ----------------------------------------------------
    // 4. Virtual Game Boy Printer Settings (Enums)
    // ----------------------------------------------------

    // Target print size simulation when saving Game Boy Printer data to PNG
    if ((val = get_var("dcgb_gb_printer_png_upscale"))) {
        std::string_view sv(val);
        ScaleTarget newTarget = ScaleTarget::NONE;
        if (sv == "DIN A4")       newTarget = ScaleTarget::DIN_A4;
        else if (sv == "DIN A5")  newTarget = ScaleTarget::DIN_A5;
        else if (sv == "DIN A6")  newTarget = ScaleTarget::DIN_A6;
        else if (sv == "Thermalpaper") newTarget = ScaleTarget::THERMAL_PAPER;

        if (gb_printer_png_scale_mode != newTarget) {
            gb_printer_png_scale_mode = newTarget;
        }
    }

    // Page alignment for virtual print outputs
    if ((val = get_var("dcgb_gb_printer_png_alignment"))) {
        Alignment newAlign = (std::string_view(val) == "Center") ? Alignment::CENTER : Alignment::TOP;
        if (gb_printer_png_alignment != newAlign) {
            gb_printer_png_alignment = newAlign;
        }
    }

    // Set default color palette for original DMG cores
    if ((val = get_var("dcgb_gb_default_palette"))) {
        for (auto& gb : v_gb) {
            gb->get_paletteManager()->SetPalette(val);
        }
    }

    // ------------------------------------------------------
    //    // 5. Peripherals, Audio & Network Emulation
    //    // --------------------------------------------------

    // Rumble emulation intensity for supported cartridges (e.g., Pokémon Pinball)
    if ((val = get_var("dcgb_power_antenna_use_rumble"))) {
        std::string_view sv(val);
        int newRumble = (sv == "Off") ? 0 : (sv == "Weak" ? 1 : 2);
        if (power_antenna_use_rumble != newRumble) {
            power_antenna_use_rumble = newRumble;
        }
    }

    // Simulate random TV remote signals via the built-in GBC Infrared port
    if ((val = get_var("dcgb_infrared_tv_remote_auto_signal"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (auto_random_tv_remote != newValue) {
            auto_random_tv_remote = newValue;
        }
    }

    if ((val = get_var("dcgb_pkmbuddyboy_auto_mew"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (pkm_buddy_boy_auto_trade_mew != newValue) {
            pkm_buddy_boy_auto_trade_mew = newValue;
        }
    }


    if ((val = get_var("dcgb_pkmbuddyboy_weekly_distributions_events"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (pkm_buddy_boy_in_options_enabled != newValue) {
            pkm_buddy_boy_in_options_enabled = newValue;

            if (!v_gb.empty() && !is_first_options_check) {
                auto_config_1p_link();
            }

        }
    }



    if ((val = get_var("dcgb_singleplayer_linked_device"))) {
        int newValue = atoi(val);

        if (single_player_forced_linkcable_device != newValue) {
            single_player_forced_linkcable_device = newValue;
            single_player_linkcable_device_auto_connect = (bool)(newValue == 1);
            single_player_force_linkcable_device = (bool)(newValue > 1);

            if (!v_gb.empty() && !is_first_options_check) {
                auto_config_1p_link();
            }
        }
    }

    // ------------------------------------------------------
    // Audio
    // --------------------------------------------------


    // Enable/disable custom low-pass audio filters
    if ((val = get_var("dcgb_audio_filter"))) {
        bool newValue = (atoi(val) != 0);
        if (dcgb_audio_filter_enabled != newValue) {
            dcgb_audio_filter_enabled = newValue;
            update_audio_options_visibility(dcgb_audio_filter_enabled);
        }
    }

    if ((val = get_var("dcgb_audio_highpass"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_highpass_multiplicator != newValue) {
            dcgb_audio_highpass_multiplicator = newValue;
            dcgb_audio_highpass_enabled = (newValue > 0.0f);
        }
    }

    if ((val = get_var("dcgb_audio_lowpass"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_lowpass_multiplicator != newValue) {
            dcgb_audio_lowpass_multiplicator = newValue;
            dcgb_audio_lowpass_enabled = (newValue > 0.0f);
        }
    }

    if ((val = get_var("dcgb_audio_softclip"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_softclip_multiplicator != newValue) {
            dcgb_audio_softclip_multiplicator = newValue;
            dcgb_audio_softclip_enabled = (newValue > 0.0f);
        }
    }
    if ((val = get_var("dcgb_audio_reverb_mix"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_reverb_mix != newValue) {
            dcgb_audio_reverb_mix = newValue;
        }
    }
    if ((val = get_var("dcgb_audio_crossfeed"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (dcgb_audio_crossfeed_mode != newValue) {
            dcgb_audio_crossfeed_mode = newValue;
        }
    }
    if ((val = get_var("dcgb_audio_compressor"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_compressor_strength != newValue) {
            dcgb_audio_compressor_strength = newValue;
        }
    }
    if ((val = get_var("dcgb_audio_bass_boost"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_bass_boost_strength != newValue) {
            dcgb_audio_bass_boost_strength = newValue;
        }
    }
    if ((val = get_var("dcgb_audio_bitcrusher"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_bitcrusher_strength != newValue) {
            dcgb_audio_bitcrusher_strength = newValue;
        }
    }
    // Force Link Cable emulation to run directly over IP networks
    if ((val = get_var("dcgb_netplay_mode"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (force_linkcable_over_ip_mode != newValue) {
            force_linkcable_over_ip_mode = newValue;
        }
    }
    if ((val = get_var("dcgb_audio_chorus"))) {
        float newValue = (float)atof(val);
        if (dcgb_audio_chorus_strength != newValue) {
            dcgb_audio_chorus_strength = newValue;
        }
    }
    // ----------------------------------------------------
    // 6. Multiplayer / Multi-Core Global Configuration
    // ----------------------------------------------------

    // Number of active emulated Game Boy instances (1 to 16 players)
    if ((val = get_var("dcgb_emulated_gameboys"))) {
        size_t value = atoi(val);
        if (value != emulated_gbs) {
            emulated_gbs = value;
            mode = (value == 1) ? MODE_SINGLE_GAME : mode;
            emulated_gbs_changed_in_options = true;

            // Automatically switch layout parameters based on instance count
            _screen_vertical = false;
            _screen_4p_split = (value > 2);
            geometry_needs_update = true;
        }
    }

    if ((val = get_var("dcgb_number_of_local_screens"))) {
        std::string_view sv(val);
        int newValue = (sv == "1") ? 1 : ((sv == "2") ? 2 : _number_of_local_screens);
        if (_number_of_local_screens != newValue) {
            _number_of_local_screens = newValue;
        }
    }

    if ((val = get_var("dcgb_2player_audio_output_mix"))) {
        uint8_t value = atoi(val);
        if (value != audio_mix_mode) {
            audio_mix_mode = value;
        }
    }
    // Developer logging option to trace link cable packet transfers to an external file
    if ((val = get_var("dcgb_dev_log_linkcable_to_file"))) {
        bool newValue = static_cast<bool>(atoi(val));
        if (logging_transfers_to_file_allowed != newValue) {
            logging_transfers_to_file_allowed = newValue;
            if (logging_transfers_to_file_allowed) {
                display_message("Logging to file is enabled");
            }
        }
    }

    // 4-Player Multi-Adapter Link Emulation (Faceball 2000 setup, etc.)
    if (emulated_gbs > 2) {
        if ((val = get_var("dcgbt_gblink_device"))) {
            bool newUseMulti = (std::string_view(val) == "4-player adapter");
            if (use_multi_adapter != newUseMulti) {
                use_multi_adapter = newUseMulti;
                if (!use_multi_adapter && master_link) {
                    master_link = nullptr;
                }
            }
        } else {
            if (_screen_vertical) {
                _screen_vertical = false;
            }
        }
    }

#ifndef DISABLE_SOCKETS
    // Mobile Adapter GB emulation (Japanese cellular network accessory)
    if ((val = get_var("dcgb_mobile_adatper_enabled"))) {
        bool lastvalue = mobile_adapter_enabled;
        bool newValue = static_cast<bool>(atoi(val)) && (emulated_gbs == 1);

        sync_mobile_adapter_options_visibility();
        if (mobile_adapter_enabled != newValue) {
            mobile_adapter_enabled = newValue;

            if (mobile_adapter_enabled && !lastvalue) {
                display_message("Mobile Adapter GB plugged in");
                v_gb[0]->set_linked_target(mobile_adapter);
            } else
                auto_link_multiplayer();

        }

    }


    if (mobile_adapter_enabled && mobile_adapter)
        mobile_adapter->update_options_from_libretro(environ_cb);
#endif

    // ----------------------------------------------------
    // 7. Screen Placement & Audio Routing (Multiplayer Only)
    // ----------------------------------------------------
    if (emulated_gbs > 1) {
        // Toggle global Link Cable synchronization
        if ((val = get_var("dcgb_gblink_enable"))) {
            if (!already_checked_options) { // Only apply this core option on initialization
                bool newGblink = (std::string_view(val) == "enabled");
                if (gblink_enable != newGblink) gblink_enable = newGblink;
            }
        } else {
            if (gblink_enable) gblink_enable = false;
        }

        // Toggle hardware lockstep mode for standard Infrared synchronization
        if ((val = get_var("dcgb_infrared_lockstep"))) {
            bool newValue = static_cast<bool>(atoi(val));
            if (infrared_lockstep != newValue) {
                infrared_lockstep = newValue;
            }
        }

        // Multiplex screen display layout orientations (Side-by-Side / Top-Down / 2x2 Grid)
        if ((val = get_var("dcgb_screen_placement"))) {
            std::string_view sv(val);
            bool newVert = false, new4p = false;
            if (sv == "top-down")  newVert = true;
            else if (sv == "grid") new4p = true;

            if (_screen_vertical != newVert || _screen_4p_split != new4p) {
                _screen_vertical = newVert;
                _screen_4p_split = new4p;
                geometry_needs_update = true;
            }
        } else {
            if (_screen_vertical) {
                _screen_vertical = false;
                geometry_needs_update = true;
            }
        }

        // Swap viewport mapping for Player 1 and Player 2
        if ((val = get_var("dcgb_switch_screens"))) {
            bool newSwitched = (std::string_view(val) == "switched");
            if (_screen_switched != newSwitched) _screen_switched = newSwitched;
        } else {
            if (_screen_switched) _screen_switched = false;
        }

        // Select whether to display all player screens or isolate a single system's video output
        if ((val = get_var("dcgb_single_screen_mp"))) {
            std::string_view sv(val);
            bool newShowAll = (sv == "all players");
            int newShowPlayer = emulated_gbs;

            if (!newShowAll) {
                int player;
                if (sscanf(val, "player %d only", &player) == 1 && player >= 1 && player <= 16) {
                    newShowPlayer = player - 1;
                    geometry_needs_update = true;
                }
            }


            if (show_all_screens != newShowAll || _show_player_screen != newShowPlayer) {
                show_all_screens = newShowAll;
                _show_player_screen = newShowPlayer;
                geometry_needs_update = true;
            }

            // Sync audio channel mapping to the isolated player screen selection
            if (_show_player_screen != emulated_gbs && audio_2p_mode != _show_player_screen) {
                audio_2p_mode = _show_player_screen;
                struct retro_variable set_var;
                set_var.key = "dcgb_audio_output";
                char buf[32];
                snprintf(buf, sizeof(buf), "Game Boy #%d", audio_2p_mode + 1);
                set_var.value = buf;
                environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &set_var);
            }
        } else {
            if (_show_player_screen != emulated_gbs) {
                _show_player_screen = emulated_gbs;
                geometry_needs_update = true;
            }
        }

        // Configure which Game Boy audio track is routed to frontend speakers
        if ((val = get_var("dcgb_audio_output"))) {
            if (_show_player_screen != emulated_gbs) {
                if (audio_2p_mode != _show_player_screen) {
                    audio_2p_mode = _show_player_screen;
                    struct retro_variable set_var;
                    set_var.key = "dcgb_audio_output";
                    char buf[32];
                    snprintf(buf, sizeof(buf), "Game Boy #%d", audio_2p_mode + 1);
                    set_var.value = buf;
                    environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &set_var);
                }
            } else {
                int audio_player;
                if (sscanf(val, "Game Boy #%d", &audio_player) == 1 && audio_player >= 1 && audio_player <= 16) {
                    if (audio_2p_mode != audio_player - 1) {
                        audio_2p_mode = audio_player - 1;
                    }
                }
            }
        }
    } else {
        // Single-Player Geometry Fallback (Executed exactly once upon initialization)
        if (!already_checked_options) {
            my_av_info.geometry.base_width = 160;
            my_av_info.geometry.base_height = 144;
            my_av_info.geometry.aspect_ratio = 160.0f / 144.0f;

            already_checked_options = true;
            environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, &my_av_info);
        }
    }

    // Only commit geometry layout alterations to the frontend if an actual state mutation happened
    if (geometry_needs_update ) {
        update_multiplayer_geometry();
    }
}

/*
static void check_variables(void)
{
    libretro_msg_interface_version = 0;
    environ_cb(RETRO_ENVIRONMENT_GET_MESSAGE_INTERFACE_VERSION,
        &libretro_msg_interface_version);

    struct retro_variable var;


    var.key = "dcgb_gbc_detect_as_GBA";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {

        int value = atoi(var.value);
        detect_as_gba= (bool)value;


    }

   // { "dcgb_gbc_color_correction", "GBC Color Correction; Gambatte Simple|Gambatte Accurate|Off" },
    var.key = "dcgb_gbc_lcdcolor_correction";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {

        int value = atoi(var.value);
        gbc_color_correction_enabled = (bool)value;
		gbc_cc_mode = (color_correction_mode)value;

    }

    //{ "dcgb_gbc_lcd_interlacing", "GBC LCD Interlacing; Off|Fast|Linear" },
    var.key = "dcgb_gbc_lcd_interlacing";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        if (!strcmp(var.value, "Off")) {
            gbc_lcd_interlacing_enabled = false;
        }
        else gbc_lcd_interlacing_enabled = true;

        if (!strcmp(var.value, "Fast"))
        {
            gbc_lcd_interlacing_enabled = true;
            gbc_lcd_interfacing_fast = true;
        }

        if (!strcmp(var.value, "Linear"))
        {
            gbc_lcd_interlacing_enabled = true;
            gbc_lcd_interfacing_fast = false;
        }

    }


    var.key = "dcgb_gbc_RGB_SubPixel_Simulation";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        gbc_rgbSubpixel_upscale_factor = value;


        int screenw = 160 * gbc_rgbSubpixel_upscale_factor;
        int screenh = 144 * gbc_rgbSubpixel_upscale_factor;
        my_av_info.geometry.base_width = screenw;
        my_av_info.geometry.base_height = screenh;
        //my_av_info.geometry.aspect_ratio = float(screenw) / float(screenh);


        environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, &my_av_info);

    }



    var.key = "dcgb_gb_dotmatrix_upscale";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        gb_dotMarix_upscale_factor = value;

        int screenw = 160 * gb_dotMarix_upscale_factor;
        int screenh = 144 * gb_dotMarix_upscale_factor;
        my_av_info.geometry.base_width = screenw;
        my_av_info.geometry.base_height = screenh;
       // my_av_info.geometry.aspect_ratio = float(screenw) / float(screenh);

        environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, &my_av_info);

    }

    var.key = "dcgb_gbc_LCD_blur";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        gbc_lcd_blur_effect_enabled = (bool)value;

    }

    var.key = "dcgb_gb_use_gbc_lcd";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        useGbcLCDforDmG = (bool)value;

    }


    var.key = "dcgb_cocktailtable_mode";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        cocktail_mode_enabled = (bool)value;
        cocktail_mode_vertical = value == 1;
        update_multiplayer_geometry();
    }

    var.key = "dcgb_gb_lcd_ghosting";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        useDmgGhosting = (bool)value;
        if (value == 1)
        {
            for (auto & i : v_gb)
                i->get_renderer()->ghosting_mode = GhostingMode::PALETTE_BLEND;

        }
        if (value == 2)
        {
            for (auto & i : v_gb)
                i->get_renderer()->ghosting_mode = GhostingMode::RGB565_BLEND;

        }

    }



    var.key = "dcgb_light_temperature";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        light_temperature = atof(var.value);

        for (size_t i = 0; i < emulated_gbs; i++)
        {
            //v_gb[i]->refresh_pal();
        }

    }


    var.key = "dcgb_gbc_lcd_interlacing_brightnesss";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        gbc_lcd_interlacing_brightness = (100.0f + (float)value) / 100.0f;

    }



     var.key = "dcgb_input_polling_rate";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        extra_inputpolling_enabled = value > 60;
        if (extra_inputpolling_enabled) extra_inputpolling_interval = value == 200 ? 5 : 8;

    }


    var.key = "dcgb_gb_printer_png_upscale";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {

        if (!strcmp(var.value, "DIN A4"))
            gb_printer_png_scale_mode = ScaleTarget::DIN_A4;
        if (!strcmp(var.value, "DIN A5"))
            gb_printer_png_scale_mode = ScaleTarget::DIN_A5;
        if (!strcmp(var.value, "DIN A6"))
            gb_printer_png_scale_mode = ScaleTarget::DIN_A6;
        if (!strcmp(var.value, "Thermalpaper"))
            gb_printer_png_scale_mode = ScaleTarget::THERMAL_PAPER;
        if (!strcmp(var.value, "Off"))
            gb_printer_png_scale_mode = ScaleTarget::NONE;

    }


    var.key = "dcgb_gb_printer_png_alignment";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        if (!strcmp(var.value, "Center"))
            gb_printer_png_alignment = Alignment::CENTER;
        if (!strcmp(var.value, "Top"))
            gb_printer_png_alignment = Alignment::TOP;
    }

    /*
    var.key = "dcgb_alleyway_analog_enabled";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        if (!strcmp(var.value, "Off"))
            alleyway_analog_controller_enabled = false;
        else
            alleyway_analog_controller_enabled = true;
    }
    */

/*
    var.key = "dcgb_gb_default_palette";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        for (size_t i = 0; i < v_gb.size(); ++i)
            v_gb[i]->get_paletteManager()->SetPalette(var.value);


    var.key = "dcgb_power_antenna_use_rumble";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        if (!strcmp(var.value, "Off"))
            power_antenna_use_rumble = 0;
        else if (!strcmp(var.value, "Weak"))
            power_antenna_use_rumble = 1;
        else if (!strcmp(var.value, "Strong"))
            power_antenna_use_rumble = 2;
    }

    var.key = "dcgb_infrared_tv_remote_auto_signal";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        auto_random_tv_remote = (bool)value;

    }


    var.key = "dcgb_audio_filter";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        dcgb_audio_filter_enabled = (bool)value;

    }

    var.key = "dcgb_netplay_mode";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        int value = atoi(var.value);
        force_linkcable_over_ip_mode = (bool)value;

    }

    var.key = "dcgb_emulated_gameboys";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        //if (!already_checked_options)
        {
            size_t value = atoi(var.value);
            //only update if not set to 1 to avoid conflicts with joined Multiplayer with Joypad
            bool value_changed = (bool)(value != emulated_gbs);
            if (value_changed )
            {
                    emulated_gbs = value;
                    mode = (value == 1) ? MODE_SINGLE_GAME : mode;
                    emulated_gbs_changed_in_options = true;

                    if (emulated_gbs == 2)
                    {
                        _screen_vertical = false;
                        _screen_4p_split = false;
                    }
                    if (emulated_gbs>2)
                    {
                        _screen_vertical = false;
                        _screen_4p_split = true;
                    }
                update_multiplayer_geometry();
            }
        }
    }


    var.key = "dcgb_number_of_local_screens";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        //if (!already_checked_options)
        {
            if (!strcmp(var.value, "1"))
                _number_of_local_screens = 1;

            if (!strcmp(var.value, "2"))
                _number_of_local_screens = 2;
        }
     }

        var.key = "dcgb_dev_log_linkcable_to_file";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            int value = atoi(var.value);
            logging_transfers_to_file_allowed = (bool)value;
            if(logging_transfers_to_file_allowed) display_message("Logging to file is enabled");
        }


    //TODO FOR 3PLAYERS
    if (emulated_gbs > 2) {
        // check 4Player Mode
        var.key = "dcgbt_gblink_device";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {

            if (!strcmp(var.value, "4-player adapter"))
            {
                use_multi_adapter = true;

            }
            else if (!strcmp(var.value, "2x2 - player link"))
            {
                use_multi_adapter = false;
                if(master_link)
                master_link = NULL;

            }

        }
        else
            _screen_vertical = false;
    }

    var.key = "dcgb_mobile_adatper_enabled";
    var.value = NULL;
    if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
    {
        bool lastvalue = mobile_adapter_enabled;
        int value = atoi(var.value);
        mobile_adapter_enabled = (bool)value && emulated_gbs == 1;
        if (mobile_adapter_enabled && !lastvalue) {
            display_message("Mobile Adapter GB plugged in");
            v_gb[0]->set_linked_target(mobile_adapter);
        }
        else if (emulated_gbs == 1) auto_config_1p_link();
        else auto_link_multiplayer();

    }

    // check whether screen placement is horz (side-by-side) or vert
    if (emulated_gbs > 1)
    {
        // check whether link cable mode is enabled
        var.key = "dcgb_gblink_enable";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            if (!already_checked_options) { // only apply this setting on init
                if (!strcmp(var.value, "disabled"))
                    gblink_enable = false;
                else if (!strcmp(var.value, "enabled"))
                    gblink_enable = true;
            }
        }
        else
            gblink_enable = false;

        var.key = "dcgb_infrared_lockstep";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            int value = atoi(var.value);
            infrared_lockstep = (bool)value;

        }


        var.key = "dcgb_screen_placement";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            if (!strcmp(var.value, "left-right"))
            {
                _screen_vertical = false;
                _screen_4p_split = false;
            }
            else if (!strcmp(var.value, "top-down"))
            {
                _screen_vertical = true;
                _screen_4p_split = false;
            }
            else if (!strcmp(var.value, "grid"))
            {
                _screen_vertical = false;
                _screen_4p_split = true;
            }
        }
        else
            _screen_vertical = false;

        // check whether player 1 and 2's screen placements are swapped
        var.key = "dcgb_switch_screens";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            if (!strcmp(var.value, "normal"))
                _screen_switched = false;
            else if (!strcmp(var.value, "switched"))
                _screen_switched = true;
        }
        else
            _screen_switched = false;

        // check whether to show all players' screens, or player only
        var.key = "dcgb_single_screen_mp";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {

            if (!strcmp(var.value, "all players"))
            {
                show_all_screens = true;
                _show_player_screen = emulated_gbs;
            }
            else {
                show_all_screens = false;
                int player;
                if (sscanf(var.value, "player %d only", &player) == 1 && player >= 1 && player <= 16)
                    _show_player_screen = player - 1;
            }

            if (_show_player_screen != emulated_gbs) {
                //display_message("köbööö");
                audio_2p_mode = _show_player_screen;
                var.key = "dcgb_audio_output";
                char buf[32];
                snprintf(buf, sizeof(buf), "Game Boy #%d", audio_2p_mode + 1);

                var.value = buf;
                environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);

            }
        }
        else
            _show_player_screen = emulated_gbs;

        update_multiplayer_geometry();

        // check whether which GameBoys audio should play
        var.key = "dcgb_audio_output";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            if (_show_player_screen != emulated_gbs) {
                audio_2p_mode = _show_player_screen;
                char buf[32];
                snprintf(buf, sizeof(buf), "Game Boy #%d", audio_2p_mode + 1);
                var.key = "dcgb_audio_output";
                var.value = buf;
                environ_cb(RETRO_ENVIRONMENT_SET_VARIABLE, &var);

            }
            else {
                int audio_player;
                if (sscanf(var.value, "Game Boy #%d", &audio_player) == 1 && audio_player >= 1 && audio_player <= 16)
                    audio_2p_mode = audio_player - 1;

            }
        }
        else
            _screen_switched = false;

    }
    else {

        /*
        var.key = "doublecherrygb_detect_gba";
        var.value = NULL;
        if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
        {
            if (!strcmp(var.value, "On"))
                detect_gba = true;
        }
        */

/*
        int screenw = 160, screenh = 144;

        my_av_info.geometry.base_width = screenw;
        my_av_info.geometry.base_height = screenh;
        my_av_info.geometry.aspect_ratio = float(screenw) / float(screenh);

        already_checked_options = true;
        environ_cb(RETRO_ENVIRONMENT_SET_GEOMETRY, &my_av_info);
    }
}
*/

