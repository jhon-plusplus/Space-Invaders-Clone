#pragma once

#include "utils.hpp"
#include "entity.hpp"
#include <cmath>


class Enemy : public Entity {
private:
    int x;
    int ampl, period, count;
    bool isAlive;
    
    Vec2 movement();
public:
    Enemy(Vec2 pos, int amplitude, int period);

    bool update() override;
    
    void onCollision(Entity &other, const int type) override;
};

