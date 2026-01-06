#pragma once 

#include "entity.hpp"
#include <list>


class CollisionHandler {
private:

    static bool checkCollision_AABB(const Entity &a, const Entity &b);

    //we need to change some things for this to work properly
    //maybe use something like "window frame/window rect" instead of this methods
    static bool checkCollision_LeftWindowBorder(const Entity &a);
    static bool checkCollision_RightWindowBorder(const Entity &a, int winWidth);
    static bool checkCollision_TopWindowBorder(const Entity &a);
    static bool checkCollision_BottomWindowBorder(const Entity &a, int winHeight);
public:
    
    //collision check method version 1.0
    //only used in the normal loop 
    void checkCollisions(std::list<Entity*> &entities, int winW, int winH);
};