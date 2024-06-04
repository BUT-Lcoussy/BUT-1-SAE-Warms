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

class GameWidget : public QWidget {
    Q_OBJECT

public:
    GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

private:
    void updateGame();
    void checkCollisions();

    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed;
    bool onGround;

    int mouseX, mouseY;

    QPixmap foregroundImage;
    QPixmap backgroundImage;

    Player player;
    Terrain terrain;

    static const int WIDTH = 1500;
    static const int HEIGHT = 800;
    static const int TILE_SIZE = 10;
    static const int TIMER_INTERVAL = 16; // Approximately 60 FPS
};

#endif // GAMEWIDGET_H
