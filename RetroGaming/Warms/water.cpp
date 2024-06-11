#include "water.h"
#include <QColor>
#include <QLinearGradient>

Water::Water(int width, int height) : width(width), height(height), waterLevel(height) {
    waterPixmap = QPixmap(width, height);
    initialize();
    timer.start();
    damageTimers[0].start();
    damageTimers[1].start();

}

void Water::initialize() {
    waterPixmap.fill(Qt::transparent);
}

void Water::update() {
    if (timer.elapsed() >= INITIAL_DELAY) {
        if (timer.elapsed() >= INITIAL_DELAY + WATER_RISE_INTERVAL) {
            waterLevel -= WATER_RISE_AMOUNT * TILE_SIZE;
            if (waterLevel < 0) waterLevel = 0;
            timer.restart();
        }
    }
}

bool Water::shouldApplyDamage(int playerIndex) {
    if (damageTimers[playerIndex].elapsed() >= DAMAGE_INTERVAL) {
        damageTimers[playerIndex].restart();
        return true;
    }
    return false;
}


int Water::getDAMAGE_AMOUNT()
{
    return DAMAGE_AMOUNT;
}

void Water::draw(QPainter &painter) {
    QLinearGradient gradient(0, waterLevel, 0, height);
    gradient.setColorAt(0.0, QColor(80, 130, 255, 127));
    gradient.setColorAt(1.0, QColor(50, 50, 255, 200));
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRect(0, waterLevel, width, height - waterLevel);
}

bool Water::isPlayerInWater(int playerX, int playerY, int playerWidth, int playerHeight) {
    return (playerY + playerHeight) >= waterLevel;
}
