#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QVector>
#include <QKeyEvent>
#include "terrain.h"

class Player {
public:
    Player(int startX, int startY, const QPixmap& playerImageLeft, const QPixmap& playerImageRight, int life);

    void moveLeft(Terrain &terrain);
    void moveRight(Terrain &terrain);
    void jump();
    void applyGravity(int groundHeight, Terrain &terrain);
    bool checkTerrainCollision(int newX, int newY, Terrain &terrain);
    void setOnGround(bool onGround);
    void draw(QPainter &painter);

    bool isDead(int damage);
    void takingDamage(int damage, Player ennemi);
    void die(Player ennemi);

    int getX() const;
    int getY() const;
    void setPosition(int x, int y);

    int getVerticalSpeed() const;
    void setVerticalSpeed(int speed);

    int getItsLife();
    int getItsKills();
    int getItsDeath();
    bool getItsVictory();

    void setItsLife(int damage);
    void setItsKills(int nbKills);
    void setItsDeath(int nbDeath);
    void setItsVictory(bool victory);

    static const int WIDTH = 30;
    static const int HEIGHT = 30;

private:

    int itsLife, itsKills, itsDeath;
    int x, y;
    int verticalSpeed;
    bool itsVictory = false;
    bool onGround;
    bool facingRight;
    QPixmap playerImageLeft;
    QPixmap playerImageRight;

    int health = 100;  // Ajoutez cette ligne

    static const int TILE_SIZE = 10;
    static const int GRAVITY = 1;
    static const int JUMP_STRENGTH = 15;
};

#endif // PLAYER_H
