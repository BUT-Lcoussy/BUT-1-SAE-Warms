#include "pickaxe.h"
#include <cmath>
#include <QDebug>

Pickaxe::Pickaxe() {
    mineCooldownTimer.start();
    placeCooldownTimer.start();
}

void Pickaxe::useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) {
    if (mineCooldownTimer.elapsed() >= mineCooldown) {
        int playerX = player.getX() + Player::WIDTH / 2;
        int playerY = player.getY() + Player::HEIGHT / 2;
        int distance = std::sqrt(std::pow(viseurX - playerX, 2) + std::pow(viseurY - playerY, 2));
        int miningRadius = 30;
        int maxDistance = 100;

        if (distance <= maxDistance) {
            terrain.mineTiles(viseurX, viseurY, miningRadius / Terrain::TILE_SIZE);
            qDebug() << "Mining tiles at:" << viseurX << viseurY;
            mineCooldownTimer.restart(); // Reset the cooldown timer
        }
    }
}

void Pickaxe::useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) {
    if (placeCooldownTimer.elapsed() >= placeCooldown) {
        int playerX = player.getX();
        int playerY = player.getY();
        int playerWidth = Player::WIDTH;
        int playerHeight = Player::HEIGHT;

        int enemyX = dummy.getX();
        int enemyY = dummy.getY();
        int enemyWidth = Player::WIDTH;
        int enemyHeight = Player::HEIGHT;

        int playerCenterX = playerX + playerWidth / 2;
        int playerCenterY = playerY + playerHeight / 2;
        int distance = std::sqrt(std::pow(viseurX - playerCenterX, 2) + std::pow(viseurY - playerCenterY, 2));
        int placingRadius = 30;
        int maxDistance = 100;

        if (distance <= maxDistance) {
            terrain.placeTiles(viseurX, viseurY, placingRadius / Terrain::TILE_SIZE, playerX, playerY, playerWidth, playerHeight, enemyX, enemyY);
            qDebug() << "Placing tiles at:" << viseurX << viseurY;
            placeCooldownTimer.restart(); // Reset the cooldown timer
        }
    }
}
