#include "GBPaletteManager.hpp"
#include "gb.h"

extern void display_message_alt(std::string msg_str);


void GBPaletteManager::NextPalette() {
        auto it = paletteDatabase.find(currentPaletteKey);
if (it != paletteDatabase.end()) {
    it++;
    if (it == paletteDatabase.end()) it = paletteDatabase.begin();
    currentPaletteKey = it->first;
}
ref_gb->get_lcd()->update_dmg_pallete();
ref_gb->get_renderer()->generateGradient();
display_message_alt(currentPaletteKey);
}

void GBPaletteManager::PreviousPalette() {
    auto it = paletteDatabase.find(currentPaletteKey);
    if (it != paletteDatabase.end()) {
        if (it == paletteDatabase.begin()) {
            it = paletteDatabase.end();
        }
        it--;
        currentPaletteKey = it->first;
    }
    ref_gb->get_lcd()->update_dmg_pallete();
    ref_gb->get_renderer()->generateGradient();
    display_message_alt(currentPaletteKey);
}

void GBPaletteManager::GlobalInit() {
    if (!paletteDatabase.empty()) return;

    // Hardware-Emulation
    paletteDatabase["Black and White"]  = { {0xFFFFFF, 0xAAAAAA, 0x555555, 0x000000} };
    paletteDatabase["Original DMG"]  = { {0xCADC06, 0x8BAC0F, 0x306230, 0x0F380F} };
    paletteDatabase["GB Pocket"]     = { {0xA7B19A, 0x86927C, 0x535F49, 0x2A3325} };
    paletteDatabase["GB Light"]      = { {0x01CBDF, 0x01B6D5, 0x269BAD, 0x00778D} };

    //Palettes from https://lospec.com/palette-list/tag/gameboy
    paletteDatabase["ICE CREAM GB"]      = { {0xfff6d3, 0xf9a875, 0xeb6b6f, 0x7c3f58} };
    paletteDatabase["AYY4"]      = { {0xf1f2da, 0xffce96, 0xff7777, 0x00303b} };
    paletteDatabase["2Bit DEMICHROME"]      = { {0xe9efec, 0xa0a08b, 0x555568, 0x211e20} };
    paletteDatabase["HOLLOW"]      = { {0xfafbf6, 0xc6b7be, 0x565a75, 0x0f0f1b} };
    paletteDatabase["Kirokaze Gameboy"]      = { {0xe2f3e4, 0x94e344, 0x46878f, 0x332c50} };
    paletteDatabase["Rustic GB"]      = { {0xedb4a1,0xa96868, 0x764462, 0x2c2137} };
    paletteDatabase["WISH GB"]      = { {0x8be5ff, 0x608fcf, 0x7550e8, 0x622e4c} };
    paletteDatabase["MIST GB"]      = { {0xc4f0c2, 0x5ab9a8, 0x1e606e, 0x2d1b00} };
    paletteDatabase["Crimson"]      = { {0xeff9d6, 0xba5044, 0x7a1c4b, 0x1b0326} };
    paletteDatabase["Velvet Cherry GB"]      = { 0x9775a6, 0x683a68, 0x412752, 0x2d162c };
    paletteDatabase["BLK AQU4"]      = { 0x9ff4e5, 0x00b9be, 0x005f8c, 0x002b59 };
    paletteDatabase["Nostalgia"]      = { 0xd0d058, 0xa0a840, 0x708028, 0x405010 };
    paletteDatabase["SpaceHaze"]      = { 0xf8e3c4, 0xcc3495, 0x6b1fb1, 0x0b0630 };
    paletteDatabase["Fiery Plague GB"]      = { 0x713141, 0x512839, 0x312137, 0x1a2129 };
    paletteDatabase["Gold GB"]      = { 0xcfab51, 0x9d654c, 0x4d222c, 0x210b1b };
    paletteDatabase["Coldfire GB"]      = { 0xf6c6a8, 0xd17c7c, 0x5b768d, 0x46425e };
    paletteDatabase["T-Lollipop"]      = { 0xe6f2ef, 0xf783b0, 0x3f6d9e, 0x151640 };
    paletteDatabase["Nymph GB"]      = { 0xa1ef8c, 0x3fac95, 0x446176, 0x2c2137 };
    paletteDatabase["Lospec GB"]      = { 0xc7c6c6, 0xc6d80, 0x382843, 0x000000};
    paletteDatabase["Bicycle"]      = { 0xf0f0f0, 0x8f9bf6, 0xab4646, 0x161616};
    paletteDatabase["Autumn Chill"]      = { 0xdad3af, 0xd58863, 0xc23a73, 0x2c1e74};
    paletteDatabase["HoneyGB"]      = { 0xe9f5da, 0xf0b695, 0x877286, 0x3e3a42};
    paletteDatabase["Slurry GB"]      = { 0xffffc7, 0xd4984a, 0x4e494c, 0x00303b};
    paletteDatabase["RGR-Papercut4"]      = { 0xcdb27b, 0x8b7d73, 0x3f3d47, 0x0c0c0d};
    paletteDatabase["Red Poster"]      = { 0xe8d6c0, 0x92938d, 0xa1281c, 0x000000};
    paletteDatabase["minty fresh"]      = { 0xfbffe0, 0x95c798, 0x856d52, 0x40332f};
    paletteDatabase["Andrade Gameboy"]      = { 0xe3eec0, 0xaeba89, 0x5e6745, 0x202020};
    paletteDatabase["Coral 4"]      = { 0xffd0a4, 0xf4949c, 0x7c9aac, 0x68518a};
    paletteDatabase["Modern 4"]      = { 0xf0e1d1, 0xd99741, 0x0c5066, 0x181b24};
    paletteDatabase["bluedream4"]      = { 0xecf2cb, 0x98d8b1, 0x4b849a, 0x1f285d};
    paletteDatabase["GB MŒBIUS"]      = { 0xf1e0cd, 0xffa49a, 0xda3467, 0x35333f};

    paletteDatabase["Cozy Camp"]      = { 0xf8eacf, 0xc07e53, 0x30455c, 0x071721};
    paletteDatabase["Winter Forest"]      = { 0xeeffff, 0x55bbdd, 0x007744, 0x332200};
    paletteDatabase["Lunar"]      = { 0xe5dac2, 0x9a7ca7, 0x484267, 0x0f1327};
    paletteDatabase["Rustic GB"]      = { 0xedb4a1, 0xa96868, 0x764462, 0x2c2137};
    paletteDatabase["2 Bit Matrix"]      = { 0xf2fff2, 0xadd9bc, 0x5b8c7c, 0x0d1a1a};
    paletteDatabase["Dusty4"]      = { 0xf5f6df, 0x5a8f78, 0x3a5068, 0x372a51};
    paletteDatabase["Slurry GB"]      = { 0xffffc7, 0xd4984a, 0x4e494c, 0x00303};
    paletteDatabase["Cosmic Cream GB"]      = { 0xfffab2, 0xffba5a, 0x615fed, 0x220780};
    paletteDatabase["Metallic GB"]      = { 0xc5dbd4, 0x778e98, 0x41485d, 0x221e31};
    paletteDatabase["THE INTERNET RAISES YOU PALETTE"]      = { 0xe4d6cf, 0x9b9880, 0x7b505c, 0x322623};
    paletteDatabase["Purpledawn"]      = { 0xeefded, 0x9a7bbc, 0x2d757e, 0x001b2e};
    paletteDatabase["Amber CRTGB"]      = { 0xfed018, 0xd35600, 0x5e1210, 0x0d0405};
    paletteDatabase["Cave4"]      = { 0xe4cbbf, 0x938282, 0x4f4e80, 0x2c0016};
    paletteDatabase["STAR POP"]      = { 0xffebe5, 0xffa3d6, 0x64b9ca, 0x674577};
    paletteDatabase["MOKKY"]      = { 0xcca66e, 0x99683d, 0x664930, 0x332920};
    paletteDatabase["EARTH GB"]      = { 0xf5f29e, 0xacb965, 0xb87652, 0x774346};
    paletteDatabase["Caramel Autumn"]      = { 0xfff4b8, 0xff8b40, 0xa22fc9, 0x290143};
    paletteDatabase["Dream Candy"]      = { 0xffffff, 0xf0d063, 0xd075b7, 0x442d6e};
    paletteDatabase["Pumpkin GB"]      = { 0xf7db7e, 0xe06e16, 0x19692c, 0x142b23};
    paletteDatabase["RED IS DEAD"]      = { 0xfffcfe, 0xff0015, 0x860020, 0x11070a};
    paletteDatabase["VIVID 2BIT SCREAM"]      = { 0xcaf532, 0x74af34, 0x5c4fa3, 0x561d17};
    paletteDatabase["SNOWFLAKE4"]      = { 0xe7edeb, 0x8ecece, 0x62a1c7, 0x3f6ecc};
    paletteDatabase["CANDYPOP!"]      = { 0xeebff5, 0x9e81d0, 0x854576, 0x301221};
    paletteDatabase["LEMON-LIME"]      = { 0xfff37b, 0x5fcc86, 0x39809c, 0x28375b};
    paletteDatabase["MONDAY4"]      = { 0xac8876, 0x906776, 0x634d69, 0x353546};
    paletteDatabase["RABBIT5PM"]      = { 0xffe7cd, 0xe4a39f, 0x629098, 0x34c3457};
    paletteDatabase["HEXPRESS4"]      = { 0xedf8c8, 0xbebc6a, 0x9b6859, 0x553840};
    paletteDatabase["ST GAMEBOY DELUXE"]      = { 0xf4f5e9, 0xa8bf4c, 0x442a8c, 0x09091a};
    paletteDatabase["MUDDYSAND"]      = { 0xe6d69c, 0xb4a56a, 0x7b7162, 0x393829};
    paletteDatabase["PUMPKIN PIE"]      = { 0xfff2e5, 0xf7b58c, 0x739ca1, 0x5d446c};
    paletteDatabase["MONOLOGOS"]      = { 0xababab, 0x7a7272, 0x372c38, 0x211f1f};
    paletteDatabase["THE ROAR OF THE OWL"]      = { 0x83e6cd, 0x66adc6, 0x4f53ab, 0x3e2469};
    paletteDatabase["COFFEE CAFE"]      = { 0xcc9e7a, 0x99745c, 0x734d45, 0x4d302e};
    paletteDatabase["GOOSEBERRY THISTLE"]      = { 0xbfdce1, 0xb883b9, 0x6c56ab, 0x48376c};
    paletteDatabase["BLUEBERRY GB"]      = { 0xb0ecf9, 0xaa73e0, 0x6c2e53, 0x280b0b};
    paletteDatabase["MUSHBLOOM"]      = { 0xfff9f1, 0xcaaea3, 0x8b6f7b, 0x2b4158};
    paletteDatabase["GB MORRIS"]      = { 0xe5d8ac, 0x7db3ab, 0x7c714a, 0x264b38};
    paletteDatabase["ACIENT SCROLL"]      = { 0xe5dab9, 0xbebba1, 0x738e85, 0x2e4252};
    paletteDatabase["ST GAMEBOY MAGMA"]      = { 0xf2c549, 0xbf531d, 0x661f1a, 0x1a0f16};
    paletteDatabase["QAMEBOY"]      = { 0xb2c27d, 0x739a56, 0x42665a, 0x353d46};
    paletteDatabase["SOULSCAPE"]      = { 0x42f4af, 0x1cb099, 0x0b586e, 0x051e45};
    paletteDatabase["SEXY04"]      = { 0xdac4b9, 0xe779a0, 0x9e2e9d, 0x141852};
    paletteDatabase["PEACH BLIZZARD"]      = { 0xfbd6ad, 0xf19386, 0xa54371, 0x4c388a};


    // Game Boy Color Palettes
    paletteDatabase["GBC P005"]      = { 0xFFFFFF, 0xFF9C00, 0xFF0000, 0x000000};
    paletteDatabase["GBC P007"]      = { 0xFFFFFF, 0xFFFF00, 0xFF0000, 0x000000};
    paletteDatabase["GBC P008"]      = { 0xA59CFF, 0xFFFF00, 0x006300, 0x000000};
    paletteDatabase["GBC P012"]      = { 0xFFFFFF, 0xFFAD63, 0x843100, 0x000000};
    paletteDatabase["GBC P016"]      = { 0xFFFFFF, 0xA5A5A5, 0x525252, 0x000000};
    paletteDatabase["GBC P017"]      = { 0xFFFFA5, 0xFF9494, 0x9494FF, 0x000000};
    paletteDatabase["GBC P01B"]      = { 0xFFFFFF, 0xFFCE00, 0x9C6300, 0x000000};
    paletteDatabase["GBC P005"]      = { 0xFFFFFF, 0xFF9C00, 0xFF0000, 0x000000};
    paletteDatabase["GBC P007"]      = { 0xFFFFFF, 0xFFFF00, 0xFF0000, 0x000000};
    paletteDatabase["GBC P008"]      = { 0xA59CFF, 0xFFFF00, 0x006300, 0x000000};
    paletteDatabase["GBC P012"]      = { 0xFFFFFF, 0xFFAD63, 0x843100, 0x000000};
    paletteDatabase["GBC P016"]      = { 0xFFFFFF, 0xA5A5A5, 0x525252, 0x000000};
    paletteDatabase["GBC P017"]      = { 0xFFFFA5, 0xFF9494, 0x9494FF, 0x000000};
    paletteDatabase["GBC P100"]      = { 0xFFFFFF, 0xADAD84, 0x42737B, 0x000000};
    paletteDatabase["GBC P110"]      = { 0xFFFFFF, 0xFF8484, 0x943A3A, 0x000000};
    paletteDatabase["GBC P11C"]      = { 0xFFFFFF, 0x7BFF31, 0x0063C5, 0x000000};
    paletteDatabase["GBC P20B"]      = { 0xFFFFFF, 0x63A5FF, 0x0000FF, 0x000000};
    paletteDatabase["GBC P20C"]      = { 0xFFFFFF, 0x8C8CDE, 0x52528C, 0x000000};

    //Credits
    //Custom Game Boy Palettes by **Patrick Adams (TheWolfBunny64)**

    // American Pop Culture Pack
    paletteDatabase["Absorbent and Yellow"]      = { {0xFFF752, 0xAEC600, 0x687600, 0x343B00} };
    paletteDatabase["Barbie Pink"]               = { {0xF200A1, 0xC10080, 0x790050, 0x480030} };
    paletteDatabase["Bedrock Caveman Vision"]    = { {0xFF7F00, 0x009EB8, 0x005E6E, 0x002F37} };
    paletteDatabase["Bikini Bottom Ver."]        = { {0xF8F880, 0x48F8E0, 0x2098F0, 0x606000} };
    paletteDatabase["Blossom Pink"]              = { {0xF59BB2, 0xC47C8E, 0x7A4D59, 0x492E35} };
    paletteDatabase["BMO Ver."]                  = { {0xC0FFCC, 0x99CCA3, 0x607F66, 0x394C3D} };
    paletteDatabase["Bubbles Blue"]              = { {0x64C4E9, 0x509CBA, 0x326274, 0x1E3A45} };
    paletteDatabase["Buttercup Green"]           = { {0xBEDC8D, 0x98B070, 0x5F6E46, 0x39422A} };
    paletteDatabase["Danny Phantom Silver"]      = { {0xABBBCC, 0x8895A3, 0x555D66, 0x33383D} };
    paletteDatabase["Eric Cartman Outfit"]       = { {0xFCDD3D, 0x00BAD2, 0xCF1F2E, 0x64392B} };
    paletteDatabase["Elphaba Green"]             = { {0xBDEA7C, 0x97BB63, 0x5E753E, 0x384625} };
    paletteDatabase["Fairly OddPalette"]         = { {0x7BB850, 0xCE5A99, 0x7B365B, 0x3D1B2D} };
    paletteDatabase["Garfield Vision"]           = { {0xF5EA8B, 0xE59436, 0x964220, 0x2D1309} };
    paletteDatabase["Glinda Pink"]               = { {0xE890AF, 0xB9738C, 0x744857, 0x452B34} };
    paletteDatabase["He-Man Armor"]              = { {0xE1E9EC, 0xEF7633, 0x7D98AD, 0xBC382A} };
    paletteDatabase["Hogwarts Goldius"]          = { {0xB6A571, 0x91845A, 0x5B5238, 0x363121} };
    paletteDatabase["Homer Simpson Palette"]     = { {0xFFFFFF, 0xFFD615, 0x6E99E5, 0x545C62} };
    paletteDatabase["Invincible Yellow and Blue"]= { {0xFEE566, 0x39C9EB, 0x22788D, 0x113C46} };
    paletteDatabase["Nick Orange"]               = { {0xFF6700, 0xCC5200, 0x7F3300, 0x4C1E00} };
    paletteDatabase["Kermit Green"]              = { {0xC1D62B, 0x8FC740, 0x557726, 0x2A3B13} };
    paletteDatabase["Ninja Turtle Green"]        = { {0x86BC25, 0x6B961D, 0x435E12, 0x28380B} };
    paletteDatabase["Optimus Prime Palette"]     = { {0xD3D3D3, 0xD92121, 0x0047AB, 0x001533} };
    paletteDatabase["Patrick Star Pink"]         = { {0xFF808B, 0xCC666F, 0x7F4045, 0x4C2629} };
    paletteDatabase["Peter Griffin Outfit"]      = { {0xFCFFFC, 0xF99B1E, 0x286531, 0x09090B} };
    paletteDatabase["Pink Panther Pizazz"]       = { {0xFDDDEC, 0xF49ABE, 0x925C72, 0x492E39} };
    paletteDatabase["Retro Bogeda"]              = { {0xFBFD1B, 0xFF6CFF, 0x6408FF, 0x000000} };
    paletteDatabase["Rocket Portable Power"]     = { {0xFEE998, 0xBDD539, 0x213F99, 0x09122D} };
    paletteDatabase["Rugrats Playtime Palette"]  = { {0xFFFFFF, 0xFFDE17, 0xED1C24, 0x662D91} };
    paletteDatabase["RWBY Vision"]               = { {0xEFC31C, 0x91BCE7, 0x585858, 0x7E1319} };
    paletteDatabase["Sailor Spinach Green"]      = { {0x7BB03C, 0x628C30, 0x3D581E, 0x243412} };
    paletteDatabase["Scooby-Doo Mystery Ver."]    = { {0xC6DE31, 0xF79321, 0x8F59A5, 0x2A1A31} };
    paletteDatabase["Smurfy Blue"]               = { {0x2CB9EF, 0x2394BF, 0x165C77, 0x0D3747} };
    paletteDatabase["SpongeBob Yellow"]          = { {0xF7E948, 0xC5BA39, 0x7B7424, 0x4A4515} };
    paletteDatabase["Squidward Sea Foam Green"]  = { {0xB9D7CD, 0x94ACA4, 0x5C6B66, 0x37403D} };
    paletteDatabase["Swampy Ogre Green"]         = { {0xC1D62E, 0x9AAB24, 0x606B17, 0x39400D} };
    paletteDatabase["Timmy Turner Pink"]         = { {0xBC486D, 0x963957, 0x5E2436, 0x381520} };
    paletteDatabase["Tom and Jerry Jamboree"]    = { {0x949CA1, 0xD18929, 0x7D5218, 0x3E290C} };
    paletteDatabase["Universal Studios Blue"]    = { {0x036CE2, 0x0256B4, 0x013671, 0x002043} };

    // Anime and Manga Pack
    paletteDatabase["All Might Hero Palette"]      = { {0xEFF0F0, 0xF3DB43, 0xD12021, 0x212F79} };
    paletteDatabase["animate vision"]              = { {0xFFFFFF, 0xF9BE00, 0x385EAA, 0x231815} };
    paletteDatabase["ANIMAX BLUE"]                 = { {0x3499E8, 0x297AB9, 0x1A4C74, 0x0F2D45} };
    paletteDatabase["Anime Digivice Ver."]         = { {0x5B7B63, 0x48624F, 0x2D3D31, 0x1B241D} };
    paletteDatabase["Anime Expo Red"]              = { {0xEE3B33, 0xBE2F28, 0x771D19, 0x47110F} };
    paletteDatabase["Anime Expo Ver."]             = { {0xE5EAEB, 0x9BA3A6, 0x656E72, 0x242A2D} };
    paletteDatabase["Berserk Blood"]               = { {0xBB1414, 0x951010, 0x5D0A0A, 0x380606} };
    paletteDatabase["Blue Stripes Ver."]           = { {0x8BD3E1, 0x999B9C, 0x5B5D5D, 0x2D2E2E} };
    paletteDatabase["Cardcaptor Pink"]             = { {0xF2F4F7, 0xEAC3D6, 0xE10E82, 0x430427} };
    paletteDatabase["Colorful Horizons"]           = { {0xF6CF72, 0x60BDC7, 0xD15252, 0x373939} };
    paletteDatabase["Deku Alpha Emerald"]          = { {0x39AD9E, 0x2D8A7E, 0x1C564F, 0x11332F} };
    paletteDatabase["Deku Epsilon Palette"]        = { {0xADA89A, 0x878B92, 0x38534E, 0x131315} };
    paletteDatabase["Deku Gamma Palette"]          = { {0xF0E8D6, 0xB6BEC8, 0x166668, 0x24262B} };
    paletteDatabase["Demon Slayer Gold"]           = { {0xBAAF56, 0x948C44, 0x5D572B, 0x373419} };
    paletteDatabase["Doraemon Tricolor"]           = { {0xFFE800, 0x00A8F4, 0xE60000, 0x450000} };
    paletteDatabase["Dragon Ball Orange"]          = { {0xF0831D, 0xC06817, 0x78410E, 0x482708} };
    paletteDatabase["Dynamight Hero Palette"]      = { {0xD1D0CC, 0xC84A31, 0x29463D, 0x161616} };
    paletteDatabase["Eden Academy Uniform"]        = { {0xF7F8F5, 0xDCBC76, 0xCC4C47, 0x483E39} };
    paletteDatabase["EVA-00"]                      = { {0xE8E8E8, 0xEB9323, 0x797986, 0x2A2B2D} };
    paletteDatabase["EVA-01"]                      = { {0x54CF54, 0xF99B22, 0x765898, 0x303345} };
    paletteDatabase["EVA-02"]                      = { {0xE9E9E9, 0xFDA42A, 0xB22C2C, 0x621313} };
    paletteDatabase["Forger Pretense Palette"]     = { {0x8EA99B, 0x697D73, 0x8D0000, 0x000000} };
    paletteDatabase["Frieren’s Mage"]              = { {0xFAFAFA, 0xD4BA7A, 0x7F6851, 0x4A4C5D} };
    paletteDatabase["Gachiakuta - Cleaners Uniform"] = { {0xD1CDB2, 0xBEB1AA, 0x786F6D, 0x292726} };
    paletteDatabase["Gear 5 Fever"]                = { {0xF7F7F7, 0xC5CEDF, 0xA662CD, 0x311D3D} };
    paletteDatabase["Goku End of Z Gi"]            = { {0xD5C5E2, 0xD68E53, 0x4B90A0, 0x17524E} };
    paletteDatabase["Goku Gi"]                     = { {0xF9F0E1, 0xE7612C, 0x173F72, 0x061222} };
    paletteDatabase["Goku GT Gi"]                  = { {0xDBE3E6, 0xF0AC18, 0x3D6EA5, 0x122131} };
    paletteDatabase["GOOD SMILE VISION"]           = { {0x9FA0A0, 0xEE7700, 0x8E4700, 0x472300} };
    paletteDatabase["Grand Ivory"]                 = { {0xD9D6BE, 0xADAB98, 0x6C6B5F, 0x414039} };
    paletteDatabase["Grand Zeno Coat"]             = { {0xFBFBFA, 0xFCE72D, 0xCE26A9, 0x3D0B32} };
    paletteDatabase["Great Hall Witch Suit"]        = { {0xF8F1DC, 0xE6D368, 0x65A6A5, 0x584D4A} };
    paletteDatabase["Hamtaro Havoc"]               = { {0xF6F2D4, 0xF4C2D8, 0xEF790F, 0x472404} };
    paletteDatabase["Hokage Orange"]               = { {0xEA8352, 0xBB6841, 0x754129, 0x462718} };
    paletteDatabase["holoblue"]                    = { {0xB0EDFA, 0x49C4F2, 0x3368D3, 0x063F5C} };
    paletteDatabase["Homura Dark Vision"]          = { {0xF9F9F9, 0xA39AA6, 0x6F5973, 0x2D272F} };
    paletteDatabase["KonoSuba Sherbet"]            = { {0xF08200, 0xE5006E, 0x890042, 0x440021} };
    paletteDatabase["Kuwabara Blue"]               = { {0x0088C5, 0x006C9D, 0x004462, 0x00283B} };
    paletteDatabase["Legendary Super Saiyan"]      = { {0xA6DA5B, 0x84AE48, 0x536D2D, 0x31411B} };
    paletteDatabase["LisAni Orange!"]              = { {0xEB5E01, 0xBC4B00, 0x752F00, 0x461C00} };
    paletteDatabase["Madoka Light Vision"]         = { {0xFFFEDE, 0xFFBAC5, 0xC44557, 0x3A141A} };
    paletteDatabase["NIJISANJI SPECTRUM"]          = { {0x4FC2F1, 0xEF7A00, 0x009C4D, 0x2D4B71} };
    paletteDatabase["Ojamajo Mix"]                 = { {0xF9DAEC, 0xFBAB4C, 0x406FC1, 0x132139} };
    paletteDatabase["Orange Namekian"]             = { {0xFFBA33, 0xCC9428, 0x7F5D19, 0x4C370F} };
    paletteDatabase["Perfect Majin Emperor"]       = { {0xFDC1BF, 0xA3B453, 0x8550A9, 0x271832} };
    paletteDatabase["Perfected Ultra Instinct"]    = { {0xC0C8D8, 0x99A0AC, 0x60646C, 0x393C40} };
    paletteDatabase["Precure Marble Raspberry"]    = { {0xD6225C, 0xAB1B49, 0x6B112E, 0x400A1B} };
    paletteDatabase["Pretty Guardian Gold"]        = { {0xB4AA82, 0x908868, 0x5A5541, 0x363327} };
    paletteDatabase["Rei’s Pink Overalls"]         = { {0xFFDADE, 0xFF59C0, 0x993573, 0x4C1A39} };
    paletteDatabase["ReZero Violet"]               = { {0x796BAE, 0x60558B, 0x3C3557, 0x242034} };
    paletteDatabase["Saiyan Beast Silver"]         = { {0x969BAF, 0x787C8C, 0x4B4D57, 0x2D2E34} };
    paletteDatabase["Section 9 Major Slate"]       = { {0x7292A7, 0x5B708B, 0x344559, 0x1D2D45} };
    paletteDatabase["Shenron Green"]               = { {0x5AC34A, 0x489C3B, 0x2D6125, 0x1B3A16} };
    paletteDatabase["Straw Hat Red"]               = { {0xF8523C, 0xC64130, 0x7C291E, 0x4A1812} };
    paletteDatabase["Super Saiyan 3"]              = { {0xF8C838, 0xC6A02C, 0x7C641C, 0x4A3C10} };
    paletteDatabase["Super Saiyan 4 - DAIMA"]      = { {0xAE1E54, 0x8B1843, 0x570F2A, 0x340919} };
    paletteDatabase["Super Saiyan Blue Evolved"]   = { {0x1B97D1, 0x1578A7, 0x0D4B68, 0x082D3E} };
    paletteDatabase["Super Saiyan Blue"]           = { {0x05BCCC, 0x0496A3, 0x025D66, 0x01383D} };
    paletteDatabase["Super Saiyan God"]            = { {0xD70362, 0xAC024E, 0x6B0131, 0x40001D} };
    paletteDatabase["Super Saiyan Rose"]           = { {0xF7AFB3, 0xC58C8F, 0x7B5759, 0x4A3435} };
    paletteDatabase["Super Saiyan"]                = { {0xFEFCC1, 0xCBC99A, 0x7F7E60, 0x4C4B39} };
    paletteDatabase["Survey Corps Uniform"]        = { {0xACABA9, 0xAC7C59, 0x593D34, 0x321D1A} };
    paletteDatabase["Sword Art Cyan"]              = { {0x59C3E2, 0x479CB4, 0x2C6171, 0x1A3A43} };
    paletteDatabase["Team Rocket Uniform"]         = { {0xEEEFEB, 0xE94E60, 0x755E88, 0x474F4D} };
    paletteDatabase["Tri Digivice Ver."]           = { {0x848F79, 0x697260, 0x42473C, 0x272A24} };
    paletteDatabase["U.A. High School Uniform"]    = { {0xEDEDED, 0xA4AAAF, 0xA02929, 0x0C4856} };
    paletteDatabase["Ultra Ego"]                   = { {0x962078, 0x781960, 0x4B103C, 0x2D0924} };
    paletteDatabase["Ultra Instinct Sign"]         = { {0x5A686F, 0x485358, 0x2D3437, 0x1B1F21} };
    paletteDatabase["Urameshi Green"]              = { {0x4DAE88, 0x3D8B6C, 0x265744, 0x173428} };
    paletteDatabase["UTA VISION"]                  = { {0xF4F4F4, 0xF1A7B5, 0xE24465, 0x262C48} };
    paletteDatabase["Vegeta Armor"]                = { {0xF0F0F0, 0xE7C96E, 0x1554A9, 0x061932} };
    paletteDatabase["Yugi Millennium Mayhem"]      = { {0xE8E8E8, 0xD2B452, 0x343C96, 0x3C3C43} };

    // Bandai Namco Pack
    paletteDatabase["1st Vision Pastel"]         = { {0xEA7CB1, 0x7FAF5A, 0x385EAD, 0x101C33} };
    paletteDatabase["765 Production Ver."]       = { {0xBBC4E4, 0x959CB6, 0x5D6272, 0x383A44} };
    paletteDatabase["765PRO Pink"]               = { {0xF34F6D, 0xC23F57, 0x792736, 0x481720} };
    paletteDatabase["765PRO TRICOLOR"]           = { {0xB4E04B, 0xE22B30, 0x2743D2, 0x0B143F} };
    paletteDatabase["Aqours Blue"]               = { {0x00A0E9, 0x0080BA, 0x005074, 0x003045} };
    paletteDatabase["A-RISE BLUE"]               = { {0x30559C, 0x26447C, 0x182A4E, 0x0E192E} };
    paletteDatabase["Bandai Namco Tricolor"]     = { {0xF6B700, 0xDF4F61, 0x0069B1, 0x001F35} };
    paletteDatabase["CINDERELLA Blue"]           = { {0x2681C8, 0x1E67A0, 0x134064, 0x0B263C} };
    paletteDatabase["Gakuen Orange"]             = { {0xFF8B00, 0xCC6F00, 0x7F4500, 0x4C2900} };
    paletteDatabase["GyuuuuuuX Mode"]            = { {0xD7EFF4, 0xF49127, 0x4D7FAD, 0x475059} };
    paletteDatabase["Hasunosora Red"]            = { {0xBE1400, 0x981000, 0x5F0A00, 0x390600} };
    paletteDatabase["IDOL WORLD TRICOLOR!!!"]    = { {0xFFC30B, 0xF34F6D, 0x2681C8, 0x0B263C} };
    paletteDatabase["Ikizu Live Orange"]         = { {0xED6C00, 0xBD5600, 0x763600, 0x472000} };
    paletteDatabase["Liella Purple!"]            = { {0xA5469B, 0x84387C, 0x52234D, 0x31152E} };
    paletteDatabase["Love Live! Strawberry!!"]   = { {0xFFFFFF, 0x72DC5A, 0xFF5B61, 0x7C4D3D} };
    paletteDatabase["MILLION LIVE GOLD!"]        = { {0xCDB261, 0xA48E4D, 0x665930, 0x3D351D} };
    paletteDatabase["MILLION Yellow!"]           = { {0xFFC30B, 0xCC9C08, 0x7F6105, 0x4C3A03} };
    paletteDatabase["Moonlight Vision"]          = { {0xF8D868, 0x3890E8, 0x305078, 0x101010} };
    paletteDatabase["Muse Pink"]                 = { {0xE4007F, 0xB60065, 0x72003F, 0x440026} };
    paletteDatabase["Namco Idol Pink"]           = { {0xFF74B8, 0xCC5C93, 0x7F3A5C, 0x4C2237} };
    paletteDatabase["Nijigasaki Orange"]         = { {0xF39800, 0xC27900, 0x794C00, 0x482D00} };
    paletteDatabase["Pac-Man Vision"]            = { {0xFFFF00, 0xFFB897, 0x3732FF, 0x000000} };
    paletteDatabase["Pac-Man Yellow"]          = { {0xFFE300, 0xCCB500, 0x7F7100, 0x4C4400} };
    paletteDatabase["PAC-PALETTE"]               = { {0xFFD800, 0xFF8C00, 0xDC0000, 0x420000} };
    paletteDatabase["RADIANT SMILE RAMP"]        = { {0xFFF89B, 0x01B3C4, 0xE6016B, 0x1B1C81} };
    paletteDatabase["RX-78-2 Gundam Mode"]       = { {0xDBDCD5, 0xDBAD40, 0xA73736, 0x333F3F} };
    paletteDatabase["Ryuuguu Sunset"]            = { {0xFFE43F, 0xFD99E1, 0x9238BE, 0x2B1039} };
    paletteDatabase["Saint Snow Red"]            = { {0xBF3936, 0x982D2B, 0x5F1C1B, 0x391110} };
    paletteDatabase["School Idol Blue"]          = { {0xF9F9F8, 0x87ADF5, 0x3960D7, 0x283066} };
    paletteDatabase["School Idol Mix"]           = { {0xF39800, 0x00A0E9, 0xA5469B, 0x31152E} };
    paletteDatabase["SHINY Sky Blue"]            = { {0x8DBBFF, 0x7095CC, 0x465D7F, 0x2A384C} };
    paletteDatabase["SideM Green"]               = { {0x0FBE94, 0x0C9876, 0x075F4A, 0x04392C} };
    paletteDatabase["Sunny Passion Paradise"]    = { {0xF0BA40, 0xE06846, 0x1E6CAE, 0x092034} };
    paletteDatabase["Sylvarant Rose Pink"]       = { {0xE88486, 0xB9696B, 0x744243, 0x452728} };
    paletteDatabase["Tarnished Gold"]            = { {0xC19D53, 0x9A7D42, 0x604E29, 0x392F18} };
    paletteDatabase["Taiko no Tatsujin Vision"]  = { {0xF8F0E0, 0x68C0C0, 0xF84828, 0x4A150C} };
    paletteDatabase["Vulnerable Blue"]           = { {0x3732FF, 0x7F5C4B, 0xCC9378, 0xFFB897} };
    paletteDatabase["Wind Ring Emerald"]         = { {0x28B585, 0x20906A, 0x145A42, 0x0C3627} };

    // Company Pack
    paletteDatabase["ALDI Savings Style"]        = { {0xFFC20E, 0xF47D20, 0xE11B22, 0x02205F} };
    paletteDatabase["Amazon Vision"]             = { {0xFFFFFF, 0xFF9900, 0x008296, 0x252F3E} };
    paletteDatabase["Android Green"]             = { {0x3DDC84, 0x30B069, 0x1E6E42, 0x124227} };
    paletteDatabase["Apple Silver"]              = { {0xA2AAAD, 0x81888A, 0x515556, 0x303333} };
    paletteDatabase["Duracell Copper"]           = { {0xC8895D, 0xA06D4A, 0x64442E, 0x3C291B} };
    paletteDatabase["Google Blue"]               = { {0x4285F4, 0x346AC3, 0x21427A, 0x132749} };
    paletteDatabase["Google Green"]              = { {0x34A853, 0x298642, 0x1A5429, 0x0F3218} };
    paletteDatabase["Google Red"]                = { {0xEA4335, 0xBB352A, 0x75211A, 0x46140F} };
    paletteDatabase["Google Yellow"]             = { {0xFBBC05, 0xC89604, 0x7D5E02, 0x4B3801} };
    paletteDatabase["Spotify Green"]             = { {0x1ED760, 0x18AC4C, 0x0F6B30, 0x09401C} };
    paletteDatabase["Walmart Mania"]             = { {0xFFFFFF, 0xFFC220, 0x0071CE, 0x041F41} };

    // Food and Drink Pack
    paletteDatabase["7-Eleven Color Combo"]      = { {0xFF6C00, 0xEB0F2A, 0x147350, 0x062218} };
    paletteDatabase["Baja Blast Beach"]          = { {0xCFE62E, 0x93D9C1, 0x588273, 0x2C4139} };
    paletteDatabase["Baja Blast Storm"]          = { {0x68C2A4, 0x539B83, 0x346152, 0x1F3A31} };
    paletteDatabase["Baskin-Robbins Sundae"]     = { {0xF05097, 0xC04078, 0x78284B, 0x402021} };
    paletteDatabase["Burger King Color Combo"]   = { {0xF5EBDC, 0xFF8732, 0xD62300, 0x502314} };
    paletteDatabase["Cheeto Orange"]             = { {0xE57600, 0xB75E00, 0x723B00, 0x442300} };
    paletteDatabase["Circle K Color Combo"]      = { {0xF99B2A, 0xEC2E24, 0x8D1B15, 0x460D0A} };
    paletteDatabase["Coca-Cola Vision"]          = { {0xFFFFFF, 0xD7D7D7, 0xF40009, 0x000000} };
    paletteDatabase["Dasani Aquatic Blue"]       = { {0x00CAD4, 0x00A1A9, 0x00656A, 0x003C3F} };
    paletteDatabase["Dew Green"]                 = { {0x4CB448, 0x3C9039, 0x265A24, 0x163615} };
    paletteDatabase["Domino's Pizza Vision"]     = { {0xFFFFFF, 0xE31837, 0x006491, 0x000000} };
    paletteDatabase["Dr Pepper Red"]             = { {0x8A2231, 0x6E1B27, 0x451118, 0x290A0E} };
    paletteDatabase["Dunkin' Vision"]            = { {0xFF6E0C, 0xF20C90, 0x910756, 0x48032B} };
    paletteDatabase["Fanta Fever"]               = { {0xFF9600, 0x1FC131, 0x222897, 0x0A0C2D} };
    paletteDatabase["Fuji Water Ocean"]          = { {0xA3C8D5, 0x00C1D5, 0x003DA5, 0x021624} };
    paletteDatabase["Kentucky Fried Red"]        = { {0xAB182F, 0x881325, 0x550C17, 0x33070E} };
    paletteDatabase["Krispy Kreme Vision"]       = { {0xFFFFFF, 0xCF152D, 0x166938, 0x000000} };
    paletteDatabase["Lemon-Lime Green"]          = { {0xF1C545, 0x51A631, 0x30631D, 0x18310E} };
    paletteDatabase["McDonald's Happy Palette"]  = { {0xFFFFFF, 0xFFB71B, 0xDC0B1C, 0x420308} };
    paletteDatabase["Mountain Dew Ver."]         = { {0xFFFFFF, 0xF4E62F, 0xCD203D, 0x0B4923} };
    paletteDatabase["Pepsi Vision"]              = { {0xFFFFFF, 0xFF1400, 0x1414C8, 0x000000} };
    paletteDatabase["Pizza Hut Red"]             = { {0xE3383E, 0xB52C31, 0x711C1F, 0x441012} };
    paletteDatabase["POCARI SWEAT BLUE"]         = { {0x015DB2, 0x004A8E, 0x002E59, 0x001B35} };
    paletteDatabase["Root Beer Bonanza"]        = { {0xFFFFFF, 0xF26C31, 0x91401D, 0x4F2C1D} };
    paletteDatabase["Sprite Green"]              = { {0x009B4E, 0x007C3E, 0x004D27, 0x002E17} };
    paletteDatabase["Tropical Tampico"]          = { {0xFFFFFF, 0xFFF100, 0xEB008B, 0x10069F} };

    // Gaming Pack
    paletteDatabase["AVGN Raging Volcano"]       = { {0xF8B800, 0xF83800, 0xA81000, 0x1C0000} };
    paletteDatabase["Blue Bomber Vision"]        = { {0xE2CDA7, 0x639AFC, 0x0D4DC4, 0x000000} };
    paletteDatabase["Bobblun Blue"]              = { {0x1FD1FD, 0x18A7CA, 0x0F687E, 0x093E4B} };
    paletteDatabase["Bubblun Green"]             = { {0x6ADC31, 0x54B027, 0x356E18, 0x1F420E} };
    paletteDatabase["Chaos Emerald Green"]       = { {0xA0E000, 0x80C800, 0x409800, 0x208000} };
    paletteDatabase["Classic Blurple"]           = { {0x7289DA, 0x5B6DAE, 0x38446D, 0x222941} };
    paletteDatabase["DMG Pea Green"]             = { {0xD7E894, 0xAEC440, 0x527F39, 0x204631} };
    paletteDatabase["Ebott Prologue"]            = { {0xC08226, 0x854A1D, 0x4A290B, 0x2C1708} };
    paletteDatabase["Game Grump Orange"]         = { {0xE9762F, 0xBA5E25, 0x743B17, 0x45230E} };
    paletteDatabase["Giga Kiwi DMG"]             = { {0xD0E040, 0xA0A830, 0x607028, 0x384828} };
    paletteDatabase["Investigation Yellow"]      = { {0xFFF919, 0xCCC714, 0x7F7C0C, 0x4C4A07} };
    paletteDatabase["Phantom Red"]               = { {0xFD2639, 0xCA1E2D, 0x7E131C, 0x4B0B11} };
    paletteDatabase["Puyo Puyo Green"]           = { {0x48E236, 0x39B42B, 0x24771B, 0x154310} };
    paletteDatabase["Rock Duck Dye"]             = { {0xFFFFDE, 0xB8DE97, 0xFF0000, 0x006897} };
    paletteDatabase["S.E.E.S. Blue"]             = { {0x19D1FF, 0x14A7CC, 0x0C687F, 0x073E4C} };
    paletteDatabase["Scarlett Green"]            = { {0x9BF00B, 0x7CC008, 0x4D7805, 0x2E4803} };
    paletteDatabase["SEGA Tokyo Blue"]           = { {0x0082D4, 0x0068A9, 0x00416A, 0x00273F} };
    paletteDatabase["Slime Blue"]                = { {0x2F8CCC, 0x2570A3, 0x174666, 0x0E2A3D} };
    paletteDatabase["Sonic Mega Blue"]           = { {0x4084D9, 0x3369AD, 0x20426C, 0x132741} };
    paletteDatabase["Steam Gray"]                = { {0xC5C3C0, 0x9D9C99, 0x626160, 0x3B3A39} };
    paletteDatabase["Teyvat Brown"]              = { {0xB89469, 0x937654, 0x5C4A34, 0x372C1F} };
    paletteDatabase["Tropical Cyber Space"]      = { {0x63FDFB, 0xEF58F7, 0x4344C1, 0x141439} };
    paletteDatabase["Umamusume - Pretty Palette"]= { {0xB5D913, 0xFF6ECB, 0x254EF8, 0x0B174A} };
    paletteDatabase["Xbox Green"]                = { {0x92C83E, 0x74A031, 0x49641F, 0x2B3C12} };

    // Holiday Pack
    paletteDatabase["Christmas Gold"]            = { {0xC0A94B, 0x99873C, 0x605425, 0x393216} };
    paletteDatabase["Christmas Silver"]          = { {0x95A8B2, 0x77868E, 0x4A5459, 0x2C3235} };
    paletteDatabase["Christmas Ver."]            = { {0xCBB96A, 0x20A465, 0xA03232, 0x300F0F} };
    paletteDatabase["Classy Christmas"]          = { {0xE8E7DF, 0x8BAB95, 0x9E5C5E, 0x534D57} };
    paletteDatabase["Clover Green"]              = { {0x39B54A, 0x2D903B, 0x1C5A25, 0x113616} };
    paletteDatabase["Creepy Purple"]             = { {0x9E7CD2, 0x7E63A8, 0x4F3E69, 0x2F253F} };
    paletteDatabase["Cupid's Love Palette"]      = { {0xE4CDD3, 0xE48397, 0xB51A3A, 0x5E081E} };
    paletteDatabase["Festive Christmas Stocking"]= { {0xECE8D2, 0xD7B74B, 0xC53F23, 0x48653C} };
    paletteDatabase["Festive Christmas"]         = { {0xBB9B60, 0xCC1902, 0x224B21, 0x0A1609} };
    paletteDatabase["Glacial Winter Blue"]       = { {0xAADAEE, 0x88AEBE, 0x556D77, 0x334147} };
    paletteDatabase["Grinchy Green"]             = { {0xB7BE1C, 0x929816, 0x5B5F0E, 0x363908} };
    paletteDatabase["Halloween Ver."]            = { {0xFFCC00, 0xF68C00, 0x9540A5, 0x2C1331} };
    paletteDatabase["Haunted Halloween"]         = { {0xCAFF37, 0xFFA52E, 0x9E1FFF, 0x2F094C} };
    paletteDatabase["Independence Boy"]          = { {0xFFFFFF, 0xB31942, 0x0A3161, 0x000000} };
    paletteDatabase["Irish Green"]               = { {0x45BE76, 0x37985E, 0x225F3B, 0x143923} };
    paletteDatabase["NES Christmas"]             = { {0xB7E5EB, 0x5ACD4E, 0x923404, 0x000000} };
    paletteDatabase["NES Halloween"]             = { {0xE2CDA7, 0xCC9E22, 0x9014AD, 0x000000} };
    paletteDatabase["NES Independence Day"]      = { {0xFCFCFC, 0xE38658, 0x4B24DE, 0x000000} };
    paletteDatabase["NES St. Patrick’s Day"]     = { {0xC8E39E, 0x72C100, 0x138008, 0x000000} };
    paletteDatabase["NES Valentine's Day"]       = { {0xFAC3E7, 0xE771AB, 0x923404, 0x000000} };
    paletteDatabase["NES Thanksgiving"]          = { {0xDADB9C, 0xA8B100, 0x735005, 0x000000} };
    paletteDatabase["Nightly Christmas"]         = { {0xB79B05, 0x597D3D, 0x9F0201, 0x2F0000} };
    paletteDatabase["Thanksgiving Feast"]        = { {0xFAB12C, 0xED732E, 0x9D221E, 0x382615} };
    paletteDatabase["Winter Christmas"]          = { {0xDDDDDD, 0x65B08F, 0xAE3B40, 0x341113} };

    // Japanese Company Pack
    paletteDatabase["ALSOK VISION"]              = { {0xFFFFFF, 0xFFF000, 0x1C4FA1, 0x050F20} };
    paletteDatabase["ANA Flight Blue"]           = { {0x00B3F0, 0x3B8BC0, 0x223F9A, 0x00146E} };
    paletteDatabase["FamilyMart Vision"]         = { {0x008CD6, 0x00A040, 0x006026, 0x003013} };
    paletteDatabase["LAWSON BLUE"]               = { {0x0068B7, 0x005392, 0x00345B, 0x001F36} };
    paletteDatabase["NHK Silver Gray"]           = { {0x808080, 0x666666, 0x404040, 0x262626} };
    paletteDatabase["SAITAMA SUPER BLUE"]        = { {0x277ABC, 0x1F6196, 0x133D5E, 0x0B2438} };
    paletteDatabase["SAITAMA SUPER GREEN"]       = { {0x16AE85, 0x118B6A, 0x0B5742, 0x063427} };
    paletteDatabase["Sanrio Pink"]               = { {0xF9C2D0, 0xF485A1, 0xE74B5A, 0x83534D} };
    paletteDatabase["SEIKO Timely Vision"]       = { {0xFFBF00, 0x4393E6, 0x0050A5, 0x202121} };
    paletteDatabase["SHIBUYA109 PASTEL"]         = { {0xF2D53F, 0xFD87B2, 0x3DACB8, 0x5503A6} };
    paletteDatabase["TOKYO SKYTREE CLOUDY BLUE"] = { {0x82B5C7, 0x68909F, 0x415A63, 0x27363B} };

    // J-Pop Pack
    paletteDatabase["Ado Blue Rose"]             = { {0x0C648F, 0x095072, 0x073C55, 0x031E2A} };
    paletteDatabase["AKB48 Pink"]                = { {0xF676A6, 0xC45E84, 0x7B3B53, 0x492331} };
    paletteDatabase["ATARASHI GAKKO PARETTO"]    = { {0xF4A7EB, 0xC375BC, 0x7A5375, 0x030A5B} };
    paletteDatabase["BABYMETAL KITSUNE RED"]     = { {0x95000C, 0x770009, 0x4A0006, 0x2C0003} };
    paletteDatabase["Fujii Kaze Kream"]          = { {0xE4FF9C, 0xB6CC7C, 0x727F4E, 0x444C2E} };
    paletteDatabase["Hinatazaka46 Blue"]         = { {0x5BBEE5, 0x4898B7, 0x2D5F72, 0x1B3944} };
    paletteDatabase["J-Pop Idol Sherbet"]        = { {0xF19DB5, 0x5BBEE5, 0x812990, 0x260C2B} };
    paletteDatabase["KAITO BLUE"]                = { {0x3366CC, 0x2851A3, 0x193366, 0x0F1E3D} };
    paletteDatabase["Luka Pink"]                 = { {0xFFBBCC, 0xCC95A3, 0x7F5D66, 0x4C383D} };
    paletteDatabase["MEIKO RED"]                 = { {0xDD4444, 0xB03636, 0x6E2222, 0x421414} };
    paletteDatabase["Miku Blue"]                 = { {0x33CCBB, 0x28A395, 0x19665D, 0x0F3D38} };
    paletteDatabase["Momoiro Clover Z Palette"]  = { {0xFFF03D, 0xEB79AA, 0xE4261A, 0x6D2F9E} };
    paletteDatabase["NiziU PrePlay Palette"]     = { {0xFFF200, 0x00B8B0, 0xEF3F35, 0x47120F} };
    paletteDatabase["Nogizaka46 Purple"]         = { {0x812990, 0x672073, 0x401448, 0x260C2B} };
    paletteDatabase["Non Sweet Diamond"]         = { {0xEFE8BB, 0xFFB875, 0x8968A9, 0x653A92} };
    paletteDatabase["ONE OK ROCK RED"]           = { {0xB93429, 0x942920, 0x5C1A14, 0x370F0C} };
    paletteDatabase["Rin and Len Yellow"]        = { {0xFFEE11, 0xFFCC11, 0x997A0A, 0x4C3D05} };
    paletteDatabase["YOASOBI AMARANTH"]          = { {0xF2285A, 0xC12048, 0x79142D, 0x480C1B} };

    // K-Pop Pack
    paletteDatabase["BANGTAN ARMY PURPLE"]       = { {0x8048D8, 0x6639AC, 0x40246C, 0x261540} };
    paletteDatabase["BLACKPINK BLINK PINK"]      = { {0xF4A7BA, 0xC38594, 0x7A535D, 0x493237} };
    paletteDatabase["EXO ERI COSMIC LATTE"]      = { {0xFFF8E7, 0xCCC6B8, 0x7F7C73, 0x4C4A45} };
    paletteDatabase["HUNTRIX HEAVEN"]            = { {0x85C6AE, 0xDC7BBE, 0x8243AA, 0x271433} };
    paletteDatabase["LE SSERAFIM FEARLESS BLUE"] = { {0x81A5F9, 0x6784C7, 0x40527C, 0x26314A} };
    paletteDatabase["NCT NTCZEN YELLOW"]         = { {0xE2E766, 0xB4B851, 0x717333, 0x43451E} };
    paletteDatabase["Saja Boys Pride"]           = { {0xEB4491, 0xBC3674, 0x5B58A6, 0x000000} };
    paletteDatabase["SEVENTEEN COOL CARAT"]      = { {0xF7CAC9, 0x92A8D1, 0x57647D, 0x2B323E} };
    paletteDatabase["SHINee SHAWOL GREEN"]       = { {0x73DBD0, 0x5CAFA6, 0x396D68, 0x22413E} };
    paletteDatabase["SNSD SO-WON PINK"]          = { {0xF24F7C, 0xC13F63, 0x79273E, 0x481725} };
    paletteDatabase["STRAY KIDS STAY PINK"]      = { {0xFF4499, 0xCC367A, 0x7F224C, 0x4C142D} };
    paletteDatabase["TROPICAL TWICE APRICOT"]    = { {0xFCC89B, 0xFF5FA2, 0x993961, 0x4C1C30} };

    // Legacy Palette Pack
    paletteDatabase["3DS Virtual Console Green"] = { {0xBDFF21, 0x9CEF29, 0x5A8C42, 0x4A4A4A} };
    paletteDatabase["3DS Virtual Console Ver."]  = { {0xCECEAD, 0xA5A58C, 0x6B6B52, 0x292918} };
    paletteDatabase["Bill's PC Screen"]          = { {0xF87800, 0xB86000, 0x783800, 0x000000} };
    paletteDatabase["Digivice Ver."]             = { {0x8C8C73, 0x70705C, 0x464639, 0x2A2A22} };
    paletteDatabase["DMG Ver."]                  = { {0x7F860F, 0x577C44, 0x365D48, 0x2A453B} };
    paletteDatabase["Gamate Ver."]               = { {0x6BA64A, 0x437A63, 0x255955, 0x12424C} };
    paletteDatabase["Game and Watch LCD"]        = { {0xC6CBAD, 0x9EA28A, 0x636556, 0x3B3C33} };
    paletteDatabase["Gamebuino Classic Ver."]    = { {0x81A17E, 0x678064, 0x40503F, 0x263025} };
    paletteDatabase["GameKing Ver."]             = { {0x8CCE94, 0x6B9C63, 0x405D3B, 0x184421} };
    paletteDatabase["Hartung Game Master Ver."]  = { {0x829FA6, 0x687F84, 0x414F53, 0x2D2D2B} };
    paletteDatabase["Light Ver."]                = { {0x00B581, 0x009A71, 0x00694A, 0x004F3B} };
    paletteDatabase["Link's Awakening DX Ver."]  = { {0xF8F8B0, 0x78C078, 0x688840, 0x583820} };
    paletteDatabase["MB Microvision Ver."]       = { {0xA0A0A0, 0x808080, 0x505050, 0x303030} };
    paletteDatabase["Mega Man V Ver."]           = { {0xD0D0D0, 0x70A0E0, 0x406890, 0x082030} };
    paletteDatabase["Neo Geo Pocket Ver."]       = { {0xF0F0F0, 0xB0B0B0, 0x707070, 0x101010} };
    paletteDatabase["Nokia 3310 Ver."]           = { {0x73A684, 0x5C8469, 0x395342, 0x223127} };
    paletteDatabase["Pocket Tales Ver."]         = { {0xD0D860, 0x88A000, 0x385000, 0x000000} };
    paletteDatabase["Pocket Ver."]               = { {0xC4CFA1, 0x8B956D, 0x4D533C, 0x1F1F1F} };
    paletteDatabase["PocketStation Ver."]        = { {0x969687, 0x78786C, 0x4B4B43, 0x2D2D28} };
    paletteDatabase["Pokemon mini Ver."]         = { {0xA9BDA9, 0x677A67, 0x485548, 0x243724} };
    paletteDatabase["Pokemon Pinball Ver."]      = { {0xE8F8B8, 0xA0B050, 0x786030, 0x181820} };
    paletteDatabase["Pokemon Ver."]              = { {0xF8E8F8, 0xF0B088, 0x807098, 0x181010} };
    paletteDatabase["Poketch Blue"]              = { {0x8888F8, 0x4050B8, 0x383868, 0x101820} };
    paletteDatabase["Poketch Green"]             = { {0x70B070, 0x508050, 0x385030, 0x102818} };
    paletteDatabase["Poketch Orange"]            = { {0xC09068, 0x886038, 0x504028, 0x282010} };
    paletteDatabase["Poketch Purple"]            = { {0xA070B0, 0x785080, 0x483050, 0x201020} };
    paletteDatabase["Poketch Red"]               = { {0xD87070, 0xA84848, 0x602020, 0x201010} };
    paletteDatabase["Poketch Turquoise"]         = { {0x58B8C0, 0x208088, 0x105860, 0x201808} };
    paletteDatabase["Poketch Yellow"]            = { {0xB8B070, 0x808040, 0x485030, 0x202010} };
    paletteDatabase["Poketch White"]             = { {0xA0A0A0, 0x787878, 0x505050, 0x242424} };
    paletteDatabase["Rocky-Valley Holiday"]      = { {0xC0F0F8, 0xD89078, 0x805850, 0x204008} };
    paletteDatabase["Tamagotchi Ver."]           = { {0xF1F0F9, 0xC0C0C7, 0x78787C, 0x3C3838} };
    paletteDatabase["TI-83 Ver."]                = { {0x9CAA8C, 0x7C8870, 0x4E5546, 0x2E332A} };
    paletteDatabase["Tiger Game.com Ver."]       = { {0xDFFF8F, 0x6F8F4F, 0x0F4F2F, 0x000000} };
    paletteDatabase["Timing Hero Ver."]          = { {0xCCCC99, 0x8C994C, 0x4C6718, 0x202E00} };
    paletteDatabase["Travel Wood"]               = { {0xF8D8B0, 0xA08058, 0x705030, 0x482810} };
    paletteDatabase["Virtual Boy Ver."]          = { {0x000000, 0x550000, 0xAA0000, 0xFF0000} };
    paletteDatabase["VMU Ver."]                  = { {0x88CCA8, 0x6CA386, 0x446654, 0x081480} };
    paletteDatabase["Watara Supervision Ver."]   = { {0x7CC67C, 0x54A68C, 0x2C6264, 0x0C322C} };
    paletteDatabase["Windows 2000 Blue"]         = { {0x3A6EA5, 0x2E5884, 0x1D3752, 0x112131} };
    paletteDatabase["Windows Classic Teal"]      = { {0x008080, 0x006666, 0x004040, 0x001919} };
    paletteDatabase["WonderSwan Ver."]           = { {0xFEFEFE, 0xC0C0C0, 0x686868, 0x2C2C2C} };

    // Misc. Palette Pack
    paletteDatabase["Camouflage Ver."]           = { {0xBCAB90, 0xAC7E54, 0x79533D, 0x373538} };
    paletteDatabase["Cherry Blossom Pink"]       = { {0xF07EB0, 0xC0648C, 0x783F58, 0x482534} };
    paletteDatabase["Emerald Green"]             = { {0x50C878, 0x40A060, 0x28643C, 0x183C24} };
    paletteDatabase["Fool's Gold and Silver"]    = { {0xC5C66D, 0x97A1B0, 0x5A6069, 0x2D3034} };
    paletteDatabase["Frutiger Aero Aquarium"]    = { {0x66BECF, 0xF4801A, 0x1E6CDC, 0x092042} };
    paletteDatabase["Frutiger Aero Bliss"]       = { {0xD9E3F0, 0x6BCB3C, 0x0079BF, 0x002439} };
    paletteDatabase["Glitchy Blue"]              = { {0x337EFB, 0x2864C8, 0x193F7D, 0x0F254B} };
    paletteDatabase["Gold, Silver, and Bronze"]  = { {0xBEB049, 0x86949A, 0x996843, 0x2D1F14} };
    paletteDatabase["Golden Trophy"]             = { {0xE8D018, 0xB9A613, 0x74680C, 0x453E07} };
    paletteDatabase["Greenscale Ver."]           = { {0x9CBE0C, 0x6E870A, 0x2C6234, 0x0C360C} };
    paletteDatabase["Leprechaun Green"]          = { {0x378861, 0x2C6C4D, 0x1B4430, 0x10281D} };
    paletteDatabase["NES Frutiger Aero"]         = { {0xAAAAAA, 0x72C100, 0x0D4DC4, 0x000000} };
    paletteDatabase["Nightvision Green"]         = { {0x1E390E, 0x335F17, 0x519825, 0x66BF2F} };
    paletteDatabase["Rising Sun Red"]            = { {0xBC002D, 0x960024, 0x5D0016, 0x38000D} };
    paletteDatabase["Treasure Gold"]             = { {0xCBB524, 0xA2901C, 0x655A12, 0x3C360A} };
    paletteDatabase["U.S. Woodland"]             = { {0x83795D, 0x4C5A41, 0x4E3B2D, 0x1D1C1F} };
    paletteDatabase["Wild West Vision"]          = { {0xD9D7C7, 0xC3976A, 0x924A36, 0x3A160E} };
    paletteDatabase["Y2K Cyber Canvas"]          = { {0x7FFF00, 0xFF1493, 0x8A2BE2, 0x290C43} };

    // Nintendo Pack
    paletteDatabase["Advanced Indigo"]           = { {0x796ABA, 0x605494, 0x3C355D, 0x241F37} };
    paletteDatabase["Aegis Cherry"]              = { {0xDD3B64, 0xB02F50, 0x6E1D32, 0x42111E} };
    paletteDatabase["Ancient Hisuian Brown"]     = { {0xB39F90, 0x8F7F73, 0x594F48, 0x352F2B} };
    paletteDatabase["Animal Crossing Green"]     = { {0x009B7E, 0x007C64, 0x004D3F, 0x002E25} };
    paletteDatabase["Brilliant Diamond Blue"]    = { {0x7FBBE1, 0x6595B4, 0x3F5D70, 0x263843} };
    paletteDatabase["Champion's Tunic"]          = { {0xE2DCB1, 0x009EDD, 0x875B40, 0x281B13} };
    paletteDatabase["Chozo Blue"]                = { {0x4EB3E1, 0x3E8FB4, 0x275970, 0x173543} };
    paletteDatabase["COLLECTION of SaGa Ver."]   = { {0xB2C0A8, 0x769A67, 0x345D51, 0x041820} };
    paletteDatabase["DK Arcade Blue"]            = { {0x47A2DE, 0x3881B1, 0x23516F, 0x153042} };
    paletteDatabase["DK Barrel Brown"]           = { {0xC3742F, 0x9C5C25, 0x613A17, 0x3A220E} };
    paletteDatabase["DMG-099"]                   = { {0x84B510, 0x6BAD19, 0x3F642F, 0x313231} };
    paletteDatabase["DMG-GOLD"]                  = { {0xA1B560, 0x80904C, 0x505A30, 0x30361C} };
    paletteDatabase["DMG-SWITCH"]                = { {0x8CAD28, 0x6C9421, 0x426B29, 0x214231} };
    paletteDatabase["Dream Land GB Ver."]        = { {0xF6FF70, 0xB9D03A, 0x788B1D, 0x48530E} };
    paletteDatabase["Eevee Brown"]               = { {0xC88D32, 0xA07028, 0x644619, 0x3C2A0F} };
    paletteDatabase["Famicom Disk Yellow"]       = { {0xF3C200, 0xC29B00, 0x796100, 0x483A00} };
    paletteDatabase["Famicom Frenzy"]            = { {0xEFECDA, 0xD9BE72, 0xA32135, 0x231916} };
    paletteDatabase["Frog Coin Green"]           = { {0xFFF7DE, 0x00EF00, 0x398400, 0x003900} };
    paletteDatabase["Fury Blue"]                 = { {0x2B5F98, 0x224C79, 0x152F4C, 0x0C1C2D} };
    paletteDatabase["GameCube Glimmer"]          = { {0xB6BED3, 0x11A396, 0xCF4151, 0x3E1318} };
    paletteDatabase["GBC Berry"]                 = { {0xB80A41, 0x930834, 0x5C0520, 0x370313} };
    paletteDatabase["GBC Dandelion"]             = { {0xDAAC06, 0xAE8904, 0x6D5603, 0x413301} };
    paletteDatabase["GBC Grape"]                 = { {0x4E4BA8, 0x3E3C86, 0x272554, 0x171632} };
    paletteDatabase["GBC Kiwi"]                  = { {0x6EB122, 0x588D1B, 0x375811, 0x21350A} };
    paletteDatabase["GBC Teal"]                  = { {0x00938A, 0x00756E, 0x004945, 0x002C29} };
    paletteDatabase["Golden Wild"]               = { {0xB99F65, 0x947F50, 0x5C4F32, 0x372F1E} };
    paletteDatabase["Goomba Brown"]              = { {0xAA593B, 0x88472F, 0x552C1D, 0x331A11} };
    paletteDatabase["Green Awakening"]           = { {0xF1FFDD, 0x98DB75, 0x367058, 0x000B16} };
    paletteDatabase["Green Banana"]              = { {0x63DF08, 0x4A9E00, 0x396939, 0x214900} };
    paletteDatabase["Inkling Tricolor"]          = { {0xEAFF3D, 0xFF505E, 0x603BFF, 0x1C114C} };
    paletteDatabase["Joy-Con 2 Light Blue"]      = { {0x67CEF5, 0x52A4C4, 0x33677A, 0x1E3D49} };
    paletteDatabase["Joy-Con 2 Light Red"]       = { {0xFC937F, 0xC97565, 0x7E493F, 0x4B2C26} };
    paletteDatabase["Labo Fawn"]                 = { {0xD7AA73, 0xAC885C, 0x6B5539, 0x403322} };
    paletteDatabase["LCD Clock Green"]           = { {0x50B580, 0x409066, 0x285A40, 0x183626} };
    paletteDatabase["Mario Red"]                 = { {0xE10F00, 0xB40C00, 0x700700, 0x430400} };
    paletteDatabase["Metallic Paldea Brass"]     = { {0xA29834, 0x817929, 0x514C1A, 0x302D0F} };
    paletteDatabase["Neon Blue"]                 = { {0x0AB9E6, 0x0894B8, 0x055C73, 0x033745} };
    paletteDatabase["Neon Green"]                = { {0x1EDC00, 0x18B000, 0x0F6E00, 0x094200} };
    paletteDatabase["Neon Orange"]               = { {0xFAA005, 0xC88004, 0x7D5002, 0x4B3001} };
    paletteDatabase["Neon Pink"]                 = { {0xFF3278, 0xCC2860, 0x7F193C, 0x4C0F24} };
    paletteDatabase["Neon Purple"]               = { {0xB400E6, 0x9000B8, 0x5A0073, 0x360045} };
    paletteDatabase["Neon Red"]                  = { {0xFF3C28, 0xCC3020, 0x7F1E14, 0x4C120C} };
    paletteDatabase["Neon Yellow"]               = { {0xE6FF00, 0xB8CC00, 0x737F00, 0x454C00} };
    paletteDatabase["Odyssey Boy"]               = { {0xACBE8C, 0x7E8E67, 0x505445, 0x222421} };
    paletteDatabase["Odyssey Gold"]              = { {0xC2A000, 0x9B8000, 0x615000, 0x3A3000} };
    paletteDatabase["Pikachu Vision"]            = { {0xFFE000, 0xE40011, 0x763B00, 0x0E131A} };
    paletteDatabase["Pikachu Yellow"]            = { {0xFFDC00, 0xCCB000, 0x7F6E00, 0x4C4200} };
    paletteDatabase["POCKET SWITCH"]             = { {0xB5C69C, 0x8D9C7B, 0x637251, 0x303820} };
    paletteDatabase["Pokedex Red"]               = { {0xEA5450, 0xBB4340, 0x752A28, 0x461918} };
    paletteDatabase["Pokemon Firey Red"]         = { {0xFD7D24, 0xCA641C, 0x7E3E12, 0x4B250A} };
    paletteDatabase["Pokemon Grassy Green"]      = { {0x9BCC50, 0x7CA340, 0x4D6628, 0x2E3D18} };
    paletteDatabase["Pokemon Watery Blue"]       = { {0x4592C4, 0x37749C, 0x224962, 0x142B3A} };
    paletteDatabase["Pokemon Yellow and Blue"]   = { {0xFFCB05, 0xCCA204, 0x7F6502, 0x003A70} };
    paletteDatabase["Royal Blue"]                = { {0x4655F5, 0x3844C4, 0x232A7A, 0x151949} };
    paletteDatabase["Shining Pearl Pink"]        = { {0xD28EA0, 0xA87180, 0x694750, 0x3F2A30} };
    paletteDatabase["Sky Pop Ivory"]             = { {0xE5E0B8, 0xBEBB95, 0x86825C, 0x525025} };
    paletteDatabase["Super Famicom Supreme"]     = { {0xFEDA5A, 0x44AC71, 0xD94040, 0x0846BA} };
    paletteDatabase["Super Mushroom Vision"]     = { {0xF7CEC3, 0xCC9E22, 0x923404, 0x000000} };
    paletteDatabase["Super Star Pink"]           = { {0xE52C77, 0xB7235F, 0x72163B, 0x440D23} };
    paletteDatabase["Superball Ivory"]           = { {0xEEF0BC, 0xBCBC8A, 0x828250, 0x646432} };
    paletteDatabase["Timeless Gold and Red"]     = { {0xC8AA50, 0xB91E23, 0x6F1215, 0x37090A} };
    paletteDatabase["Ultra Black"]               = { {0x4D5263, 0x3D414F, 0x262931, 0x17181D} };
    paletteDatabase["WarioWare MicroBlue"]       = { {0x1189CA, 0x0D6DA1, 0x084465, 0x05293C} };
    paletteDatabase["Wonder Purple"]             = { {0xE658DF, 0xB846B2, 0x732C6F, 0x451A42} };
    paletteDatabase["Yellow Banana"]             = { {0xFFDF08, 0xDE9E00, 0xAD6939, 0x734900} };
    paletteDatabase["Yoshi Egg Green"]           = { {0x66C430, 0x519C26, 0x336218, 0x1E3A0E} };

    // Sports Pack
    paletteDatabase["MLB Vision"]                = { {0xFFFFFF, 0x057AFF, 0xBF0D3E, 0x041E42} };
    paletteDatabase["NASCAR Ver."]               = { {0xFFD659, 0xE4002B, 0x007AC2, 0x000000} };
    paletteDatabase["NBA Vision"]                = { {0xFFFFFF, 0xC8102E, 0x253B73, 0x000000} };
    paletteDatabase["NCAA Blue"]                 = { {0x009CDE, 0x007CB1, 0x004E6F, 0x002E42} };
    paletteDatabase["NFL Vision"]                = { {0xFFFFFF, 0xD50A0A, 0x013369, 0x000000} };
    paletteDatabase["Olympic Bronze"]            = { {0xCD8152, 0xA46741, 0x664029, 0x3D2618} };
    paletteDatabase["Olympic Gold"]              = { {0xD5B624, 0xAA911C, 0x6A5B12, 0x3F360A} };
    paletteDatabase["Olympic Silver"]            = { {0x9EA59C, 0x7E847C, 0x4F524E, 0x2F312E} };
    paletteDatabase["PGA Tour Vision"]           = { {0xFFFFFF, 0xF1373D, 0x003C80, 0x000000} };
    paletteDatabase["WWE White and Red"]         = { {0xFFFFFF, 0xD7182A, 0x810E19, 0x40070C} };

    // Traditional JPN Colors Pack
    paletteDatabase["Aquatic Iro"]               = { {0xA0D8EF, 0x2CA9E1, 0x3E62AD, 0x192F60} };
    paletteDatabase["Fruity Orange"]             = { {0xF3BF88, 0xF08300, 0x9F563A, 0x241A08} };
    paletteDatabase["Ghostly Aoi"]               = { {0x84A2D4, 0x5A79BA, 0x19448E, 0x0F2350} };
    paletteDatabase["Golden Kiiro"]              = { {0xF8E58C, 0xDCCB18, 0xA69425, 0x6A5D21} };
    paletteDatabase["Lime Midori"]               = { {0xE0EBAF, 0xAACF53, 0x7B8D42, 0x475950} };
    paletteDatabase["Oni Aka"]                   = { {0xEC6D71, 0xD9333F, 0xA22041, 0x640125} };
    paletteDatabase["Sakura Pink"]               = { {0xFDEFF2, 0xEEBBCB, 0xE7609E, 0xA25768} };
    paletteDatabase["Silver Shiro"]              = { {0xDCDDDD, 0xAFAFB0, 0x727171, 0x383C3C} };
    paletteDatabase["Tea Midori"]                = { {0xD6E9CA, 0x88CB7F, 0x028760, 0x333631} };
    paletteDatabase["Wisteria Murasaki"]         = { {0xDBD0E6, 0xA59ACA, 0x7058A3, 0x2E2930} };
}


void GBPaletteManager::SetPalette(const std::string& key)
{
    if (paletteDatabase.count(key)) {
        currentPaletteKey = key;
    }
    ref_gb->get_lcd()->update_dmg_pallete();
    ref_gb->get_renderer()->generateGradient();
}
