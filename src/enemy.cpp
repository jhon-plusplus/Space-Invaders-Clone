#include "include/enemy.hpp"

Enemy::Enemy(Vec2 pos, int amplitude, int period) : Entity(50, 50, pos), ampl(amplitude), period(period) {
    isAlive = true;
    x = pos.x;
    count = 0;
}

bool Enemy::update() {
    Entity::update();
    
    position.x = x + (2*ampl/3.14) * asin(sin(2*3.14*count/period));
    count = (count + 1) % period;

    return isAlive;
}

void Enemy::onCollision(Entity &other, const int type) {
    isAlive = false;
}