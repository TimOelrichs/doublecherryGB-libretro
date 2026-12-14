#pragma once

bool is_rom_with_known_trading_or_battling_feature()
{
    // Check ROM header for known games with trading/battling features


    // Pokemon games (except Pinball)
    if (!strncmp(cart_name, "POKEMON", 7) || !strncmp(cart_name, "PM_CRYSTAL", 10))
    {
        // Exclude POKEMON PINBALL and Pokemon Puzzle Challenge
         if (!strncmp(cart_name, "POKEMONPIN", 10) || !strncmp(cart_name, "POKEMONPC", 9))
            return false;
        return true;
    }

    // Robopon
    if (!strncmp(cart_name, "ROBOPON", 7))
    {
        return true;
    }

    // Zelda Oracle games (trading between versions)
    if (!strncmp(cart_name, "ZELDA NAYRUA", 12) || !strncmp(cart_name, "ZELDA DIN", 9))
    {
        return true;
    }

    // Harvest Moon games
    if (!strcmp(cart_name, "HARVEST-MOON GB") ||
        !strncmp(cart_name, "H-MOON2", 7) ||
        !strncmp(cart_name, "H-MOON3", 7))
    {
        return true;
    }

    /*
    // Legend of the River King
    // TODO: Verify if trading is possible (not mentioned on boxart)
    if (!strncmp(cart_name, "THE RIVER K", 11))
    {
        return true;
    }
    */

    // Legend of the River King 2
    if (!strncmp(cart_name, "RIVER KING2", 11))
    {
        return true;
    }

    // Shin Megami Tensei Devil Children
    if (!strncmp(cart_name, "DEBITIRU", 8))
    {
        return true;
    }

    // Shaman King Card Game
    // TODO: Verify if trading is possible
    if (!strncmp(cart_name, "SHAMAN", 6))
    {
        return true;
    }

    // Telefang Games
    if (!strncmp(cart_name, "TELEFANG", 8))
    {
        return true;
    }

    // Network Boukenki Bugsite Games
    if (!strncmp(cart_name, "BUGSITE", 7))
    {
        return true;
    }

    // Medarot Games
    if (!strncmp(cart_name, "MEDAROT", 7))
    {
        return true;
    }

    // Medarot Card Games
    if (!strncmp(cart_name, "MEDACARD", 8))
    {
        return true;
    }

    // Dragon Warrior Monster games (various spellings)
    if (!strncmp(cart_name, "DRAGON QMON", 8) ||
        !strncmp(cart_name, "DRAGON WMON", 8) ||
        !strncmp(cart_name, "DWM2-", 5) ||
        !strncmp(cart_name, "DWQ2-", 5))
    {
        return true;
    }

    // Dino Breeder games
    if (!strncmp(cart_name, "DINO3", 5) || !strncmp(cart_name, "DINO4", 5))
    {
        return true;
    }

    // Azure Dream
    if (!strncmp(cart_name, "AZUREDREAM", 10))
    {
        return true;
    }

    // Star Ocean
    if (!strncmp(cart_name, "STAROCEAN", 10))
    {
        return true;
    }

    // Space-net Games
    if (!strncmp(cart_name, "SNCOSMO", 7))
    {
        return true;
    }

    // Trade & Battle Card Hero
    if (!strncmp(cart_name, "CARD HERO", 7))
    {
        return true;
    }

    // Yu-Gi-Oh Games
    if (!strncmp(cart_name, "YU GI OH", 8) || !strncmp(cart_name, "YUGIOU", 6))
    {
        return true;
    }

    // Animastar GB
    if (!strncmp(cart_name, "ANIMASTAR", 9))
    {
        return true;
    }

    // Arle no Bouken - Mahou no Jewel
    if (!strncmp(cart_name, "ADV OF ARLE", 11))
    {
        return true;
    }

    // Bad Badtz-Maru Robo Battle
    if (!strncmp(cart_name, "XO R-BATTLE", 11))
    {
        return true;
    }

    // Super B-Daman games
    if (!strncmp(cart_name, "SUPERBDAMAN", 11) ||
        !strncmp(cart_name, "BAKUGAIDEN", 10) ||
        !strncmp(cart_name, "F.MEGA TUNE", 11))
    {
        return true;
    }

    // Pokemon Trading Card Game
    if (!strncmp(cart_name, "POKECARD", 8))
    {
        return true;
    }

    // Barcode Taisen Bardigun
    if (!strncmp(cart_name, "BARDIGUN", 8))
    {
        return true;
    }

    // Brave Saga
    if (!strncmp(cart_name, "BRAVESAGA", 8))
    {
        return true;
    }

    // Bouken! Dondoko Shima
    if (!strncmp(cart_name, "DONDOKO", 7))
    {
        return true;
    }

    // Cardcaptor Sakura games
    if (!strncmp(cart_name, "CC-SAKURA2", 10))
    {
        return true;
    }

    // Cross Hunter Games
    if (!strncmp(cart_name, "CROSS-H", 7))
    {
        return true;
    }

    // Daikaijuu Monogatari
    if (!strncmp(cart_name, "POYON'SD", 7))
    {
        return true;
    }

    // Doki x Doki Sasete!!
    // TODO: Verify trading capability
    if (!strncmp(cart_name, "DOKIDOKI", 7))
    {
        return true;
    }

    // Dragon Quest III / Dragon Warrior III
    if (!strncmp(cart_name, "GBDQ3", 5) || !strncmp(cart_name, "DW 3BD3E", 8))
    {
        return true;
    }

    // Dr. Rin ni Kiitemite!
    if (!strncmp(cart_name, "DR.RIN", 6))
    {
        return true;
    }

    // Fushigi no Dungeon - Fuurai no Shiren GB 2
    if (!strncmp(cart_name, "SIREN GB2 ", 9))
    {
        return true;
    }

    // GB Harobots
    if (!strncmp(cart_name, "HAROBOTS", 8))
    {
        return true;
    }

    // Get Chuu Club
    // TODO: Verify trading capability
    if (!strncmp(cart_name, "MUSHI-CLUB", 10))
    {
        return true;
    }

    // Grandia - Parallel Trippers
    if (!strncmp(cart_name, "GRANDIA", 7))
    {
        return true;
    }

    // Granduel
    if (!strncmp(cart_name, "GRANDUEL", 8))
    {
        return true;
    }

    // Hamster Club / Hamster Paradise games
    if (!strncmp(cart_name, "HAMSTERCLUB", 8) ||
        !strncmp(cart_name, "AWASETE C", 9) ||
        !strncmp(cart_name, "HAMSTAR PRADISE", 15) ||
        !strncmp(cart_name, "HAMUPARA2", 9) ||
        !strncmp(cart_name, " HAMPARA", 9))
    {
        return true;
    }

    // Harry Potter games
    if (!strncmp(cart_name, "HPCOSECRETS", 11) ||
        !strncmp(cart_name, "HARRYPOTTER", 11))
    {
        return true;
    }

    // Atelier games
    if (!strncmp(cart_name, "ATELIER", 7))
    {
        return true;
    }

    // Kakurenbo Battle - Monster Tactics
    if (!strncmp(cart_name, "MONTAC", 6))
    {
        return true;
    }

    // Bistro Recipe games
    if (!strncmp(cart_name, "BISTRO RC", 9))
    {
        return true;
    }

    // Kanzume Monsters Parfait
    if (!strncmp(cart_name, "MONSTER KAN", 11))
    {
        return true;
    }

    // Kaseki Sousei Reborn II
    if (!strncmp(cart_name, "KASEKI REBORN", 13))
    {
        return true;
    }

    // Kawaii Pet Shop Monogatari 2
    if (!strncmp(cart_name, "PET SHOP2", 9))
    {
        return true;
    }

    // Transformers Beast Wars
    if (!strncmp(cart_name, "BEAST WARS", 10))
    {
        return true;
    }

    // Konchuu games
    if (!strncmp(cart_name, "KONCHUFIGHT", 11) ||
        !strncmp(cart_name, "KONCHU HAK", 10))
    {
        return true;
    }

    // Lil' Monster
    if (!strncmp(cart_name, "LIL'MONSTER", 11))
    {
        return true;
    }

    // Monster Race 2
    // TODO: Verify trading capability
    if (!strncmp(cart_name, "MONSTER RACE 2", 14))
    {
        return true;
    }

    // Monster Rancher games
    if (!strncmp(cart_name, "MREXPLORER", 10) ||
        !strncmp(cart_name, "MR CARD GB", 10))
    {
        return true;
    }

    // Rokumon Tengai Mon-Colle-Knight
    if (!strncmp(cart_name, "RTMONCOLLE", 10))
    {
        return true;
    }

    // Sanrio Timenet
    if (!strncmp(cart_name, "TIMENET", 7))
    {
        return true;
    }

    // Seme COM Dungeon
    if (!strncmp(cart_name, "DRURURUAGA", 10))
    {
        return true;
    }

    // Survival Kids 2
    // TODO: Verify trading capability
    if (!strncmp(cart_name, "SURVIVAL K2", 11))
    {
        return true;
    }

    // Sweet Ange
    // TODO: Verify trading capability
    if (!strncmp(cart_name, "SWEET ANGE", 11))
    {
        return true;
    }

    // Zok Zok Heroes
    if (!strncmp(cart_name, "ZOKZOK HERO", 11))
    {
        return true;
    }

    return false;
}


void auto_config_4p_hack()
{
    if (!strcmp(cart_name, "TETRIS"))
    {
        master_link = new hack_4p_tetris(v_gb);
        display_message("TETRIS Battle Royal Multiplayer Hack Adapter plugged in");
        return;
    }
    if (!strcmp(cart_name, "KWIRK"))
    {

        master_link = NULL;
        linked_target_device = new hack_4p_kwirk(v_gb);
        display_message("KWIRK Multiplayer Hack Adapter plugged in");
        return;
    }

    if (!strcmp(cart_name, "BURGER TIME"))
    {
        master_link = new hack_4p_burger_time_deluxe(v_gb);
        display_message("Burger Time Deluxe Multiplayer Hack Adapter plugged in");
        return;
    }




};

#include "../libretro/DoubleCherryEngine/Netplay/NetpacketHandler/PokemonTcgNetpacketHandler.h"
std::shared_ptr<PokemonTcgNetpacketHandler> shared_handler; // = std::make_shared<PokemonTcgNetpacketHandler>();


void custom_1p_link_config();

void auto_config_1p_link() {


    master_link = nullptr;
    hotkey_target = nullptr;
    v_gb[0]->set_linked_target(nullptr);

    if (single_player_force_linkcable_device) {
        custom_1p_link_config();
        return;
    }

    //POKEMON TCG  - Netplay Hack
    if (!strncmp(cart_name, "POKECARD", 8 )|| !strcmp(cart_name, "POKEMON CARD GB") )
    {   shared_handler = std::make_shared<PokemonTcgNetpacketHandler>(130, 17336);
        shared_handler->setHandshakeBytes(0x29, 0x12);
        log_cb(RETRO_LOG_INFO, "Trying to set custom NetpacketHandler\n");
        shared_handler->gb_instance = v_gb[0];
        master_link = shared_handler.get();
        log_cb(RETRO_LOG_INFO, "Set Masterlink");

        auto send_handler = std::make_unique<PokemonTcgNetpacketHandler>(*shared_handler);
        auto receive_handler = std::make_unique<PokemonTcgNetpacketHandler>(*shared_handler);

        NetpacketManager::getInstance().setSendHandler(shared_handler);
        log_cb(RETRO_LOG_INFO, "Set SendHandler\n");
        NetpacketManager::getInstance().setReceiveHandler(shared_handler);
        log_cb(RETRO_LOG_INFO, "Set ReceiverHandler\n");
        NetpacketManager::getInstance().activate_netpacket_api();
        return;
    }

    //Pokemon Trading Card Game 2 - Netplay Hack
    if (!strncmp(cart_name, "POKEMON-CG2", 11 ))
    {   shared_handler = std::make_shared<PokemonTcgNetpacketHandler>(150, 34656);
        shared_handler->setHandshakeBytes(0x92, 0x21);
        log_cb(RETRO_LOG_INFO, "Trying to set custom NetpacketHandler\n");
        shared_handler->gb_instance = v_gb[0];
        master_link = shared_handler.get();
        log_cb(RETRO_LOG_INFO, "Set Masterlink");

        auto send_handler = std::make_unique<PokemonTcgNetpacketHandler>(*shared_handler);
        auto receive_handler = std::make_unique<PokemonTcgNetpacketHandler>(*shared_handler);

        NetpacketManager::getInstance().setSendHandler(shared_handler);
        log_cb(RETRO_LOG_INFO, "Set SendHandler\n");
        NetpacketManager::getInstance().setReceiveHandler(shared_handler);
        log_cb(RETRO_LOG_INFO, "Set ReceiverHandler\n");

        return;
    }


    if (!single_player_linkcable_device_auto_connect) {
        return;
    }

    //link Alleyway paddle controller
    if (!strcmp(cart_name, "ALLEY WAY"))
    {
        alleyway_link_controller* alc = new alleyway_link_controller();
        hotkey_target = alc;
        v_gb[0]->set_linked_target(alc);

        display_message("Analog Alleyway Controller plugged in");
        display_message("Press SELECT to switch between Digital and Analog controls");


        return;
    }


    //link barcodeboy
    if (!strcmp(cart_name, "BATTLE SPACE") ||
        !strcmp(cart_name, "MONSTER MAKER") ||
        !strcmp(cart_name, "KATTOBI ROAD") ||
        !strcmp(cart_name, "FAMILY JOCKEY2") ||
        !strcmp(cart_name, "FAMISTA3")
        )
    {
        display_message("Game supports BARCODE BOY! BARCODE BOY plugged in");
        barcodeboy* bcb = new barcodeboy(v_gb, cart_name);
        master_link = bcb;
        hotkey_target = bcb;
        return;
    }

    //link barcode taisen bardigun
    if (!strcmp(cart_name, "BARDIGUN"))
    {
        display_message("Game supports BARCODE TAISEN BARDIGUN! BARDIGUN plugged in");
        barcode_taisen_bardigun* btb = new barcode_taisen_bardigun();
        hotkey_target = btb;
        v_gb[0]->set_linked_target(btb);
        return;
    }


    //link power_antenna/bugsensor
    if (!strncmp(cart_name, "TELEFANG", 8) ||
        !strncmp(cart_name, "BUGSITE", 7)
        )
    {
        master_link = NULL;
        v_gb[0]->set_linked_target(new power_antenna());
        display_message("Game supports POWER ANTENNA/BUGSENSOR! POWER ANTENNA/BUGSENSOR plugged in");
        return;
    }


    //Default Linkcable_Hub to auto enable gb_printer if needed
    LinkCableHUB* linkHUB = new LinkCableHUB();
    v_gb[0]->set_linked_target(linkHUB);

    if ((!strncmp(cart_name, "POKEMONPINB", 11) ||       //Pokemon Pinball
        (!strncmp(cart_name, "ZELDA", 5) &&
         strncmp(cart_name, "ZELDA N", 7) != 0 &&
         strncmp(cart_name, "ZELDA D", 7) != 0)
        ) && is_gbc_rom)
    {
        //v_gb[0]->set_linked_target(new gameboy_printer());

        display_message("Game supports Gameboy Printer");
        display_message("Gameboy Printer plugged in");
        return;
    }


    //Pokemon Stuff
    if (!strncmp(cart_name, "POKEMON", 7 ) || !strncmp(cart_name, "PM_CRYSTAL", 10))
    {
        if (!NetpacketManager::getInstance().netpacket_is_active() && pkm_buddy_boy_in_options_enabled) {
            PK_Buddy_Boy* pkbuddy = new PK_Buddy_Boy(v_gb);
            hotkey_target = pkbuddy;
            v_serializable_devices.push_back(pkbuddy);

            //v_gb[0]->set_linked_target(pkbuddy);
            linkHUB->set_default_link_target(pkbuddy);

            display_message("PKMBUDDY BOY plugged in");
            display_message("Check out the CABLE CLUB for weekly Distributions!");

            //Mytery Gift Maschine WIP - Not working yet

            //TODO IR ONLY  for GEN2
            /*
            pikachu_2_gs* pika2gs = new pikachu_2_gs(v_gb);
            v_gb[0]->set_ir_target(pika2gs);
            v_gb[0]->set_ir_master_device(pika2gs);
            */
        }else {
            hotkey_target = nullptr;

        }
        return;
    }




    //TV REMOTE Emulation
    if (is_gbc_rom && (!strncmp(cart_name, "SUN",  3)      ||      //ROBONPON SUN
        !strncmp(cart_name, "STAR", 4)      ||      //ROBOPON STAR (BETA)
        !strncmp(cart_name, "B-MAX", 5)     ||      //Bomberman Max Blue/Red/AIN
        !strncmp(cart_name, "F.MEGA", 6)    ||      //Bomberman Daman Bakugaiden V - Final Mega Tune
        !strncmp(cart_name, "DORAEMONMEM", 11)      //Doraemon Memories - Nobita no Omoide Daibouken
        ))
    {

        display_message("Game can unlock content with a TV REMOTE");
        if(auto_random_tv_remote) display_message("TV REMOTE Emulation enabled (auto random signals) ");
        else display_message("TV REMOTE EMULATION enabled (use the Numpad to send signals)");

        tv_remote* tvremote = new tv_remote(v_gb);
        hotkey_target = tvremote;
        v_gb[0]->set_ir_master_device(tvremote);

        return;
    }


    //Full Changer Emulation Zok Zok Heroes
    if (!strncmp(cart_name, "ZOKZOK", 6))
    {

        //WIP not working yet

        display_message("Game features the Full Changer Accessory");
        display_message("Full Changer Emulation enabled! ");

        full_changer* fullchanger = new full_changer(v_gb);
        hotkey_target = fullchanger;
        v_gb[0]->set_ir_master_device(fullchanger);

        return;

    }

    //Game and Watch Gallery Unlocker
    if (!strncmp(cart_name, "G&W GALLERY2", 12))
    {

        /*

        //WIP - not working yet
        v_gb[0]->set_linked_target(new game_and_watch_gallery_unlocker(v_gb));

        display_message("This Game as unlockable Content!");
        display_message("UNLOCKER BOY plugged in");

        */

    }


    //UbiKey Games WIP
    if (!strncmp(cart_name, "LAURA", 5) ||
        !strncmp(cart_name, "CARL LEWIS", 10) ||
        !strncmp(cart_name, "FLIPPER", 7)
        )
    {


        //WIP not working yet

        /**
        display_message("Game has UBIKEY feature");
        display_message("Ubikey Unlocker is ready");
        ubikey_unlocker* ubi_unlocker = new ubikey_unlocker(v_gb);
        v_gb[0]->set_ir_target(ubi_unlocker);
        v_gb[0]->set_ir_master_device(ubi_unlocker);

        */
        return;
    }

}

void custom_1p_link_config() {
    // Reset previous link targets before assigning a new device
    master_link = nullptr;
    hotkey_target = nullptr;
    v_gb[0]->set_linked_target(nullptr);

    switch (single_player_forced_linkcable_device) {
        case 0: // Off

            break;

        case 1: // auto

            break;

        case 2: // Gameboy Printer
        {

            v_gb[0]->set_linked_target(new gameboy_printer());

            display_message("Gameboy Printer forced / plugged in");
            break;
        }

        case 3: // Barcode Boy
        {
            //This doesn't make sense, because barcodes are currently hardcoded for specific games
            break;
            barcodeboy* bcb = new barcodeboy(v_gb, cart_name);
            master_link = bcb;
            hotkey_target = bcb;

            display_message("BARCODE BOY forced / plugged in");
            break;
        }

        case 4: // Bardigan Taisen Bardigun
        {
            //This doesn't make sense, because barcodes are currently hardcoded for specific games
            break;
            barcode_taisen_bardigun* btb = new barcode_taisen_bardigun();
            hotkey_target = btb;
            v_gb[0]->set_linked_target(btb);

            display_message("BARCODE TAISEN BARDIGUN forced / plugged in");
            break;
        }

        case 5: // Power Antenna/Bugsensor
        {
            v_gb[0]->set_linked_target(new power_antenna());

            display_message("POWER ANTENNA/BUGSENSOR forced / plugged in");
            break;
        }

        case 6: // PKMBuddy Boy
        {
            if (!NetpacketManager::getInstance().netpacket_is_active()) {
                LinkCableHUB* linkHUB = new LinkCableHUB();
                v_gb[0]->set_linked_target(linkHUB);

                PK_Buddy_Boy* pkbuddy = new PK_Buddy_Boy(v_gb);
                hotkey_target = pkbuddy;
                v_serializable_devices.push_back(pkbuddy);
                linkHUB->set_default_link_target(pkbuddy);

                display_message("PKMBUDDY BOY forced / plugged in");
                display_message("Check out the CABLE CLUB for weekly Distributions!");
            }
            break;
        }

        case 7: // Alleyway Analog Controller
        {
            alleyway_link_controller* alc = new alleyway_link_controller();
            hotkey_target = alc;
            v_gb[0]->set_linked_target(alc);

            display_message("Analog Alleyway Controller forced / plugged in");
            display_message("Press SELECT to switch between Digital and Analog controls");
            break;
        }
        default:
            break;
    }
}

void auto_link_multiplayer() {

    //set link connections
    switch (emulated_gbs)
    {
    case 1:
    {
        //TODO only if DUAL-GAME ROM
        // set interface for netpaket api (easy pokemon trading)

        if(force_linkcable_over_ip_mode) {
            NetpacketManager::getInstance().activate_netpacket_api();
        }
        else if (is_rom_with_known_trading_or_battling_feature())
            NetpacketManager::getInstance().activate_netpacket_api();

        master_link  = nullptr;
        auto_config_1p_link();
        mode = MODE_SINGLE_GAME;
        break;
    }
    case 2:
    {
        // mode = MODE_DUAL_GAME;
        mode = MODE_SINGLE_GAME_DUAL;
        // for link cables and IR:
        // if (gblink_enable) {
        v_gb[0]->set_target(v_gb[1]);
        v_gb[1]->set_target(v_gb[0]);

        //}
        //
        master_link  = nullptr;
        break;
    }
    case 3:
    {
        mode = MODE_SINGLE_GAME_DUAL;

        if (!master_link)
        {
            std::vector<gb*> _gbs;
            _gbs.insert(_gbs.begin(), std::begin(v_gb), std::begin(v_gb) + 3);
            master_link = new dmg07(_gbs);
        }
        auto_config_4p_hack();

        break;
    }

    case 4:
    {
        mode = MODE_SINGLE_GAME_DUAL;

        //if (use_multi_adapter && !master_link)
       // if (use_multi_adapter)
        {

            std::vector<gb*> _gbs;
            _gbs.insert(_gbs.begin(), std::begin(v_gb), std::begin(v_gb) + 4);
            master_link = new dmg07(_gbs);
        }

        if (!use_multi_adapter && gblink_enable)
        {
            v_gb[0]->set_target(v_gb[1]);
            v_gb[1]->set_target(v_gb[0]);
            v_gb[2]->set_target(v_gb[3]);
            v_gb[3]->set_target(v_gb[2]);
        }
        auto_config_4p_hack();

        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    {
        mode = MODE_SINGLE_GAME_DUAL;

        if (!strncmp(cart_name, "FACEBALL 2000", 13))
        {

            master_link = NULL;
            linked_target_device = new faceball2000_cable(v_gb);
            v_gb[0]->set_linked_target(linked_target_device);
            display_message("RING LINK CABLE plugged in");
            break;
        }
        if (!strcmp(cart_name, "KWIRK"))
        {

            master_link = NULL;
            linked_target_device = new hack_4p_kwirk(v_gb);
            display_message("KWIRK Multiplayer Hack Adapter plugged in");
            break;
        }
        if (!strcmp(cart_name, "TETRIS"))
        {
            master_link = new hack_4p_tetris(v_gb);
            display_message("TETRIS Battle Royal Multiplayer Hack Adapter plugged in");
            break;
        }

        master_link = new dmg07x4(v_gb, emulated_gbs);
        display_message("4x FOUR PLAYER ADAPTERs are plugged in");

        break;
    }

    }
}


