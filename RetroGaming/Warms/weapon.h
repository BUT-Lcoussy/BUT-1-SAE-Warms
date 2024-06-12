#ifndef WEAPON_H
#define WEAPON_H

#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>
#include <QPainter>
#include <QVector>
#include <QDebug>

class Weapon {
public:
    Weapon();
    virtual ~Weapon() = default;

    virtual void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) = 0;
    virtual void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) = 0;
    void updateBullets(Terrain &terrain, Player &player, Player &dummy);
    void drawBullets(QPainter &painter);

protected:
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

    int bulletSpeed;
    int bulletCooldown;
};

#endif // WEAPON_H
