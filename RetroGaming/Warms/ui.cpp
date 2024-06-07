#include "ui.h"
#include <QPixmap>
#include <QFontDatabase>
#include <QDebug>

UI::UI(QWidget *parent) : QWidget(parent) {

    // Load the Minecraft font from resources
    int fontId = QFontDatabase::addApplicationFont(":/fonts/Minecraft.ttf");
    if (fontId == -1) {
        qDebug() << "Failed to load Minecraft font.";
    } else {
        QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
        pixelArtFont = QFont(fontFamily, 10);
    }

    // Load heart image
    heartPixmap = QPixmap(":/images/images/heart.png");

    // Player UI setup
    playerLifeLabel = new QLabel("Player:", this);
    playerLifeLabel->setFont(pixelArtFont);
    playerLifeLabel->setStyleSheet("color: white;");

    playerHealthBar = new QProgressBar(this);
    playerHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: purple; width: 1px; }"
        );
    playerHealthBar->setMaximum(100);

    playerLivesLabel = new QLabel(this);
    playerLivesLabel->setFont(pixelArtFont);
    playerLivesLabel->setStyleSheet("color: white;");

    playerLayout = new QVBoxLayout;
    playerLayout->addWidget(playerLifeLabel);
    playerLayout->addWidget(playerHealthBar);
    playerLayout->addWidget(playerLivesLabel);

    QHBoxLayout *playerContainer = new QHBoxLayout;
    playerContainer->addLayout(playerLayout);
    playerContainer->addStretch();

    // Dummy UI setup
    dummyLifeLabel = new QLabel("Dummy:", this);
    dummyLifeLabel->setFont(pixelArtFont);
    dummyLifeLabel->setStyleSheet("color: white;");

    dummyHealthBar = new QProgressBar(this);
    dummyHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: pink; width: 1px; }"
        );
    dummyHealthBar->setMaximum(100);

    dummyLivesLabel = new QLabel(this);
    dummyLivesLabel->setFont(pixelArtFont);
    dummyLivesLabel->setStyleSheet("color: white;");

    dummyLayout = new QVBoxLayout;
    dummyLayout->addWidget(dummyLifeLabel);
    dummyLayout->addWidget(dummyHealthBar);
    dummyLayout->addWidget(dummyLivesLabel);

    QHBoxLayout *dummyContainer = new QHBoxLayout;
    dummyContainer->addLayout(dummyLayout);
    dummyContainer->addStretch();

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *bottomLayout = new QHBoxLayout;

    bottomLayout->addLayout(playerContainer);
    bottomLayout->addStretch();
    bottomLayout->addLayout(dummyContainer);

    mainLayout->addStretch();  // Add empty space at the top
    mainLayout->addLayout(bottomLayout);  // Position the info boxes at the bottom

    setLayout(mainLayout);
}

void UI::updatePlayerInfo(const Player &player, const Player &dummy) {
    playerHealthBar->setValue(player.getItsLife());
    playerLivesLabel->setText("Vie: ");
    for (int i = 0; i < 3 - player.getItsDeath(); ++i) {  // Use getItsDeath() for number of lives
        playerLivesLabel->setText(playerLivesLabel->text() + "❤");  // Use heart symbol
    }

    dummyHealthBar->setValue(dummy.getItsLife());
    dummyLivesLabel->setText("Vie: ");
    for (int i = 0; 3 - dummy.getItsDeath(); ++i) {  // Use getItsDeath() for number of lives
        dummyLivesLabel->setText(dummyLivesLabel->text() + "❤");  // Use heart symbol
    }
}
