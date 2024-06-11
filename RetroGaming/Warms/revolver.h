#ifndef REVOLVER_H
#define REVOLVER_H

#include "weapon.h"

class Revolver : public Weapon {
public:
    Revolver();

    void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override {}
};

#endif // REVOLVER_H
