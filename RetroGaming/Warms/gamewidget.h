#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>
#include <QKeyEvent>
#include <QTimer>
#include <QVector>
#include <QElapsedTimer>
#include <QMouseEvent>
#include <QPixmap>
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

enum click {LEFT, RIGHT};

class GameWidget : public QWidget {
    Q_OBJECT

public:
    GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    void victory(Player winner);
    void changeWeapon();
    void setPlayerNames(const QString &player1Name, const QString &player2Name);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

    void mouseReleaseEvent(QMouseEvent * event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    void updateGame();
    void checkCollisions();
    void changeWeapon(Player player);

    GamepadHandler *gamepadHandler;

    QRect viseurPlayer1;
    QRect viseurPlayer2;

    QLineF trajectoryViseur1;
    QLineF trajectoryViseur2;

    bool isPress;
    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed;
    bool leftDummyPressed, rightDummyPressed, upDummyPressed, downDummyPressed, spaceDummyPressed;
    bool onGround;
    click clicked;

    double rightJoystickX, rightJoystickY;
    double L2, R2;
    int mouseX, mouseY;


    QPixmap foregroundImage;
    QPixmap backgroundImage;

    QPixmap pickaxeImage1;
    QPixmap pickaxeImage2;
    QPixmap revolverImage1;
    QPixmap revolverImage2;
    QPixmap rifleImage1;
    QPixmap rifleImage2;
    QPixmap rocketImage1;
    QPixmap rocketImage2;

    Player player;
    Player dummy;
    Terrain terrain;

    Water *water;
    Powers *powers;

    Weapon *player1CurrentWeapon;
    Pickaxe player1Pickaxe;
    Revolver player1Revolver;
    Rifle player1Rifle;
    Rocket player1Rocket;

    Weapon *player2CurrentWeapon;
    Pickaxe player2Pickaxe;
    Revolver player2Revolver;
    Rifle player2Rifle;
    Rocket player2Rocket;

    QElapsedTimer mineCooldownTimer;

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
