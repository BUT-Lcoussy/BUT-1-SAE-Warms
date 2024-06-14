#ifndef WATER_H
#define WATER_H

#include <QPixmap>
#include <QElapsedTimer>
#include <QPainter>

/**
 * @class Water
 * @brief A class representing the water level in the game.
 */
class Water {
public:
    /**
     * @brief Constructs a Water object.
     * @param width The width of the game area.
     * @param height The height of the game area.
     */
    Water(int width, int height);

    /**
     * @brief Initializes the water.
     */
    void initialize();

    /**
     * @brief Updates the water level.
     */
    void update();

    /**
     * @brief Draws the water on the provided QPainter.
     * @param painter The QPainter object to draw the water on.
     */
    void draw(QPainter &painter);

    /**
     * @brief Checks if a player is in water.
     * @param playerX The X coordinate of the player.
     * @param playerY The Y coordinate of the player.
     * @param playerWidth The width of the player.
     * @param playerHeight The height of the player.
     * @return True if the player is in water, otherwise false.
     */
    bool isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight);

    /**
     * @brief Checks if damage should be applied to a player.
     * @param playerIndex The index of the player.
     * @return True if damage should be applied, otherwise false.
     */
    bool shouldApplyDamage(int playerIndex);

    /**
     * @brief Gets the amount of damage caused by the water.
     * @return The amount of damage caused by the water.
     */
    static int getDAMAGE_AMOUNT();

private:
    int width; /**< The width of the game area. */
    int height; /**< The height of the game area. */
    int waterLevel; /**< The current water level. */
    QElapsedTimer timer; /**< Timer for the water level. */
    QElapsedTimer damageTimers[2]; /**< Timers for applying damage to players. */
    QPixmap waterPixmap; /**< Pixmap representing the water. */

    static const int TILE_SIZE = 5; /**< Size of each water tile. */
    static const int INITIAL_DELAY = 1000; /**< Initial delay before water rises, in milliseconds. */
    static const int WATER_RISE_INTERVAL = 500; /**< Interval at which the water rises, in milliseconds. */
    static const int WATER_RISE_AMOUNT = 1; /**< Amount the water rises at each interval, in tiles. */
    static const int DAMAGE_INTERVAL = 500; /**< Interval at which damage is applied, in milliseconds. */
    static const int DAMAGE_AMOUNT = 5; /**< Amount of damage caused by the water. */
};

#endif // WATER_H
