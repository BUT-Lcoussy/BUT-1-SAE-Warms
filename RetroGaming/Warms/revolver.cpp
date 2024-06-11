#include "revolver.h"
#include <QVector2D>

Revolver::Revolver() {
    bulletSpeed = 10;
    bulletCooldown = 500;
    shootCooldownTimer.start();
}

void Revolver::useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &shooter, Player &target) {
    if (shootCooldownTimer.elapsed() >= bulletCooldown) {
        int shooterX = shooter.getX() + Player::WIDTH / 2;
        int shooterY = shooter.getY() + Player::HEIGHT / 2;

        QVector2D direction(mouseX - shooterX, mouseY - shooterY);
        direction.normalize();
        direction *= bulletSpeed;

        Bullet bullet = {shooterX, shooterY, static_cast<int>(direction.x()), static_cast<int>(direction.y()), true, QElapsedTimer(), &shooter};
        bullet.timer.start();
        bullets.append(bullet);

        shootCooldownTimer.restart();
        qDebug() << "Shooting bullet at:" << mouseX << mouseY;
    }
}
