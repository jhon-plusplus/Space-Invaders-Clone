#include "include/utils.hpp"

bool operator==(const SDL_Color &c1, const SDL_Color &c2) {
    return (c1.r == c2.r) && (c1.g == c2.g) && (c1.b == c2.b) && (c1.a == c2.a);
}

bool operator!=(const SDL_Color &c1, const SDL_Color &c2) {
    return !(c1 == c2);
}

float min(float x, float y) {
    return (x < y) ? x : y;
}

float max(float x, float y) {
    return (x > y) ? x : y;
}


void assertSDL(bool condition, const char* message) {
    if (!condition) {
        std::cerr << SDL_GetError() << ": " << message << std::endl;
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
}

void assertMix(bool condition, const char* message) {
    if (!condition) {
        std::cerr << Mix_GetError() << ": " << message << std::endl;
        Mix_Quit();
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
}

void assertIMG(bool condition, const char* message) {
    if (!condition) {
        std::cerr << IMG_GetError() << ": " << message << std::endl;
        IMG_Quit();
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
}

void assertTTF(bool condition, const char* message) {
    if (!condition) {
        std::cerr << TTF_GetError() << ": " << message << std::endl;
        TTF_Quit();
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
}