#ifndef WATER_H
#define WATER_H

#include <QPixmap>
#include <QTimer>
#include <QPainter>

class Water : public QObject {
    Q_OBJECT

public:
    Water(int width, int height);

    void initialize();
    void draw(QPainter &painter);
    bool isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight);

private slots:
    void startRising();
    void rise();

private:
    int width;
    int height;
    int waterLevel;
    QTimer initialDelayTimer;
    QTimer riseTimer;
    QPixmap waterPixmap;

    static const int TILE_SIZE = 2;
    static const int INITIAL_DELAY = 1000; // Milliseconds (10 seconds)
    static const int WATER_RISE_INTERVAL = 500; // Milliseconds
    static const int WATER_RISE_AMOUNT = 1; // Tiles
};

#endif // WATER_H
