#include "menu.h"
#include <QFontDatabase>
#include <QPalette>
#include <QPixmap>
#include <QDebug>

Menu::Menu(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void Menu::setupUI()
{
    // Load the Minecraft font from resources
    int fontId = QFontDatabase::addApplicationFont(":/fonts/Minecraft.ttf");
    if (fontId == -1) {
        qDebug() << "Failed to load Minecraft font.";
    }
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont pixelArtFont(fontFamily, 36);

    // Set up the title
    titleLabel = new QLabel("WARMS", this);
    QFont titleFont = pixelArtFont;
    titleFont.setPointSize(72);  // Increase the size for better visibility
    titleFont.setBold(true);  // Make the title bold
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #4B0082;");  // Darker violet color

    // Set up the buttons
    playButton = new QPushButton("JOUER", this);
    exitButton = new QPushButton("EXIT", this);

    QFont buttonFont = pixelArtFont;
    buttonFont.setPointSize(36);  // Slightly smaller size than title
    playButton->setFont(buttonFont);
    exitButton->setFont(buttonFont);

    // Style the buttons to match pixel art style
    QString buttonStyle = R"(
        QPushButton {
            color: pink;
            background: none;
            border: none;
        }
        QPushButton:hover {
            color: #4B0082;  /* Darker violet color on hover */
        }
    )";
    playButton->setStyleSheet(buttonStyle);
    exitButton->setStyleSheet(buttonStyle);

    // Connect the buttons to the signals
    connect(playButton, &QPushButton::clicked, this, &Menu::playClicked);
    connect(exitButton, &QPushButton::clicked, this, &Menu::exitClicked);

    // Set up the layout
    layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addSpacing(50);  // Add some spacing between title and buttons
    layout->addWidget(playButton);
    layout->addWidget(exitButton);
    layout->setAlignment(Qt::AlignCenter);

    // Set background image
    QPixmap background(":/images/images/fondmenu.png");
    QPalette palette;
    palette.setBrush(QPalette::Window, background.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    this->setPalette(palette);

    // Set the window size
    setFixedSize(800, 480);
}
