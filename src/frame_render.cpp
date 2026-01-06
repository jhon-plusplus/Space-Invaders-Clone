#include "include/frame_renderer.hpp"

FrameRenderer::FrameRenderer(const char* winTitle, const int winWidth, const int winHeight, int frameRate)
: windowWidth(winWidth), windowHeight(winHeight), frameRate(frameRate) {
    
    window = SDL_CreateWindow(winTitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, 0);
    assertSDL(window, "Failed to create window");

    renderer = SDL_CreateRenderer(window, -1, 0);
    assertSDL(renderer, "Failed to create renderer");

    delay = 1000/frameRate;
}

FrameRenderer::FrameRenderer() : windowWidth(500), windowHeight(500), frameRate(60) {
    window = SDL_CreateWindow("default", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_RESIZABLE);
    assertSDL(window, "Failed to create window");

    renderer = SDL_CreateRenderer(window, -1, 0);
    assertSDL(window, "Failed to create window");

    delay = 1000/frameRate;
}

FrameRenderer::~FrameRenderer() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    //maybe add a cleanup for entitiesBuffer
}


void FrameRenderer::drawTexture(const Entity &entity) {
    if (entity.texture) {
        SDL_RenderCopy(renderer, entity.texture, NULL, &entity.rect);
    }
}

void FrameRenderer::drawRectangle(const Entity &entity) {
    SDL_SetRenderDrawColor(renderer, entity.color.r, entity.color.g, entity.color.b, entity.color.a);
    SDL_RenderFillRect(renderer, &entity.rect);
}

void FrameRenderer::clear(SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer);
}

void FrameRenderer::present() {
    SDL_RenderPresent(renderer);
}

void FrameRenderer::frameDelay(const Uint32 frameStart) {
    int frameTime = SDL_GetTicks() - frameStart;
    if (delay > frameTime) {
        SDL_Delay(delay - frameTime);
    }
}

void FrameRenderer::setFrameRate(const int frameRate) {
    this->frameRate = frameRate;
    delay = 1000 / frameRate;
}

SDL_Texture* FrameRenderer::createTexture(SDL_Surface* surface) {
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    assertIMG(texture != NULL, "error createing texture");
    return texture;
}