#ifndef WEAPON_H
#define WEAPON_H

#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>
#include <QPainter>
#include <QVector>
#include <QDebug>

/**
 * @class Weapon
 * @brief An abstract class representing a weapon.
 */
class Weapon {
public:
    /**
     * @brief Virtual destructor for Weapon.
     */
    virtual ~Weapon() = default;

    /**
     * @brief Uses the weapon with a left click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player using the weapon.
     * @param target The target player.
     */
    virtual void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) = 0;

    /**
     * @brief Uses the weapon with a right click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player using the weapon.
     * @param target The target player.
     */
    virtual void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) = 0;

    /**
     * @brief Updates the bullets fired by the weapon.
     * @param terrain The terrain to interact with.
     * @param player The player to check collisions with.
     * @param dummy The dummy player to check collisions with.
     */
    void updateBullets(Terrain &terrain, Player &player, Player &dummy);

    /**
     * @brief Draws the bullets on the provided QPainter.
     * @param painter The QPainter object to draw the bullets on.
     */
    void drawBullets(QPainter &painter);

protected:
    /**
     * @struct Bullet
     * @brief Structure representing a bullet.
     */
    struct Bullet {
        int x, y; /**< Coordinates of the bullet. */
        int dx, dy; /**< Direction and speed of the bullet. */
        bool active; /**< Indicates if the bullet is active. */
        QElapsedTimer timer; /**< Timer for the bullet's lifetime. */
        Player* shooter; /**< The player who shot the bullet. */
    };

    QVector<Bullet> bullets; /**< Vector of active bullets. */
    QElapsedTimer shootCooldownTimer; /**< Timer for shooting cooldown. */

    /**
     * @brief Checks if a bullet has collided with a player.
     * @param bullet The bullet to check.
     * @param player The player to check against.
     * @return True if there is a collision, otherwise false.
     */
    bool checkCollisionWithPlayer(Bullet &bullet, Player &player);

    int bulletSpeed; /**< Speed of the bullets. */
    int bulletCooldown; /**< Cooldown time between shots in milliseconds. */
};

#endif // WEAPON_H
