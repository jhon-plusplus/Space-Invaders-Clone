#pragma once

#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <SDL_image.h>
#include <iostream>

/* ----------------------------------- Colors Macros ----------------------------------- */

#define SDL_COLOR_BLACK         {000, 000, 000, 255}
#define SDL_COLOR_WHITE         {255, 255, 255, 255}
#define SDL_COLOR_RED           {255, 000, 000, 255}
#define SDL_COLOR_GREEN         {000, 255, 000, 255}
#define SDL_COLOR_BLUE          {000, 000, 255, 255}
#define SDL_COLOR_YELLOW        {255, 255, 000, 255}
#define SDL_COLOR_CYAN          {000, 255, 255, 255}
#define SDL_COLOR_MAGENTA       {255, 000, 255, 255}
#define SDL_COLOR_ORANGE        {255, 165, 000, 255}
#define SDL_COLOR_PURPLE        {128, 000, 128, 255}
#define SDL_COLOR_TRANSPARENT   {000, 000, 000, 000}


/* ----------------------------------- Collision Types ----------------------------------- */

#define COLLISION_AABB                    0x0001
#define COLLISION_LEFT_WINDOW_BORDER      0x0002
#define COLLISION_RIGHT_WINDOW_BORDER     0x0004
#define COLLISION_TOP_WINDOW_BORDER       0x0008
#define COLLISION_BOTTOM_WINDOW_BORDER    0x0010


/* ----------------------------------- Event Types ----------------------------------- */

#define LISTEN_ON_LEFT_MOUSE_BUTTON_PRESSED     0x0001
#define LISTEN_ON_RIGHT_MOUSE_BUTTON_PRESSED    0x0002
#define LISTEN_ON_MIDDLE_MOUSE_BUTTON_PRESSED   0x0004
#define LISTEN_ON_LEFT_MOUSE_BUTTON_DOWN        0x0008
#define LISTEN_ON_RIGHT_MOUSE_BUTTON_DOWN       0x0010
#define LISTEN_ON_MIDDLE_MOUSE_BUTTON_DOWN      0x0020
#define LISTEN_ON_LEFT_MOUSE_BUTTON_UP          0x0040
#define LISTEN_ON_RIGHT_MOUSE_BUTTON_UP         0x0080
#define LISTEN_ON_MIDDLE_MOUSE_BUTTON_UP        0x0100
#define LISTEN_ON_KEY_PRESSED                   0x0200
#define LISTEN_ON_KEY_DOWN                      0x0400
#define LISTEN_ON_KEY_UP                        0x0800


/* ----------------------------------- Assertion Functions ----------------------------------- */

bool operator==(const SDL_Color &c1, const SDL_Color &c2);
bool operator!=(const SDL_Color &c1, const SDL_Color &c2);

float min(float x, float y);
float max(float x, float y);

void assertSDL(bool condition, const char* message);
void assertMix(bool condition, const char* message);
void assertIMG(bool condition, const char* message);
void assertTTF(bool condition, const char* message);