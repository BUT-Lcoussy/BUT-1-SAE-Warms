#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QVector>
#include <QKeyEvent>
#include "terrain.h"

class Player {
public:
    Player(int startX, int startY, const QPixmap& playerImageLeft, const QPixmap& playerImageRight);

    void moveLeft();
    void moveRight();
    void jump();
    void applyGravity(int groundHeight);
    bool checkTerrainCollision(int newX, int newY);
    void setOnGround(bool onGround);
    void draw(QPainter &painter);

    int getX() const;
    int getY() const;
    void setPosition(int x, int y);

    int getVerticalSpeed() const;
    void setVerticalSpeed(int speed);

    static const int WIDTH = 30;
    static const int HEIGHT = 30;

private:
    int x, y;
    int verticalSpeed;
    bool onGround;
    bool facingRight;
    QPixmap playerImageLeft;
    QPixmap playerImageRight;

    static const int TILE_SIZE = 10;
    static const int GRAVITY = 1;
    static const int JUMP_STRENGTH = 15;
};

#endif // PLAYER_H
