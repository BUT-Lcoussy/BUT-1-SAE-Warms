#ifndef REVOLVER_H
#define REVOLVER_H

#include "weapon.h"
#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>
#include <QPainter>
#include <QVector>

class Revolver : public Weapon {
public:
    Revolver();

    void useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) override {}
    void updateBullets(Terrain &terrain, Player &player, Player &dummy);
    void drawBullets(QPainter &painter);

private:
    struct Bullet {
        int x, y;
        int dx, dy;
        bool active;
        QElapsedTimer timer;
        Player* shooter;
    };

    QVector<Bullet> bullets;
    QElapsedTimer shootCooldownTimer;

    bool checkCollisionWithPlayer(Bullet &bullet, Player &player);

    static const int BULLET_SPEED = 10;
    static const int BULLET_COOLDOWN = 1000; // 1 second
};

#endif // REVOLVER_H
