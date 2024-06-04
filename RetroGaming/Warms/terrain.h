#ifndef TERRAIN_H
#define TERRAIN_H

#include <QPixmap>
#include <QPainter>

class Terrain {
public:
    Terrain(int width, int height);
    void initialize();
    void clearAreaForPlayer(int playerX, int playerY);
    void draw(QPainter &painter);
    void drawForeground(QPainter &painter, const QPixmap &foregroundImage);

    QImage getImage() const;
    int getWidth() const;
    int getHeight() const;

private:
    int width, height;
    QPixmap terrainPixmap;

    static const int TILE_SIZE = 10;
};

#endif // TERRAIN_H
