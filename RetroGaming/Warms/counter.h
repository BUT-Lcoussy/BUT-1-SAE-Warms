// counter.h
#ifndef COUNTER_H
#define COUNTER_H

#include <QElapsedTimer>
#include <QPainter>
#include <QString>

class Counter {
public:
    Counter();

    void start();
    void update();
    void draw(QPainter &painter);

private:
    QElapsedTimer timer;
    int frameCount;
    int fps;
    qint64 lastUpdate;
};

#endif // COUNTER_H
