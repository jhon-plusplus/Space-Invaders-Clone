#pragma once 

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <functional>
#include <unordered_map>
#include "utils.hpp"
#include "vec2.hpp"

struct Mix_Sound {
    int channel;
    Mix_Chunk *sound;

    Mix_Sound() : channel(-1), sound(nullptr) {}
    Mix_Sound(int c, Mix_Chunk *s) : channel(c), sound(s) {}
};

class Entity {
protected:
    Vec2 position;
    int channel;

    int EVENT_KeyPressed;
    bool EVENT_LeftMouseButtonPressed;
    bool EVENT_RightMouseButtonPressed;
    bool EVENT_MiddleMouseButtonPressed;

    std::unordered_map<std::string, Mix_Sound> sounds;

    virtual void onLeftMouseButtonPressed();
    virtual void onRightMouseButtonPressed();
    virtual void onMiddleMouseButtonPressed();

public:
    SDL_Texture *texture;
    SDL_Color color;
    SDL_Rect rect;

    Entity(
        int rectH, 
        int rectW, 
        Vec2 position, 
        SDL_Texture *texture = NULL,
        SDL_Color color = SDL_COLOR_BLACK
    );
    virtual ~Entity();

    void playSound(std::string key);
    void bindSound(std::string key, int channel, Mix_Chunk *sound);

    void setKeyPressed(bool flag);
    void setLeftMouseButtonPressed(bool flag);
    void setRightMouseButtonPressed(bool flag);
    void setMiddleMouseButtonPressed(bool flag);

    virtual void onMouseMotion(int &x, int &y);

    virtual void onLeftMouseButtonDown();
    virtual void onRightMouseButtonDown();
    virtual void onMiddleMouseButtonDown();

    virtual void onLeftMouseButtonUp();
    virtual void onRightMouseButtonUp();
    virtual void onMiddleMouseButtonUp();

    //scancode parameter can be removed,
    //get the state of all keys inside the method as another way
    virtual void onKeyPressed();
    virtual void onKeyDown();
    virtual void onKeyUp();

    virtual void onCollision(Entity &other, const int type);

    //True if its alive, false otherwise
    virtual bool update();
};