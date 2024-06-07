#ifndef GAMEPADHANDLER_H
#define GAMEPADHANDLER_H

#include <QObject>
#include <QGamepad>

class GamepadHandler : public QObject {
    Q_OBJECT

public:
    explicit GamepadHandler(QObject *parent = nullptr);

signals:
    void axisLeftXChanged(double value);
    void axisLeftYChanged(double value);
    void axisRightXChanged(double value);
    void axisRightYChanged(double value);
    void buttonAChanged(bool pressed);
    void buttonBChanged(bool pressed);

private:
    QGamepad *gamepad;
};

#endif // GAMEPADHANDLER_H
