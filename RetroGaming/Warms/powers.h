#ifndef POWERS_H
#define POWERS_H

#include <QPixmap>
#include <QPainter>
#include <QElapsedTimer>
#include <QList>
#include <QRandomGenerator>
#include "terrain.h"
#include "player.h"

enum PowerUpType {
    Health25,
    Health100,
    MaxAmmo,
    AddShield
};

struct PowerUp {
    PowerUpType type;
    int x, y;
    QPixmap image;
};

class Powers {
public:
    Powers(int width, int height);

    void initialize();
    void update();
    void draw(QPainter &painter);
    void spawnPowerUp();
    bool checkCollision(int playerX, int playerY, int playerWidth, int playerHeight, PowerUp &powerUp);
    void applyPowerUp(PowerUpType type, Player &player);
    QList<PowerUp>& getPowerUps();
    void setTerrain(Terrain* terrain);

private:
    int width;
    int height;
    Terrain* terrain;
    QElapsedTimer spawnTimer;
    QList<PowerUp> powerUps;
    QPixmap health25Image;
    QPixmap health100Image;
    QPixmap maxAmmoImage;
    QPixmap addShieldImage;

    static const int INITIAL_POWER_UPS = 2;
    static const int SPAWN_INTERVAL = 300; // 30 seconds in milliseconds
};

#endif // POWERS_H
