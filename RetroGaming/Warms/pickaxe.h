#ifndef PICKAXE_H
#define PICKAXE_H

#include "weapon.h"

class Pickaxe : public Weapon {
public:
    void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) override;
    void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) override;
};

#endif // PICKAXE_H
