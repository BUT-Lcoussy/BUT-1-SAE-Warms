#include "player.h"
#include <QPainter>
#include <QImage>
#include <cmath>

Player::Player(int startX, int startY, const QPixmap& image)
    : x(startX), y(startY), verticalSpeed(0), onGround(false), playerImage(image) {
    if (playerImage.isNull()) {
        playerImage = QPixmap(":/images/images/player.png");
        if (playerImage.isNull()) {
            qDebug() << "Failed to load player image";
        }
    }
}

// --------------------------------------- déplacement --------------------------------------- //

//gauche
void Player::moveLeft() {
    int newX = x - 5;
    if (!checkTerrainCollision(newX, y)) {
        x = newX;
    }
}

//droite
void Player::moveRight() {
    int newX = x + 5;
    if (!checkTerrainCollision(newX, y)) {
        x = newX;
    }
}

//saut
void Player::jump() {
    if (onGround) {
        verticalSpeed = -JUMP_STRENGTH;
        onGround = false;
    }
}

//gravité
void Player::applyGravity(int groundHeight) {
    verticalSpeed += GRAVITY;
    int newY = y + verticalSpeed;

    if (newY >= groundHeight - HEIGHT) {
        y = groundHeight - HEIGHT;
        verticalSpeed = 0;
        onGround = true;
    } else {
        y = newY;
        onGround = false;
    }
}

bool Player::checkTerrainCollision(int newX, int newY)
{
    return false;
}

void Player::setOnGround(bool onGround) {
    this->onGround = onGround;
}

void Player::draw(QPainter &painter) {
    painter.drawPixmap(x, y, WIDTH, HEIGHT, playerImage);
}

int Player::getX() const {
    return x;
}

int Player::getY() const {
    return y;
}

void Player::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

int Player::getVerticalSpeed() const {
    return verticalSpeed;
}

void Player::setVerticalSpeed(int speed) {
    verticalSpeed = speed;
}
