#ifndef GAME_H
#define GAME_H

#include <QWidget>
#include "gamewidget.h"
#include <QFontDatabase>

class Game : public QWidget {
    Q_OBJECT

public:
    Game(QWidget *parent = nullptr);
    ~Game();
    // QLabel * victory();



private:
    GameWidget *gameWidget;
};

#endif // GAME_H
