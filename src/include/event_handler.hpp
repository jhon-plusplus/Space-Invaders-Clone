#pragma once

#include <SDL.h>
#include <unordered_map>
#include <vector>
#include <functional>
#include "entity.hpp"

/* This class may have some issue in the future */
// it only holds a reference to the entities
// if an entity is deleted but not unbound from the event handler the program may crash
// maybe use weak_ptr instead of raw pointer

class EventHandler {
private:
    SDL_Event event;

    void call(int type, std::function<void(Entity*)> lambda);
    
    void resolveMouseButtonDown(SDL_Event &event);
    void resolveMouseButtonUp(SDL_Event &event);
    void resolveMouseMotion(SDL_Event &event);
    void resolveKeyDown(SDL_Scancode &scancode);
    void resolveKeyUp(SDL_Scancode &scancode);

    //smart poiters may be used here
    //be aware that you are goona use it inside of a map
    std::unordered_multimap<int, Entity*> listeners;

public:
    bool EVENT_Quit;
   
    EventHandler();
    ~EventHandler();

    void bindListener(Entity &entity, std::vector<int> types);
    void unbindListener(Entity &entity, std::vector<int> types);
    
    void checkEvents();
};