#include "powers.h"
#include "player.h"

Powers::Powers(int width, int height)
    : width(width), height(height), terrain(nullptr),
    health25Image(":/images/images/health25.png"),
    health100Image(":/images/images/health100.png"),
    maxAmmoImage(":/images/images/maxammo.png"),
    addShieldImage(":/images/images/addshield.png") {
}

void Powers::initialize() {
    spawnTimer.start();
    for (int i = 0; i < INITIAL_POWER_UPS; ++i) {
        spawnPowerUp();
    }
}

void Powers::update() {
    if (spawnTimer.elapsed() >= SPAWN_INTERVAL) {
        spawnPowerUp();
        spawnTimer.restart();
    }
}

void Powers::draw(QPainter &painter) {
    for (const PowerUp &powerUp : powerUps) {
        painter.drawPixmap(powerUp.x, powerUp.y, powerUp.image);
    }
}
void Powers::spawnPowerUp() {
    const int MAX_ATTEMPTS = 100;
    int attempts = 0;
    int x, y;
    bool validPosition = false;

    while (!validPosition && attempts < MAX_ATTEMPTS) {
        x = QRandomGenerator::global()->bounded(100, width - 100);
        y = QRandomGenerator::global()->bounded(100, height - 100);
        validPosition = true;

        for (const PowerUp &existingPowerUp : powerUps) {
            int distance = std::sqrt(std::pow(x - existingPowerUp.x, 2) + std::pow(y - existingPowerUp.y, 2));
            if (distance < 500) {
                validPosition = false;
                break;
            }
        }

        if (validPosition) {
            if (terrain->checkRockCollision(x, y) || x < 100 || x > width - 100 || y < 100 || y > height - 100) {
                validPosition = false;
            }
        }

        attempts++;
    }

    if (!validPosition) {
        return;
    }

    PowerUpType type = static_cast<PowerUpType>(QRandomGenerator::global()->bounded(4));
    QPixmap image;
    switch (type) {
    case Health25:
        image = health25Image;
        break;
    case Health100:
        image = health100Image;
        break;
    case MaxAmmo:
        image = maxAmmoImage;
        break;
    case AddShield:
        image = addShieldImage;
        break;
    }

    powerUps.append({type, x, y, image});

    if (terrain) {
        terrain->mineTiles(x + image.width() / 2, y + image.height() / 2, 6);
    }
}


bool Powers::checkCollision(int playerX, int playerY, int playerWidth, int playerHeight, PowerUp &powerUp) {
    return !(playerX > powerUp.x + powerUp.image.width() ||
             playerX + playerWidth < powerUp.x ||
             playerY > powerUp.y + powerUp.image.height() ||
             playerY + playerHeight < powerUp.y);
}

void Powers::applyPowerUp(PowerUpType type, Player &player) {
    if (type == Health25) {
        player.setItsLife(std::min(player.getItsLife() + 25, 100));
    } else if (type == Health100) {
        player.setItsLife(100);
    } else if (type == AddShield) {
        player.setItsShield(std::min(player.getItsShield() + 25, 100)); // Ensure shield does not exceed 100
    } else if (type == MaxAmmo) {
        player.setRocketAmmo(5); // Refill rocket ammo to maximum
    }
}

QList<PowerUp>& Powers::getPowerUps() {
    return powerUps;
}

void Powers::setTerrain(Terrain* terrain) {
    this->terrain = terrain;
}
