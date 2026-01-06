#pragma once


#include <SDL_image.h>
#include <SDL_ttf.h>

#include <list> // maybe change to another container
#include <iostream>
#include <unordered_map>

#include "collison_handler.hpp"
#include "frame_renderer.hpp"
#include "event_handler.hpp"
#include "entity.hpp"

#include "player.hpp"
#include "enemy.hpp"


//Add music support later
class Game {
private:
    CollisionHandler *collisionHandler;
    FrameRenderer *FrameRenderer;
    EventHandler  *eventHandler;

    int windowWidth;
    int windowHeight;

    std::list<Entity*> entitesBuffer;

    std::unordered_map<std::string, TTF_Font*> fontsBuffer;
    std::unordered_map<std::string, Mix_Chunk*> soundBuffer;
    std::unordered_map<std::string, SDL_Texture*> texturesBuffer;

    //initialize game state
    void setup();

    void loadSound(const char* filePath, std::string soundKey);
    void loadImage(const char* imagePath, std::string textureKey);
    void loadFont(const char* fontPath, int fontSize, std::string fontKey); //remove fontSize

    void formatText(const char* text, std::string fontKey, SDL_Color fgColor, SDL_Color bgColor, std::string format, std::string textureKey);

    void freeSound(std::string soundKey);
    void freeSound(std::vector<std::string> soundKeys);
    void freeAllSounds();

    void freeTexture(std::string textureKey);
    void freeTexture(std::vector<std::string> textureKey);
    void freeAllTextures();

    void freeFont(std::string fontKey);
    void freeFont(std::vector<std::string> fontKey);
    void freeAllFonts();

public:
    Game(int W, int H);
    ~Game();

    void loopNormal();
    void loopAccelerated();
};