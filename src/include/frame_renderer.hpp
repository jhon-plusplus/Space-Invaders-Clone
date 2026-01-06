#pragma once


#include "entity.hpp"
#include "utils.hpp"

class FrameRenderer {
private:
    int windowWidth;
    int windowHeight;
    int frameRate;
    float delay;

    SDL_Window *window;
    SDL_Renderer *renderer;
    
public:

    FrameRenderer(const char* winTitle, const int winWidth, const int winHeight, int frameRate);
    FrameRenderer();

    ~FrameRenderer();

    void clear(SDL_Color color);
    void drawTexture(const Entity &entity);
    void drawRectangle(const Entity &entity);

    void present();

    void frameDelay(const Uint32 frameStart);
    void setFrameRate(const int frameRate);

    SDL_Texture* createTexture(SDL_Surface* surface);
};