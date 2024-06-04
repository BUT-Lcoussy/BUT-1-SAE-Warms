#ifndef GUI_H
#define GUI_H

#include <QWidget>
#include "game.h"

class Gui : public QWidget {
    Q_OBJECT

public:
    Gui(QWidget *parent = nullptr);
    ~Gui();

private:
    Game *game;
};

#endif // GUI_H
