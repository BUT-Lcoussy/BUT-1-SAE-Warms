#include "revolver.h"
#include <QVector2D>
#include <QDebug>

Revolver::Revolver() {
    bulletSpeed = 10;
    bulletCooldown = 500;
    shootCooldownTimer.start();
}

void Revolver::useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) {
    if (shootCooldownTimer.elapsed() >= bulletCooldown) {
        int shooterX = shooter.getX() + Player::WIDTH / 2;
        int shooterY = shooter.getY() + Player::HEIGHT / 2;

        QVector2D direction(viseurX - shooterX, viseurY - shooterY);
        direction.normalize();
        direction *= bulletSpeed;

        Bullet bullet = {shooterX, shooterY, static_cast<int>(direction.x()), static_cast<int>(direction.y()), true, QElapsedTimer(), &shooter};
        bullet.timer.start();
        bullets.append(bullet);

        shootCooldownTimer.restart();
        qDebug() << "Shooting bullet at:" << viseurX << viseurY;
    }
}
