#include "player.h"
#include <QPainter>
#include <QImage>
#include <cmath>
#include <QRandomGenerator>
#include <iostream>

Player::Player(int startX, int startY, const QPixmap& imageLeft, const QPixmap& imageRight, int life)
    : itsLife(life), itsShield(0), itsLives(3), rocketAmmo(MAX_ROCKET_AMMO), x(startX), y(startY),
    verticalSpeed(0), onGround(false), facingRight(true), playerImageLeft(imageLeft), playerImageRight(imageRight) {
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
    int newX = x - 4;
    facingRight = false;
    if (newX >= 0 && !checkTerrainCollision(newX, y, terrain)) {
        x = newX;
    }
}

void Player::moveRight(Terrain &terrain) {
    int newX = x + 4;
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
    int left = newX / Terrain::TILE_SIZE;
    int right = (newX + WIDTH - 1) / Terrain::TILE_SIZE;
    int top = newY / Terrain::TILE_SIZE;
    int bottom = (newY + HEIGHT - 1) / Terrain::TILE_SIZE;

    for (int x = left; x <= right; ++x) {
        for (int y = top; y <= bottom; ++y) {
            if (terrain.checkCollision(x * Terrain::TILE_SIZE, y * Terrain::TILE_SIZE)) {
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

int Player::getItsLife() const {
    return this->itsLife;
}

int Player::getItsShield() const {
    return this->itsShield;
}

int Player::getItsKills() const {
    return this->itsKills;
}

int Player::getItsDeath() const {
    return this->itsDeath;
}

bool Player::getItsVictory() const {
    return this->itsVictory;
}

void Player::setItsLife(int life) {
    this->itsLife = life;
}

void Player::setItsShield(int shield) {
    this->itsShield = shield;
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

int Player::getItsLives() const {
    return itsLives;
}

void Player::setItsLives(int lives) {
    itsLives = lives;
}

QPointF Player::getItsCenter() const {
    return QPointF(this->x+(this->WIDTH/2), this->y+(this->HEIGHT/2));
}

QLineF* Player::getTrajectoryViseur() {
    return &trajectoryViseur;
}

QRect* Player::getItsViseur() {
    return &itsViseur;
}

void Player::setItsViseur() {}

int Player::getRocketAmmo() const {
    return rocketAmmo;
}

void Player::setRocketAmmo(int ammo) {
    rocketAmmo = ammo;
}

void Player::useRocket() {
    if (rocketAmmo > 0) {
        rocketAmmo--;
    }
}

int Player::getItsWeaponIndex() const {
    return this->weaponIndex;
}

void Player::setItsWeapondIndex(int weaponIndex) {
    this->weaponIndex = weaponIndex;
}

void Player::takingDamage(int damage, Player &ennemi, Terrain &terrain) {
    if (itsShield > 0) {
        int remainingDamage = damage - itsShield;
        setItsShield(std::max(itsShield - damage, 0));

        if (remainingDamage > 0) {
            setItsLife(std::max(itsLife - remainingDamage, 0));
        }
    } else {
        setItsLife(std::max(itsLife - damage, 0));
    }

    if (isDead(0)) {
        die(ennemi);
    }
}

bool Player::isDead(int damage) {
    return itsLife <= 0;
}

void Player::die(Player &ennemi) {
    if (itsLives > 0) {
        itsLives--;
        itsDeath++;
        ennemi.itsKills++;
        isActuallyDead = true;
    }
    if (itsLives == 0) {
        ennemi.itsVictory = true;
    }
}

void Player::respawn(Player &ennemi, Terrain &terrain, Water &water) {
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

    bool validPosition = false;
    int newX, newY;
    int attempts = 0;

    while (!validPosition && attempts < 100) {
        newX = QRandomGenerator::global()->bounded(xMin, xMax);
        newY = QRandomGenerator::global()->bounded(yMin, yMax);

        if (!terrain.checkRockCollision(newX, newY) && !water.isPlayerInWater(newX, newY, Player::WIDTH, Player::HEIGHT)) {
            validPosition = true;
        }

        attempts++;
    }

    if (!validPosition) {
        newX = QRandomGenerator::global()->bounded(Player::WIDTH, width - Player::WIDTH);
        newY = 0;
    }

    QPoint newSpawnCoord(newX, newY);

    terrain.clearAreaForPlayer(newSpawnCoord.x(), newSpawnCoord.y());
    this->setPosition(newSpawnCoord.x(), newSpawnCoord.y());
    this->itsLife = 100;
    this->itsShield = 0;
    this->rocketAmmo = MAX_ROCKET_AMMO;
}
