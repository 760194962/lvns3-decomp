cmake_minimum_required(VERSION 3.16)
project(lvns3-port C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Locate SDL2 (works with MSYS2, Linux apt, and local MinGW SDL2 dev packages)
if(DEFINED SDL2_ROOT)
    set(SDL2_INCLUDE_DIRS "${SDL2_ROOT}/include/SDL2")
    set(SDL2_LIBRARIES    "${SDL2_ROOT}/lib/libSDL2.dll.a")
else()
    find_package(SDL2 REQUIRED)
    if(TARGET SDL2::SDL2)
        set(SDL2_LIBRARIES SDL2::SDL2)
    endif()
endif()

set(LVNS3_GAME_SOURCES
    src/pak_img.c
    src/gfx.c
    src/trans.c
    src/text.c
    src/script.c
    src/msg.c
    src/save.c
    src/effects.c
    src/opening.c
    src/menus.c
    src/name_entry.c
    src/album.c
    src/music_staff.c
)

set(LVNS3_PORT_SOURCES
    port/exe_data.c
    port/disc.c
    port/audio.c
    port/audio_bridge.c
    port/debug_menu.c
    port/platform_sdl.c
)

add_executable(lvns3-port ${LVNS3_GAME_SOURCES} ${LVNS3_PORT_SOURCES})

target_compile_definitions(lvns3-port PRIVATE LVNS3_PORT)
target_include_directories(lvns3-port PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/port"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    ${SDL2_INCLUDE_DIRS}
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lvns3-port PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

target_link_libraries(lvns3-port PRIVATE ${SDL2_LIBRARIES})
if(NOT WIN32)
    target_link_libraries(lvns3-port PRIVATE m)
endif()
