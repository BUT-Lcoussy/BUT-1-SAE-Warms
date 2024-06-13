#include "rocket.h"
#include <cmath>
#include <QDebug>
#include <QVector2D>

const double Rocket::GRAVITY = 0.025; // Constante de gravité ajustée

Rocket::Rocket() {
    shootCooldownTimer.start();
}

void Rocket::useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) {
    if (shooter.getRocketAmmo() > 0 && shootCooldownTimer.elapsed() >= BULLET_COOLDOWN) {
        double shooterX = shooter.getX() + Player::WIDTH / 2;
        double shooterY = shooter.getY() + Player::HEIGHT / 2;

        QVector2D direction(viseurX - shooterX, viseurY - shooterY);
        direction.normalize();
        direction *= BULLET_SPEED;

        Bullet bullet = {shooterX, shooterY, (direction.x()), (direction.y()), true, QElapsedTimer(), &shooter};
        bullet.timer.start();
        bullets.append(bullet);

        shooter.useRocket(); // Decrease rocket ammo by 1

        shootCooldownTimer.restart();
        qDebug() << "Shooting bullet at:" << viseurX << viseurY;
    }
}

void Rocket::updateBullets(Terrain &terrain, Player &player, Player &dummy) {
    for (Bullet &bullet : bullets) {
        if (bullet.active) {
            bullet.x += bullet.dx;
            bullet.y += bullet.dy;
            bullet.dy += GRAVITY; // Appliquer la gravité ajustée à la balle

            // Vérifiez les collisions avec le terrain
            if (terrain.checkCollision(bullet.x, bullet.y)) {
                terrain.mineTiles(bullet.x, bullet.y, 8);
                bullet.active = false;
                qDebug() << "Bullet hit terrain at:" << bullet.x << bullet.y;
            }

            // Vérifiez les collisions avec le joueur
            if (bullet.active && bullet.shooter != &player && checkCollisionWithPlayer(bullet, player)) {
                player.takingDamage(70, player, terrain);
                terrain.mineTiles(bullet.x, bullet.y, 7);
                bullet.active = false;
                qDebug() << "Bullet hit player at:" << bullet.x << bullet.y;
            }

            // Vérifiez les collisions avec le dummy
            if (bullet.active && bullet.shooter != &dummy && checkCollisionWithPlayer(bullet, dummy)) {
                dummy.takingDamage(70, dummy, terrain);
                terrain.mineTiles(bullet.x, bullet.y, 7);
                bullet.active = false;
                qDebug() << "Bullet hit dummy at:" << bullet.x << bullet.y;
            }
        }
    }

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &b) { return !b.active; }), bullets.end());
}

bool Rocket::checkCollisionWithPlayer(Bullet &bullet, Player &player) {
    int playerX = player.getX();
    int playerY = player.getY();
    return (bullet.x >= playerX && bullet.x <= playerX + Player::WIDTH &&
            bullet.y >= playerY && bullet.y <= playerY + Player::HEIGHT);
}

void Rocket::drawBullets(QPainter &painter) {
    painter.setBrush(Qt::yellow);
    for (const Bullet &bullet : bullets) {
        if (bullet.active) {
            painter.drawRect(bullet.x, bullet.y, 5, 5);
        }
    }
}
