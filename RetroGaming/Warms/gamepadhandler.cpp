#include "gamepadhandler.h"

GamepadHandler::GamepadHandler(QObject *parent) : QObject(parent) {
    gamepad = new QGamepad(0, this); // Assume the first connected gamepad (ID 0)

    connect(gamepad, &QGamepad::buttonLeftChanged, this, &GamepadHandler::buttonLeftChanged);
    connect(gamepad, &QGamepad::buttonRightChanged, this, &GamepadHandler::buttonRightChanged);
    connect(gamepad, &QGamepad::buttonUpChanged, this, &GamepadHandler::buttonUpChanged);
    connect(gamepad, &QGamepad::axisRightXChanged, this, &GamepadHandler::axisRightXChanged);
    connect(gamepad, &QGamepad::axisRightYChanged, this, &GamepadHandler::axisRightYChanged);
    connect(gamepad, &QGamepad::buttonAChanged, this, &GamepadHandler::buttonAChanged);
    connect(gamepad, &QGamepad::buttonBChanged, this, &GamepadHandler::buttonBChanged);
}
