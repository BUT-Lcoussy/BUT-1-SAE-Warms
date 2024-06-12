#ifndef PICKAXE_H
#define PICKAXE_H

#include "weapon.h"
#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>

class Pickaxe : public Weapon {
public:
    Pickaxe();

    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) override;
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) override;

private:
    QElapsedTimer mineCooldownTimer;
    QElapsedTimer placeCooldownTimer;

    const int mineCooldown = 150;
    const int placeCooldown = 150;
};

#endif // PICKAXE_H
