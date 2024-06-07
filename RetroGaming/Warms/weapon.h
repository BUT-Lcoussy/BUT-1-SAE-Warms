#ifndef WEAPON_H
#define WEAPON_H

#include <QWidget>
#include <QMouseEvent>
#include "terrain.h"
#include "player.h"

class Weapon {
public:
    virtual void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) = 0;
    virtual void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) = 0;
};

#endif // WEAPON_H
