#include "include/event_handler.hpp"

#include <iostream>

EventHandler::EventHandler() {
    EVENT_Quit = false;
}

EventHandler::~EventHandler() {
    listeners.clear();
}

// I think is better to handling keyboard events in the entity
// class with get keyboard event, im only handling mouse event here cause
// of some bugs regard to touchpads

void EventHandler::checkEvents() {
    while (SDL_PollEvent(&event)) {

        switch(event.type) {
            case SDL_QUIT:
                EVENT_Quit = true;
                break;
            case SDL_KEYDOWN:
                resolveKeyDown(event.key.keysym.scancode);
                break;
            case SDL_KEYUP:
                resolveKeyUp(event.key.keysym.scancode);
                break;
            case SDL_MOUSEMOTION:

                break;
            case SDL_MOUSEWHEEL:

                break;
            case SDL_MOUSEBUTTONDOWN:
                resolveMouseButtonDown(event);
                break;
            case SDL_MOUSEBUTTONUP:
                resolveMouseButtonUp(event);
                break;
            default:
                break;
        }
    }
}

void EventHandler::call(int type, std::function<void(Entity*)> lambda) {
    auto range = listeners.equal_range(type);
    for (auto it = range.first; it != range.second; it++) {

        Entity *entity = it->second;
        lambda(entity);
    }
}


/* ----------------------------------------------------------------------- */


void EventHandler::resolveMouseButtonDown(SDL_Event &event) {
    switch (event.button.button) {
        case SDL_BUTTON_LEFT: {
            
            call(LISTEN_ON_LEFT_MOUSE_BUTTON_DOWN, 
                [](Entity* entity) { entity->onLeftMouseButtonDown(); }
            );
            call(LISTEN_ON_LEFT_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setLeftMouseButtonPressed(true); }
            );
            
            break;
        }
        case SDL_BUTTON_RIGHT: {
            
            call(LISTEN_ON_RIGHT_MOUSE_BUTTON_DOWN, 
                [](Entity* entity) { entity->onRightMouseButtonDown(); }
            );
            call(LISTEN_ON_RIGHT_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setRightMouseButtonPressed(true); }
            );

            break;
        }
        case SDL_BUTTON_MIDDLE: {
            
            call(LISTEN_ON_MIDDLE_MOUSE_BUTTON_DOWN, 
                [](Entity* entity) { entity->onMiddleMouseButtonDown(); }
            );
            call(LISTEN_ON_MIDDLE_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setMiddleMouseButtonPressed(true); }
            );


            break;
        }
    }
}

void EventHandler::resolveMouseButtonUp(SDL_Event &event) {
    switch (event.button.button) {
        case SDL_BUTTON_LEFT: {
            
            call(LISTEN_ON_LEFT_MOUSE_BUTTON_UP, 
                [](Entity* entity) { entity->onLeftMouseButtonUp(); }
            );
            call(LISTEN_ON_LEFT_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setLeftMouseButtonPressed(false); }
            );
            
            break;
        }
        case SDL_BUTTON_RIGHT: {
            
            call(LISTEN_ON_RIGHT_MOUSE_BUTTON_UP, 
                [](Entity* entity) { entity->onRightMouseButtonUp(); }
            );
            call(LISTEN_ON_RIGHT_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setRightMouseButtonPressed(false); }
            );

            break;
        }
        case SDL_BUTTON_MIDDLE: {
            
            call(LISTEN_ON_MIDDLE_MOUSE_BUTTON_UP, 
                [](Entity* entity) { entity->onMiddleMouseButtonUp(); }
            );
            call(LISTEN_ON_MIDDLE_MOUSE_BUTTON_PRESSED, 
                [](Entity* entity) { entity->setMiddleMouseButtonPressed(false); }
            );


            break;
        }
    }
}

void EventHandler::resolveKeyDown(SDL_Scancode &scancode) {
    call(LISTEN_ON_KEY_DOWN, 
        [](Entity* entity) { entity->onKeyDown(); }
    );
    call(LISTEN_ON_KEY_PRESSED, 
        [](Entity* entity) { entity->setKeyPressed(true); }
    );
}

void EventHandler::resolveKeyUp(SDL_Scancode &scancode) {
    call(LISTEN_ON_KEY_UP, 
        [](Entity* entity) { entity->onKeyUp(); }
    );
    call(LISTEN_ON_KEY_PRESSED, 
        [](Entity* entity) { entity->setKeyPressed(false); }
    );
}

void EventHandler::bindListener(Entity &entity, std::vector<int> types) {
    for (int type : types ) {
        listeners.insert({type, &entity});
    }
}


void EventHandler::unbindListener(Entity &entity, std::vector<int> types) {
    for (int type : types) {

        auto range = listeners.equal_range(type);
        for (auto it = range.first ; it != range.second; ) {
            
            Entity *e = (*it).second;
            // check if both points to the same memory postion
            (e == &entity) ? it = listeners.erase(it) : it++;
        }
    }
}