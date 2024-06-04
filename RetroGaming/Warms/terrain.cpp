#include "terrain.h"
#include <QRandomGenerator>
#include <cmath>

Terrain::Terrain(int width, int height)
    : width(width), height(height), terrainPixmap(width, height) {
}

void Terrain::initialize() {
    terrainPixmap.fill(Qt::transparent);

    QPainter terrainPainter(&terrainPixmap);
    terrainPainter.fillRect(terrainPixmap.rect(), QColor(139, 69, 19));
}

void Terrain::clearAreaForPlayer(int playerX, int playerY) {
    QPainter painter(&terrainPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);

    int startX = playerX / TILE_SIZE;
    int startY = playerY / TILE_SIZE;

    for (int y = startY - 1; y <= startY + 3; ++y) {
        for (int x = startX - 1; x <= startX + 2; ++x) {
            if (x >= 0 && x < width / TILE_SIZE && y >= 0 && y < height / TILE_SIZE) {
                painter.fillRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, Qt::transparent);
            }
        }
    }
}

void Terrain::draw(QPainter &painter) {
    painter.drawPixmap(0, 0, terrainPixmap);
}

void Terrain::drawForeground(QPainter &painter, const QPixmap &foregroundImage) {
    /*
    QImage terrainImage = terrainPixmap.toImage();
    QImage foregroundMask = foregroundImage.toImage();
    for (int y = 0; y < height; y += TILE_SIZE) {
        for (int x = 0; x < width; x += TILE_SIZE) {
            if (terrainImage.pixelColor(x, y).alpha() > 0) {
                painter.drawPixmap(x, y, TILE_SIZE, TILE_SIZE, foregroundImage, x, y, TILE_SIZE, TILE_SIZE);
            }
        }
    }
*/
}




