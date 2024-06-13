#include "gamewidget.h"
#include <QPainter>
#include <QRandomGenerator>
#include <cmath>
#include <QDebug>
#include <future>
#include <qscreen.h>
#include <QApplication>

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
    rifleImage(":/images/images/rifleViolet.png"),
    rocketImage(":/images/images/bazookaViolet.png"),
    player(0, 0,
           QPixmap(":/images/images/player_left.png"),
           QPixmap(":/images/images/player_right.png"), 100),
    dummy(0, 0,
          QPixmap(":/images/images/enemy_left.png"),
          QPixmap(":/images/images/enemy_right.png"), 100),
    terrain(0, 0),
    currentWeapon(&pickaxe),
    ui(new UI(this)),
    grapplingHook(),
    water(new Water(0, 0)),
    powers(new Powers(0, 0))
{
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
    startTimer(TIMER_INTERVAL);

    // Set up UI layout
    ui->setGeometry(0, 0, WIDTH, HEIGHT);
    ui->raise();
}

void GameWidget::victory(Player winner) {
    // Logique de victoire
}

void GameWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    terrain.draw(painter);

    painter.setBrush(Qt::black);
    grapplingHook.draw(painter);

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

    revolver.drawBullets(painter);
    rifle.drawBullets(painter);
    rocket.drawBullets(painter);// Draw bullets

    water->draw(painter); // Draw water
    powers->draw(painter); // Draw powers

    // Draw the current weapon in front of the player
    int weaponX, weaponY;
    if (player.isFacingRight()) {
        weaponX = player.getX() + Player::WIDTH - 10;
    } else {
        weaponX = player.getX() - pickaxeImage.width() + 10;
    }
    weaponY = player.getY() + (Player::HEIGHT / 2);

    QPixmap weaponImage;
    if (currentWeapon == &pickaxe) {
        weaponImage = pickaxeImage;
        this->player.setItsHorizontalSpeed(2.5);
    }
    else if (currentWeapon == &revolver) {
        weaponImage = revolverImage;
        this->player.setItsHorizontalSpeed(3.5);
    }
    else if (currentWeapon == &rifle) {
        weaponImage = rifleImage;
        this->player.setItsHorizontalSpeed(3.5);
    }
    else {
        this->player.setItsHorizontalSpeed(3.5);
        if (currentWeapon == &rocket) {
            weaponImage = rocketImage;
        }
    }

    if (!player.isFacingRight()) {
        QTransform transform;
        transform.scale(-1, 1);
        weaponImage = weaponImage.transformed(transform);
    }

    painter.drawPixmap(weaponX, weaponY, weaponImage);

    painter.setBrush(Qt::yellow);
    painter.drawRect(*player.getItsViseur());
}

void GameWidget::updateGame() {
    if (grapplingHook.isThrowed()) {
        if (isPress && clicked == LEFT) {
            grapplingHook.endGrapplingHook();
        } else {
            if (ePressed) {
                grapplingHook.updateGrapplingHook(terrain, player);
            } else {
                grapplingHook.endGrapplingHook();
            }
        }
    } else {
        if (ePressed) {
            grapplingHook.startGrapplingHook(player);
        }
    }
    if (!grapplingHook.isThrowed())
    {
        if (leftPressed) {
            player.moveLeft(terrain);
        }
        if (leftDummyPressed) {
            dummy.moveLeft(terrain);
        }
        if (rightPressed) {
            player.moveRight(terrain);
        }
        if (rightDummyPressed) {
            dummy.moveRight(terrain);
        }
        if (upPressed) {
            player.jump();
            upPressed = false;
        }
        if (upDummyPressed) {
            dummy.jump();
            upDummyPressed = false;
        }
    }
    player.getTrajectoryViseur()->setP1(player.getItsCenter());
    player.getTrajectoryViseur()->setP2(QPointF(mouseX, mouseY));
    player.getTrajectoryViseur()->setLength(player.WIDTH*1.5);
    player.getItsViseur()->setRect(player.getTrajectoryViseur()->p2().x()-2, player.getTrajectoryViseur()->p2().y()-2, 4, 4);

    grapplingHook.updateGrapplingHook(terrain, player);

    if (!grapplingHook.isHooked()) {
        player.applyGravity(HEIGHT, terrain);
    }
    dummy.applyGravity(HEIGHT, terrain);

    revolver.updateBullets(terrain, player, dummy);
    rifle.updateBullets(terrain, player, dummy);
    rocket.updateBullets(terrain, player, dummy);// Update bullets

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

    if (player.getItsVictory()) {
        this->victory(player);
    } else if (dummy.getItsVictory()) {
        this->victory(dummy);
    }
    ui->updatePlayerInfo(player, dummy);
}


void GameWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = true; break;
    case Qt::Key_D: rightPressed = true; break;
    case Qt::Key_Z: upPressed = true; break;
    case Qt::Key_1: changeWeapon(1); break;
    case Qt::Key_2: changeWeapon(2); break;
    case Qt::Key_3: changeWeapon(3); break;
    case Qt::Key_4: changeWeapon(4); break;
    case Qt::Key_E: ePressed = true; break;
    case Qt::Key_Space: spacePressed = true; qDebug() << "key space pressed"; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = true; break;
    case Qt::Key_Right: rightDummyPressed = true; break;
    case Qt::Key_Up: upPressed = true; break;
    case Qt::Key_Space: spaceDummyPressed = true; qDebug() << "key space pressed"; break;
    }
}

void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_Q: leftPressed = false; break;
    case Qt::Key_D: rightPressed = false; break;
    case Qt::Key_Space: spacePressed = false; break;
    case Qt::Key_E: ePressed = false; break;
    }
    switch (event->key()) {
    case Qt::Key_Left: leftDummyPressed = false; break;
    case Qt::Key_Right: rightDummyPressed = false; break;
    case Qt::Key_Space: spaceDummyPressed = false; break;
    }
}

void GameWidget::mousePressEvent(QMouseEvent *event) {
    isPress = true;
    mouseX = event->x();
    mouseY = event->y();
    QPointF tempTrajectoryViseur = player.getTrajectoryViseur()->p2();
    if (event->button() == Qt::LeftButton) {
        clicked = LEFT;
        currentWeapon->useLeftClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
    } else if (event->button() == Qt::RightButton) {
        clicked = RIGHT;
        currentWeapon->useRightClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
    }
}

void GameWidget::mouseMoveEvent(QMouseEvent *event) {
    mouseX = event->x();
    mouseY = event->y();
    QPointF tempTrajectoryViseur = player.getTrajectoryViseur()->p2();
    if (isPress) {
        if (clicked == LEFT) {
            currentWeapon->useLeftClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
        } else if (clicked == RIGHT) {
            currentWeapon->useRightClick(terrain, tempTrajectoryViseur.x(), tempTrajectoryViseur.y(), player, dummy);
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
    case 3:
        currentWeapon = &rifle;
        qDebug() << "Selected rifle";
        break;
    case 4:
        currentWeapon = &rocket;
        qDebug() << "Selected rocket";
        break;
    }
}

void GameWidget::setPlayerNames(const QString &player1Name, const QString &player2Name) {
    ui->setPlayerNames(player1Name, player2Name);
}

GameWidget::~GameWidget() {
    delete water;
}
