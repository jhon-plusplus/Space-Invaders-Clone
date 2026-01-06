cmake_minimum_required(VERSION 3.10)
project(Space-Invaders)

set(CMAKE_CXX_STANDARD 20)

set(SDL2_INCLUDE_DIR "../SDL2/include")
set(SDL2_LIB_DIR "../SDL2/lib/x86")

include_directories(${SDL2_INCLUDE_DIR})
link_directories(${SDL2_LIB_DIR})

add_executable( Space-Invaders  
    src/main.cpp 
    src/frame_render.cpp
    src/event_handler.cpp
    src/collision_handler.cpp
    src/game.cpp
    src/utils.cpp
    src/vec2.cpp
    src/entity.cpp
    src/player.cpp
    src/enemy.cpp
    src/bullet.cpp
    src/enemy.cpp
)

target_link_libraries(${PROJECT_NAME} SDL2main SDL2 SDL2_image SDL2_mixer SDL2_ttf)
