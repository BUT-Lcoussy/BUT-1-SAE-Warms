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
    QFont pixelArtFont(fontFamily, 36);

    // Player UI setup
    playerLifeLabel = new QLabel("Player:", this);
    playerLifeLabel->setFont(pixelArtFont);
    playerLifeLabel->setStyleSheet("color: white;");
    playerLifeLabel->setGeometry(screenWidth * 0.02, screenHeight * 0.81, screenWidth * 0.11, screenHeight * 0.04);

    playerHealthBar = new QProgressBar(this);
    playerHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(128, 0, 128, 127); width: 1px; }"
        );
    playerHealthBar->setMaximum(100);
    playerHealthBar->setGeometry(screenWidth * 0.02, screenHeight * 0.87, screenWidth * 0.11, screenHeight * 0.04);

    playerLivesLabel = new QLabel(this);
    playerLivesLabel->setFont(pixelArtFont);
    playerLivesLabel->setStyleSheet("color: white;");
    playerLivesLabel->setGeometry(screenWidth * 0.02, screenHeight * 0.94, screenWidth * 0.11, screenHeight * 0.04);

    // Dummy UI setup
    dummyLifeLabel = new QLabel("Dummy:", this);
    dummyLifeLabel->setFont(pixelArtFont);
    dummyLifeLabel->setStyleSheet("color: white;");
    dummyLifeLabel->setGeometry(screenWidth * 0.87, screenHeight * 0.81, screenWidth * 0.11, screenHeight * 0.04);

    dummyHealthBar = new QProgressBar(this);
    dummyHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; background-color: rgba(0, 0, 0, 0); }"
        "QProgressBar::chunk { background-color: rgba(255, 192, 203, 127); width: 1px; }"
        );
    dummyHealthBar->setMaximum(100);
    dummyHealthBar->setGeometry(screenWidth * 0.87, screenHeight * 0.87, screenWidth * 0.11, screenHeight * 0.04);

    dummyLivesLabel = new QLabel(this);
    dummyLivesLabel->setFont(pixelArtFont);
    dummyLivesLabel->setStyleSheet("color: white;");
    dummyLivesLabel->setGeometry(screenWidth * 0.87, screenHeight * 0.94, screenWidth * 0.11, screenHeight * 0.04);
}

void UI::updatePlayerInfo(const Player &player, const Player &dummy) {
    playerHealthBar->setValue(player.getItsLife());
    playerLivesLabel->setText("Lives: ");
    for (int i = 0; i < player.getItsLives(); ++i) {
        playerLivesLabel->setText(playerLivesLabel->text() + "❤");
    }

    dummyHealthBar->setValue(dummy.getItsLife());
    dummyLivesLabel->setText("Lives: ");
    for (int i = 0; i < dummy.getItsLives(); ++i) {
        dummyLivesLabel->setText(dummyLivesLabel->text() + "❤");
    }
}

void UI::setPlayerNames(const QString &player1Name, const QString &player2Name) {
    playerLifeLabel->setText(player1Name + ":");
    dummyLifeLabel->setText(player2Name + ":");
}
