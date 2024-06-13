#include "salon.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFontDatabase>
#include <QPalette>
#include <QPixmap>
#include <QDebug>

Salon::Salon(QWidget *parent) : QWidget(parent) {
    setupUI();
}

void Salon::setupUI() {
    // Load the Minecraft font from resources
    int fontId = QFontDatabase::addApplicationFont(":/fonts/Minecraft.ttf");
    if (fontId == -1) {
        qDebug() << "Failed to load Minecraft font.";
    }
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont pixelArtFont(fontFamily, 36);

    // Set up the title
    titleLabel = new QLabel("Enter Player Names", this);
    QFont titleFont = pixelArtFont;
    titleFont.setPointSize(48);  // Set size for better visibility
    titleFont.setBold(true);  // Make the title bold
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #4B0082;");  // Darker violet color

    // Set up the input fields and labels
    player1NameEdit = new QLineEdit(this);
    player2NameEdit = new QLineEdit(this);
    player1NameEdit->setFont(pixelArtFont);
    player2NameEdit->setFont(pixelArtFont);
    player1NameEdit->setStyleSheet("color: white; background-color: rgba(0,0,0,0.5);");
    player2NameEdit->setStyleSheet("color: white; background-color: rgba(0,0,0,0.5);");

    QLabel *player1Label = new QLabel("Player 1 Name:", this);
    QLabel *player2Label = new QLabel("Player 2 Name:", this);
    player1Label->setFont(pixelArtFont);
    player2Label->setFont(pixelArtFont);
    player1Label->setStyleSheet("color: pink;");
    player2Label->setStyleSheet("color: pink;");

    // Set up the button
    startButton = new QPushButton("Start Game", this);
    QFont buttonFont = pixelArtFont;
    buttonFont.setPointSize(36);  // Slightly smaller size than title
    startButton->setFont(buttonFont);
    startButton->setStyleSheet(R"(
        QPushButton {
            color: pink;
            background: none;
            border: none;
        }
        QPushButton:hover {
            color: #4B0082;
        }
    )");

    connect(startButton, &QPushButton::clicked, this, &Salon::onStartClicked);

    // Set up the layout
    layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addSpacing(20);

    QHBoxLayout *player1Layout = new QHBoxLayout();
    player1Layout->addWidget(player1Label);
    player1Layout->addWidget(player1NameEdit);
    layout->addLayout(player1Layout);

    QHBoxLayout *player2Layout = new QHBoxLayout();
    player2Layout->addWidget(player2Label);
    player2Layout->addWidget(player2NameEdit);
    layout->addLayout(player2Layout);

    layout->addSpacing(20);
    layout->addWidget(startButton);
    layout->setAlignment(Qt::AlignCenter);

    // Set background image
    QPixmap background(":/images/images/fondmenu.png");
    QPalette palette;
    palette.setBrush(QPalette::Window, background.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    this->setPalette(palette);

    // Set the window size
    setFixedSize(800, 480);
}

void Salon::onStartClicked() {
    QString player1Name = player1NameEdit->text();
    QString player2Name = player2NameEdit->text();
    emit startGame(player1Name, player2Name);
}
