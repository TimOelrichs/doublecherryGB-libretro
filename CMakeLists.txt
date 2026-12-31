cmake_minimum_required(VERSION 3.15)
project(DoubleCherryGB LANGUAGES C CXX) # C hinzugefügt, da libmobile C-Code ist

# Basiseinstellungen
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Plattformauswahl
option(MIYOO_BUILD "Build for Miyoo Mini" OFF)
option(TRIMUI_BUILD "Build for Trimui Smart Pro" OFF)
option(BRICK_BUILD "Build for Trimui Brick" OFF)

# Toolchain-Konfiguration
if(MIYOO_BUILD)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/toolchains/miyoo.cmake)
    add_definitions(-DMIYOO_MINI)
elseif(TRIMUI_BUILD)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/toolchains/trimui.cmake)
    add_definitions(-DTRIMUI_SMART_PRO)
elseif(BRICK_BUILD)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/toolchains/brick.cmake)
    add_definitions(-DTRIMUI_BRICK)
endif()

# ==============================================================================
# Externe Abhängigkeiten
# ==============================================================================
# Führt die CMakeLists.txt im Unterordner aus und stellt das Target bereit
add_subdirectory(extern/libmobile)

# Quell-Dateien (organisiert nach Modulen)
set(CORE_DIR ${CMAKE_SOURCE_DIR})
set(SOURCES
        ${CORE_DIR}/gb_core/apu.cpp
        ${CORE_DIR}/gb_core/cheat.cpp
        ${CORE_DIR}/gb_core/cpu.cpp
        ${CORE_DIR}/gb_core/gb.cpp
        ${CORE_DIR}/gb_core/lcd.cpp
        ${CORE_DIR}/gb_core/mbc.cpp
        ${CORE_DIR}/gb_core/mbc6.cpp
        ${CORE_DIR}/gb_core/rom.cpp
        ${CORE_DIR}/gb_core/Infrared_Transceiver.cpp
        ${CORE_DIR}/gb_core/GBPaletteManager.cpp

        ${CORE_DIR}/libretro/dmy_renderer.cpp
        ${CORE_DIR}/libretro/libretro.cpp

        ${CORE_DIR}/gb_core/linkcable/alleyway_link_controller.cpp
        ${CORE_DIR}/gb_core/linkcable/link_master_device.cpp
        ${CORE_DIR}/gb_core/linkcable/linkcable_hub.cpp
        ${CORE_DIR}/gb_core/linkcable/dmg07.cpp
        ${CORE_DIR}/gb_core/linkcable/dmg07x4.cpp
        ${CORE_DIR}/gb_core/linkcable/hack_4p_tetris.cpp
        ${CORE_DIR}/gb_core/linkcable/hack_4p_kwirk.cpp
        ${CORE_DIR}/gb_core/linkcable/hack_4p_burger_time_deluxe.cpp
        ${CORE_DIR}/gb_core/linkcable/barcodeboy.cpp
        ${CORE_DIR}/gb_core/linkcable/barcode_taisen_bardigun.cpp
        ${CORE_DIR}/gb_core/linkcable/faceball2000_cable.cpp
        ${CORE_DIR}/gb_core/linkcable/gameboy_printer.cpp
        ${CORE_DIR}/gb_core/linkcable/game_and_watch_gallery_unlocker.cpp
        ${CORE_DIR}/gb_core/linkcable/power_antenna.cpp
        ${CORE_DIR}/gb_core/linkcable/PK_Buddy_Boy.cpp
        ${CORE_DIR}/gb_core/linkcable/Mobile_Adapter_GB.cpp

        ${CORE_DIR}/gb_core/infrared/pikachu_2_gs.cpp
        ${CORE_DIR}/gb_core/infrared/ubikey_unlocker.cpp
        ${CORE_DIR}/gb_core/infrared/tv_remote.cpp
        ${CORE_DIR}/gb_core/infrared/full_changer.cpp

        ${CORE_DIR}/services/printer/bmp_printer.cpp
        ${CORE_DIR}/services/printer/png_printer.cpp
        ${CORE_DIR}/services/printer/image_scaler.cpp
        ${CORE_DIR}/services/printer/printer_registry.cpp

        ${CORE_DIR}/libretro/DoubleCherryEngine/Netplay/NetplayManager.cpp
        ${CORE_DIR}/libretro/DoubleCherryEngine/Netplay/NetPacketManager.cpp
        ${CORE_DIR}/libretro/DoubleCherryEngine/Netplay/NetPacketReceiveHandler.cpp
        ${CORE_DIR}/libretro/DoubleCherryEngine/Netplay/NetPacketSendHandler.cpp
        ${CORE_DIR}/libretro/DoubleCherryEngine/Netplay/NetpacketHandler/PokemonTcgNetpacketHandler.cpp

        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/net/net_socket.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/net/net_compat.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/net/net_http.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/features/features_cpu.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/time/rtime.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/file/config_file.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/file/file_path.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/file/file_path_io.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/file/retro_dirent.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/encodings/encoding_utf.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/lists/dir_list.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/lists/string_list.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/string/stdstring.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/compat/compat_strl.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/compat/compat_strcasestr.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/streams/file_stream.c
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/libretro-common/vfs/vfs_implementation.c
        gb_core/linkcable/include/PKBuddy/pokemon_moves.h
        gb_core/linkcable/include/PKBuddy/pokemon_species.h
        libretro/inline/inline_auto_link_cable_config.h
        libretro/inline/inline_options_functions.h
)

# Bibliothek erstellen
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Verlinkung mit libmobile (Target-Name aus der externen CMakeLists)
# Das sorgt dafür, dass die Symbole beim Linken in deine .so-Datei wandern
target_link_libraries(${PROJECT_NAME} PRIVATE libmobile_static)

# Plattformspezifische Compiler-Flags
if(MIYOO_BUILD)
    target_compile_options(${PROJECT_NAME} PRIVATE
            -mcpu=cortex-a7
            -mfpu=neon-vfpv4
            -mfloat-abi=hard
            -marm
            -Os
    )
elseif(TRIMUI_BUILD)
    target_compile_options(${PROJECT_NAME} PRIVATE
            -mcpu=cortex-a35
            -march=armv8-a
            -mtune=cortex-a35
            -O2
    )
elseif(BRICK_BUILD)
    target_compile_options(${PROJECT_NAME} PRIVATE
            -march=mips32
            -mtune=x1000
            -msoft-float
            -Os
    )
elseif(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
            /W4
            /WX-
            /wd4244
            /wd4018
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
            -Wall
            -Wextra
            -Wno-missing-field-initializers
            -Wno-unused-parameter
    )
endif()

# Include-Verzeichnisse
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CORE_DIR}
        ${CORE_DIR}/gb_core
        ${CORE_DIR}/libretro
        ${CORE_DIR}/extern/libretro-common/include
        ${CORE_DIR}/extern/libmobile
        ${CORE_DIR}/extern/stb
)

# Libretro-spezifische Einstellungen
target_compile_definitions(${PROJECT_NAME} PRIVATE __LIBRETRO__)

# Ausgabeformat
set_target_properties(${PROJECT_NAME} PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${PROJECT_NAME}"
        SUFFIX "_libretro${CMAKE_SHARED_LIBRARY_SUFFIX}"
)

# Installation
install(TARGETS ${PROJECT_NAME} DESTINATION cores)

# Automatische Versionsnummer aus Git
execute_process(
        COMMAND git rev-parse --short HEAD
        OUTPUT_VARIABLE GIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
)
add_definitions(-DBUILD_VERSION="${GIT_HASH}")

# Tests: cmake -DDCGB_BUILD_TESTS=ON, then ctest
option(DCGB_BUILD_TESTS "Build native regression tests" OFF)
if(DCGB_BUILD_TESTS)
    enable_testing()
    if(MSVC)
        set_target_properties(${PROJECT_NAME} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
    endif()
    add_executable(mbc6_tests tests/mbc6_tests.cpp)
    target_compile_definitions(mbc6_tests PRIVATE RETRO_IMPORT_SYMBOLS)
    target_include_directories(mbc6_tests PRIVATE ${CORE_DIR} ${CORE_DIR}/gb_core)
    target_link_libraries(mbc6_tests PRIVATE ${PROJECT_NAME})
    add_test(NAME mbc6 COMMAND mbc6_tests)
endif()
