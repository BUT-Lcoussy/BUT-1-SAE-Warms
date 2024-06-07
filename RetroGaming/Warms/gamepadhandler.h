#ifndef GAMEPADHANDLER_H
#define GAMEPADHANDLER_H

#include <QObject>
#include <QGamepad>

class GamepadHandler : public QObject {
    Q_OBJECT

public:
    explicit GamepadHandler(QObject *parent = nullptr);

signals:
    void buttonLeftChanged(bool pressed);
    void buttonRightChanged(bool pressed);
    void buttonUpChanged(bool pressed);
    void axisRightXChanged(double value);
    void axisRightYChanged(double value);
    void buttonAChanged(bool pressed);
    void buttonBChanged(bool pressed);

private:
    QGamepad *gamepad;
};

#endif // GAMEPADHANDLER_H
