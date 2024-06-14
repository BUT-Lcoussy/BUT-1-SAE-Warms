#ifndef ROCKET_H
#define ROCKET_H

#include "weapon.h"
#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>
#include <QPainter>
#include <QVector>

/**
 * @class Rocket
 * @brief A class representing the rocket weapon.
 */
class Rocket : public Weapon {
public:
    /**
     * @brief Constructs a Rocket object.
     */
    Rocket();

    /**
     * @brief Uses the rocket with a left click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the rocket.
     * @param target The target player.
     */
    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;

    /**
     * @brief Uses the rocket with a right click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the rocket.
     * @param target The target player.
     */
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}

    /**
     * @brief Updates the state of the bullets.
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

private:
    /**
     * @struct Bullet
     * @brief Structure representing a bullet.
     */
    struct Bullet {
        double x, y; /**< Coordinates of the bullet. */
        double dx, dy; /**< Direction and speed of the bullet. */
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

    static const int BULLET_SPEED = 10; /**< Speed of the bullets. */
    static const int BULLET_COOLDOWN = 3000; /**< Cooldown time between shots in milliseconds. */
    static const double GRAVITY; /**< Gravity affecting the bullets. */
};

#endif // ROCKET_H
