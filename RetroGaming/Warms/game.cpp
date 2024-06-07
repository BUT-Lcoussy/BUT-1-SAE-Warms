#include "game.h"
#include <QVBoxLayout>

Game::Game(QWidget *parent)
    : QWidget(parent), gameWidget(new GameWidget(this)) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(gameWidget);
    setLayout(layout);
}

Game::~Game() {
    delete gameWidget;
}


