#ifndef RIFLE_H
#define RIFLE_H

#include "weapon.h"

class Rifle : public Weapon {
public:
    Rifle();

    void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override {}
};

#endif // RIFLE_H
