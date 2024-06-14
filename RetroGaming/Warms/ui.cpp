#include "ui.h"
#include <QPixmap>
#include <QFontDatabase>
#include <QDebug>
#include <QApplication>
#include <QScreen>
#include <QGuiApplication>

UI::UI(QWidget *parent) : QWidget(parent) {
    QScreen *screen = QGuiApplication::primaryScreen();
    QSize screenSize = screen->size();
    int screenWidth = screenSize.width();
    int screenHeight = screenSize.height();

    // Load the Minecraft font from resources
    int fontId = QFontDatabase::addApplicationFont(":/fonts/Minecraft.ttf");
    if (fontId == -1) {
        qDebug() << "Failed to load Minecraft font.";
    }
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont pixelArtFont(fontFamily, 24); // Reduced font size

    // Player UI setup
    playerLifeLabel = new QLabel("Player:", this);
    playerLifeLabel->setFont(pixelArtFont);
    playerLifeLabel->setStyleSheet("color: white;");
    playerLifeLabel->setGeometry(screenWidth * 0.01, screenHeight * 0.8, screenWidth * 0.08, screenHeight * 0.03);

    playerShieldBar = new QProgressBar(this);
    playerShieldBar->setStyleSheet(
        "QProgressBar { border: 1px solid grey; border-radius: 3px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(0, 128, 255, 127); width: 1px; }"
        );
    playerShieldBar->setMaximum(100);
    playerShieldBar->setGeometry(screenWidth * 0.01, screenHeight * 0.83, screenWidth * 0.08, screenHeight * 0.02);

    playerHealthBar = new QProgressBar(this);
    playerHealthBar->setStyleSheet(
        "QProgressBar { border: 1px solid grey; border-radius: 3px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(128, 0, 128, 127); width: 1px; }"
        );
    playerHealthBar->setMaximum(100);
    playerHealthBar->setGeometry(screenWidth * 0.01, screenHeight * 0.86, screenWidth * 0.08, screenHeight * 0.02);

    playerLivesLabel = new QLabel(this);
    playerLivesLabel->setFont(pixelArtFont);
    playerLivesLabel->setStyleSheet("color: white;");
    playerLivesLabel->setGeometry(screenWidth * 0.01, screenHeight * 0.89, screenWidth * 0.08, screenHeight * 0.03);

    playerRocketLabel = new QLabel("Rockets: 5", this);
    playerRocketLabel->setFont(pixelArtFont);
    playerRocketLabel->setStyleSheet("color: white;");
    playerRocketLabel->setGeometry(screenWidth * 0.01, screenHeight * 0.92, screenWidth * 0.08, screenHeight * 0.03);

    // Dummy UI setup
    dummyLifeLabel = new QLabel("Dummy:", this);
    dummyLifeLabel->setFont(pixelArtFont);
    dummyLifeLabel->setStyleSheet("color: white;");
    dummyLifeLabel->setGeometry(screenWidth * 0.91, screenHeight * 0.8, screenWidth * 0.08, screenHeight * 0.03);

    dummyShieldBar = new QProgressBar(this);
    dummyShieldBar->setStyleSheet(
        "QProgressBar { border: 1px solid grey; border-radius: 3px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(0, 128, 255, 127); width: 1px; }"
        );
    dummyShieldBar->setMaximum(100);
    dummyShieldBar->setGeometry(screenWidth * 0.91, screenHeight * 0.83, screenWidth * 0.08, screenHeight * 0.02);

    dummyHealthBar = new QProgressBar(this);
    dummyHealthBar->setStyleSheet(
        "QProgressBar { border: 1px solid grey; border-radius: 3px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(255, 192, 203, 127); width: 1px; }"
        );
    dummyHealthBar->setMaximum(100);
    dummyHealthBar->setGeometry(screenWidth * 0.91, screenHeight * 0.86, screenWidth * 0.08, screenHeight * 0.02);

    dummyLivesLabel = new QLabel(this);
    dummyLivesLabel->setFont(pixelArtFont);
    dummyLivesLabel->setStyleSheet("color: white;");
    dummyLivesLabel->setGeometry(screenWidth * 0.91, screenHeight * 0.89, screenWidth * 0.08, screenHeight * 0.03);

    dummyRocketLabel = new QLabel("Rockets: 5", this);
    dummyRocketLabel->setFont(pixelArtFont);
    dummyRocketLabel->setStyleSheet("color: white;");
    dummyRocketLabel->setGeometry(screenWidth * 0.91, screenHeight * 0.92, screenWidth * 0.08, screenHeight * 0.03);
}

void UI::updatePlayerInfo(const Player &player, const Player &dummy) {
    playerHealthBar->setValue(player.getItsLife());
    playerShieldBar->setValue(player.getItsShield());
    playerLivesLabel->setText("Lives: ");
    for (int i = 0; i < player.getItsLives(); ++i) {
        playerLivesLabel->setText(playerLivesLabel->text() + "❤");
    }
    playerRocketLabel->setText("Rockets: " + QString::number(player.getRocketAmmo()));

    dummyHealthBar->setValue(dummy.getItsLife());
    dummyShieldBar->setValue(dummy.getItsShield());
    dummyLivesLabel->setText("Lives: ");
    for (int i = 0; i < dummy.getItsLives(); ++i) {
        dummyLivesLabel->setText(dummyLivesLabel->text() + "❤");
    }
    dummyRocketLabel->setText("Rockets: " + QString::number(dummy.getRocketAmmo()));
}

void UI::setPlayerNames(const QString &player1Name, const QString &player2Name) {
    playerLifeLabel->setText(player1Name + ":");
    dummyLifeLabel->setText(player2Name + ":");
}
