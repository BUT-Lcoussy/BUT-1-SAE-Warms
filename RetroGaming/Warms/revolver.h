#ifndef REVOLVER_H
#define REVOLVER_H

#include "weapon.h"

class Revolver : public Weapon {
public:
    Revolver();

    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}
};

#endif // REVOLVER_H
