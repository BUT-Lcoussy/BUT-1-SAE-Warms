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


enum click {LEFT, RIGHT};

class GameWidget : public QWidget {
    Q_OBJECT

public:
    GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    void setPlayerNames(const QString &player1Name, const QString &player2Name);

    Player getPlayer();
    Player getDummy();
    bool getIsTimerRunning();
    void setIsTimerRunning(bool value);
    int getTimer();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

    void mouseReleaseEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:

    void updateGame();
    void checkCollisions();
    void changeWeapon();

    GamepadHandler *gamepadHandler;

    bool isTimerRunning;

    bool isPress;
    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed, ePressed, eReleased;
    bool leftDummyPressed, rightDummyPressed, upDummyPressed, downDummyPressed, spaceDummyPressed, eDummyPressed, eDummyReleased;
    bool onGround;
    click clicked;
    Counter counter;

    int timer;

    double rightJoystickX, rightJoystickY;
    double L2, R2;
    int mouseX, mouseY;

    QPixmap foregroundImage;
    QPixmap backgroundImage;
    QPixmap backgroundPixmap; // Background cached pixmap

    QPixmap playerPickaxeImage;
    QPixmap dummyPickaxeImage;
    QPixmap playerRevolverImage;
    QPixmap dummyRevolverImage;
    QPixmap playerRifleImage;
    QPixmap dummyRifleImage;
    QPixmap playerRocketImage;
    QPixmap dummyRocketImage;

    Player player;
    Player dummy;
    Terrain terrain;

    QElapsedTimer mineCooldownTimer;

    Water *water;
    Powers *powers;

    Weapon *playerCurrentWeapon;
    Pickaxe playerPickaxe;
    Revolver playerRevolver;
    Rifle playerRifle;
    Rocket playerRocket;

    Weapon *dummyCurrentWeapon;
    Pickaxe dummyPickaxe;
    Revolver dummyRevolver;
    Rifle dummyRifle;
    Rocket dummyRocket;

    GrapplingHook playerGrapplingHook;
    GrapplingHook dummyGrapplingHook;

    UI *ui;

    int WIDTH;
    int HEIGHT;
    static const int TILE_SIZE = 10;
    static const int TIMER_INTERVAL = 16; // Approximately 60 FPS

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
