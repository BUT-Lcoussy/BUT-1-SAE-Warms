#include "player.h"
#include <QPainter>
#include <QImage>
#include <cmath>
#include <QRandomGenerator>
#include <iostream>


Player::Player(int startX, int startY, const QPixmap& imageLeft, const QPixmap& imageRight, int life)
    : x(startX), y(startY), verticalSpeed(0), onGround(false),
    facingRight(true), playerImageLeft(imageLeft), playerImageRight(imageRight), itsLife(life) {
    if (playerImageLeft.isNull() || playerImageRight.isNull()) {
        playerImageLeft = QPixmap(":/images/images/player_left.png");
        playerImageRight = QPixmap(":/images/images/player_right.png");
        if (playerImageLeft.isNull() || playerImageRight.isNull()) {
            std::cout << "Failed to load player images" << std::endl;
        }
    }
}

// --------------------------------------- déplacement --------------------------------------- //

void Player::moveLeft(Terrain &terrain) {
    int newX = x - this->itsHorizontalSpeed;
    facingRight = false;
    if (newX >= 0 && !checkTerrainCollision(newX, y, terrain)) {
        x = newX;
    }
}

void Player::moveRight(Terrain &terrain) {
    int newX = x + this->itsHorizontalSpeed;
    facingRight = true;
    if (newX + WIDTH <= terrain.getWidth() && !checkTerrainCollision(newX, y, terrain)) {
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
    } else if (newY <= 0) {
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

void Player::erase(Terrain &terrain, Player &ennemi) {
    //player = QPixmap();
    //player.fill(Qt::transparent); // Détruit l'objet QPixmap
    //terrain.draw(painter);
    //ennemi.draw(painter);
}


int Player::getX() const {
    return x;
}

int Player::getY() const {
    return y;
}

bool Player::isFacingRight() const {
    return facingRight;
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

double Player::getItsHorizontalSpeed() {
    return this->itsHorizontalSpeed;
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

void Player::setItsHorizontalSpeed(double newSpeed) {
    this->itsHorizontalSpeed = newSpeed;
}


void Player::takingDamage(int damage, Player &ennemi, Terrain &terrain) {
    this->isActuallyDead = this->isDead(damage);
    if (this->isActuallyDead) {
        std::cout << this->isDead(damage) << std::endl;
        this->die(ennemi);
    } else {
        this->setItsLife(this->getItsLife() - damage);
        std::cout << this->getItsLife() << std::endl;
    }
}

bool Player::isDead(int damage) {
    return (this->itsLife - damage) <= 0;
}

void Player::die(Player &ennemi) {
    if (this->itsDeath < 3) {
        this->itsDeath++;
        ennemi.itsKills++;
        //        terrain.clearAreaForPlayer(this->getX(), this->getY());
        // switch (this->facingRight) {
        // case true:
        //     terrain.getItsPixmap().swap(this->playerImageRight);
        //     terrain.update();
        //     //this->erase(painter, terrain, ennemi);
        //     break;
        // case false:
        //     terrain.getItsPixmap().swap(this->playerImageLeft);
        //     terrain.update();
        //     //this->erase(painter, terrain, ennemi);
        //     break;
        // }
    }
    if (this->itsDeath == 3) {
        ennemi.itsVictory = true;
    }
}

// void Player::respawn(Player &ennemi, Terrain &terrain) {
//     QPoint newSpawnCoord(QRandomGenerator::global()->bounded(terrain.getWidth() - Player::WIDTH), QRandomGenerator::global()->bounded(terrain.getHeight() - Player::HEIGHT));
//     if (ennemi.getX() < terrain.getWidth()/2) {
//         if (ennemi.getY() < terrain.getHeight()/2) {
//             QPoint newSpawnCoord(QRandomGenerator::global()->bounded(ennemi.getX() + ((terrain.getWidth()/2) - this->WIDTH), terrain.getWidth() - this->WIDTH), QRandomGenerator::global()->bounded(ennemi.getY() + ((terrain.getHeight()/2) - this->HEIGHT), terrain.getHeight() - this->HEIGHT));
//         } else {
//             QPoint newSpawnCoord(QRandomGenerator::global()->bounded(ennemi.getX() + ((terrain.getWidth()/2) - this->WIDTH), terrain.getWidth() - this->WIDTH), QRandomGenerator::global()->bounded(this->HEIGHT, ennemi.getY() - ((terrain.getHeight()/2) + this->HEIGHT)));
//         }
//     } else {
//         if (ennemi.getY() < terrain.getHeight()/2) {
//             QPoint newSpawnCoord(QRandomGenerator::global()->bounded(this->WIDTH, ennemi.getX() - ((terrain.getWidth()/2) + this->WIDTH)), QRandomGenerator::global()->bounded(ennemi.getY() + ((terrain.getHeight()/2) - this->HEIGHT), terrain.getHeight() - this->HEIGHT));
//         } else {
//             QPoint newSpawnCoord(QRandomGenerator::global()->bounded(this->WIDTH, ennemi.getX() - ((terrain.getWidth()/2) + this->WIDTH)), QRandomGenerator::global()->bounded(this->HEIGHT, ennemi.getY() - ((terrain.getHeight()/2) + this->HEIGHT)));
//         }
//     }
//     terrain.clearAreaForPlayer(newSpawnCoord.x(), newSpawnCoord.y());
//     this->setPosition(newSpawnCoord.x(), newSpawnCoord.y());
//     this->itsLife = 100;
// }

void Player::respawn(Player &ennemi, Terrain &terrain) {
    int width = terrain.getWidth();
    int height = terrain.getHeight();

    int xMin, xMax, yMin, yMax;

    if (ennemi.getX() < width / 2) {
        xMin = ennemi.getX() + ((width / 2) - Player::WIDTH);
        xMax = width - Player::WIDTH;
    } else {
        xMin = Player::WIDTH;
        xMax = ennemi.getX() - ((width / 2) + Player::WIDTH);
    }

    if (ennemi.getY() < height / 2) {
        yMin = ennemi.getY() + ((height / 2) - Player::HEIGHT);
        yMax = height - Player::HEIGHT;
    } else {
        yMin = Player::HEIGHT;
        yMax = ennemi.getY() - ((height / 2) + Player::HEIGHT);
    }

    // Assurez-vous que les valeurs maximales sont toujours supérieures aux valeurs minimales
    if (xMin >= xMax) {
        xMin = Player::WIDTH;
        xMax = width - Player::WIDTH;
    }
    if (yMin >= yMax) {
        yMin = Player::HEIGHT;
        yMax = height - Player::HEIGHT;
    }

    // Générer les coordonnées de réapparition dans les limites valides
    int newX = QRandomGenerator::global()->bounded(xMin, xMax);
    int newY = QRandomGenerator::global()->bounded(yMin, yMax);

    QPoint newSpawnCoord(newX, newY);

    terrain.clearAreaForPlayer(newSpawnCoord.x(), newSpawnCoord.y());
    this->setPosition(newSpawnCoord.x(), newSpawnCoord.y());
    this->itsLife = 100;
}
