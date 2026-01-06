#pragma once 

#include "entity.hpp"
#include "bullet.hpp"
#include <algorithm>
#include <iostream>
#include <list>


class Player : public Entity {
private:
    int health;
    Vec2 speed;

    

public:
    //a reference to the Game class's entitiesBuffer 
    std::list<Entity*> *ptr_entities;

    Player(int h, int w, Vec2 pos, SDL_Texture* texture);
    ~Player();

    void takeDemage();
    void shoot();

    void onKeyDown() override;
    void onKeyPressed() override;
    void onCollision(Entity &other, const int type) override;
    bool update() override;
};