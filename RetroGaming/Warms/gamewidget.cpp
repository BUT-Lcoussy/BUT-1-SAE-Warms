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
    pickaxeImage1(":/images/images/pickaxe.png"),
    revolverImage1(":/images/images/revolver.png"),
    pickaxeImage2(":/images/images/pickaxe.png"),
    revolverImage2(":/images/images/revolver.png"),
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
    player1CurrentWeapon(&player1Pickaxe),
    player2CurrentWeapon(&player2Pickaxe),
    ui(new UI(this)),
    gamepadHandler(new GamepadHandler(this))
{
    connect(gamepadHandler, &GamepadHandler::buttonLeftChanged, this, &GameWidget::onButtonLeftChanged);
    connect(gamepadHandler, &GamepadHandler::buttonRightChanged, this, &GameWidget::onButtonLeftChanged);
    connect(gamepadHandler, &GamepadHandler::buttonUpChanged, this, &GameWidget::onButtonUpChanged);
    connect(gamepadHandler, &GamepadHandler::buttonDownChanged, this, &GameWidget::onButtonDownChanged);
    connect(gamepadHandler, &GamepadHandler::axisLeftXChanged, this, &GameWidget::onAxisLeftXChanged);
    connect(gamepadHandler, &GamepadHandler::axisLeftYChanged, this, &GameWidget::onAxisLeftYChanged);
    connect(gamepadHandler, &GamepadHandler::axisRightXChanged, this, &GameWidget::onAxisRightXChanged);
    connect(gamepadHandler, &GamepadHandler::axisRightYChanged, this, &GameWidget::onAxisRightYChanged);
    connect(gamepadHandler, &GamepadHandler::buttonAChanged, this, &GameWidget::onButtonAChanged);
    connect(gamepadHandler, &GamepadHandler::buttonBChanged, this, &GameWidget::onButtonBChanged);
    connect(gamepadHandler, &GamepadHandler::buttonXChanged, this, &GameWidget::onButtonXChanged);
    connect(gamepadHandler, &GamepadHandler::buttonYChanged, this, &GameWidget::onButtonYChanged);
    connect(gamepadHandler, &GamepadHandler::buttonR1Changed, this, &GameWidget::onButtonR1Changed);
    connect(gamepadHandler, &GamepadHandler::buttonR2Changed, this, &GameWidget::onButtonR2Changed);
    connect(gamepadHandler, &GamepadHandler::buttonL1Changed, this, &GameWidget::onButtonL1Changed);
    connect(gamepadHandler, &GamepadHandler::buttonL2Changed, this, &GameWidget::onButtonL2Changed);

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


    player1Revolver.drawBullets(painter); // Draw bullets
    player2Revolver.drawBullets(painter); // Draw bullets

    // Draw the current weapon in front of the player
    int weapon1X, weapon1Y;
    if (player.isFacingRight()) {
        weapon1X = player.getX() + Player::WIDTH -10;
    } else {
        weapon1X = player.getX() - pickaxeImage1.width() +10;
    }
    weapon1Y = player.getY() + (Player::HEIGHT / 2);

    int weapon2X, weapon2Y;
    if (dummy.isFacingRight()) {
        weapon2X = dummy.getX() + Player::WIDTH -10;
    } else {
        weapon2X = dummy.getX() - pickaxeImage2.width() +10;
    }
    weapon2Y = dummy.getY() + (Player::HEIGHT / 2);

    QPixmap weaponImage1;
    if (player1CurrentWeapon == &player1Pickaxe) {
        weaponImage1 = pickaxeImage1;
        this->player.setItsHorizontalSpeed(2.5);
    } else {
        this->player.setItsHorizontalSpeed(3.5);
        if (player1CurrentWeapon == &player1Revolver) {
            weaponImage1 = revolverImage1;
        }
    }

    if (!player.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage1 = weaponImage1.transformed(transform);
    }

    QPixmap weaponImage2;
    if (player2CurrentWeapon == &player2Pickaxe) {
        weaponImage2 = pickaxeImage2;
        this->dummy.setItsHorizontalSpeed(2.5);
    } else {
        this->dummy.setItsHorizontalSpeed(3.5);
        if (player2CurrentWeapon == &player2Revolver) {
            weaponImage2 = revolverImage2;
        }
    }

    if (!dummy.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage2 = weaponImage2.transformed(transform);
    }

    painter.drawPixmap(weapon1X, weapon1Y, weaponImage1);
    painter.drawPixmap(weapon2X, weapon2Y, weaponImage2);
    // std::cout << "rect";
    painter.drawRect(viseurPlayer1);
    painter.drawRect(viseurPlayer2);
}


void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_A:
        player.setItsWeapondIndex(player.getItsWeaponIndex()+1);
        if (player.getItsWeaponIndex()> 2) {
            player.setItsWeapondIndex(player.getItsWeaponIndex()-1);
        }
        changeWeapon();
        break;
    case Qt::Key_E:
        player.setItsWeapondIndex(player.getItsWeaponIndex()-1);
        if (player.getItsWeaponIndex()< 1) {
            player.setItsWeapondIndex(player.getItsWeaponIndex()+1);
        }
        changeWeapon();
        break;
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

void GameWidget::mousePressEvent(QMouseEvent *event) {
    isPress = true;
    mouseX = event->x();
    mouseY = event->y();
    if (event->button() == Qt::LeftButton) {
        clicked = LEFT;
        player1CurrentWeapon->useLeftClick(terrain, trajectoryViseur1.p2().x(), trajectoryViseur1.p2().y(), player, dummy);
    } else if (event->button() == Qt::RightButton) {
        clicked = RIGHT;
        player1CurrentWeapon->useRightClick(terrain, trajectoryViseur1.p2().x(), trajectoryViseur1.p2().y(), player, dummy);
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
            player1CurrentWeapon->useLeftClick(terrain, trajectoryViseur1.p2().x(), trajectoryViseur1.p2().y(), player, dummy);
        } else if (clicked == RIGHT) {
            player1CurrentWeapon->useRightClick(terrain, trajectoryViseur1.p2().x(), trajectoryViseur1.p2().y(), player, dummy);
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


    player.applyGravity(HEIGHT, terrain);
    dummy.applyGravity(HEIGHT, terrain);

    trajectoryViseur1.setP1(player.getItsCenter());
    trajectoryViseur1.setP2(QPointF(mouseX, mouseY));
    trajectoryViseur1.setLength(player.WIDTH*1.5);
    viseurPlayer1.setRect(trajectoryViseur1.p2().x()-2, trajectoryViseur1.p2().y()-2, 4, 4);

    trajectoryViseur2.setP1(dummy.getItsCenter());
    trajectoryViseur2.setP2(QPointF(rightJoystickX, rightJoystickY) += trajectoryViseur2.p1());
    trajectoryViseur2.setLength(dummy.WIDTH*1.5);
    viseurPlayer2.setRect(trajectoryViseur2.p2().x()-2, trajectoryViseur2.p2().y()-2, 4, 4);

    // if (this->L2 > 0.75) {
    //     player2CurrentWeapon->useLeftClick(this->terrain, this->trajectoryViseur2.p2().x(), this->trajectoryViseur2.p2().y(), dummy, player);
    // }

    // if (this->R2 > 0.75) {
    //     player2CurrentWeapon->useRightClick(this->terrain, this->trajectoryViseur2.p2().x(), this->trajectoryViseur2.p2().y(), dummy, player);
    // }

    player1Revolver.updateBullets(terrain, player, dummy); // Update bullets
    player2Revolver.updateBullets(terrain, player, dummy); // Update bullets

    if (player.getItsVictory()) {
        this->victory(player);
    } else if (dummy.getItsVictory()) {
        this->victory(dummy);
    }
    ui->updatePlayerInfo(player, dummy);

}

void GameWidget::changeWeapon() {
    switch (player.getItsWeaponIndex()) {
    case 1:
        player1CurrentWeapon = &player1Pickaxe;
        qDebug() << "Selected pickaxe";
        break;
    case 2:
        player1CurrentWeapon = &player1Revolver;
        qDebug() << "Selected revolver";
        break;
    }
    switch (dummy.getItsWeaponIndex()) {
    case 1:
        player2CurrentWeapon = &player2Pickaxe;
        qDebug() << "Selected pickaxe";
        break;
    case 2:
        player2CurrentWeapon = &player2Revolver;
        qDebug() << "Selected revolver";
        break;
    }
}

void GameWidget::onButtonLeftChanged(bool pressed) {}
void GameWidget::onButtonRightChanged(bool pressed) {}
void GameWidget::onButtonUpChanged(bool pressed) {
    if (pressed) {
        qDebug() << "fkjeig";
        dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()+1);
        if (dummy.getItsWeaponIndex() > 2) {
            dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()-1);
        }
        changeWeapon();
    }
}
void GameWidget::onButtonDownChanged(bool pressed) {
    if (pressed) {
        qDebug() << "feojgiehigehiegh";
        dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()-1);
        if (dummy.getItsWeaponIndex() < 1) {
            dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()+1);
        }
        changeWeapon();
    }
}
void GameWidget::onAxisLeftXChanged(double value) {
    if (value < -0.5) {
        leftDummyPressed = true;
    } else {
        leftDummyPressed = false;
    }
    if (value > 0.5) {
        rightDummyPressed = true;
    } else {
        rightDummyPressed = false;
    }
}
void GameWidget::onAxisLeftYChanged(double value) {
    // if (value < -0.5) {
    //     dummy.jump();
    // }
}
void GameWidget::onAxisRightXChanged(double value) {
    this->rightJoystickX = value;
}
void GameWidget::onAxisRightYChanged(double value) {
    this->rightJoystickY = value;
}
void GameWidget::onButtonAChanged(bool pressed) {
}
void GameWidget::onButtonBChanged(bool pressed) {

}
void GameWidget::onButtonXChanged(bool pressed) {
}
void GameWidget::onButtonYChanged(bool pressed) {

}

void GameWidget::onButtonL1Changed(bool pressed) {
    if (pressed) {
        dummy.jump();
    }
}

void GameWidget::onButtonR1Changed(bool pressed) {
}

void GameWidget::onButtonL2Changed(double value) {
    if (value > 0.75) {
        player2CurrentWeapon->useRightClick(this->terrain, this->trajectoryViseur2.p2().x(), this->trajectoryViseur2.p2().y(), dummy, player);
    }
    this->R2 = value;
    qDebug() << value;
}

void GameWidget::onButtonR2Changed(double value) {
    if (value > 0.75) {
        player2CurrentWeapon->useLeftClick(this->terrain, this->trajectoryViseur2.p2().x(), this->trajectoryViseur2.p2().y(), dummy, player);
    }
    this->L2 = value;
    qDebug() << value;
}
