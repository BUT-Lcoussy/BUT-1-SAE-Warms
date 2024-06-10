#ifndef TERRAIN_H
#define TERRAIN_H

#include <QPixmap>
#include <QPainter>
#include <QColor>
#include "rock.h"

class Terrain {
public:
    Terrain(int width, int height);
    void initialize();
    void clearAreaForPlayer(int playerX, int playerY);
    void draw(QPainter &painter);
    void drawForeground(QPainter &painter, const QPixmap &foregroundImage);
    void mineTiles(int centerX, int centerY, int radius);
    void placeTiles(int centerX, int centerY, int radius, int playerX, int playerY, int playerWidth, int playerHeight, int enemyX, int enemyY);
    bool isTileSolid(int x, int y);
    bool checkCollision(int x, int y);



    static const int TILE_SIZE = 10;


    QPixmap getItsPixmap();
    int getWidth() const;
    int getHeight() const;

private:
    int width, height;
    QPixmap terrainPixmap;
    QVector<Rock> rocks;
    void initializeRocks();

    QColor randomColor();
};

#endif // TERRAIN_H
