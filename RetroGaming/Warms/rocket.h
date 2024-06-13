#ifndef ROCKET_H
#define ROCKET_H

#include "weapon.h"
#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>
#include <QPainter>
#include <QVector>

class Rocket : public Weapon {
public:
    Rocket();

    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}
    void updateBullets(Terrain &terrain, Player &player, Player &dummy);
    void drawBullets(QPainter &painter);

private:
    struct Bullet {
        double x, y;
        double dx, dy;
        bool active;
        QElapsedTimer timer;
        Player* shooter;
    };

    QVector<Bullet> bullets;
    QElapsedTimer shootCooldownTimer;

    bool checkCollisionWithPlayer(Bullet &bullet, Player &player);

    static const int BULLET_SPEED = 10;
    static const int BULLET_COOLDOWN = 3000;
    static const double GRAVITY;
};

#endif // ROCKET_H
