#include "gamepadhandler.h"

GamepadHandler::GamepadHandler(QObject *parent) : QObject(parent) {
    gamepad = new QGamepad(0, this); // Assume the first connected gamepad (ID 0)

    connect(gamepad, &QGamepad::buttonLeftChanged, this, &GamepadHandler::buttonLeftChanged);
    connect(gamepad, &QGamepad::buttonRightChanged, this, &GamepadHandler::buttonRightChanged);
    connect(gamepad, &QGamepad::buttonUpChanged, this, &GamepadHandler::buttonUpChanged);
    connect(gamepad, &QGamepad::buttonDownChanged, this, &GamepadHandler::buttonDownChanged);
    connect(gamepad, &QGamepad::axisLeftXChanged, this, &GamepadHandler::axisLeftXChanged);
    connect(gamepad, &QGamepad::axisLeftYChanged, this, &GamepadHandler::axisLeftYChanged);
    connect(gamepad, &QGamepad::axisRightXChanged, this, &GamepadHandler::axisRightXChanged);
    connect(gamepad, &QGamepad::axisRightYChanged, this, &GamepadHandler::axisRightYChanged);
    connect(gamepad, &QGamepad::buttonAChanged, this, &GamepadHandler::buttonAChanged);
    connect(gamepad, &QGamepad::buttonBChanged, this, &GamepadHandler::buttonBChanged);
    connect(gamepad, &QGamepad::buttonXChanged, this, &GamepadHandler::buttonXChanged);
    connect(gamepad, &QGamepad::buttonYChanged, this, &GamepadHandler::buttonYChanged);
    connect(gamepad, &QGamepad::buttonL1Changed, this, &GamepadHandler::buttonL1Changed);
    connect(gamepad, &QGamepad::buttonR1Changed, this, &GamepadHandler::buttonR1Changed);
    connect(gamepad, &QGamepad::buttonL2Changed, this, &GamepadHandler::buttonL2Changed);
    connect(gamepad, &QGamepad::buttonR2Changed, this, &GamepadHandler::buttonR2Changed);
}
