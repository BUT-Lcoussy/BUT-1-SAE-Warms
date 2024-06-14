#ifndef POWERS_H
#define POWERS_H

#include <QPixmap>
#include <QPainter>
#include <QElapsedTimer>
#include <QList>
#include <QRandomGenerator>
#include "terrain.h"
#include "player.h"

/**
 * @enum PowerUpType
 * @brief Enumeration for different types of power-ups.
 */
enum PowerUpType {
    Health25, /**< Power-up that restores 25 health. */
    Health100, /**< Power-up that restores 100 health. */
    MaxAmmo, /**< Power-up that refills maximum ammo. */
    AddShield /**< Power-up that adds a shield. */
};

/**
 * @struct PowerUp
 * @brief Structure representing a power-up.
 */
struct PowerUp {
    PowerUpType type; /**< Type of the power-up. */
    int x, y; /**< Coordinates of the power-up. */
    QPixmap image; /**< Image of the power-up. */
};

/**
 * @class Powers
 * @brief A class to manage power-ups in the game.
 */
class Powers {
public:
    /**
     * @brief Constructs a Powers object.
     * @param width The width of the game area.
     * @param height The height of the game area.
     */
    Powers(int width, int height);

    /**
     * @brief Initializes the power-ups.
     */
    void initialize();

    /**
     * @brief Updates the power-ups.
     */
    void update();

    /**
     * @brief Draws the power-ups on the provided QPainter.
     * @param painter The QPainter object to draw the power-ups on.
     */
    void draw(QPainter &painter);

    /**
     * @brief Spawns a new power-up.
     */
    void spawnPowerUp();

    /**
     * @brief Checks for collision with a power-up.
     * @param playerX The X coordinate of the player.
     * @param playerY The Y coordinate of the player.
     * @param playerWidth The width of the player.
     * @param playerHeight The height of the player.
     * @param powerUp The power-up to check collision with.
     * @return True if there is a collision, otherwise false.
     */
    bool checkCollision(int playerX, int playerY, int playerWidth, int playerHeight, PowerUp &powerUp);

    /**
     * @brief Applies the effect of a power-up to a player.
     * @param type The type of the power-up.
     * @param player The player to apply the power-up to.
     */
    void applyPowerUp(PowerUpType type, Player &player);

    /**
     * @brief Gets the list of power-ups.
     * @return The list of power-ups.
     */
    QList<PowerUp>& getPowerUps();

    /**
     * @brief Sets the terrain for the power-ups.
     * @param terrain The terrain to set.
     */
    void setTerrain(Terrain* terrain);

private:
    int width; /**< Width of the game area. */
    int height; /**< Height of the game area. */
    Terrain* terrain; /**< Pointer to the terrain. */
    QElapsedTimer spawnTimer; /**< Timer for spawning power-ups. */
    QList<PowerUp> powerUps; /**< List of power-ups. */
    QPixmap health25Image; /**< Image for the 25 health power-up. */
    QPixmap health100Image; /**< Image for the 100 health power-up. */
    QPixmap maxAmmoImage; /**< Image for the max ammo power-up. */
    QPixmap addShieldImage; /**< Image for the add shield power-up. */

    static const int INITIAL_POWER_UPS = 2; /**< Initial number of power-ups. */
    static const int SPAWN_INTERVAL = 30000; /**< Interval for spawning power-ups in milliseconds. */
};

#endif // POWERS_H
