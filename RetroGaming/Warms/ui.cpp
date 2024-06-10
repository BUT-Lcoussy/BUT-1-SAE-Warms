#include "ui.h"
#include <QPixmap>
#include <QFontDatabase>
#include <QDebug>

UI::UI(QWidget *parent) : QWidget(parent) {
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
    playerLifeLabel->setGeometry(25, 650, 200, 50); // Set position and size

    playerHealthBar = new QProgressBar(this);
    playerHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: purple; width: 1px; }"
    );
    playerHealthBar->setMaximum(100);
    playerHealthBar->setValue(100);  // Ensure the bar shows something initially
    playerHealthBar->setGeometry(25, 700, 190, 30); // Set position and size

    playerLivesLabel = new QLabel(this);
    playerLivesLabel->setFont(pixelArtFont);
    playerLivesLabel->setStyleSheet("color: white;");
    playerLivesLabel->setGeometry(25, 750, 200, 50); // Set position and size

    // Dummy UI setup
    dummyLifeLabel = new QLabel("Dummy:", this);
    dummyLifeLabel->setFont(pixelArtFont);
    dummyLifeLabel->setStyleSheet("color: white;");
    dummyLifeLabel->setGeometry(1300, 650, 200, 50); // Set position and size

    dummyHealthBar = new QProgressBar(this);
    dummyHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: pink; width: 1px; }"
    );
    dummyHealthBar->setMaximum(100);
    dummyHealthBar->setValue(100);  // Ensure the bar shows something initially
    dummyHealthBar->setGeometry(1300, 700, 190, 30); // Set position and size

    dummyLivesLabel = new QLabel(this);
    dummyLivesLabel->setFont(pixelArtFont);
    dummyLivesLabel->setStyleSheet("color: white;");
    dummyLivesLabel->setGeometry(1300, 750, 200, 50); // Set position and size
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
