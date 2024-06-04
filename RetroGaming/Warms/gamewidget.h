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



    void mousePressEvent(QMouseEvent *event) override;  // Ajoutez cette ligne
    void mouseMoveEvent(QMouseEvent *event) override;   // Ajoutez cette ligne

private:
    void updateGame();
    void checkCollisions();
    void mineTiles();  // Ajouter cette ligne

    bool leftPressed, rightPressed, upPressed, downPressed, spacePressed;
    bool onGround;

    int mouseX, mouseY;

    QPixmap foregroundImage;
    QPixmap backgroundImage;

    Player player;
    Terrain terrain;

    QElapsedTimer mineCooldownTimer;

    static const int WIDTH = 1500;
    static const int HEIGHT = 800;
    static const int TILE_SIZE = 10;
    static const int TIMER_INTERVAL = 16; // Approximately 60 FPS
    static const int MINE_RADIUS = 50;    // Rayon de minage
};


#endif // GAMEWIDGET_H
