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

/**
 * @class Player
 * @brief A class representing a player in the game.
 */
class Player {
public:
    /**
     * @brief Constructs a Player object.
     * @param startX The starting X coordinate.
     * @param startY The starting Y coordinate.
     * @param playerImageLeft The image of the player facing left.
     * @param playerImageRight The image of the player facing right.
     * @param life The initial life of the player.
     */
    Player(int startX, int startY, const QPixmap& playerImageLeft, const QPixmap& playerImageRight, int life);

    /**
     * @brief Moves the player to the left.
     * @param terrain The terrain to interact with.
     */
    void moveLeft(Terrain &terrain);

    /**
     * @brief Moves the player to the right.
     * @param terrain The terrain to interact with.
     */
    void moveRight(Terrain &terrain);

    /**
     * @brief Makes the player jump.
     */
    void jump();

    /**
     * @brief Applies gravity to the player.
     * @param groundHeight The height of the ground.
     * @param terrain The terrain to interact with.
     */
    void applyGravity(int groundHeight, Terrain &terrain);

    /**
     * @brief Checks for collision with the terrain.
     * @param newX The new X coordinate.
     * @param newY The new Y coordinate.
     * @param terrain The terrain to check against.
     * @return True if there is a collision, otherwise false.
     */
    bool checkTerrainCollision(int newX, int newY, Terrain &terrain);

    /**
     * @brief Sets whether the player is on the ground.
     * @param onGround True if the player is on the ground, otherwise false.
     */
    void setOnGround(bool onGround);

    /**
     * @brief Draws the player on the provided QPainter.
     * @param painter The QPainter object to draw the player on.
     */
    void draw(QPainter &painter);

    /**
     * @brief Erases the player from the terrain.
     * @param terrain The terrain to erase the player from.
     * @param ennemi The enemy player.
     */
    void erase(Terrain &terrain, Player &ennemi);

    /**
     * @brief Checks if the player is dead.
     * @param damage The damage to check against.
     * @return True if the player is dead, otherwise false.
     */
    bool isDead(int damage);

    /**
     * @brief Applies damage to the player.
     * @param damage The amount of damage.
     * @param ennemi The enemy player.
     * @param terrain The terrain to interact with.
     */
    void takingDamage(int damage, Player &ennemi, Terrain &terrain);

    /**
     * @brief Kills the player.
     * @param ennemi The enemy player.
     */
    void die(Player &ennemi);

    /**
     * @brief Respawns the player.
     * @param ennemi The enemy player.
     * @param terrain The terrain to respawn on.
     * @param water The water to interact with.
     */
    void respawn(Player &ennemi, Terrain &terrain, Water &water);

    /**
     * @brief Gets the X coordinate of the player.
     * @return The X coordinate.
     */
    int getX() const;

    /**
     * @brief Gets the Y coordinate of the player.
     * @return The Y coordinate.
     */
    int getY() const;

    /**
     * @brief Sets the position of the player.
     * @param x The new X coordinate.
     * @param y The new Y coordinate.
     */
    void setPosition(int x, int y);

    /**
     * @brief Gets the vertical speed of the player.
     * @return The vertical speed.
     */
    int getVerticalSpeed() const;

    /**
     * @brief Sets the vertical speed of the player.
     * @param speed The new vertical speed.
     */
    void setVerticalSpeed(int speed);

    /**
     * @brief Gets the life of the player.
     * @return The life of the player.
     */
    int getItsLife() const;

    /**
     * @brief Gets the shield of the player.
     * @return The shield of the player.
     */
    int getItsShield() const;

    /**
     * @brief Gets the kills of the player.
     * @return The kills of the player.
     */
    int getItsKills() const;

    /**
     * @brief Gets the deaths of the player.
     * @return The deaths of the player.
     */
    int getItsDeath() const;

    /**
     * @brief Gets the lives of the player.
     * @return The lives of the player.
     */
    int getItsLives() const;

    /**
     * @brief Checks if the player has won.
     * @return True if the player has won, otherwise false.
     */
    bool getItsVictory() const;

    /**
     * @brief Checks if the player is facing right.
     * @return True if the player is facing right, otherwise false.
     */
    bool isFacingRight() const;

    /**
     * @brief Checks if the grappling hook is in use.
     * @return True if the grappling hook is in use, otherwise false.
     */
    bool getIsGrapplingHookUses() const;

    /**
     * @brief Gets the center point of the player.
     * @return The center point.
     */
    QPointF getItsCenter() const;

    /**
     * @brief Gets the trajectory of the player's aim.
     * @return A pointer to the trajectory line.
     */
    QLineF* getTrajectoryViseur();

    /**
     * @brief Gets the aiming reticle of the player.
     * @return A pointer to the reticle rectangle.
     */
    QRect* getItsViseur();

    /**
     * @brief Gets the weapon index of the player.
     * @return The weapon index.
     */
    int getItsWeaponIndex() const;

    /**
     * @brief Gets the rocket ammo of the player.
     * @return The rocket ammo.
     */
    int getRocketAmmo() const;

    /**
     * @brief Sets the rocket ammo of the player.
     * @param ammo The new rocket ammo.
     */
    void setRocketAmmo(int ammo);

    /**
     * @brief Uses a rocket.
     */
    void useRocket();

    /**
     * @brief Sets the life of the player.
     * @param life The new life.
     */
    void setItsLife(int life);

    /**
     * @brief Sets the shield of the player.
     * @param shield The new shield.
     */
    void setItsShield(int shield);

    /**
     * @brief Sets the kills of the player.
     * @param nbKills The new number of kills.
     */
    void setItsKills(int nbKills);

    /**
     * @brief Sets the deaths of the player.
     * @param nbDeath The new number of deaths.
     */
    void setItsDeath(int nbDeath);

    /**
     * @brief Sets the lives of the player.
     * @param nbLives The new number of lives.
     */
    void setItsLives(int nbLives);

    /**
     * @brief Sets the victory status of the player.
     * @param victory The new victory status.
     */
    void setItsVictory(bool victory);

    /**
     * @brief Sets the horizontal speed of the player.
     * @param newSpeed The new horizontal speed.
     */
    void setItsHorizontalSpeed(double newSpeed);

    /**
     * @brief Sets the usage state of the grappling hook.
     * @param use True if the grappling hook is in use, otherwise false.
     */
    void setIsGrapplingHookUses(bool use);

    /**
     * @brief Sets the weapon index of the player.
     * @param weaponIndex The new weapon index.
     */
    void setItsWeapondIndex(int weaponIndex);

    /**
     * @brief Sets the aiming reticle of the player.
     */
    void setItsViseur();

    static const int WIDTH = 30; /**< Width of the player. */
    static const int HEIGHT = 30; /**< Height of the player. */
    bool isActuallyDead = false; /**< Indicates if the player is actually dead. */

private:
    int weaponIndex = 1; /**< Index of the current weapon. */

    QLineF trajectoryViseur; /**< Line representing the player's aim trajectory. */
    QRect itsViseur; /**< Rectangle representing the player's aiming reticle. */
    QPoint itsCenter; /**< Center point of the player. */

    int itsLife, itsShield, itsKills, itsDeath, itsLives, rocketAmmo;
    int x, y;
    double itsHorizontalSpeed = 10;
    int verticalSpeed;
    bool itsVictory = false;
    bool onGround;
    bool facingRight;
    QPixmap playerImageLeft;
    QPixmap playerImageRight;

    static const int TILE_SIZE = 10; /**< Size of each tile. */
    static const int GRAVITY = 1; /**< Gravity applied to the player. */
    static const int JUMP_STRENGTH = 15; /**< Strength of the player's jump. */
    static const int MAX_ROCKET_AMMO = 5; /**< Maximum rocket ammo. */
};

#endif // PLAYER_H
