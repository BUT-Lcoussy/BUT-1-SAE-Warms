#include <QApplication>
#include "menu.h"
#include "gamewidget.h"
#include "salon.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Menu menu;
    GameWidget game;
    Salon salon;

    QObject::connect(&menu, &Menu::playClicked, [&]() {
        menu.hide();
        salon.show();
    });

    QObject::connect(&menu, &Menu::exitClicked, &app, &QApplication::quit);

    QObject::connect(&salon, &Salon::startGame, [&game, &salon](const QString &player1Name, const QString &player2Name) {
        salon.hide();
        game.setPlayerNames(player1Name, player2Name);
        game.showFullScreen();
    });

    menu.show();

    return app.exec();
}
