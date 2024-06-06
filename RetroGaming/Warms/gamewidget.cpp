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
    terrain(WIDTH, HEIGHT),
    currentWeapon(&pickaxe)
{
    if (foregroundImage.isNull()) {
        qDebug() << "Failed to load foreground image";
    }
    if (backgroundImage.isNull()) {
        qDebug() << "Failed to load background image";
    }

    setFixedSize(WIDTH, HEIGHT);
    setFocusPolicy(Qt::StrongFocus);
    setFocus();

    terrain.initialize();
    terrain.clearAreaForPlayer(player.getX(), player.getY());
    terrain.clearAreaForPlayer(dummy.getX(), dummy.getY());

    mineCooldownTimer.start();

    startTimer(TIMER_INTERVAL);
}

GameWidget::~GameWidget() {}

void GameWidget::victory(Player winner) {
    // Logique de victoire
}

void GameWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    terrain.draw(painter);

    terrain.drawForeground(painter, foregroundImage);

    player.draw(painter);

    dummy.draw(painter);

    revolver.drawBullets(painter); // Draw bullets
}

void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_1: changeWeapon(1); break;
    case Qt::Key_2: changeWeapon(2); break;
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
        currentWeapon->useLeftClick(terrain, mouseX, mouseY, player, dummy);
    } else if (event->button() == Qt::RightButton) {
        currentWeapon->useRightClick(terrain, mouseX, mouseY, player, dummy);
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
    } else if (leftDummyPressed) {
        dummy.moveLeft(terrain);
    }
    if (rightPressed) {
        player.moveRight(terrain);
    } else if (rightDummyPressed) {
        dummy.moveRight(terrain);
    }
    player.applyGravity(HEIGHT, terrain);
    dummy.applyGravity(HEIGHT, terrain);

    revolver.updateBullets(terrain, player, dummy); // Update bullets

    if (player.getItsVictory()) {
        this->victory(player);
    } else if (dummy.getItsVictory()) {
        this->victory(dummy);
    }
}

void GameWidget::changeWeapon(int weaponIndex) {
    switch (weaponIndex) {
    case 1:
        currentWeapon = &pickaxe;
        qDebug() << "Selected pickaxe";
        break;
    case 2:
        currentWeapon = &revolver;
        qDebug() << "Selected revolver";
        break;
    }
}
