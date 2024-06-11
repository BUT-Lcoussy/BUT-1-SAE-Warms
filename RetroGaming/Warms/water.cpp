#include "water.h"
#include <QColor>

Water::Water(int width, int height) : width(width), height(height), waterLevel(height) {
    waterPixmap = QPixmap(width, height);
    initialize();

    connect(&initialDelayTimer, &QTimer::timeout, this, &Water::startRising);
    connect(&riseTimer, &QTimer::timeout, this, &Water::rise);

    initialDelayTimer.setSingleShot(true);
    initialDelayTimer.start(INITIAL_DELAY);
}

void Water::initialize() {
    waterPixmap.fill(Qt::transparent);
}

void Water::startRising() {
    riseTimer.start(WATER_RISE_INTERVAL);
}

void Water::rise() {
    waterLevel -= WATER_RISE_AMOUNT * TILE_SIZE;
    if (waterLevel < 0) waterLevel = 0;
}

void Water::draw(QPainter &painter) {
    QColor waterColor(0, 80, 240, 127); // Blue color with transparency
    painter.setBrush(waterColor);
    painter.setPen(Qt::NoPen);
    painter.drawRect(0, waterLevel, width, height - waterLevel);
}

bool Water::isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight) {
    return (playerY + playerHeight) >= waterLevel;
}
