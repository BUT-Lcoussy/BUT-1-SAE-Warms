#include "gamewidget.h"
#include <QPainter>
#include <QRandomGenerator>
#include <cmath>
#include <QDebug>
#include <future>
#include <iostream>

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
    pickaxeImage(":/images/images/pickaxe.png"),
    revolverImage(":/images/images/revolver.png"),
    player(WIDTH/4, HEIGHT/2,
           QPixmap(":/images/images/player_left.png"),
           QPixmap(":/images/images/player_right.png"), 100),
    dummy(WIDTH-(WIDTH/4), HEIGHT/2,
          QPixmap(":/images/images/enemy_left.png"),
          QPixmap(":/images/images/enemy_right.png"), 100),
    terrain(WIDTH, HEIGHT),
    // player(QRandomGenerator::global()->bounded(WIDTH - Player::WIDTH),
    //        QRandomGenerator::global()->bounded(HEIGHT - Player::HEIGHT),
    //        QPixmap(":/images/images/player_left.png"),
    //        QPixmap(":/images/images/player_right.png"), 100),
    // dummy(QRandomGenerator::global()->bounded(WIDTH - Player::WIDTH),
    //       QRandomGenerator::global()->bounded(HEIGHT - Player::HEIGHT),
    //       QPixmap(":/images/images/player_left.png"),
    //       QPixmap(":/images/images/player_right.png"), 100),
    currentWeapon(&pickaxe),
    ui(new UI(this))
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

    //    terrain.drawForeground(painter, foregroundImage);

    if (!player.isActuallyDead) {
        player.draw(painter);
    } else {
        terrain.draw(painter);
        dummy.draw(painter);
        player.respawn(dummy, terrain);
        player.isActuallyDead = false;
    }

    if (!dummy.isActuallyDead) {
        dummy.draw(painter);
    } else {
        terrain.draw(painter);
        player.draw(painter);
        dummy.respawn(player, terrain);
        dummy.isActuallyDead = false;
    }

    revolver.drawBullets(painter); // Draw bullets

    // Draw the current weapon in front of the player
    int weaponX, weaponY;
    if (player.isFacingRight()) {
        weaponX = player.getX() + Player::WIDTH -10;
    } else {
        weaponX = player.getX() - pickaxeImage.width() +10;
    }
    weaponY = player.getY() + (Player::HEIGHT / 2);

    QPixmap weaponImage;
    if (currentWeapon == &pickaxe) {
        weaponImage = pickaxeImage;
        this->player.setItsHorizontalSpeed(2.5);
    } else {
        this->player.setItsHorizontalSpeed(3.5);
        if (currentWeapon == &revolver) {
            weaponImage = revolverImage;
        }
    }

    if (!player.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage = weaponImage.transformed(transform);
    }

    painter.drawPixmap(weaponX, weaponY, weaponImage);

    for (QRect grapplingHookTiles : this->listGrapplingHook) {
        painter.drawRect(grapplingHookTiles);
    }
}


void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_1: changeWeapon(1); break;
    case Qt::Key_2: changeWeapon(2); break;
    case Qt::Key_E: ePressed = true; player.setIsGrapplingHookUses(true); break;
    case Qt::Key_Space: spacePressed = true; qDebug() << "key space pressed"; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = true; break;
    case Qt::Key_Right: rightDummyPressed = true; break;
    case Qt::Key_Up: upDummyPressed = true; dummy.jump(); break;
    case Qt::Key_E: eDummyPressed = true; player.setIsGrapplingHookUses(true); break;
    case Qt::Key_Space: spaceDummyPressed = true; qDebug() << "key space pressed"; break;
    }
}

void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = false; break;
    case Qt::Key_D: rightPressed = false; break;
    case Qt::Key_Z: upPressed = false; break;
    case Qt::Key_E: ePressed = true; player.setIsGrapplingHookUses(false); break;
    case Qt::Key_Space: spacePressed = false; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = false; break;
    case Qt::Key_Right: rightDummyPressed = false; break;
    case Qt::Key_Up: upDummyPressed = false; break;
    case Qt::Key_E: eDummyPressed = true; player.setIsGrapplingHookUses(false); break;
    case Qt::Key_Space: spaceDummyPressed = false; break;
    }
}

void GameWidget::mousePressEvent(QMouseEvent *event) {
    isPress = true;
    mouseX = event->x();
    mouseY = event->y();
    if (event->button() == Qt::LeftButton) {
        clicked = LEFT;
        currentWeapon->useLeftClick(terrain, mouseX, mouseY, player, dummy);
    } else if (event->button() == Qt::RightButton) {
        clicked = RIGHT;
        currentWeapon->useRightClick(terrain, mouseX, mouseY, player, dummy);
    }
}

void GameWidget::mouseMoveEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();

    //this->player.setItsHorizontalSpeed(5);

    if (isPress) {
        // if (currentWeapon == &pickaxe) {
        //     this->player.setItsHorizontalSpeed(2.5);
        // }

        if (clicked == LEFT) {
            currentWeapon->useLeftClick(terrain, mouseX, mouseY, player, dummy);
        } else if (clicked == RIGHT) {
            currentWeapon->useRightClick(terrain, mouseX, mouseY, player, dummy);
        }
    }
}

void GameWidget::mouseReleaseEvent(QMouseEvent *event) {
    isPress = false;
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

    trajectoryViseur1.setP1(player.getItsCenter());
    trajectoryViseur1.setP2(QPointF(mouseX, mouseY));
    trajectoryViseur1.setLength(player.WIDTH*1.5);
    viseurPlayer1.setRect(trajectoryViseur1.p2().x()-2, trajectoryViseur1.p2().y()-2, 4, 4);

    trajectoryViseur2.setP1(dummy.getItsCenter());
    trajectoryViseur2.setP2(QPointF(rightJoystickX, rightJoystickY) += trajectoryViseur2.p1());
    trajectoryViseur2.setLength(dummy.WIDTH*1.5);
    viseurPlayer2.setRect(trajectoryViseur2.p2().x()-2, trajectoryViseur2.p2().y()-2, 4, 4);

    if (ePressed) {
        int tempX = mouseX, tempY = mouseY;

        this->listGrapplingHook = player.useGrapplingHook(terrain, tempX, tempY);
        std::cout << "encore une fois";
    } else if (player.getIsGrapplingHookUses()) {
        player.updatePositionGrapplingHook(terrain);
        this->listGrapplingHook = player.updateGrapplingHook(terrain, QRect(player.getX(), player.getY(), player.WIDTH, player.HEIGHT));
    }


    player.applyGravity(HEIGHT, terrain);
    dummy.applyGravity(HEIGHT, terrain);

    revolver.updateBullets(terrain, player, dummy); // Update bullets

    if (player.getItsVictory()) {
        this->victory(player);
    } else if (dummy.getItsVictory()) {
        this->victory(dummy);
    }
    ui->updatePlayerInfo(player, dummy);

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

