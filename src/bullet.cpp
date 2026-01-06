#include "include/bullet.hpp"

Bullet::Bullet(Vec2 pos) : Entity(20, 10, pos) {
    isAlive = true;
    speed = {0,5};
}


/* Question, should position be update before or after
// Entity::update? it can lead to problems?*/
bool Bullet::update() {
    Entity::update();
    position -= speed;

    if (position.y + rect.h <= 0) { 
        isAlive = false;
    }
    return isAlive;
}

void Bullet::onCollision(Entity &entity, int type) {
    Enemy *en = dynamic_cast<Enemy*>(&entity);
    if (en) {
        isAlive = false;
    }
}