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
    void buttonDownChanged(bool pressed);
    void axisLeftXChanged(double value);
    void axisLeftYChanged(double value);
    void axisRightXChanged(double value);
    void axisRightYChanged(double value);
    void buttonAChanged(bool pressed);
    void buttonBChanged(bool pressed);
    void buttonXChanged(bool pressed);
    void buttonYChanged(bool pressed);
    void buttonL1Changed(bool pressed);
    void buttonR1Changed(bool pressed);
    void buttonL2Changed(double value);
    void buttonR2Changed(double value);
private:
    QGamepad *gamepad;
};

#endif // GAMEPADHANDLER_H
