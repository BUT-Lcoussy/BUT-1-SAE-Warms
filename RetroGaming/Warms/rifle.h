#ifndef RIFLE_H
#define RIFLE_H

#include "weapon.h"

class Rifle : public Weapon {
public:
    Rifle();

    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}
};

#endif // RIFLE_H
