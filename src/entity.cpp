#include "include/entity.hpp"

Entity::Entity(int rectH, int rectW, Vec2 position, SDL_Texture *texture, SDL_Color color) : position(position) {
    rect.h = rectH;
    rect.w = rectW;
    rect.x = position.x;
    rect.y = position.y;

    EVENT_KeyPressed = 0;
    EVENT_LeftMouseButtonPressed = false;
    EVENT_RightMouseButtonPressed = false;
    EVENT_MiddleMouseButtonPressed = false;
    
    this->texture = texture;
    this->color = color;
}

Entity::~Entity() {
   
}

void Entity::playSound(std::string key) {
    if (sounds.find(key) == sounds.end()) {
        std::cerr << "sound " << key << " : not found\n";
        return;
    }
    Mix_Sound &s = sounds[key];

    if(!Mix_Playing(s.channel)) 
        Mix_PlayChannel(s.channel, s.sound, 0);
}

void Entity::bindSound(std::string key, int channel, Mix_Chunk *sound) {
    if (sounds.find(key) != sounds.end()) {
        std::cerr << "sound " << key << " already in use\n";
        return;
    }
    
    sounds.emplace(key, Mix_Sound(channel, sound));
}


void Entity::setKeyPressed(bool flag) {
    flag ? EVENT_KeyPressed++ : EVENT_KeyPressed--;
    EVENT_KeyPressed = std::max(0, EVENT_KeyPressed);
}

void Entity::setLeftMouseButtonPressed(bool flag) {
    EVENT_LeftMouseButtonPressed = flag;
}

void Entity::setRightMouseButtonPressed(bool flag) {
    EVENT_RightMouseButtonPressed = flag;
}

void Entity::setMiddleMouseButtonPressed(bool flag) {
    EVENT_MiddleMouseButtonPressed = flag;
}

// maybe merge every mouse event in a sigle one
bool Entity::update() {
    if (EVENT_LeftMouseButtonPressed) {
        onLeftMouseButtonPressed();
    }
    if (EVENT_RightMouseButtonPressed) {
        onRightMouseButtonPressed();
    }
    if (EVENT_MiddleMouseButtonPressed) {
        onMiddleMouseButtonPressed();
    }
    if (EVENT_KeyPressed > 0) {
        onKeyPressed();
    }
    //added
    rect.x = position.x;
    rect.y = position.y;
    return true;
}

void Entity::onMouseMotion(int &x, int &y) {}

void Entity::onLeftMouseButtonPressed() {}
void Entity::onRightMouseButtonPressed() {}
void Entity::onMiddleMouseButtonPressed() {}

void Entity::onLeftMouseButtonDown() {}
void Entity::onRightMouseButtonDown() {}
void Entity::onMiddleMouseButtonDown() {}

void Entity::onLeftMouseButtonUp() {}
void Entity::onRightMouseButtonUp() {}
void Entity::onMiddleMouseButtonUp() {}

void Entity::onKeyPressed() {}
void Entity::onKeyDown() {}
void Entity::onKeyUp() {}

void Entity::onCollision(Entity &other, const int type) {}