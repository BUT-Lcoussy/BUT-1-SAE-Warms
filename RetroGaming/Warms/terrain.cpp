#include <QRandomGenerator>
#include <cmath>
#include "terrain.h"

// Constructor to initialize the Terrain with specified width and height
Terrain::Terrain(int width, int height)
    : width(width), height(height), terrainPixmap(width, height), rocksPixmap(width, height) {
}

// Initialize the terrain with random colors and generate rocks
void Terrain::initialize() {
    // Fill the terrain with transparent color initially
    terrainPixmap.fill(Qt::transparent);
    QPainter terrainPainter(&terrainPixmap);

    // Fill the terrain with random colored tiles
    for (int y = 0; y < height; y += TILE_SIZE) {
        for (int x = 0; x < width; x += TILE_SIZE) {
            terrainPainter.fillRect(x, y, TILE_SIZE, TILE_SIZE, randomColor());
        }
    }
    // Generate rocks in the terrain
    generateRocks(15);
}

// Generate rocks at random positions in the terrain
void Terrain::generateRocks(int numberOfRocks) {
    rocksPixmap.fill(Qt::transparent);
    QPainter rocksPainter(&rocksPixmap);

    // Define safe zones for player spawns to avoid rocks in these areas
    int player1StartX = width / 4;
    int player1StartY = height / 2;
    int player2StartX = 3 * width / 4;
    int player2StartY = height / 2;
    int safeZoneRadius = 100;

    QRect player1SafeZone(player1StartX - safeZoneRadius, player1StartY - safeZoneRadius, safeZoneRadius * 2, safeZoneRadius * 2);
    QRect player2SafeZone(player2StartX - safeZoneRadius, player2StartY - safeZoneRadius, safeZoneRadius * 2, safeZoneRadius * 2);

    // Generate the specified number of rocks
    for (int i = 0; i < numberOfRocks; ++i) {
        int clusterSize = QRandomGenerator::global()->bounded(500, 1000);
        int rockX = QRandomGenerator::global()->bounded(0, width / TILE_SIZE) * TILE_SIZE;
        int rockY = QRandomGenerator::global()->bounded(0, height / TILE_SIZE) * TILE_SIZE;

        // Ensure rocks are not placed in the player spawn safe zones
        if (player1SafeZone.contains(rockX, rockY) || player2SafeZone.contains(rockX, rockY)) {
            --i;
            continue;
        }

        // Generate a cluster of rocks
        generateRockCluster(rocksPainter, rockX, rockY, clusterSize);
    }
}

// Hash function for QPoint to use in QSet
inline uint qHash(const QPoint &key, uint seed = 0) {
    return qHash(key.x(), seed) ^ qHash(key.y(), seed);
}

// Generate a cluster of rocks starting from a specified point
void Terrain::generateRockCluster(QPainter &rocksPainter, int startX, int startY, int clusterSize) {
    QSet<QPoint> cluster;
    QPoint pos(startX, startY);

    // Start the cluster from the initial point
    cluster.insert(pos);

    // Expand the cluster to the specified size
    for (int i = 0; i < clusterSize; ++i) {
        QPoint current = cluster.values().at(QRandomGenerator::global()->bounded(cluster.size()));
        QPoint newPoint;

        // Randomly choose a direction to expand the cluster
        switch (QRandomGenerator::global()->bounded(4)) {
        case 0: newPoint = QPoint(current.x() + TILE_SIZE, current.y()); break; // Right
        case 1: newPoint = QPoint(current.x() - TILE_SIZE, current.y()); break; // Left
        case 2: newPoint = QPoint(current.x(), current.y() + TILE_SIZE); break; // Down
        case 3: newPoint = QPoint(current.x(), current.y() - TILE_SIZE); break; // Up
        }

        // Add the new point to the cluster if it is within bounds
        if (newPoint.x() >= 0 && newPoint.x() < width && newPoint.y() >= 0 && newPoint.y() < height) {
            cluster.insert(newPoint);
        }
    }

    // Draw the rock cluster
    for (const QPoint &point : cluster) {
        QRect rockRect(point.x(), point.y(), TILE_SIZE, TILE_SIZE);
        RockTile rockTile;
        rockTile.rect = rockRect;
        rockTile.color = randomGrayColor();
        rocks.append(rockTile);
        rocksPainter.fillRect(rockRect, rockTile.color);
    }
}

// Draw the terrain, rocks, and debris
void Terrain::draw(QPainter &painter) {
    painter.drawPixmap(0, 0, terrainPixmap);
    painter.drawPixmap(0, 0, rocksPixmap); // Draw the rocks
    drawDebris(painter); // Draw the debris
}

// Draw the foreground image (not implemented in this example)
void Terrain::drawForeground(QPainter &painter, const QPixmap &foregroundImage) {
    // Foreground drawing method
}

// Generate a random brown color for the terrain
QColor Terrain::randomColor() {
    int baseRed = 139;
    int baseGreen = 69;
    int baseBlue = 19;
    int variation = QRandomGenerator::global()->bounded(-17, 20);

    int red = baseRed + variation;
    int green = baseGreen + variation;
    int blue = baseBlue + variation;

    return QColor(red, green, blue);
}

// Generate a random gray color for the rocks
QColor Terrain::randomGrayColor() {
    int grayValue = QRandomGenerator::global()->bounded(120, 150);
    return QColor(grayValue, grayValue, grayValue);
}

// Mine (remove) tiles in a circular area around the given center
void Terrain::mineTiles(int centerX, int centerY, int radius) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);

    QImage terrainImage = terrainPixmap.toImage();

    int startX = centerX / TILE_SIZE - radius;
    int startY = centerY / TILE_SIZE - radius;
    int endX = centerX / TILE_SIZE + radius;
    int endY = centerY / TILE_SIZE + radius;

    // Iterate through the area and clear tiles within the radius
    for (int y = startY; y <= endY; ++y) {
        for (int x = startX; x <= endX; ++x) {
            if ((x - centerX / TILE_SIZE) * (x - centerX / TILE_SIZE) + (y - centerY / TILE_SIZE) * (y - centerY / TILE_SIZE) <= radius * radius) {
                if (x >= 0 && x < width / TILE_SIZE && y >= 0 && y < height / TILE_SIZE) {
                    QColor tileColor = terrainImage.pixelColor(x * TILE_SIZE, y * TILE_SIZE);
                    painter.fillRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, Qt::transparent);
                    // Add debris
                    if (tileColor.alpha() > 0) {
                        Debris debris;
                        debris.rect = QRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                        debris.velocity = QPointF(QRandomGenerator::global()->bounded(-5, 5), QRandomGenerator::global()->bounded(-5, 5));
                        debris.timer.start();
                        debris.color = tileColor;

                        // Ensure debris is not inside rocks
                        while (checkRockCollision(debris.rect.left(), debris.rect.top())) {
                            debris.rect.moveLeft(debris.rect.left() + QRandomGenerator::global()->bounded(-5, 5));
                            debris.rect.moveTop(debris.rect.top() + QRandomGenerator::global()->bounded(-5, 5));
                        }

                        debrisList.append(debris);
                    }
                }
            }
        }
    }
}

// Place tiles in a circular area around the given center
void Terrain::placeTiles(int centerX, int centerY, int radius, int playerX, int playerY, int playerWidth, int playerHeight, int enemyX, int enemyY) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    QImage terrainImage = terrainPixmap.toImage();

    int startX = centerX / TILE_SIZE - radius;
    int startY = centerY / TILE_SIZE - radius;
    int endX = centerX / TILE_SIZE + radius;
    int endY = centerY / TILE_SIZE + radius;

    // Iterate through the area and place tiles within the radius
    for (int y = startY; y <= endY; ++y) {
        for (int x = startX; x <= endX; ++x) {
            int tilePosX = x * TILE_SIZE;
            int tilePosY = y * TILE_SIZE;

            if (x >= 0 && x < width / TILE_SIZE && y >= 0 && y < height / TILE_SIZE) {
                if ((x - centerX / TILE_SIZE) * (x - centerX / TILE_SIZE) + (y - centerY / TILE_SIZE) * (y - centerY / TILE_SIZE) <= radius * radius) {
                    if (terrainImage.pixelColor(tilePosX, tilePosY).alpha() == 0) {
                        // Ensure new tiles do not overlap with players
                        if (!(tilePosX + TILE_SIZE > playerX && tilePosX < playerX + playerWidth &&
                              tilePosY + TILE_SIZE > playerY && tilePosY < playerY + playerHeight) &&
                            !(tilePosX + TILE_SIZE > enemyX && tilePosX < enemyX + playerWidth &&
                              tilePosY + TILE_SIZE > enemyY && tilePosY < enemyY + playerHeight)) {
                            painter.fillRect(tilePosX, tilePosY, TILE_SIZE, TILE_SIZE, randomColor());
                        }
                    }
                }
            }
        }
    }
}

// Check if a tile at the given coordinates is solid
bool Terrain::isTileSolid(int x, int y) {
    QImage terrainImage = terrainPixmap.toImage();
    int tileX = x / TILE_SIZE;
    int tileY = y / TILE_SIZE;
    if (tileX >= 0 && tileX < width / TILE_SIZE && tileY >= 0 && tileY < height / TILE_SIZE) {
        return terrainImage.pixelColor(tileX * TILE_SIZE, tileY * TILE_SIZE).alpha() > 0;
    }
    return false;
}

// Get the QRect for a tile at the given coordinates
QRect Terrain::getTile(int x, int y) {
    int tileX = x / TILE_SIZE;
    int tileY = y / TILE_SIZE;
    return QRect(tileX * TILE_SIZE, tileY * TILE_SIZE, TILE_SIZE, TILE_SIZE);
}

// Check for collision with solid tiles or rocks
bool Terrain::checkCollision(int x, int y) {
    return isTileSolid(x, y) || checkRockCollision(x, y);
}

// Check for collision with rocks
bool Terrain::checkRockCollision(int x, int y) {
    for (const RockTile &rockTile : rocks) {
        if (rockTile.rect.contains(x, y)) {
            return true;
        }
    }
    return false;
}

// Get the width of the terrain
int Terrain::getWidth() const {
    return width;
}

// Get the height of the terrain
int Terrain::getHeight() const {
    return height;
}

// Get the pixmap representing the terrain
QPixmap Terrain::getItsPixmap() {
    return this->terrainPixmap;
}

// Clear an area around the given player coordinates
void Terrain::clearAreaForPlayer(int playerX, int playerY) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);

    int startX = playerX / TILE_SIZE - 1;
    int startY = playerY / TILE_SIZE - 1;
    int endX = playerX / TILE_SIZE + 3;
    int endY = playerY / TILE_SIZE + 3;

    // Iterate through the area and clear tiles
    for (int y = startY; y <= endY; ++y) {
        for (int x = startX; x <= endX; ++x) {
            if (x >= 0 && x < width / TILE_SIZE && y >= 0 && y < height / TILE_SIZE) {
                painter.fillRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, Qt::transparent);
            }
        }
    }
}

// Update the position and state of debris particles
void Terrain::updateDebris() {
    for (Debris &debris : debrisList) {
        if (debris.timer.elapsed() > 2000) {
            continue; // Skip if the debris has lived for more than 2 seconds
        }
        if (!checkCollision(debris.rect.left() + debris.velocity.x(), debris.rect.top() + debris.velocity.y())) {
            debris.rect.moveLeft(debris.rect.left() + debris.velocity.x());
            debris.rect.moveTop(debris.rect.top() + debris.velocity.y());
            debris.velocity.ry() += 0.5; // Gravity effect
        } else {
            // Stop the movement if collision detected
            debris.velocity = QPointF(0, 0);
        }
    }

    // Remove debris that are out of bounds or have lived for more than 2 seconds
    debrisList.erase(std::remove_if(debrisList.begin(), debrisList.end(), [this](const Debris &debris) {
                         return debris.rect.top() > height || debris.timer.elapsed() > 2000;
                     }), debrisList.end());
}

// Draw the debris particles on the terrain
void Terrain::drawDebris(QPainter &painter) {
    for (const Debris &debris : debrisList) {
        if (debris.timer.elapsed() <= 2000) {
            painter.setBrush(debris.color); // Use the color of the original tile
            painter.setPen(Qt::NoPen); // No border
            painter.drawRect(debris.rect);
        }
    }
}
