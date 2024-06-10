#ifndef ROCK_H
#define ROCK_H

#include <QPainter>
#include <QVector>

class Rock {
public:
    Rock(int startX, int startY, const QVector<QPoint>& shape);

    void draw(QPainter &painter);
    bool isTileSolid(int x, int y) const;

    static QVector<QVector<QPoint>> predefinedShapes();
    int TILE_SIZE = 10;
    QVector<QPoint> shape;
    QColor randomGrayColor()const ;
    void initializeTileColors();


private:
    int x, y;
    static const QColor ROCK_COLOR;
    QVector<QColor> tileColors;
};

#endif // ROCK_H
