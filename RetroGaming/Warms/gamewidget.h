#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>
#include <QKeyEvent>
#include <QTimer>
#include <QVector>
#include <QElapsedTimer>
#include <QMouseEvent>
#include <QPixmap>
#include "grapplinghook.h"
#include "player.h"
#include "gamepadhandler.h"
#include "powers.h"
#include "terrain.h"
#include "weapon.h"
#include "pickaxe.h"
#include "revolver.h"
#include "ui.h"
#include "water.h"
#include "rifle.h"
#include "rocket.h"
#include "counter.h"

/**
 * @enum click
 * @brief Enumeration for mouse click types.
 */
enum click { LEFT, RIGHT };

/**
 * @class GameWidget
 * @brief A class representing the main game widget.
 */
class GameWidget : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs a GameWidget object.
     * @param parent The parent widget, default is nullptr.
     */
    GameWidget(QWidget *parent = nullptr);

    /**
     * @brief Destructs the GameWidget object.
     */
    ~GameWidget();

    /**
     * @brief Sets the names of the players.
     * @param player1Name Name of player 1.
     * @param player2Name Name of player 2.
     */
    void setPlayerNames(const QString &player1Name, const QString &player2Name);

    /**
     * @brief Gets the player object.
     * @return The player object.
     */
    Player getPlayer();

    /**
     * @brief Gets the dummy player object.
     * @return The dummy player object.
     */
    Player getDummy();

    /**
     * @brief Checks if the timer is running.
     * @return True if the timer is running, otherwise false.
     */
    bool getIsTimerRunning();

    /**
     * @brief Sets the timer running state.
     * @param value The new state of the timer.
     */
    void setIsTimerRunning(bool value);

    /**
     * @brief Gets the timer value.
     * @return The timer value.
     */
    int getTimer();

protected:
    /**
     * @brief Handles the paint event to render the game.
     * @param event The paint event.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Handles the key press event.
     * @param event The key event.
     */
    void keyPressEvent(QKeyEvent *event) override;

    /**
     * @brief Handles the key release event.
     * @param event The key event.
     */
    void keyReleaseEvent(QKeyEvent *event) override;

    /**
     * @brief Handles the timer event.
     * @param event The timer event.
     */
    void timerEvent(QTimerEvent *event) override;

    /**
     * @brief Handles the mouse release event.
     * @param event The mouse event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief Handles the mouse press event.
     * @param event The mouse event.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Handles the mouse move event.
     * @param event The mouse event.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    /**
     * @brief Updates the game state.
     */
    void updateGame();

    /**
     * @brief Checks for collisions in the game.
     */
    void checkCollisions();

    /**
     * @brief Changes the current weapon.
     */
    void changeWeapon();

    GamepadHandler *gamepadHandler; /**< Handler for gamepad input. */

    bool isTimerRunning; /**< Indicates if the timer is running. */

    bool isPress; /**< Indicates if the mouse button is pressed. */
    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed, ePressed, eReleased;
    bool leftDummyPressed, rightDummyPressed, upDummyPressed, downDummyPressed, spaceDummyPressed, eDummyPressed, eDummyReleased;
    bool onGround; /**< Indicates if the player is on the ground. */
    click clicked; /**< The type of mouse click. */
    Counter counter; /**< FPS counter. */

    int timer; /**< Game timer. */

    double rightJoystickX, rightJoystickY; /**< Right joystick coordinates. */
    double L2, R2; /**< Trigger values. */
    int mouseX, mouseY; /**< Mouse coordinates. */

    QPixmap foregroundImage; /**< Foreground image. */
    QPixmap backgroundImage; /**< Background image. */
    QPixmap backgroundPixmap; /**< Cached background pixmap. */

    QPixmap playerPickaxeImage; /**< Player pickaxe image. */
    QPixmap dummyPickaxeImage; /**< Dummy pickaxe image. */
    QPixmap playerRevolverImage; /**< Player revolver image. */
    QPixmap dummyRevolverImage; /**< Dummy revolver image. */
    QPixmap playerRifleImage; /**< Player rifle image. */
    QPixmap dummyRifleImage; /**< Dummy rifle image. */
    QPixmap playerRocketImage; /**< Player rocket image. */
    QPixmap dummyRocketImage; /**< Dummy rocket image. */

    Player player; /**< Player object. */
    Player dummy; /**< Dummy player object. */
    Terrain terrain; /**< Terrain object. */

    QElapsedTimer mineCooldownTimer; /**< Timer for mine cooldown. */

    Water *water; /**< Water object. */
    Powers *powers; /**< Powers object. */

    Weapon *playerCurrentWeapon; /**< Current weapon of the player. */
    Pickaxe playerPickaxe; /**< Player pickaxe object. */
    Revolver playerRevolver; /**< Player revolver object. */
    Rifle playerRifle; /**< Player rifle object. */
    Rocket playerRocket; /**< Player rocket object. */

    Weapon *dummyCurrentWeapon; /**< Current weapon of the dummy. */
    Pickaxe dummyPickaxe; /**< Dummy pickaxe object. */
    Revolver dummyRevolver; /**< Dummy revolver object. */
    Rifle dummyRifle; /**< Dummy rifle object. */
    Rocket dummyRocket; /**< Dummy rocket object. */

    GrapplingHook playerGrapplingHook; /**< Player grappling hook object. */
    GrapplingHook dummyGrapplingHook; /**< Dummy grappling hook object. */

    UI *ui; /**< UI object. */

    int WIDTH; /**< Game width. */
    int HEIGHT; /**< Game height. */
    static const int TILE_SIZE = 10; /**< Size of each tile. */
    static const int TIMER_INTERVAL = 16; /**< Timer interval for 60 FPS. */

private slots:
    void onButtonLeftChanged(bool pressed);
    void onButtonRightChanged(bool pressed);
    void onButtonUpChanged(bool pressed);
    void onButtonDownChanged(bool pressed);
    void onAxisLeftXChanged(double value);
    void onAxisLeftYChanged(double value);
    void onAxisRightXChanged(double value);
    void onAxisRightYChanged(double value);
    void onButtonAChanged(bool pressed);
    void onButtonBChanged(bool pressed);
    void onButtonXChanged(bool pressed);
    void onButtonYChanged(bool pressed);
    void onButtonL1Changed(bool pressed);
    void onButtonR1Changed(bool pressed);
    void onButtonL2Changed(double value);
    void onButtonR2Changed(double value);
};

#endif // GAMEWIDGET_H
