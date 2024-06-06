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
           QPixmap(":/images/images/player_left.png"),
           QPixmap(":/images/images/player_right.png"), 100),
    dummy(QRandomGenerator::global()->bounded(WIDTH - Player::WIDTH),
           QRandomGenerator::global()->bounded(HEIGHT - Player::HEIGHT),
           QPixmap(":/images/images/player_left.png"),
           QPixmap(":/images/images/player_right.png"), 100),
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
    terrain.clearAreaForPlayer(dummy.getX(), dummy.getY());

    mineCooldownTimer.start();

    startTimer(TIMER_INTERVAL);
}

GameWidget::~GameWidget() {}

void GameWidget::victory(Player winner) {

}

void GameWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    terrain.draw(painter);

    terrain.drawForeground(painter, foregroundImage);

    player.draw(painter);

    dummy.draw(painter);
}

void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_Space: spacePressed = true; qDebug() << "key space pressed"; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = true; break;
    case Qt::Key_Right: rightDummyPressed = true; break;
    case Qt::Key_Up: upDummyPressed = true; dummy.jump(); break;
    case Qt::Key_Space: spaceDummyPressed = true; qDebug() << "key space pressed"; break;
    }
}

void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = false; break;
    case Qt::Key_D: rightPressed = false; break;
    case Qt::Key_Z: upPressed = false; break;
    case Qt::Key_Space: spacePressed = false; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = false; break;
    case Qt::Key_Right: rightDummyPressed = false; break;
    case Qt::Key_Up: upDummyPressed = false; break;
    case Qt::Key_Space: spaceDummyPressed = false; break;
    }
}

void GameWidget::mouseReleaseEvent(QMouseEvent *event) {
    isPress = false;
}

void GameWidget::mousePressEvent(QMouseEvent *event) {
    isPress = true;
    if (event->button() == Qt::LeftButton) {
        clicked = LEFT;
    }
    else if (event->button() == Qt::RightButton) {
        clicked = RIGHT;
    }
}

void GameWidget::mouseMoveEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();
    if (isPress) {
        if (clicked == LEFT) {
            mineTiles();
        }
        else if (clicked == RIGHT) {
            placeTiles();
        }
    }
}

void GameWidget::timerEvent(QTimerEvent *event) {
    updateGame();
    update();
}

void GameWidget::updateGame() {
    if (leftPressed) {
        player.moveLeft(terrain);
    }else if (leftDummyPressed){
        dummy.moveLeft(terrain);
    }
    if (rightPressed) {
        player.moveRight(terrain);
    }else if (rightDummyPressed){
        dummy.moveRight(terrain);
    }
    player.applyGravity(HEIGHT,terrain);
    dummy.applyGravity(HEIGHT,terrain);

    if (player.getItsVictory()) {
        this->victory(player);
    } else if (dummy.getItsVictory()) {
        this->victory(dummy);
    }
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
    int playerX = player.getX();
    int playerY = player.getY();
    int playerWidth = Player::WIDTH;
    int playerHeight = Player::HEIGHT;

    int enemyX = dummy.getX();
    int enemyY = dummy.getY();

    int playerCenterX = playerX + playerWidth / 2;
    int playerCenterY = playerY + playerHeight / 2;
    int distance = std::sqrt(std::pow(mouseX - playerCenterX, 2) + std::pow(mouseY - playerCenterY, 2));
    int placingRadius = 30;
    int maxDistance = 100;

    if (distance <= maxDistance) {
        terrain.placeTiles(mouseX, mouseY, placingRadius / TILE_SIZE, playerX, playerY, playerWidth, playerHeight, enemyX, enemyY);
        qDebug() << "Placing tiles at:" << mouseX << mouseY;
    }
}
