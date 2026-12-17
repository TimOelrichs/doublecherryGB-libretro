#include <DoubleCherryEngine/libretro.h>

struct retro_core_option_v2_category option_cats_us[] = {

    {
        "System",
        "System",
        "Game Boy System settings"
        },
      {
	  "DotMatrixGrid",
	  "Game Boy LCD",
      "Game Boy DotMatrix Simulation settings"
      },
      {
      "LCD",
      "Game Boy Color LCD",
      "Game Boy Color LCD Simulation settings"
      },
       {
      "Input",
      "Core Inputs Settings",
      "Core Inputs Settings"
      },
{
    "Audio",
    "Core Audio Settings",
    "Core Audio Settings"
    },
      {
      "Linkcable",
      "GameBoy Linkcable Emulation",
      "Settings for different emulated Gameboy Periphererals"
      },
{
    "Infrared",
    "GameBoy Infrared Emulation",
    "Settings for different emulated Infrared feature"
    },
      {
      "Multiplayer",
      "Multiplayer",
      "Settings for 2-16 Players"
      },
#ifndef DISABLE_SOCKETS
{
    "Gameboy Mobile Adapter",
    "Gameboy Mobile Adapter",
    "Settings for Gameboy Mobile Adapter Emulation"
    },
#endif
{
    "Developer",
    "Developer",
    "Developer Settings"
    },

      {NULL, NULL, NULL}

};

static struct retro_core_option_v2_definition core_options_us[] = {
    //******************** SYSTEM OPTIONS *********************************
    {
        "dcgb_gbc_detect_as_GBA",
        "Detect as Played on Game Boy Advance",
        NULL,
        "Some Game Boy Color games offer enhanced features when played on a Game Boy Advance.\n\nKnown GBA-enhanced games:\n   - Shantae\n   - Wendy: Every Witch Way\n   - Zelda: Oracle of Ages / Seasons\n   - Medarot 5\n   - Mega Man Extreme 2",
        NULL,
        "System",
        {
                {"0", "Off"},
                {"1", "On"},
                {NULL, NULL}
        },
        "0",
    },
    {
        "dcgb_rtc_use_system_clock",
        "Real-Time Clock Mode",
        NULL,
        "Controls how the in-game Real-Time Clock (RTC) ticks. 'Real-Time' uses your host device's system clock (resists fast-forwarding; time passes while the emulator is closed). 'Emulated' calculates time strictly based on emulated CPU cycles.",
        NULL,
        "System",
        {
                {"0", "Emulated (Cycle-based)"},
                {"1", "Real-Time (System Clock)"},
                {NULL, NULL}
        },
        "1",
    },

    //******************** DOTMATRIX GRID OPTIONS *********************************
    {
        "dcgb_gb_lcd_ghosting",
        "Game Boy LCD Ghosting",
        NULL,
        "Simulates the screen ghosting/motion blur effect of the original Game Boy (DMG) DotMatrix LCD.",
        NULL,
        "DotMatrixGrid",
        {
                {"0", "Off"},
                {"1", "Gradient Blend"},
                {"2", "Simple Blend"},
                {NULL, NULL}
        },
        "1",
    },
    {
        "dcgb_gb_dotmatrix_upscale",
        "Game Boy DotMatrix Grid",
        NULL,
        "Simulates the physical DotMatrix pixel grid of the original Game Boy. Intended for hardware without GPU or shader support. If your device supports them, use shaders instead.",
        NULL,
        "DotMatrixGrid",
        {
                {"1", "Off"},
                {"3", "x3 (480p)"},
                {"4", "x4 (640p)"},
                {"5", "x5 (800p)"},
                {"6", "x6 (960p)"},
                {"7", "x7 (1120p)"},
                {"8", "x8 (1280p)"},
                {"9", "x9 (1440p)"},
                {"10", "x9 (1600p)"},
                {"11", "x9 (1760p)"},
                {"12", "x9 (1920p)"},
                {"13", "x9 (2080p)"},
                {NULL, NULL}
        },
        "1",
    },
    {
        "dcgb_gb_default_palette",
        "Game Boy Default Palette",
        NULL,
        "Selects the default color palette for original Game Boy games. You can cycle through palettes during gameplay by pressing L1/LB and R1/RB.",
        NULL,
        "DotMatrixGrid",
        {
                { "Black and White", NULL },
                { "Original DMG", NULL },
                { "GB Pocket", NULL },
                { "GB Light", NULL },
                { "ICE CREAM GB", NULL },
                { "AYY4", NULL },
                { "2Bit DEMICHROME", NULL },
                { "HOLLOW", NULL },
                { "Kirokaze Gameboy", NULL },
                { "Rustic GB", NULL },
                { "WISH GB", NULL },
                { "MIST GB", NULL },
                { "Crimson", NULL },
                { "Velvet Cherry GB", NULL },
                { "BLK AQU4", NULL },
                { "Nostalgia", NULL },
                { "SpaceHaze", NULL },
                { "Fiery Plague GB", NULL },
                { "Gold GB", NULL },
                { "Coldfire GB", NULL },
                { "T-Lollipop", NULL },
                { "Nymph GB", NULL },
                { "Lospec GB", NULL },
                { "Bicycle", NULL },
                { "Autumn Chill", NULL },
                { "HoneyGB", NULL },
                { "Slurry GB", NULL },
                { "RGR-Papercut4", NULL },
                { "Red Poster", NULL },
                { "minty fresh", NULL },
                { "Andrade Gameboy", NULL },
                { "Coral 4", NULL },
                { "Modern 4", NULL },
                { "bluedream4", NULL },
                { "GB MŒBIUS", NULL },
{ "Cozy Camp", NULL },
{ "Winter Forest", NULL },
{ "Lunar", NULL },
{ "Rustic GB", NULL },
{ "2 Bit Matrix", NULL },
{ "Dusty4", NULL },
{ "Slurry GB", NULL },
{ "Cosmic Cream GB", NULL },
{ "Metallic GB", NULL },
{ "THE INTERNET RAISES YOU PALETTE", NULL },
{ "Purpledawn", NULL },
{ "Amber CRTGB", NULL },
{ "Cave4", NULL },
{ "STAR POP", NULL },
{ "MOKKY", NULL },
{ "EARTH GB", NULL },
{ "Caramel Autumn", NULL },
{ "Dream Candy", NULL },
{ "Pumpkin GB", NULL },
{ "RED IS DEAD", NULL },
{ "VIVID 2BIT SCREAM", NULL },
{ "SNOWFLAKE4", NULL },
{ "CANDYPOP!", NULL },
{ "LEMON-LIME", NULL },
{ "MONDAY4", NULL },
{ "RABBIT5PM", NULL },
{ "HEXPRESS4", NULL },
{ "ST GAMEBOY DELUXE", NULL },
{ "MUDDYSAND", NULL },
{ "PUMPKIN PIE", NULL },
{ "MONOLOGOS", NULL },
{ "THE ROAR OF THE OWL", NULL },
{ "COFFEE CAFE", NULL },
{ "GOOSEBERRY THISTLE", NULL },
{ "BLUEBERRY GB", NULL },
{ "GB MORRIS", NULL },
{ "ACIENT SCROLL", NULL },
{ "ST GAMEBOY MAGMA", NULL },
{ "QAMEBOY", NULL },
{ "SOULSCAPE", NULL },
{ "SEXY04", NULL },
{ "PEACH BLIZZARD", NULL },
{  "MUSHBLOOM", NULL },

                { "GBC P005", NULL },
                { "GBC P007", NULL },
                { "GBC P008", NULL },
                { "GBC P012", NULL },
                { "GBC P016", NULL },
                { "GBC P017", NULL },
                { "GBC P01B", NULL },
                { "GBC P100", NULL },
                { "GBC P110", NULL },
                { "GBC P11C", NULL },
                { "GBC P20B", NULL },
                { "GBC P20C", NULL },
                { NULL, NULL }
        },
        "Black and White",
    },
    {
        "dcgb_gb_use_gbc_lcd",
        "Use Game Boy Color LCD Options",
        NULL,
        "Forces the core to use the Game Boy Color LCD layout and settings instead of the standard original Game Boy DotMatrix grid.",
        NULL,
        "DotMatrixGrid",
        {
                {"0", "Off"},
                {"1", "On"},
                {NULL, NULL}
        },
        "0",
    },

    //******************** LCD OPTIONS *********************************
    {
        "dcgb_gbc_lcdcolor_correction",
        "GBC Color Correction",
        NULL,
        "Simulates the screen saturation of the physical GBC display. Disable this option if you are using external RetroArch shaders, as most shaders already apply color correction.",
        NULL,
        "LCD",
        {
                {"0", "Off"},
                {"1", "Simple"},
                {"2", "Accurate"},
                {NULL, NULL}
        },
        "2",
    },
    {
        "dcgb_gbc_lcd_interlacing",
        "GBC LCD Interlacing Simulation",
        NULL,
        "Simulates the interlacing scanline effect of the Game Boy Color LCD to add visual depth.",
        NULL,
        "LCD",
        {
                {"Off", NULL},
                {"Fast", NULL},
                {"Linear", NULL},
                {NULL, NULL}
        },
        "Fast",
    },
    {
        "dcgb_gbc_lcd_interlacing_brightnesss",
        "GBC LCD Interlacing Brightness",
        NULL,
        "Adjusts the intensity of the interlacing effect. Keep this value low when not using shaders. Higher values are recommended when combined with a shader to make the effect visible.",
        NULL,
        "LCD",
        {
                {"1", NULL},
                {"2", NULL},
                {"3", NULL},
                {"4", NULL},
                {"5", NULL},
                {"10", NULL},
                {"15", NULL},
                {"20", NULL},
                {"25", NULL},
                {"30", NULL},
                {"35", NULL},
                {"40", NULL},
                {"45", NULL},
                {"50", NULL},
                {NULL, NULL}
        },
        "2",
    },
    {
        "dcgb_gbc_RGB_SubPixel_Simulation",
        "GBC LCD RGB Subpixel Scale Factor",
        NULL,
        "Simulates physical GBC subpixels by upscaling and replacing each color pixel with corresponding RGB components.\n\nFor best results:\n- Enable 'Integer Scaling' in RetroArch (Settings -> Video -> Scaling).\n- A core restart may be required after changing this setting.",
        NULL,
        "LCD",
        {
                {"1", "Off"},
                {"3", "x3 (480p)"},
                {"6", "x6 (960p)"},
                {"9", "x9 (1440p)"},
                {NULL, NULL}
        },
        "1",
    },
    {
        "dcgb_gbc_LCD_blur",
        "GBC LCD Blur",
        NULL,
        "Applies a display blur effect. This setting is highly CPU-intensive. Turn it off on weaker hardware or utilize shaders instead.",
        NULL,
        "LCD",
        {
                {"0", "Off"},
                {"1", "On"},
                {NULL, NULL}
        },
        "0",
    },
    {
        "dcgb_light_temperature",
        "Ambient Light Temperature",
        NULL,
        "Simulates an ambient light source reflecting off non-backlit Game Boy screens by adjusting the color temperature. This option has no effect when emulating an original Game Boy (DMG) model.",
        NULL,
        "LCD",
        {
                { "1.0",   "1000K (Warmest)"       },
                { "0.9",   "1550K" },
                { "0.8",   "2100K" },
                { "0.7",   "2650K" },
                { "0.6",   "3200K" },
                { "0.5",   "3750K" },
                { "0.4",   "4300K" },
                { "0.2",   "5400K" },
                { "0.1",   "5950K" },
                { "0",     "6500K (Neutral White)" },
                { "-0.1",  "7050K" },
                { "-0.2",  "7600K" },
                { "-0.3",  "8150K" },
                { "-0.4",  "8700K" },
                { "-0.5",  "9250K" },
                { "-0.6",  "9800K" },
                { "-0.7",  "10350K" },
                { "-0.8",  "10900K" },
                { "-0.9",  "11450K" },
                { "-1.0",  "12000K (Coolest)"       },
                { NULL, NULL }
        },
        "0"
    },

    //******************** AUDIO OPTIONS *********************************
    {
        "dcgb_audio_filter",
        "Audio Filter",
        NULL,
        "Enables experimental audio filter.",
        NULL,
        "Audio",
        {
                {"0", "Off"},
                {"1", "On"},
                {NULL, NULL}
        },
        "1",
    },
    // 1. Highpass (DC-Blocker) - Stärke / Multiplikator
  {
      "dcgb_audio_highpass_mult",
      "Audio Highpass Filter Strength",
      NULL,
      "Adjusts the cutoff/feedback multiplier for DC removal.",
      NULL,
      "Audio",
      {
            {"0.0", "Off (0.0)"},
            {"0.5", "Light (0.5)"},
            {"0.8", "Medium (0.8)"},
            {"0.95", "Standard (0.95)"},
            {"0.99", "Strong (0.99)"},
            { NULL, NULL }
      },
      "0.95"
  },

  // 2. Lowpass (DAC Smoothing) - Dämpfungs-Multiplikator
{
    "dcgb_audio_lowpass_mult",
    "Audio Lowpass Smoothing Factor",
    NULL,
    "Adjusts how aggressively high frequencies are smoothed out.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (0.0 - Raw)"},
            {"0.1", "Ultra Subtle (0.1)"},
            {"0.2", "Very Light (0.2)"},
            {"0.3", "Light (0.3)"},
            {"0.4", "Soft (0.4)"},
            {"0.5", "Balanced (0.5)"},
            {"0.6", "Warm (0.6)"},
            {"0.7", "Mellow (0.7)"},
            {"0.8", "Dark (0.8)"},
            {"0.9", "Very Soft / Muffled (0.9)"},
            { NULL, NULL }
    },
    "0.4" // Ein kleiner Hauch von Glättung als idealer Standardwert
},

  // 3. Softclip / Limiter - Schwellenwert / Aggressivität
  {
      "dcgb_audio_softclip_mult",
      "Audio Softclip Threshold",
      NULL,
      "Adjusts clipping saturation and limit threshold.",
      NULL,
      "Audio",
      {
            {"0", "Off"},
            {"1", "Light"},
            {"2", "Medium"},
            {"3", "Heavy"},
            { NULL, NULL }
      },
      "1"
  },
{
    "dcgb_audio_reverb_mix",
    "Audio Reverb / Hall Effect",
    NULL,
    "Adds an adjustable room reverberation/echo effect.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (0.0)"},
            {"0.1", "Ultra Subtle (10%)"},
            {"0.2", "Subtle Room (20%)"},
            {"0.3", "Small Room (30%)"},
            {"0.4", "Medium Room (40%)"},
            {"0.5", "Medium / Cave (50%)"},
            {"0.6", "Large Hall (60%)"},
            {"0.7", "Spacious (70%)"},
            {"0.8", "Cathedral (80%)"},
            {"0.9", "Massive Echo (90%)"},
            {"1.0", "Maximum Wet (100%)"},
            { NULL, NULL }
    },
    "0.0"
},
{
    "dcgb_audio_crossfeed",
    "Audio Stereo Crossfeed (Headphone Mode)",
    NULL,
    "Blends left and right channels slightly to reduce ear fatigue on headphones.",
    NULL,
    "Audio",
    {
            {"0", "Off"},
            {"1", "Light"},
            {"2", "Medium"},
            {"3", "Strong"},
            { NULL, NULL }
    },
    "light"
},
{
    "dcgb_audio_compressor",
    "Audio Dynamic Range Compressor",
    NULL,
    "Evens out loud peaks and boosts quiet parts for a balanced sound.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (0.0)"},
            {"0.3", "Light (Subtle)"},
            {"0.6", "Medium (Balanced)"},
            {"1.0", "Heavy (Punchy)"},
            { NULL, NULL }
    },
    "0.0"
},
{
    "dcgb_audio_bass_boost",
    "Audio Bass Boost",
    NULL,
    "Enhances low-end frequencies and Wave Channel warmth.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (0.0)"},
            {"0.1", "Ultra Subtle (10%)"},
            {"0.2", "Subtle (20%)"},
            {"0.3", "Light (30%)"},
            {"0.4", "Balanced (40%)"},
            {"0.5", "Warm (50%)"},
            {"0.6", "Punchy (60%)"},
            {"0.7", "Rich (70%)"},
            {"0.8", "Deep (80%)"},
            {"0.9", "Heavy (90%)"},
            {"1.0", "Massive (100%)"},
            { NULL, NULL }
    },
    "0.0"
},
{
    "dcgb_audio_bitcrusher",
    "Audio Bitcrusher / Lo-Fi Grit",
    NULL,
    "Reduces bit depth for a gritty, crunchy lo-fi texture.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (16-bit Pristine)"},
            {"0.25", "Subtle (12-bit Warmth)"},
            {"0.5", "Medium (8-bit Retro)"},
            {"0.75", "Heavy (6-bit Grit)"},
            {"1.0", "Extreme (4-bit Lo-Fi)"},
            { NULL, NULL }
    },
    "0.0"
},
{
    "dcgb_audio_chorus",
    "Audio Chorus / Pseudostereo Widener",
    NULL,
    "Adds a modulated delay for a wide, lush, shimmering stereo effect.",
    NULL,
    "Audio",
    {
            {"0.0", "Off (0.0)"},
            {"0.2", "Subtle (20%)"},
            {"0.4", "Balanced (40%)"},
            {"0.6", "Lush (60%)"},
            {"0.8", "Wide (80%)"},
            {"1.0", "Maximum (100%)"},
            { NULL, NULL }
    },
    "0.0"
},
    //******************** INPUT OPTIONS *********************************
    {
        "dcgb_input_polling_rate",
        "Input Polling Rate (Hz)",
        NULL,
        "Increases the input polling rate for improved controller responsiveness. While it reduces latency in most games, it may feel overly sensitive in others.",
        NULL,
        "Input",
        {
                {"200", NULL},
                {"120", NULL},
                {"60", NULL},
                {NULL, NULL}
        },
        "200",
    },

{
    "dcgb_motion_tilt_offset",
    "Comfortable Tilt Angle (deg)",
    NULL,
    "Neutral tilt angle so you do not have to hold the phone completely flat.\nGames with tilt-controls:\n\n- Kirby Tilt 'n' Tumble\n- Command Master",
    NULL,
    "Input",
    {
            { "0", "0° (Flat)" },
            { "15", "15°" },
            { "30", "30°" },
            { "45", "45°" },
            { NULL, NULL }
    },
    "0"
},
{
    "dcgb_motion_orientation",
    "Motion Control Orientation",
    NULL,
    "Switch sensor axes when holding the phone in landscape mode on Android.",
    NULL,
    "Input",
    {
                { "0", "Portrait (Vertical)" },
                { "1", "Landscape (Horizontal)" },
                { NULL, NULL }
    },
    "0"
},

    //******************** LINK CABLE DEVICES *********************************
    {
        "dcgb_singleplayer_linked_device",
        "Single-Player Link Cable Device",
        NULL,
        "Keeps the link cable device on 'Auto' detection unless you need to manually force a specific hardware expansion for unsupported software.",
        NULL,
        "Linkcable",
        {
                {"1", "auto"},
                {"0", "Off"},
                {"2", "Gameboy Printer"},
               // {"3", "Barcode Boy"},
               // {"4", "Bardigan Taisen Bardigun"},
                {"5", "Power Antenna/Bugsensor"},
                {"6", "PKMBuddy Boy"},
                {"7", "Alleyway Analog Controller"},
                { NULL, NULL }
        },
        "1",
    },
    {
        "dcgb_gb_printer_png_upscale",
        "Game Boy Printer Output Scale",
        NULL,
        "Sets the target paper size format for the exported Game Boy Printer image outputs.",
        NULL,
        "Linkcable",
        {
                {"Off", NULL},
                {"DIN A4", NULL},
                {"DIN A5", NULL},
                {"DIN A6", NULL},
                {"Thermalpaper", NULL},
                { NULL, NULL }
        },
        "Off",
    },
    {
        "dcgb_gb_printer_png_alignment",
        "Game Boy Printer Output Alignment",
        NULL,
        "Determines the canvas alignment for saved Game Boy Printer images.",
        NULL,
        "Linkcable",
        {
                {"Center", NULL},
                {"Top", NULL},
                { NULL, NULL }
        },
        "Center",
    },
{
    "dcgb_pkmbuddyboy_weekly_distributions_events",
    "PKMBuddy Boy: Weekly Distribution Events",
    NULL,
    "Enables weekly offline simulated Pokémon distribution events via the PKMBuddy Boy.",
    NULL,
    "Linkcable",
    {
                    {"0", "Off"},
                    {"1", "auto"},
                    { NULL, NULL }
    },
    "1",
},
    {
        "dcgb_pkmbuddyboy_auto_mew",
        "PKMBuddy Boy: Auto Trade Mew/Celebi",
        NULL,
        "Automatically trades a Mew or Celebi in the cable club if you do not currently own one.",
        NULL,
        "Linkcable",
        {
                {"0", "Off"},
                {"1", "auto"},
                { NULL, NULL }
        },
        "1",
    },

    {
        "dcgb_power_antenna_use_rumble",
        "Power Antenna / Bugsensor Rumble",
        NULL,
        "Emulates the unique hardware add-ons packaged with 'Keitai Denjuu Telefang' and 'Network Adventure Bugsite'. DoubleCherryGB replicates this functionality via the RetroArch LED API and adds rumble support. The LED driver needs to be specified in your retroarch.cfg.",
        NULL,
        "Linkcable",
        {
                {"Off", NULL},
                {"LED api only", NULL},
                {"Weak Rumble", NULL},
                {"Strong Rumble", NULL},
                { NULL, NULL }
        },
        "Off",
    },
    {
        "dcgb_alleyway_analog_enabled",
        "Alleyway Analog Controls",
        NULL,
        "Selects the input method used to control the Alleyway Link Cable Controller.",
        NULL,
        "Linkcable",
        {
                {"Off", NULL},
                {"left Analogstick / Steering Wheel", NULL},
                {"Mouse", NULL},
                {"Touchscreen", NULL},
                {NULL, NULL}
        },
        "Mouse",
    },

    //******************** INFRARED OPTIONS *********************************
    {
        "dcgb_infrared_lockstep",
        "Infrared Multiplayer Lockstep",
        NULL,
        "Forces synchronized step-by-step execution across core instances. Needed for precise GBC Infrared (IR) features like Card Pop!. Note: Infrared emulation is experimental.",
        NULL,
        "Infrared",
        {
                {"0", "Off"},
                {"1", "On"},
                { NULL, NULL }
        },
        "0"
    },
    {
        "dcgb_infrared_tv_remote_auto_signal",
        "TV Remote - Auto Random Signal",
        NULL,
        "Certain GBC games unlock secrets via household IR TV remotes. While the keyboard Numpad can be used to send manual codes, this option transmits randomized signals automatically.",
        NULL,
        "Infrared",
        {
                {"0", "Off"},
                {"1", "On"},
                { NULL, NULL }
        },
        "0"
    },

    //******************** MULTIPLAYER OPTIONS *********************************
    {
        "dcgb_emulated_gameboys",
        "Number of Emulated Game Boys",
        NULL,
        "Defines the fixed number of concurrent emulated instances (1-16). Alternatively, players can hot-join at any time during gameplay by pressing the LB/L1 button on their controller.",
        NULL,
        "Multiplayer",
        {
                {"1", NULL}, {"2", NULL}, {"3", NULL}, {"4", NULL},
                {"5", NULL}, {"6", NULL}, {"7", NULL}, {"8", NULL},
                {"9", NULL}, {"10", NULL}, {"11", NULL}, {"12", NULL},
                {"13", NULL}, {"14", NULL}, {"15", NULL}, {"16", NULL},
                {NULL, NULL}
        },
        "1",
    },
    {
        "dcgb_netplay_mode",
        "Netplay Mode",
        NULL,
        "Keep on 'Auto' unless you need to force a fallback protocol for stubborn or officially unsupported multiplayer software.",
        NULL,
        "Multiplayer",
        {
                {"0", "auto"},
                {"1", "force linkcable-over-ip / trading mode (slow)"},
                { NULL, NULL }
        },
        "0",
    },
    {
        "dcgb_multiplayer_linked_devive",
        "Multiplayer Link Adapter",
        NULL,
        "Selects the multi-device link topology. Keep on 'Auto' unless manual override is required for specific rom hacks or multiplayer games.",
        NULL,
        "Multiplayer",
        {
                {"Off", NULL},
                {"auto", NULL},
                {"2-Player Linkcable", NULL},
                {"Gameboy 4 Player Adapter", NULL},
                {"Faceball 2000 Ring-Linkcable", NULL},
                {"Tetris Multiplayer Hack Adapter", NULL},
                {"Kwirk Multiplayer Hack Adapter", NULL},
                { NULL, NULL }
        },
        "auto",
    },
    {
        "dcgb_screen_placement",
        "Local Splitscreen Layout",
        NULL,
        "Sets the screen arrangement strategy for local multiplayer sessions.",
        NULL,
        "Multiplayer",
        {
                {"grid", NULL},
                {"top-down", NULL},
                {"left-right", NULL},
                { NULL, NULL }
        },
        "grid",
    },
    {
        "dcgb_single_screen_mp",
        "Show Player Screens (Netplay)",
        NULL,
        "Configures visibility parameters for remote network players' video streams.",
        NULL,
        "Multiplayer",
        {
                {"all players", NULL},
                {"player 1 only", NULL}, {"player 2 only", NULL},
                {"player 3 only", NULL}, {"player 4 only", NULL},
                {"player 5 only", NULL}, {"player 6 only", NULL},
                {"player 7 only", NULL}, {"player 8 only", NULL},
                {"player 9 only", NULL}, {"player 10 only", NULL},
                {"player 11 only", NULL}, {"player 12 only", NULL},
                {"player 13 only", NULL}, {"player 14 only", NULL},
                {"player 15 only", NULL}, {"player 16 only", NULL},
                { NULL, NULL }
        },
        "all players",
    },
{
    "dcgb_2player_audio_output_mix",
    "Multiplayer Audio Focus",
    NULL,
    "Mixes local 2-Player Audio Outputs to Stero",
    NULL,
    "Multiplayer",
{
                    {"0", "Off"},
                    {"1", "Player 1: Left Speaker, Player 2: Right Speaker"},
                    {"2", "Player 2: Left Speaker, Player 1: Right Speaker"},
                    { NULL, NULL }
},
"0"
},
    {
        "dcgb_audio_output",
        "Multiplayer Audio Focus",
        NULL,
        "Selects which emulated Game Boy instance outputs its sound to the host system audio.",
        NULL,
        "Multiplayer",
        {
                {"Game Boy #1", NULL}, {"Game Boy #2", NULL},
                {"Game Boy #3", NULL}, {"Game Boy #4", NULL},
                {"Game Boy #5", NULL}, {"Game Boy #6", NULL},
                {"Game Boy #7", NULL}, {"Game Boy #8", NULL},
                {"Game Boy #9", NULL}, {"Game Boy #10", NULL},
                {"Game Boy #11", NULL}, {"Game Boy #12", NULL},
                {"Game Boy #13", NULL}, {"Game Boy #14", NULL},
                {"Game Boy #15", NULL}, {"Game Boy #16", NULL},
                { NULL, NULL }
        },
        "Game Boy #1",
    },
    {
        "dcgb_cocktailtable_mode",
        "Cocktail Table Display Mode",
        NULL,
        "Rotates screen configurations dynamically for usage in custom physical head-to-head Arcade Cocktail Cabinets (Strictly limited to 2-Player setups).",
        NULL,
        "Multiplayer",
        {
                {"0", "Off"},
                {"1", "vertical"},
                {"2", "horizontal"},
                { NULL, NULL }
        },
        "0",
    },

#ifndef DISABLE_SOCKETS
    //******************** MOBILE ADAPTER OPTIONS *********************************
    {
        "dcgb_mobile_adatper_enabled",
        "Mobile Adapter GB Emulation",
        NULL,
        "Enables emulation of the Japanese Mobile Adapter GB peripheral.\n\nSupported Titles:\n   - Pokemon Crystal (Japan or mobile adapter patched)\n   - Game Boy Wars 3\n   - Hello Kitty Happy House\n   - Mobile Golf\n   - Mobile Trainer\n   - Net de Get",
        NULL,
        "Gameboy Mobile Adapter",
        {
                {"0", "Off"},
                {"1", "On"},
                {NULL, NULL}
        },
        "0",
    },
{
    "dcgb_mobile_adapter_show_p2p_phonenumber",
    "Show your Phone Number at start",
    NULL,
    "Shows your P2P phone number at startup. \n\nWarning: Without a relay server, this exposes your public IP address. Only share this with trusted users.",
    NULL,
    "Gameboy Mobile Adapter",
    {
                {"0", "Off"},
                {"1", "On"},
            },
            "0",
        },
    {
        "dcgb_mobile_adatper_device_color",
        "Mobile Adapter GB Device Color",
        NULL,
        "Sets the cosmetic shell color of the emulated Mobile Adapter device.",
        NULL,
        "Gameboy Mobile Adapter",
        {
                {"8", "Blue"},
                {"9", "Yellow"},
                {"10", "Green"},
                {"11", "Red"},
                {NULL, NULL}
        },
        "8",
    },
    {
        "dcgb_mobile_adatper_dns_ip",
        "DNS Server IP",
        NULL,
        "Official Nintendo servers are offline. You can host infrastructure replacements yourself, using custom stacks like REON: https://github.com/REONTeam/reon.\n\nFor custom configuration edit the mobile_adapter_gb_custom_server_config.ini in your retroarch systems folder.",
        NULL,
        "Gameboy Mobile Adapter",
        {
                {"127.0.0.1", "127.0.0.1 (Localhost)"},
                {"172.18.0.1", "172.18.0.1 (Local Docker)"},
                {"99", "Custom"}
        },
        "127.0.0.1",
    },
    {
        "dcgb_mobile_adatper_dns_port",
        "DNS Server Port",
        NULL,
        "Specify the target port connection for the custom network infrastructure.\n\nFor custom configuration edit the mobile_adapter_gb_custom_server_config.ini in your retroarch systems folder.",
        NULL,
        "Gameboy Mobile Adapter",
        {
                {"1", "53 (Default)"},
                {"2", "1053"},
                {"99", "Custom"}
        },
        "1",
    },
{
    "dcgb_mobile_adatper_use_relay_server",
    "Use P2P Relay Server",
    NULL,
    "Use a custom relay server for P2P Calls.\n\nFor custom configuration edit the mobile_adapter_gb_custom_server_config.ini in your retroarch systems folder.",
    NULL,
    "Gameboy Mobile Adapter",
    {
                {"0", "Off"},
                {"1", "On"},
    },
    "0",
},

{
    "dcgb_mobile_adatper_relay_ip",
    "P2P Relay Server IP",
    NULL,
    "Specify the target port connection for the custom network infrastructure.\n\nFor custom configuration edit the mobile_adapter_gb_custom_server_config.ini in your retroarch systems folder.",
    NULL,
    "Gameboy Mobile Adapter",
    {
            {"127.0.0.1", "127.0.0.1 (Localhost)"},
            {"172.18.0.1", "172.18.0.1 (Local Docker)"},
            {"99", "Custom"}
    },
    "1",
},
{
    "dcgb_mobile_adatper_relay_port",
    "P2P Relay Server port",
    NULL,
    "Specify the target port connection for the custom P2P relay serber.\n\nFor custom configuration edit the mobile_adapter_gb_custom_server_config.ini in your retroarch systems folder.",
    NULL,
    "Gameboy Mobile Adapter",
    {
                    {"1", "31227 (Default)"},
                    {"99", "Custom"}
    },
    "1",
},
#endif

    //******************** DEVELOPER OPTIONS *********************************
    {
        "dcgb_dev_log_linkcable_to_file",
        "Log Link Cable Transfers to File",
        NULL,
        "Dumps raw communication traffic data into files. Keep disabled unless actively reverse-engineering hexadecimal protocols, as heavy file I/O operations will bottleneck emulation speeds.",
        NULL,
        "Developer",
        {
            {"0", "Off"},
            {"1", "On"},
            { NULL, NULL }
        },
        "0"
    },

    { NULL, NULL, NULL, NULL, NULL }
};