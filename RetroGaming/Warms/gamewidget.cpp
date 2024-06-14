#include "gamewidget.h"
#include <QPainter>
#include <QRandomGenerator>
#include <cmath>
#include <QDebug>
#include <future>
#include <qscreen.h>
#include <QApplication>
#include <QFontDatabase>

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
    playerPickaxeImage(":/images/images/pickaxe.png"),
    dummyPickaxeImage(":/images/images/pickaxe.png"),
    playerRevolverImage(":/images/images/revolver.png"),
    dummyRevolverImage(":/images/images/revolver.png"),
    playerRifleImage(":/images/images/rifleViolet.png"),
    dummyRifleImage(":/images/images/rifleViolet.png"),
    playerRocketImage(":/images/images/bazookaViolet.png"),
    dummyRocketImage(":/images/images/bazookaViolet.png"),
    player(0, 0,
           QPixmap(":/images/images/player_left.png"),
           QPixmap(":/images/images/player_right.png"), 100),
    dummy(0, 0,
          QPixmap(":/images/images/enemy_left.png"),
          QPixmap(":/images/images/enemy_right.png"), 100),
    playerCurrentWeapon(&playerPickaxe),
    dummyCurrentWeapon(&dummyPickaxe),
    gamepadHandler(new GamepadHandler(this)),
    terrain(0, 0),
    ui(new UI(this)),
    playerGrapplingHook(),
    dummyGrapplingHook(),
    water(new Water(0, 0)),
    powers(new Powers(0, 0)),
    isTimerRunning(false) // Initialize the flag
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
    // Get screen size
    QScreen *screen = QGuiApplication::primaryScreen();
    QSize screenSize = screen->size();
    WIDTH = screenSize.width();
    HEIGHT = screenSize.height();

    player.setPosition(WIDTH / 4, HEIGHT / 2);
    dummy.setPosition(WIDTH - (WIDTH / 4), HEIGHT / 2);

    terrain = Terrain(WIDTH, HEIGHT);
    water = new Water(WIDTH, HEIGHT);
    powers = new Powers(WIDTH, HEIGHT);

    powers->setTerrain(&terrain); // Set the terrain for powers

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
    water->initialize();
    powers->initialize();
    timer = startTimer(TIMER_INTERVAL);
    isTimerRunning = true;

    // Set up UI layout
    ui->setGeometry(0, 0, WIDTH, HEIGHT);
    ui->raise();
}

void GameWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    terrain.draw(painter);

    painter.setBrush(Qt::black);
    playerGrapplingHook.draw(painter);
    dummyGrapplingHook.draw(painter);

    if (!player.isActuallyDead) {
        player.draw(painter);
    } else {
        terrain.draw(painter);
        dummy.draw(painter);
        player.respawn(dummy, terrain, *water);
        player.isActuallyDead = false;
    }

    if (!dummy.isActuallyDead) {
        dummy.draw(painter);
    } else {
        terrain.draw(painter);
        player.draw(painter);
        dummy.respawn(player, terrain, *water);
        dummy.isActuallyDead = false;
    }

    playerRevolver.drawBullets(painter); // Draw bullets
    dummyRevolver.drawBullets(painter); // Draw bullets
    playerRifle.drawBullets(painter);
    dummyRifle.drawBullets(painter);
    playerRocket.drawBullets(painter);// Draw bullets
    dummyRocket.drawBullets(painter);// Draw bullets

    water->draw(painter); // Draw water
    powers->draw(painter); // Draw powers    

    // Draw the current weapon in front of the player
    int weapon1X, weapon1Y;
    if (player.isFacingRight()) {
        weapon1X = player.getX() + Player::WIDTH -10;
    } else {
        weapon1X = player.getX() - playerPickaxeImage.width() +10;
    }
    weapon1Y = player.getY() + (Player::HEIGHT / 2);

    int weapon2X, weapon2Y;
    if (dummy.isFacingRight()) {
        weapon2X = dummy.getX() + Player::WIDTH -10;
    } else {
        weapon2X = dummy.getX() - dummyPickaxeImage.width() +10;
    }
    weapon2Y = dummy.getY() + (Player::HEIGHT / 2);

    QPixmap weaponImage1;
    if (playerCurrentWeapon == &playerPickaxe) {
        weaponImage1 = playerPickaxeImage;
        this->player.setItsHorizontalSpeed(2.5);
    }
    else if (playerCurrentWeapon == &playerRevolver) {
        weaponImage1 = playerRevolverImage;
        this->player.setItsHorizontalSpeed(3.5);
    }
    else if (playerCurrentWeapon == &playerRifle) {
        weaponImage1 = playerRifleImage;
        this->player.setItsHorizontalSpeed(3.5);
    }
    else {
        this->player.setItsHorizontalSpeed(3.5);
        if (playerCurrentWeapon == &playerRocket) {
            weaponImage1 = playerRocketImage;
        }
    }

    if (!player.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage1 = weaponImage1.transformed(transform);
    }

    QPixmap weaponImage2;
    if (dummyCurrentWeapon == &dummyPickaxe) {
        weaponImage2 = dummyPickaxeImage;
        this->dummy.setItsHorizontalSpeed(2.5);
    }
    else if (dummyCurrentWeapon == &dummyRevolver) {
        weaponImage2 = dummyRevolverImage;
        this->dummy.setItsHorizontalSpeed(3.5);
    }
    else if (dummyCurrentWeapon == &dummyRifle) {
        weaponImage2 = dummyRifleImage;
        this->dummy.setItsHorizontalSpeed(3.5);
    }
    else {
        this->player.setItsHorizontalSpeed(3.5);
        if (dummyCurrentWeapon == &dummyRocket) {
            weaponImage2 = dummyRocketImage;
        }
    }

    if (!dummy.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage2 = weaponImage2.transformed(transform);
    }

    painter.drawPixmap(weapon1X, weapon1Y, weaponImage1);
    painter.drawPixmap(weapon2X, weapon2Y, weaponImage2);
    painter.drawRect(*player.getItsViseur());
    painter.drawRect(*dummy.getItsViseur());
    painter.fillRect(*player.getItsViseur(), Qt::red);
    painter.fillRect(*dummy.getItsViseur(), Qt::red);
}

void GameWidget::updateGame() {
    if (playerGrapplingHook.isThrowed()) {
        if (isPress && clicked == LEFT) {
            playerGrapplingHook.endGrapplingHook();
        } else {
            if (ePressed) {
                playerGrapplingHook.updateGrapplingHook(terrain, player);
            } else {
                playerGrapplingHook.endGrapplingHook();
            }
        }
    } else {
        if (ePressed) {
            playerGrapplingHook.startGrapplingHook(player);
        }
    }

/*     if (dummyGrapplingHook.isThrowed()) {
        if (isPress && clicked == LEFT) {
            playerGrapplingHook.endGrapplingHook();
        } else {
            if (ePressed) {
                playerGrapplingHook.updateGrapplingHook(terrain, player);
            } else {
                playerGrapplingHook.endGrapplingHook();
            }
        }
    } else {
        if (ePressed) {
            playerGrapplingHook.startGrapplingHook(player);
        }
    }*/
    if (!playerGrapplingHook.isThrowed()) {
        if (leftPressed) {
            player.moveLeft(terrain);
        }
        if (rightPressed) {
            player.moveRight(terrain);
        }
        if (upPressed) {
            player.jump();
            upPressed = false;
        }
    }
    if (leftDummyPressed) {
        dummy.moveLeft(terrain);
    }
    if (rightDummyPressed) {
        dummy.moveRight(terrain);
    }
    if (upDummyPressed) {
        dummy.jump();
        upDummyPressed = false;
    }

    player.getTrajectoryViseur()->setP1(player.getItsCenter());
    player.getTrajectoryViseur()->setP2(QPointF(mouseX, mouseY));
    player.getTrajectoryViseur()->setLength(player.WIDTH*1.5);
    player.getItsViseur()->setRect(player.getTrajectoryViseur()->p2().x()-2, player.getTrajectoryViseur()->p2().y()-2, 4, 4);
    dummy.getTrajectoryViseur()->setP1(dummy.getItsCenter());
    dummy.getTrajectoryViseur()->setP2(QPointF(rightJoystickX, rightJoystickY) += dummy.getTrajectoryViseur()->p1());
    dummy.getTrajectoryViseur()->setLength(dummy.WIDTH*1.5);
    dummy.getItsViseur()->setRect(dummy.getTrajectoryViseur()->p2().x()-2, dummy.getTrajectoryViseur()->p2().y()-2, 4, 4);

    playerGrapplingHook.updateGrapplingHook(terrain, player);

    if (!playerGrapplingHook.isHooked()) {
        player.applyGravity(HEIGHT, terrain);
    }
    dummy.applyGravity(HEIGHT, terrain);

    if (this->L2 > 0.75) {
        dummyCurrentWeapon->useLeftClick(this->terrain, dummy.getTrajectoryViseur()->p2().x(), dummy.getTrajectoryViseur()->p2().y(), dummy, player);
    }

    if (this->R2 > 0.75) {
        dummyCurrentWeapon->useRightClick(this->terrain, dummy.getTrajectoryViseur()->p2().x(), dummy.getTrajectoryViseur()->p2().y(), dummy, player);
    }

    playerRevolver.updateBullets(terrain, player, dummy); // Update bullets
    dummyRevolver.updateBullets(terrain, player, dummy); // Update bullets
    playerRifle.updateBullets(terrain, player, dummy);
    dummyRifle.updateBullets(terrain, player, dummy);
    playerRocket.updateBullets(terrain, player, dummy);// Update bullets
    dummyRocket.updateBullets(terrain, player, dummy);// Update bullets

    water->update(); // Update water
    powers->update(); // Update powers
    terrain.updateDebris(); // Update debris


    // Check for power-up collisions
    QList<PowerUp> &powerUps = powers->getPowerUps();
    auto it = powerUps.begin();
    while (it != powerUps.end()) {
        if (powers->checkCollision(player.getX(), player.getY(), Player::WIDTH, Player::HEIGHT, *it)) {
            powers->applyPowerUp(it->type, player);
            it = powerUps.erase(it);
        } else if (powers->checkCollision(dummy.getX(), dummy.getY(), Player::WIDTH, Player::HEIGHT, *it)) {
            powers->applyPowerUp(it->type, dummy);
            it = powerUps.erase(it);
        } else {
            ++it;
        }
    }

    if (water->isPlayerInWater(player.getX(), player.getY(), Player::WIDTH, Player::HEIGHT)) {
        if (water->shouldApplyDamage(0)) { // Check damage for player 1
            player.takingDamage(Water::getDAMAGE_AMOUNT(), dummy, terrain);
        }
    }

    if (water->isPlayerInWater(dummy.getX(), dummy.getY(), Player::WIDTH, Player::HEIGHT)) {
        if (water->shouldApplyDamage(1)) { // Check damage for player 2
            dummy.takingDamage(Water::getDAMAGE_AMOUNT(), player, terrain);
        }
    }

    ui->updatePlayerInfo(player, dummy);
}


void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; player.jump(); break;
    case Qt::Key_R:
        player.setItsWeapondIndex(player.getItsWeaponIndex()+1);
        if (player.getItsWeaponIndex()> 4) {
            player.setItsWeapondIndex(player.getItsWeaponIndex()-1);
        }
        changeWeapon();
        break;
    case Qt::Key_F:
        player.setItsWeapondIndex(player.getItsWeaponIndex()-1);
        if (player.getItsWeaponIndex()< 1) {
            player.setItsWeapondIndex(player.getItsWeaponIndex()+1);
        }
        changeWeapon();
        break;
    case Qt::Key_E: ePressed = true; break;
    case Qt::Key_Space: spacePressed = true; qDebug() << "key space pressed"; break;
    }
/*     switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = true; break;
    case Qt::Key_Right: rightDummyPressed = true; break;
    case Qt::Key_Up: upPressed = true; break;
    case Qt::Key_Space: spaceDummyPressed = true; qDebug() << "key space pressed"; break;
    }*/
}

void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = false; break;
    case Qt::Key_D: rightPressed = false; break;
    case Qt::Key_Z: upPressed = false; break;
    case Qt::Key_Space: spacePressed = false; break;
    case Qt::Key_E: ePressed = false; break;
    }
/*     switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = false; break;
    case Qt::Key_Right: rightDummyPressed = false; break;
    case Qt::Key_Space: spaceDummyPressed = false; break;
    }
 */
}

void GameWidget::mousePressEvent(QMouseEvent *event) {
    isPress = true;
    mouseX = event->x();
    mouseY = event->y();
    QPointF tempTrajectoryViseur = player.getTrajectoryViseur()->p2();
    if (event->button() == Qt::LeftButton) {
        clicked = LEFT;
        playerCurrentWeapon->useLeftClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
    } else if (event->button() == Qt::RightButton) {
        clicked = RIGHT;
        playerCurrentWeapon->useRightClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
    }
}

void GameWidget::mouseMoveEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();
    QPointF tempTrajectoryViseur = player.getTrajectoryViseur()->p2();
    if (isPress) {
        if (clicked == LEFT) {
            playerCurrentWeapon->useLeftClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
        } else if (clicked == RIGHT) {
            playerCurrentWeapon->useRightClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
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

void GameWidget::changeWeapon() {
    switch (player.getItsWeaponIndex()) {
    case 1:
        playerCurrentWeapon = &playerPickaxe;
        qDebug() << "Selected pickaxe";
        break;
    case 2:
        playerCurrentWeapon = &playerRevolver;
        qDebug() << "Selected revolver";
        break;
    case 3:
        playerCurrentWeapon = &playerRifle;
        qDebug() << "Selected rifle";
        break;
    case 4:
        playerCurrentWeapon = &playerRocket;
        qDebug() << "Selected rocket";
        break;
    }
    switch (dummy.getItsWeaponIndex()) {
    case 1:
        dummyCurrentWeapon = &dummyPickaxe;
        qDebug() << "Selected pickaxe";
        break;
    case 2:
        dummyCurrentWeapon = &dummyRevolver;
        qDebug() << "Selected revolver";
        break;
    case 3:
        dummyCurrentWeapon = &dummyRifle;
        qDebug() << "Selected rifle";
        break;
    case 4:
        dummyCurrentWeapon = &dummyRocket;
        qDebug() << "Selected rocket";
        break;
    }
}

void GameWidget::onButtonLeftChanged(bool pressed) {}
void GameWidget::onButtonRightChanged(bool pressed) {}
void GameWidget::onButtonUpChanged(bool pressed) {
    if (pressed) {
        dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()+1);
        if (dummy.getItsWeaponIndex() > 4) {
            dummy.setItsWeapondIndex(dummy.getItsWeaponIndex()-1);
        }
        changeWeapon();
    }
}
void GameWidget::onButtonDownChanged(bool pressed) {
    if (pressed) {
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
    if (dummyGrapplingHook.isThrowed()) {
        if (pressed && this->R2 > 0.75) {
            playerGrapplingHook.endGrapplingHook();
        } else {
            if (pressed) {
                playerGrapplingHook.updateGrapplingHook(terrain, player);
            } else {
                playerGrapplingHook.endGrapplingHook();
            }
        }
    } else {
        if (pressed) {
            playerGrapplingHook.startGrapplingHook(player);
        }
    }
}

void GameWidget::onButtonL2Changed(double value) {
    this->R2 = value;
}

void GameWidget::onButtonR2Changed(double value) {
    this->L2 = value;
}

void GameWidget::setPlayerNames(const QString &player1Name, const QString &player2Name) {
    ui->setPlayerNames(player1Name, player2Name);
}

Player GameWidget::getPlayer() {return player;}
Player GameWidget::getDummy() {return dummy;}
bool GameWidget::getIsTimerRunning() {return isTimerRunning;}
void GameWidget::setIsTimerRunning(bool value) {isTimerRunning = value;}
int GameWidget::getTimer() {return timer;}

GameWidget::~GameWidget() {
    delete water;
}
