#include "menu.h"

Menu::Menu(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void Menu::setupUI()
{
    // Set up the title
    titleLabel = new QLabel("WARMS", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(72);  // Increase the size for better visibility
    titleFont.setBold(true);  // Make the title bold
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #4B0082;");  // Darker violet color

    // Set up the buttons
    playButton = new QPushButton("JOUER", this);
    exitButton = new QPushButton("EXIT", this);

    QFont buttonFont = playButton->font();
    buttonFont.setPointSize(36);  // Slightly smaller size than title
    playButton->setFont(buttonFont);
    exitButton->setFont(buttonFont);

    // Style the buttons to match pixel art style
    playButton->setStyleSheet("color: pink; background: none; border: none;");
    exitButton->setStyleSheet("color: pink; background: none; border: none;");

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

    // Set background color
    setStyleSheet("background-color: lightblue;");

    // Set the window size
    setFixedSize(800, 600);
}
