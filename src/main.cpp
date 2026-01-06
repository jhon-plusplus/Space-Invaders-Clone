#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>

#include "include/utils.hpp"
#include "include/frame_renderer.hpp"
#include "include/event_handler.hpp"
#include "include/game.hpp"

#include <stdlib.h>
// Current Version 1.0

int main(int argc, char **argv) {
    
    Game game(1000, 600);
    game.loopNormal();

    return 0;
}