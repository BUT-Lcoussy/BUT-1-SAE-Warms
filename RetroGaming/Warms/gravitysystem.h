#ifndef GRAVITYSYSTEM_H
#define GRAVITYSYSTEM_H

class GravitySystem {
public:
    GravitySystem();
    void applyGravity(int &verticalSpeed, bool &onGround, int &y, int playerHeight, int groundHeight);
    static const int GRAVITY = 15;
    static const int JUMP_STRENGTH = 10;
};

#endif // GRAVITYSYSTEM_H
