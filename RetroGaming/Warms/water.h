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
    int width;
    int height;
    int waterLevel;
    QElapsedTimer timer;
    QElapsedTimer damageTimers[2];
    QPixmap waterPixmap;

    static const int TILE_SIZE = 5;
    static const int INITIAL_DELAY = 20000; // Milliseconds (10 seconds)
    static const int WATER_RISE_INTERVAL = 500; // Milliseconds
    static const int WATER_RISE_AMOUNT = 1; // Tiles
    static const int DAMAGE_INTERVAL = 500; // Milliseconds (1 second)
    static const int DAMAGE_AMOUNT = 5;
};

#endif // WATER_H
