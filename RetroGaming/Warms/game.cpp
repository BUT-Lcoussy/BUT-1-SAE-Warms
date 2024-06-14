#include "game.h"
#include <QVBoxLayout>

Game::Game(QWidget *parent)
    : QWidget(parent), gameWidget(new GameWidget(this)) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(gameWidget);

    // if (gameWidget->getPlayer().getItsVictory() || gameWidget->getDummy().getItsVictory()) {
    //     layout->addWidget(victory());
    //     setLayout(layout);
    //     if (gameWidget->getIsTimerRunning()) {
    //         killTimer(gameWidget->getTimer());
    //         gameWidget->setIsTimerRunning(false); // Update the flag
    //         qDebug() << "Timer successfully killed.";
    //     }
    // }
    setLayout(layout);
}

Game::~Game() {
    delete gameWidget;
}


// QLabel *Game::victory() {
//     int fontId = QFontDatabase::addApplicationFont(":/fonts/Minecraft.ttf");
//     if (fontId == -1) {
//         qDebug() << "Failed to load Minecraft font.";
//     }
//     QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
//     QFont pixelArtFont(fontFamily, 36);

//     // Set up the title
//     QLabel *victoryTitle("VICTORY", this->gameWidget);
//     QFont victoryFont = pixelArtFont;
//     victoryFont.setPointSize(72);  // Increase the size for better visibility
//     victoryFont.setBold(true);  // Make the title bold
//     victoryTitle->setFont(victoryFont);
//     victoryTitle->setAlignment(Qt::AlignCenter);
//     victoryTitle->setStyleSheet("color: #4B0082;");  // Darker violet color
//     return victoryTitle;
// }
