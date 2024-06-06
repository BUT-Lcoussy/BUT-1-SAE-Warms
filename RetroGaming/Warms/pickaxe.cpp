#include "pickaxe.h"
#include <cmath>
#include <QDebug>

Pickaxe::Pickaxe() {
    mineCooldownTimer.start();
    placeCooldownTimer.start();
}

void Pickaxe::useLeftClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) {
    if (mineCooldownTimer.elapsed() >= mineCooldown) {
        int playerX = player.getX() + Player::WIDTH / 2;
        int playerY = player.getY() + Player::HEIGHT / 2;
        int distance = std::sqrt(std::pow(mouseX - playerX, 2) + std::pow(mouseY - playerY, 2));
        int miningRadius = 30;
        int maxDistance = 100;

        if (distance <= maxDistance) {
            terrain.mineTiles(mouseX, mouseY, miningRadius / Terrain::TILE_SIZE);
            qDebug() << "Mining tiles at:" << mouseX << mouseY;
            mineCooldownTimer.restart(); // Reset the cooldown timer
        }
    }
}

void Pickaxe::useRightClick(Terrain &terrain, int mouseX, int mouseY, Player &player, Player &dummy) {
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
        int distance = std::sqrt(std::pow(mouseX - playerCenterX, 2) + std::pow(mouseY - playerCenterY, 2));
        int placingRadius = 30;
        int maxDistance = 100;

        if (distance <= maxDistance) {
            terrain.placeTiles(mouseX, mouseY, placingRadius / Terrain::TILE_SIZE, playerX, playerY, playerWidth, playerHeight, enemyX, enemyY);
            qDebug() << "Placing tiles at:" << mouseX << mouseY;
            placeCooldownTimer.restart(); // Reset the cooldown timer
        }
    }
}
