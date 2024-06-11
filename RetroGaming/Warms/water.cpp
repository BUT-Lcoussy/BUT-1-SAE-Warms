#include "water.h"
#include <QColor>

Water::Water(int width, int height) : width(width), height(height), waterLevel(height), initialDelayElapsed(false) {
    waterPixmap = QPixmap(width, height);
    initialize();
    timer.start();
}

void Water::initialize() {
    waterPixmap.fill(Qt::transparent);
}

void Water::update() {
    if (!initialDelayElapsed && timer.elapsed() >= INITIAL_DELAY) {
        initialDelayElapsed = true;
        timer.restart();
    }

    if (initialDelayElapsed && timer.elapsed() >= WATER_RISE_INTERVAL) {
        waterLevel -= WATER_RISE_AMOUNT * TILE_SIZE;
        if (waterLevel < 0) waterLevel = 0;
        timer.restart();
    }
}

void Water::draw(QPainter &painter) {
    QColor waterColor(0, 0, 255, 127); // Blue color with transparency
    painter.setBrush(waterColor);
    painter.drawRect(0, waterLevel, width, height - waterLevel);
}

bool Water::isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight) {
    return (playerY + playerHeight) >= waterLevel;
}
