#ifndef REVOLVER_H
#define REVOLVER_H

#include "weapon.h"
#include <QVector>
#include <QElapsedTimer>

struct Bullet {
    int x, y;
    int dx, dy;
    bool active;
    QElapsedTimer timer;
};

class Revolver : public Weapon {
public:
    Revolver();
    void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) override;
    void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) override {}

    void updateBullets(Terrain &terrain);
    void drawBullets(QPainter &painter);

private:
    QVector<Bullet> bullets;
    QElapsedTimer shootCooldownTimer;
    static const int BULLET_SPEED = 30;
    static const int BULLET_COOLDOWN = 500;
};

#endif // REVOLVER_H
