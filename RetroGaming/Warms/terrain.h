#ifndef TERRAIN_H
#define TERRAIN_H

#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <QVector>
#include <QRect>
#include <QSet>
#include <QPair>
#include <QElapsedTimer>

/**
 * @class Terrain
 * @brief A class representing the game terrain.
 */
class Terrain {
public:
    /**
     * @brief Constructs a Terrain object.
     * @param width The width of the terrain.
     * @param height The height of the terrain.
     */
    Terrain(int width, int height);

    /**
     * @brief Initializes the terrain.
     */
    void initialize();

    /**
     * @brief Clears an area for the player.
     * @param playerX The X coordinate of the player.
     * @param playerY The Y coordinate of the player.
     */
    void clearAreaForPlayer(int playerX, int playerY);

    /**
     * @brief Draws the terrain on the provided QPainter.
     * @param painter The QPainter object to draw the terrain on.
     */
    void draw(QPainter &painter);

    /**
     * @brief Draws the foreground on the provided QPainter.
     * @param painter The QPainter object to draw the foreground on.
     * @param foregroundImage The image of the foreground.
     */
    void drawForeground(QPainter &painter, const QPixmap &foregroundImage);

    /**
     * @brief Mines tiles in the terrain.
     * @param centerX The X coordinate of the center of the mining area.
     * @param centerY The Y coordinate of the center of the mining area.
     * @param radius The radius of the mining area.
     */
    void mineTiles(int centerX, int centerY, int radius);

    /**
     * @brief Places tiles in the terrain.
     * @param centerX The X coordinate of the center of the placing area.
     * @param centerY The Y coordinate of the center of the placing area.
     * @param radius The radius of the placing area.
     * @param playerX The X coordinate of the player.
     * @param playerY The Y coordinate of the player.
     * @param playerWidth The width of the player.
     * @param playerHeight The height of the player.
     * @param enemyX The X coordinate of the enemy.
     * @param enemyY The Y coordinate of the enemy.
     */
    void placeTiles(int centerX, int centerY, int radius, int playerX, int playerY, int playerWidth, int playerHeight, int enemyX, int enemyY);

    /**
     * @brief Checks if a tile is solid.
     * @param x The X coordinate of the tile.
     * @param y The Y coordinate of the tile.
     * @return True if the tile is solid, otherwise false.
     */
    bool isTileSolid(int x, int y);

    /**
     * @brief Checks for collision with the terrain.
     * @param x The X coordinate to check.
     * @param y The Y coordinate to check.
     * @return True if there is a collision, otherwise false.
     */
    bool checkCollision(int x, int y);

    /**
     * @brief Gets the rectangle of a tile.
     * @param x The X coordinate of the tile.
     * @param y The Y coordinate of the tile.
     * @return The rectangle of the tile.
     */
    QRect getTile(int x, int y);

    /**
     * @brief Checks for collision with rocks.
     * @param x The X coordinate to check.
     * @param y The Y coordinate to check.
     * @return True if there is a rock collision, otherwise false.
     */
    bool checkRockCollision(int x, int y);

    /**
     * @brief Generates rocks in the terrain.
     * @param numberOfRocks The number of rocks to generate.
     */
    void generateRocks(int numberOfRocks);

    /**
     * @brief Generates a cluster of rocks.
     * @param rocksPainter The QPainter object to draw the rocks.
     * @param startX The starting X coordinate of the cluster.
     * @param startY The starting Y coordinate of the cluster.
     * @param clusterSize The size of the cluster.
     */
    void generateRockCluster(QPainter &rocksPainter, int startX, int startY, int clusterSize);

    /**
     * @brief Updates the debris in the terrain.
     */
    void updateDebris();

    /**
     * @brief Draws the debris on the provided QPainter.
     * @param painter The QPainter object to draw the debris on.
     */
    void drawDebris(QPainter &painter);

    static const int TILE_SIZE = 10; /**< Size of each tile. */

    /**
     * @brief Gets the pixmap of the terrain.
     * @return The pixmap of the terrain.
     */
    QPixmap getItsPixmap();

    /**
     * @brief Gets the width of the terrain.
     * @return The width of the terrain.
     */
    int getWidth() const;

    /**
     * @brief Gets the height of the terrain.
     * @return The height of the terrain.
     */
    int getHeight() const;

private:
    int width, height;
    QPixmap terrainPixmap;
    QPixmap rocksPixmap; /**< Separate QPixmap for rocks. */

    /**
     * @struct RockTile
     * @brief Structure representing a rock tile.
     */
    struct RockTile {
        QRect rect; /**< Rectangle representing the rock tile. */
        QColor color; /**< Color of the rock tile. */
    };

    /**
     * @struct Debris
     * @brief Structure representing a piece of debris.
     */
    struct Debris {
        QRect rect; /**< Rectangle representing the debris. */
        QPointF velocity; /**< Velocity of the debris. */
        QElapsedTimer timer; /**< Timer for the debris lifetime. */
        QColor color; /**< Color of the debris. */
    };

    QVector<RockTile> rocks; /**< Stores the positions and colors of rock tiles. */
    QVector<Debris> debrisList; /**< Stores the debris particles. */

    /**
     * @brief Generates a random color.
     * @return The generated random color.
     */
    QColor randomColor();

    /**
     * @brief Generates a random gray color.
     * @return The generated random gray color.
     */
    QColor randomGrayColor();
};

#endif // TERRAIN_H
