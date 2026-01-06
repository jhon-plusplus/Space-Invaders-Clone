#pragma once

#include "entity.hpp"
#include "enemy.hpp"

class Bullet : public Entity {
private:
    Vec2 speed;
    bool isAlive;
    
public:
    Bullet(Vec2 pos);
    
    bool update() override;
    void onCollision(Entity &entity, int type) override;
};