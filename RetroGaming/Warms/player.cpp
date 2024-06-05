#include "player.h"
#include <QPainter>
#include <QImage>
#include <cmath>

Player::Player(int startX, int startY, const QPixmap& imageLeft, const QPixmap& imageRight)
    : x(startX), y(startY), verticalSpeed(0), onGround(false),
    facingRight(true), playerImageLeft(imageLeft), playerImageRight(imageRight) {
    if (playerImageLeft.isNull() || playerImageRight.isNull()) {
        playerImageLeft = QPixmap(":/images/images/player_left.png");
        playerImageRight = QPixmap(":/images/images/player_right.png");
        if (playerImageLeft.isNull() || playerImageRight.isNull()) {
            qDebug() << "Failed to load player images";
        }
    }
}

// --------------------------------------- déplacement --------------------------------------- //

//gauche
void Player::moveLeft() {
    int newX = x - 5;
    facingRight = false;
    if (!checkTerrainCollision(newX, y)) {
        x = newX;
    }
}

//droite
void Player::moveRight() {
    int newX = x + 5;
    facingRight = true;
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
    if (facingRight) {
        painter.drawPixmap(x, y, WIDTH, HEIGHT, playerImageRight);
    } else {
        painter.drawPixmap(x, y, WIDTH, HEIGHT, playerImageLeft);
    }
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
