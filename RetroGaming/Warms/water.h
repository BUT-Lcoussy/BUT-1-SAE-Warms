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

private:
    int width;
    int height;
    int waterLevel;
    QElapsedTimer timer;
    bool initialDelayElapsed;
    QPixmap waterPixmap;

    static const int TILE_SIZE = 10;
    static const int INITIAL_DELAY = 10000; // Milliseconds (10 seconds)
    static const int WATER_RISE_INTERVAL = 5000; // Milliseconds
    static const int WATER_RISE_AMOUNT = 2; // Tiles
};

#endif // WATER_H
