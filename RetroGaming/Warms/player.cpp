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

void Player::moveLeft(Terrain &terrain) {
    int newX = x - 5;
    facingRight = false;
    if (!checkTerrainCollision(newX, y, terrain)) {
        x = newX;
    }
}

void Player::moveRight(Terrain &terrain) {
    int newX = x + 5;
    facingRight = true;
    if (!checkTerrainCollision(newX, y, terrain)) {
        x = newX;
    }
}

void Player::jump() {
    if (onGround) {
        verticalSpeed = -JUMP_STRENGTH;
        onGround = false;
    }
}

void Player::applyGravity(int groundHeight, Terrain &terrain) {
    verticalSpeed += GRAVITY;
    int newY = y + verticalSpeed;

    if (newY >= groundHeight - HEIGHT) {
        y = groundHeight - HEIGHT;
        verticalSpeed = 0;
        onGround = true;
    } else {
        if (!checkTerrainCollision(x, newY, terrain)) {
            y = newY;
            onGround = false;
        } else {
            verticalSpeed = 0;
            onGround = true;
        }
    }
}
bool Player::checkTerrainCollision(int newX, int newY, Terrain &terrain) {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            if (terrain.isTileSolid(newX + i, newY + j)) {
                return true;
            }
        }
    }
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

void Player::playerHit(int damage) {
    health -= damage;
    if (health <= 0) {
        // Player is dead, handle accordingly
        qDebug() << "Player is dead";
    } else {
        qDebug() << "Player hit: " << health << " HP remaining";
    }
}
