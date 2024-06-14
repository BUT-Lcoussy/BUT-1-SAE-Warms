#ifndef WATER_H
#define WATER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QPainter>

class Water {
public:
    Water(int width, int height);

    void initialize();
    void update();
    void draw(QPainter &painter);
    bool isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight);
    bool shouldApplyDamage(int playerIndex);



    static int getDAMAGE_AMOUNT();

private:
    int width;
    int height;
    int waterLevel;
    QElapsedTimer timer;
    QElapsedTimer damageTimers[2];
    QPixmap waterPixmap;

    static const int TILE_SIZE = 5;
    static const int INITIAL_DELAY = 20000; // Milliseconds (10 seconds)
    static const int WATER_RISE_INTERVAL = 500; // Milliseconds
    static const int WATER_RISE_AMOUNT = 1; // Tiles
    static const int DAMAGE_INTERVAL = 500; // Milliseconds (1 second)
    static const int DAMAGE_AMOUNT = 5;

};

#endif // WATER_H
