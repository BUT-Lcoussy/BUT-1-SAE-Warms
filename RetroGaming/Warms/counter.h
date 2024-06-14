#ifndef COUNTER_H
#define COUNTER_H

#include <QElapsedTimer>
#include <QPainter>
#include <QString>

/**
 * @class Counter
 * @brief A class to count and display frames per second (FPS).
 */
class Counter {
public:
    /**
     * @brief Constructs a Counter object.
     */
    Counter();

    /**
     * @brief Starts or restarts the timer.
     */
    void start();

    /**
     * @brief Updates the frame count and calculates FPS.
     */
    void update();

    /**
     * @brief Draws the FPS counter on the provided QPainter.
     * @param painter The QPainter object to draw the FPS counter on.
     */
    void draw(QPainter &painter);

private:
    QElapsedTimer timer; /**< Timer to track elapsed time. */
    int frameCount;      /**< Number of frames counted. */
    int fps;             /**< Frames per second. */
    qint64 lastUpdate;   /**< Time of the last FPS update. */
};

#endif // COUNTER_H
