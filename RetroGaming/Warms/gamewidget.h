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
#include "terrain.h"
#include "weapon.h"
#include "pickaxe.h"
#include "revolver.h"
#include "ui.h"
#include "gamepadhandler.h"

enum click {LEFT, RIGHT};

class GameWidget : public QWidget {
    Q_OBJECT

public:
    GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    void victory(Player winner);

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
    void changeWeapon(int weaponIndex);

    bool isPress;
    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed;
    bool leftDummyPressed, rightDummyPressed, upDummyPressed, downDummyPressed, spaceDummyPressed;
    bool onGround;
    click clicked;

    int mouseX, mouseY;

    GamepadHandler *gamepadHandler;

    QPixmap foregroundImage;
    QPixmap backgroundImage;
    QPixmap pickaxeImage;
    QPixmap revolverImage;

    Player player;
    Player dummy;
    Terrain terrain;

    QElapsedTimer mineCooldownTimer;

    Weapon *currentWeapon;
    Pickaxe pickaxe;
    Revolver revolver;

    UI *ui;

    static const int WIDTH = 1500;
    static const int HEIGHT = 800;
    static const int TILE_SIZE = 10;
    static const int TIMER_INTERVAL = 16; // Approximately 60 FPS

private slots:
    void onButtonLeftChanged(bool pressed);
    void onButtonRightChanged(bool pressed);
    void onButtonUpChanged(bool pressed);
    void onAxisRightXChanged(double value);
    void onAxisRightYChanged(double value);
    void onButtonAChanged(bool pressed);
    void onButtonBChanged(bool pressed);
};

#endif // GAMEWIDGET_H
