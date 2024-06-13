#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QVector>
#include <QKeyEvent>
#include <QRect>
#include "terrain.h"
#include "grapplinghook.h"
#include "water.h"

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
    void respawn(Player &ennemi, Terrain &terrain, Water &water);

    int getX() const;
    int getY() const;
    void setPosition(int x, int y);

    int getVerticalSpeed() const;
    void setVerticalSpeed(int speed);

    int getItsLife() const;
    int getItsShield() const;
    int getItsKills() const;
    int getItsDeath() const;
    int getItsLives() const;
    bool getItsVictory() const;
    bool isFacingRight() const;
    bool getIsGrapplingHookUses() const;
    QPointF getItsCenter() const;
    QLineF* getTrajectoryViseur();
    QRect* getItsViseur();
    int getItsWeaponIndex() const;

    int getRocketAmmo() const;
    void setRocketAmmo(int ammo);
    void useRocket();

    void setItsLife(int life);
    void setItsShield(int shield);
    void setItsKills(int nbKills);
    void setItsDeath(int nbDeath);
    void setItsLives(int nbLives);
    void setItsVictory(bool victory);
    void setItsHorizontalSpeed(double newSpeed);
    void setIsGrapplingHookUses(bool use);
    void setItsWeapondIndex(int weaponIndex);

    void setItsViseur();

    static const int WIDTH = 30;
    static const int HEIGHT = 30;
    bool isActuallyDead = false;

private:
    int weaponIndex = 1;

    QLineF trajectoryViseur;

    QRect itsViseur;

    QPoint itsCenter;

    int itsLife, itsShield, itsKills, itsDeath, itsLives, rocketAmmo;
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
    static const int JUMP_STRENGTH = 15;
    static const int MAX_ROCKET_AMMO = 5;
};

#endif // PLAYER_H
