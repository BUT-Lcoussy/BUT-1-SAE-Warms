#include <QRandomGenerator>
#include <cmath>
#include "terrain.h"

Terrain::Terrain(int width, int height)
    : width(width), height(height), terrainPixmap(width, height) {
}

void Terrain::initialize() {
    terrainPixmap.fill(Qt::transparent);
    QPainter terrainPainter(&terrainPixmap);
    for (int y = 0; y < height; y += TILE_SIZE) {
        for (int x = 0; x < width; x += TILE_SIZE) {
            terrainPainter.fillRect(x, y, TILE_SIZE, TILE_SIZE, randomColor());
        }
    }
    initializeRocks();
}

void Terrain::initializeRocks() {
    auto shapes = Rock::predefinedShapes();
    for (int i = 0; i < 4; ++i) {
        int startX, startY;
        bool positionValid;
        do {
            positionValid = true;
            startX = QRandomGenerator::global()->bounded(width / TILE_SIZE) * TILE_SIZE;
            startY = QRandomGenerator::global()->bounded(height / TILE_SIZE) * TILE_SIZE;
            Rock rock(startX, startY, shapes[QRandomGenerator::global()->bounded(shapes.size())]);
            for (const Rock& existingRock : rocks) {
                for (const QPoint& point : rock.shape) {
                    int x = startX + point.x() * TILE_SIZE;
                    int y = startY + point.y() * TILE_SIZE;
                    if (existingRock.isTileSolid(x, y)) {
                        positionValid = false;
                        break;
                    }
                }
                if (!positionValid) break;
            }
        } while (!positionValid);
        rocks.append(Rock(startX, startY, shapes[QRandomGenerator::global()->bounded(shapes.size())]));
    }
}

void Terrain::draw(QPainter &painter) {
    painter.drawPixmap(0, 0, terrainPixmap);
    for (Rock &rock : rocks) {
        rock.draw(painter);
    }
}

void Terrain::clearAreaForPlayer(int playerX, int playerY) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);

    int startX = playerX / TILE_SIZE;
    int startY = playerY / TILE_SIZE;

    for (int y = startY - 1; y <= startY + 3; ++y) {
        for (int x = startX - 1; x <= startX + 3; ++x) {
            if (x >= 0 && x < width / TILE_SIZE && y >= 0 && y < height / TILE_SIZE)
            {
                painter.fillRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, Qt::transparent);
            }
        }
    }
}



void Terrain::drawForeground(QPainter &painter, const QPixmap &foregroundImage) {
    // Méthode de dessin de premier plan
}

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

void Terrain::mineTiles(int centerX, int centerY, int radius) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);

    for (int y = -radius; y <= radius; ++y) {
        for (int x = -radius; x <= radius; ++x) {
            if (x * x + y * y <= radius * radius) {
                int tileX = (centerX / TILE_SIZE) + x;
                int tileY = (centerY / TILE_SIZE) + y;
                if (tileX >= 0 && tileX < width / TILE_SIZE && tileY >= 0 && tileY < height / TILE_SIZE) {
                    painter.fillRect(tileX * TILE_SIZE, tileY * TILE_SIZE, TILE_SIZE, TILE_SIZE, Qt::transparent);
                }
            }
        }
    }
}

void Terrain::placeTiles(int centerX, int centerY, int radius, int playerX, int playerY, int playerWidth, int playerHeight, int enemyX, int enemyY) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    QImage terrainImage = terrainPixmap.toImage();

    for (int y = -radius; y <= radius; ++y) {
        for (int x = -radius; x <= radius; ++x) {
            if (x * x + y * y <= radius * radius) {
                int tileX = (centerX / TILE_SIZE) + x;
                int tileY = (centerY / TILE_SIZE) + y;
                int tilePosX = tileX * TILE_SIZE;
                int tilePosY = tileY * TILE_SIZE;

                if (tileX >= 0 && tileX < width / TILE_SIZE && tileY >= 0 && tileY < height / TILE_SIZE) {
                    if (terrainImage.pixelColor(tilePosX, tilePosY).alpha() == 0) {
                        // Vérifiez si la tuile est à l'intérieur du joueur ou de l'ennemi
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

bool Terrain::isTileSolid(int x, int y) {
    for (const Rock &rock : rocks) {
        if (rock.isTileSolid(x, y)) {
            return true;
        }
    }
    QImage terrainImage = terrainPixmap.toImage();
    int tileX = x / TILE_SIZE;
    int tileY = y / TILE_SIZE;
    if (tileX >= 0 && tileX < width / TILE_SIZE && tileY >= 0 && tileY < height / TILE_SIZE) {
        return terrainImage.pixelColor(tileX * TILE_SIZE, tileY * TILE_SIZE).alpha() > 0;
    }
    return false;
}

int Terrain::getWidth() const {
    return width;
}

int Terrain::getHeight() const {
    return height;
}

QPixmap Terrain::getItsPixmap() {
    return this->terrainPixmap;
}

