#include <QApplication>
#include "menu.h"
#include "gamewidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Menu menu;
    GameWidget game;

    QObject::connect(&menu, &Menu::playClicked, [&]() {
        menu.hide();
        game.showFullScreen();
    });

    QObject::connect(&menu, &Menu::exitClicked, &app, &QApplication::quit);

    menu.show();

    return app.exec();
}
