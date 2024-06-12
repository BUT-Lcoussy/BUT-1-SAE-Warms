#include "salon.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

Salon::Salon(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QHBoxLayout *player1Layout = new QHBoxLayout();
    QLabel *player1Label = new QLabel("Player 1 Name:", this);
    player1NameEdit = new QLineEdit(this);
    player1Layout->addWidget(player1Label);
    player1Layout->addWidget(player1NameEdit);
    mainLayout->addLayout(player1Layout);

    QHBoxLayout *player2Layout = new QHBoxLayout();
    QLabel *player2Label = new QLabel("Player 2 Name:", this);
    player2NameEdit = new QLineEdit(this);
    player2Layout->addWidget(player2Label);
    player2Layout->addWidget(player2NameEdit);
    mainLayout->addLayout(player2Layout);

    startButton = new QPushButton("Start Game", this);
    mainLayout->addWidget(startButton);

    connect(startButton, &QPushButton::clicked, this, &Salon::onStartClicked);
}

void Salon::onStartClicked() {
    QString player1Name = player1NameEdit->text();
    QString player2Name = player2NameEdit->text();
    emit startGame(player1Name, player2Name);
}
