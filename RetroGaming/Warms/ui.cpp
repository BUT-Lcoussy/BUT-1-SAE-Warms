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

    playerHealthBar = new QProgressBar(this);
    playerHealthBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: purple; width: 1px; }"
    );
    playerHealthBar->setMaximum(100);
    playerHealthBar->setValue(100);  // Ensure the bar shows something initially

    playerLivesLabel = new QLabel(this);
    playerLivesLabel->setFont(pixelArtFont);
    playerLivesLabel->setStyleSheet("color: white;");

    playerLayout = new QVBoxLayout;
    playerLayout->addWidget(playerLifeLabel);
    playerLayout->addWidget(playerHealthBar);
    playerLayout->addWidget(playerLivesLabel);

    QVBoxLayout *playerContainer = new QVBoxLayout;
    playerContainer->addStretch();
    playerContainer->addLayout(playerLayout);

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
    dummyHealthBar->setValue(100);  // Ensure the bar shows something initially

    dummyLivesLabel = new QLabel(this);
    dummyLivesLabel->setFont(pixelArtFont);
    dummyLivesLabel->setStyleSheet("color: white;");

    dummyLayout = new QVBoxLayout;
    dummyLayout->addWidget(dummyLifeLabel);
    dummyLayout->addWidget(dummyHealthBar);
    dummyLayout->addWidget(dummyLivesLabel);

    QVBoxLayout *dummyContainer = new QVBoxLayout;
    dummyContainer->addStretch();
    dummyContainer->addLayout(dummyLayout);

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *bottomLayout = new QHBoxLayout;

    bottomLayout->addLayout(playerContainer);
    bottomLayout->addStretch();
    bottomLayout->addLayout(dummyContainer);

    mainLayout->addStretch();
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);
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
