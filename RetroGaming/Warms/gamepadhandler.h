#ifndef GAMEPADHANDLER_H
#define GAMEPADHANDLER_H

#include <QObject>
#include <QGamepad>

/**
 * @class GamepadHandler
 * @brief A class to handle gamepad input events.
 */
class GamepadHandler : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Constructs a GamepadHandler object.
     * @param parent The parent QObject, default is nullptr.
     */
    explicit GamepadHandler(QObject *parent = nullptr);

signals:
    /**
     * @brief Signal emitted when the left button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonLeftChanged(bool pressed);

    /**
     * @brief Signal emitted when the right button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonRightChanged(bool pressed);

    /**
     * @brief Signal emitted when the up button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonUpChanged(bool pressed);

    /**
     * @brief Signal emitted when the down button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonDownChanged(bool pressed);

    /**
     * @brief Signal emitted when the left X-axis value changes.
     * @param value The new axis value.
     */
    void axisLeftXChanged(double value);

    /**
     * @brief Signal emitted when the left Y-axis value changes.
     * @param value The new axis value.
     */
    void axisLeftYChanged(double value);

    /**
     * @brief Signal emitted when the right X-axis value changes.
     * @param value The new axis value.
     */
    void axisRightXChanged(double value);

    /**
     * @brief Signal emitted when the right Y-axis value changes.
     * @param value The new axis value.
     */
    void axisRightYChanged(double value);

    /**
     * @brief Signal emitted when the A button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonAChanged(bool pressed);

    /**
     * @brief Signal emitted when the B button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonBChanged(bool pressed);

    /**
     * @brief Signal emitted when the X button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonXChanged(bool pressed);

    /**
     * @brief Signal emitted when the Y button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonYChanged(bool pressed);

    /**
     * @brief Signal emitted when the L1 button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonL1Changed(bool pressed);

    /**
     * @brief Signal emitted when the R1 button state changes.
     * @param pressed Whether the button is pressed.
     */
    void buttonR1Changed(bool pressed);

    /**
     * @brief Signal emitted when the L2 button value changes.
     * @param value The new button value.
     */
    void buttonL2Changed(double value);

    /**
     * @brief Signal emitted when the R2 button value changes.
     * @param value The new button value.
     */
    void buttonR2Changed(double value);

private:
    QGamepad *gamepad; /**< Pointer to the QGamepad object. */
};

#endif // GAMEPADHANDLER_H
