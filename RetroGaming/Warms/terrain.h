#ifndef TERRAIN_H
#define TERRAIN_H

#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <QVector>
#include <QRect>
#include <QSet>
#include <QPair>
#include <QElapsedTimer>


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
    QRect getTile(int x, int y);
    bool checkRockCollision(int x, int y);
    void generateRocks(int numberOfRocks);
    void generateRockCluster(QPainter &rocksPainter, int startX, int startY, int clusterSize);

    void updateDebris();
    void drawDebris(QPainter &painter);

    static const int TILE_SIZE = 10;

    QPixmap getItsPixmap();
    int getWidth() const;
    int getHeight() const;


private:
    int width, height;
    QPixmap terrainPixmap;
    QPixmap rocksPixmap; // Separate QPixmap for rocks

    struct RockTile {
        QRect rect;
        QColor color;
    };

    struct Debris {
        QRect rect;
        QPointF velocity;
        QElapsedTimer timer;
        QColor color;
    };

    QVector<RockTile> rocks; // Stores the positions and colors of rock tiles
    QVector<Debris> debrisList; // Stores the debris particles



    QColor randomColor();
    QColor randomGrayColor();
};

#endif // TERRAIN_H
