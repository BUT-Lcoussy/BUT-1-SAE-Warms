#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QVector>
#include <QKeyEvent>
#include <QRect>
#include "terrain.h"
#include <vector>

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
    void erase(Terrain &terrain, Player &ennemi);

    bool isDead(int damage);
    void takingDamage(int damage, Player &ennemi, Terrain &terrain);
    void die(Player &ennemi);
    void respawn(Player &ennemi, Terrain &terrain);

    std::vector<QRect> createRect(Terrain &terrain, QRect originalRect);
    std::vector<QRect> useGrapplingHook(Terrain &terrain, int xArrive, int yArrive);
    std::vector<QRect> updateGrapplingHook(Terrain &terrain, QRect actualGrapplingHook);
    void updatePositionGrapplingHook(Terrain &terrain);

    int getX() const;
    int getY() const;
    void setPosition(int x, int y);

    int getVerticalSpeed() const;
    void setVerticalSpeed(int speed);

    int getItsLife() const;
    int getItsKills() const;
    int getItsDeath() const;
    int getItsLives() const;
    bool getItsVictory() const;
    bool isFacingRight() const;
    bool getIsGrapplingHookUses() const;

    void setItsLife(int life);
    void setItsKills(int nbKills);
    void setItsDeath(int nbDeath);
    void setItsLives(int nbLives);
    void setItsVictory(bool victory);
    void setItsHorizontalSpeed(double newSpeed);
    void setIsGrapplingHookUses(bool use);

    static const int WIDTH = 30;
    static const int HEIGHT = 30;
    bool isActuallyDead = false;

private:
    QLineF grapplingTrajectory;
    QPoint itsCenter;
    bool isGrapplingHookUses = false;
    int itsLife, itsKills, itsDeath, itsLives;
    int x, y;
    double itsHorizontalSpeed = 10;
    int verticalSpeed;
    bool itsVictory = false;
    bool onGround;
    bool facingRight;
    QPixmap playerImageLeft;
    QPixmap playerImageRight;

    static const int TILE_SIZE = 10;
    static const int GRAVITY = 1;
    static const int JUMP_STRENGTH = 10;
};

#endif // PLAYER_H
