#include "gui.h"
#include <QVBoxLayout>

Gui::Gui(QWidget *parent)
    : QWidget(parent), game(new Game(this)) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(game);
    setLayout(layout);
}

Gui::~Gui() {
    delete game;
}
