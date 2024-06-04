#include "gamewidget.h"
#include <QPainter>
#include <QRandomGenerator>
#include <cmath>
#include <QDebug>

GameWidget::GameWidget(QWidget *parent)
    : QWidget(parent),
    leftPressed(false),
    rightPressed(false),
    upPressed(false),
    downPressed(false),
    spacePressed(false),
    onGround(false),
    mouseX(0),
    mouseY(0),
    foregroundImage(":/images/images/foreground.png"),
    backgroundImage(":/images/images/background.png"),
    player(QRandomGenerator::global()->bounded(WIDTH - Player::WIDTH),
           QRandomGenerator::global()->bounded(HEIGHT - Player::HEIGHT),
           QPixmap(":/images/player.png")),
    terrain(WIDTH, HEIGHT) {

    // Verify that images are loaded correctly
    if (foregroundImage.isNull()) {
        qDebug() << "Failed to load foreground image";
    }
    if (backgroundImage.isNull()) {
        qDebug() << "Failed to load background image";
    }


    setFixedSize(WIDTH, HEIGHT);
    setFocusPolicy(Qt::StrongFocus);
    setFocus();


    // Initialize the terrain
    terrain.initialize();
    terrain.clearAreaForPlayer(player.getX(), player.getY());

    startTimer(TIMER_INTERVAL);
}

GameWidget::~GameWidget() {}

void GameWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    // Draw background image
    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    // Draw terrain
    terrain.draw(painter);

    // Draw foreground only on non-transparent parts of the terrain
    terrain.drawForeground(painter, foregroundImage);

    // Draw player
    player.draw(painter);




}

void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Left: leftPressed = true; player.moveLeft(); qDebug() << "key left pressed"; break;
    case Qt::Key_Right: rightPressed = true; player.moveRight(); break;
    case Qt::Key_Up: upPressed = true; player.jump(); break;
    case Qt::Key_Down: downPressed = true; break;
    case Qt::Key_Space: spacePressed = true; break;
    }
}



void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Left: leftPressed = false; break;
    case Qt::Key_Right: rightPressed = false; break;
    case Qt::Key_Up: upPressed = false; break;
    case Qt::Key_Down: downPressed = false; break;
    case Qt::Key_Space: spacePressed = false; break;
    }
}



void GameWidget::timerEvent(QTimerEvent *event) {
    updateGame();
    update();
}

void GameWidget::updateGame() {
    player.applyGravity(HEIGHT);

}


