#include "gravitysystem.h"



GravitySystem::GravitySystem() {}

void GravitySystem::applyGravity(int &verticalSpeed, bool &onGround, int &y, int playerHeight, int groundHeight) {
    verticalSpeed += GRAVITY;
    int newY = y + verticalSpeed;

    if (newY >= groundHeight - playerHeight) {
        y = groundHeight - playerHeight;
        verticalSpeed = 0;
        onGround = true;
    } else {
        y = newY;
        onGround = false;
    }
}
