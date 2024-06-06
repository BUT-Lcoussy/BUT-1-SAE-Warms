#include "revolver.h"
#include <cmath>
#include <QDebug>
#include <QVector2D>


Revolver::Revolver() {
    shootCooldownTimer.start();
}


void Revolver::useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) {
    if (shootCooldownTimer.elapsed() >= BULLET_COOLDOWN) {
        int playerX = player.getX() + Player::WIDTH / 2;
        int playerY = player.getY() + Player::HEIGHT / 2;

        QVector2D direction(mouseX - playerX, mouseY - playerY);
        direction.normalize();
        direction *= BULLET_SPEED;

        Bullet bullet = {playerX, playerY, static_cast<int>(direction.x()), static_cast<int>(direction.y()), true, QElapsedTimer()};
        bullet.timer.start();
        bullets.append(bullet);

        shootCooldownTimer.restart();
        qDebug() << "Shooting bullet at:" << mouseX << mouseY;
    }
}

void Revolver::updateBullets(Terrain &terrain) {
    for (Bullet &bullet : bullets) {
        if (bullet.active) {
            bullet.x += bullet.dx;
            bullet.y += bullet.dy;

            if (terrain.isTileSolid(bullet.x, bullet.y)) {
                terrain.mineTiles(bullet.x, bullet.y, 2);
                bullet.active = false;
                qDebug() << "Bullet hit terrain at:" << bullet.x << bullet.y;
            }
        }
    }

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &b) { return !b.active; }), bullets.end());
}

void Revolver::drawBullets(QPainter &painter) {
    painter.setBrush(Qt::yellow);
    for (const Bullet &bullet : bullets) {
        if (bullet.active) {
            painter.drawRect(bullet.x, bullet.y, 5, 5);
        }
    }
}
