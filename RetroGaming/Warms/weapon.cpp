#include "weapon.h"
#include <cmath>
#include <QVector2D>
#include <QDebug>


Weapon::Weapon() {
    // Constructeur de Weapon
}


void Weapon::updateBullets(Terrain &terrain, Player &player, Player &dummy) {
    for (Bullet &bullet : bullets) {
        if (bullet.active) {
            bullet.x += bullet.dx;
            bullet.y += bullet.dy;

            if (terrain.isTileSolid(bullet.x, bullet.y)) {
                terrain.mineTiles(bullet.x, bullet.y, 2);
                bullet.active = false;
                qDebug() << "Bullet hit terrain at:" << bullet.x << bullet.y;
            }

            if (bullet.active && bullet.shooter != &player && checkCollisionWithPlayer(bullet, player)) {
                player.takingDamage(15, dummy, terrain);
                bullet.active = false;
                qDebug() << "Bullet hit player at:" << bullet.x << bullet.y;
            }

            if (bullet.active && bullet.shooter != &dummy && checkCollisionWithPlayer(bullet, dummy)) {
                dummy.takingDamage(15, dummy, terrain);
                bullet.active = false;
                qDebug() << "Bullet hit dummy at:" << bullet.x << bullet.y;
            }
        }
    }

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &b) { return !b.active; }), bullets.end());
}

bool Weapon::checkCollisionWithPlayer(Bullet &bullet, Player &player) {
    int playerX = player.getX();
    int playerY = player.getY();
    return (bullet.x >= playerX && bullet.x <= playerX + Player::WIDTH &&
            bullet.y >= playerY && bullet.y <= playerY + Player::HEIGHT);
}

void Weapon::drawBullets(QPainter &painter) {
    painter.setBrush(Qt::yellow);
    for (const Bullet &bullet : bullets) {
        if (bullet.active) {
            painter.drawRect(bullet.x, bullet.y, 5, 5);
        }
    }
}
