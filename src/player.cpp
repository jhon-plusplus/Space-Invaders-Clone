#include "include/player.hpp"


Player::Player(int h, int w, Vec2 pos, SDL_Texture* texture) : Entity(h, w, pos, texture) {
    health = 100;
    speed = {5, 0};
}

Player::~Player() {

}

bool Player::update() {
    return Entity::update();
}

void Player::shoot() {
    Entity *e = new Bullet(position + Vec2(20, 0));
    ptr_entities->push_back(e);
}

void Player::onKeyDown() {
    const Uint8* state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_SPACE] || state[SDL_SCANCODE_RETURN]) {
        shoot();
    }
}

void Player::onKeyPressed() {
    const Uint8* state = SDL_GetKeyboardState(NULL);
    
    if (state[SDL_SCANCODE_LEFT] || state[SDL_SCANCODE_A]) {
        position -= speed;
        position.x = max(position.x, 0); //better than check collision
    }
    else if (state[SDL_SCANCODE_RIGHT] || state[SDL_SCANCODE_D]) {
        position += speed;
        position.x = min(position.x, 1000 - rect.w); //better than check collision
    }
}

void Player::onCollision(Entity &other, const int type) {
    
}