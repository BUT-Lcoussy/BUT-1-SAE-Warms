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
    terrain(WIDTH, HEIGHT)
{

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

    mineCooldownTimer.start();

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
    case Qt::Key_Q: leftPressed = true; player.moveLeft(); qDebug() << "key left pressed"; break;
    case Qt::Key_D: rightPressed = true; player.moveRight(); break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_Down: downPressed = true; break;
    case Qt::Key_Space: spacePressed = true; qDebug() << "key space pressed"; break;
    }
}

void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = false; break;
    case Qt::Key_D: rightPressed = false; break;
    case Qt::Key_Z: spacePressed = false; break;
    case Qt::Key_Space: spacePressed = false; break;
    }
}


void GameWidget::mousePressEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();
    if (event->button() == Qt::LeftButton) {
        mineTiles();
    }
    else if (event->button() == Qt::RightButton) {
        placeTiles();
    }
}

void GameWidget::mouseMoveEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();
}


void GameWidget::timerEvent(QTimerEvent *event) {
    updateGame();
    update();
}

void GameWidget::updateGame() {
    if (leftPressed) {
        player.moveLeft();
    }
    if (rightPressed) {
        player.moveRight();
    }
    player.applyGravity(HEIGHT);
}

void GameWidget::mineTiles() {
    int playerX = player.getX() + Player::WIDTH / 2;
    int playerY = player.getY() + Player::HEIGHT / 2;
    int distance = std::sqrt(std::pow(mouseX - playerX, 2) + std::pow(mouseY - playerY, 2));


    if (distance <= maxDistance) {
        terrain.mineTiles(mouseX, mouseY, miningRadius / TILE_SIZE);
        qDebug() << "Mining tiles at:" << mouseX << mouseY;
    }
}

void GameWidget::placeTiles() {
    int playerX = player.getX() + Player::WIDTH / 2;
    int playerY = player.getY() + Player::HEIGHT / 2;
    int distance = std::sqrt(std::pow(mouseX - playerX, 2) + std::pow(mouseY - playerY, 2));
    int placingRadius = 30; // Adjust the placing radius as needed
    int maxDistance = 100; // Max distance to place

    if (distance <= maxDistance) {
        terrain.placeTiles(mouseX, mouseY, placingRadius / TILE_SIZE);
        qDebug() << "Placing tiles at:" << mouseX << mouseY;
    }
}
