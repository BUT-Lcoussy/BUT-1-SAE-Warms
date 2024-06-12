// counter.cpp
#include "counter.h"
#include <QFont>

Counter::Counter() : frameCount(0), fps(0), lastUpdate(0) {
    timer.start();
}

void Counter::start() {
    timer.restart();
}

void Counter::update() {
    ++frameCount;
    qint64 now = timer.elapsed();
    if (now - lastUpdate >= 1000) { // Mise à jour des FPS chaque seconde
        fps = frameCount;
        frameCount = 0;
        lastUpdate = now;
    }
}

void Counter::draw(QPainter &painter) {
    QFont font("Arial", 12);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(10, 20, QString("FPS: %1").arg(fps));
}
