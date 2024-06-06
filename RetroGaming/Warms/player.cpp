#include "player.h"
#include <QPainter>
#include <QImage>
#include <cmath>

Player::Player(int startX, int startY, const QPixmap& imageLeft, const QPixmap& imageRight, int life)
    : x(startX), y(startY), verticalSpeed(0), onGround(false),
    facingRight(true), playerImageLeft(imageLeft), playerImageRight(imageRight), itsLife(life) {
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
    if (newX >= 0 && !checkTerrainCollision(newX, y, terrain)) {  // Vérifier les limites gauche
        x = newX;
    }
}

void Player::moveRight(Terrain &terrain) {
    int newX = x + 5;
    facingRight = true;
    if (newX + WIDTH <= terrain.getWidth() && !checkTerrainCollision(newX, y, terrain)) {  // Vérifier les limites droite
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

    if (newY >= groundHeight - HEIGHT) {  // Vérifier les limites bas
        y = groundHeight - HEIGHT;
        verticalSpeed = 0;
        onGround = true;
    } else if (newY <= 0) {  // Vérifier les limites haut
        y = 0;
        verticalSpeed = 0;
        onGround = false;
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

int Player::getItsLife() {
    return this->itsLife;
}

int Player::getItsKills() {
    return this->itsKills;
}

int Player::getItsDeath() {
    return this->itsDeath;
}

bool Player::getItsVictory() {
    return this->itsVictory;
}

void Player::setItsLife(int life) {
    this->itsLife = life;
}

void Player::setItsKills(int nbKills) {
    this->itsKills = nbKills;
}

void Player::setItsDeath(int nbDeath) {
    this->itsDeath = nbDeath;
}

void Player::setItsVictory(bool victory) {
    this->itsVictory = victory;
}

void Player::takingDamage(int damage, Player ennemi) {
    if (this->isDead(damage)) {
        this->die(ennemi);
    } else {
        this->setItsLife(getItsLife()-damage);
    }
}

bool Player::isDead(int damage) {
    if (this->itsLife-damage > 0) {
        return false;
    } else {
        return true;
    }
}

void Player::die(Player ennemi) {
    if (this->itsDeath < 3) {
        this->itsDeath++;
        ennemi.itsKills++;

    }
    if (this->itsDeath = 3) {
        ennemi.itsVictory = true;
    }
}
