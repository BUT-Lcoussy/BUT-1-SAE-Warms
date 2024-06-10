#include "rock.h"
#include <QRandomGenerator>

const QColor Rock::ROCK_COLOR = Qt::gray;

Rock::Rock(int startX, int startY, const QVector<QPoint>& shape)
    : x(startX), y(startY), shape(shape) {
    initializeTileColors();
}

void Rock::initializeTileColors() {
    for (int i = 0; i < shape.size(); ++i) {
        tileColors.append(randomGrayColor());
    }
}

void Rock::draw(QPainter &painter) {
    painter.setPen(Qt::NoPen);
    for (int i = 0; i < shape.size(); ++i) {
        painter.setBrush(tileColors[i]);
        const QPoint& point = shape[i];
        painter.drawRect(x + point.x() * TILE_SIZE, y + point.y() * TILE_SIZE, TILE_SIZE, TILE_SIZE);
    }
}

bool Rock::isTileSolid(int tileX, int tileY) const {
    for (const QPoint& point : shape) {
        if (x + point.x() * TILE_SIZE == tileX && y + point.y() * TILE_SIZE == tileY) {
            return true;
        }
    }
    return false;
}

QVector<QVector<QPoint>> Rock::predefinedShapes() {
    return {
        { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {0, 2}, {1, 2}, {2, 2}, {3, 2}, {4, 2} }, // Large rectangle
        { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {0, 2}, {1, 2}, {2, 2}, {3, 2}, {4, 2}, {5, 2} }, // Larger rectangle
        { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}, {0, 1}, {5, 1}, {0, 2}, {5, 2}, {0, 3}, {5, 3}, {0, 4}, {5, 4}, {0, 5}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5} }, // Square with hollow center
        { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {0, 1}, {3, 1}, {0, 2}, {3, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3} }, // L shape
        { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {0, 2}, {1, 2}, {2, 2}, {3, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {4, 0}, {4, 1}, {4, 2}, {4, 3} }, // T shape
        // Add more large shapes as needed
    };
}

QColor Rock::randomGrayColor()  const {
    int baseValue = 100;
    int variation = QRandomGenerator::global()->bounded(50);
    int grayValue = baseValue + variation;
    return QColor(grayValue, grayValue, grayValue);
}
