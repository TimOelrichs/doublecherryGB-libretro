#pragma once
#include "inline_variables.h"
#include "../DoubleCherryEngine/libretro.h"

#include "../../extern/libretro-common/include/features/features_cpu.h"
#include <thread>
#include <thread>
#include <string_view>

// Netplay (Netpacket) interface
void handlePlayerJoined();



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


/*
void add_new_player() {
    // v_gb.push_back(new gb)
}*/



/*
#include <chrono>
bool get_monotonic_time(struct timespec* ts) {
    auto now = std::chrono::steady_clock::now();
    auto secs = std::chrono::time_point_cast<std::chrono::seconds>(now);
    auto ns = std::chrono::time_point_cast<std::chrono::nanoseconds>(now) -
        std::chrono::time_point_cast<std::chrono::nanoseconds>(secs);

    ts->tv_sec = secs.time_since_epoch().count();
    ts->tv_nsec = ns.count();
    return true;
}*/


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

#include <string_view>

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
        bool newValue = static_cast<bool>(atoi(val));
        if (dcgb_audio_filter_enabled != newValue) {
            dcgb_audio_filter_enabled = newValue;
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

    // Mobile Adapter GB emulation (Japanese cellular network accessory)
    if ((val = get_var("dcgb_mobile_adatper_enabled"))) {
        bool lastvalue = mobile_adapter_enabled;
        bool newValue = static_cast<bool>(atoi(val)) && (emulated_gbs == 1);

        if (mobile_adapter_enabled != newValue) {
            mobile_adapter_enabled = newValue;
            if (mobile_adapter_enabled && !lastvalue) {
                display_message("Mobile Adapter GB plugged in");
                v_gb[0]->set_linked_target(mobile_adapter);
            } else
                auto_link_multiplayer();

        }
    }

#ifndef DISABLE_SOCKETS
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