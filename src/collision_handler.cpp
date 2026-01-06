#include "include/collison_handler.hpp"


void CollisionHandler::checkCollisions(std::list<Entity*> &entities, int winW, int winH) {

    for (auto it = entities.begin(); it != entities.end(); it++) {

        for (auto jt = std::next(it); jt != entities.end(); jt++) {
            if (checkCollision_AABB(**it, **jt)) {
                (*it)->onCollision(**jt, COLLISION_AABB);
                (*jt)->onCollision(**it, COLLISION_AABB);
            }   
        }
       
        //right and bottom need some fixes
        if (checkCollision_LeftWindowBorder(**it)) {
            (*it)->onCollision(**it, COLLISION_LEFT_WINDOW_BORDER);
            
        }
        if (checkCollision_RightWindowBorder(**it, winW)) {
            (*it)->onCollision(**it, COLLISION_RIGHT_WINDOW_BORDER);
        }
        if (checkCollision_TopWindowBorder(**it)) {
            (*it)->onCollision(**it, COLLISION_TOP_WINDOW_BORDER);
        }
        if (checkCollision_BottomWindowBorder(**it, winH)) {
            (*it)->onCollision(**it, COLLISION_BOTTOM_WINDOW_BORDER);
        }

    }
}

bool CollisionHandler::checkCollision_AABB(const Entity &a, const Entity &b) {
    return SDL_HasIntersection(&a.rect, &b.rect);
}

bool CollisionHandler::checkCollision_LeftWindowBorder(const Entity &a) {
    return (a.rect.x <= 0);
}

bool CollisionHandler::checkCollision_RightWindowBorder(const Entity &a, int winWidth) {
    return (a.rect.x + a.rect.w >= winWidth);
}

bool CollisionHandler::checkCollision_TopWindowBorder(const Entity &a) {
    return (a.rect.y <= 0);
}

bool CollisionHandler::checkCollision_BottomWindowBorder(const Entity &a, int winHeight) {
    return (a.rect.y + a.rect.h >= winHeight);
}
