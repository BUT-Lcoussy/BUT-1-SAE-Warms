#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "player.h"

class UI : public QWidget {
    Q_OBJECT

public:
    explicit UI(QWidget *parent = nullptr);

    void updatePlayerInfo(const Player &player, const Player &dummy);
    void setPlayerNames(const QString &player1Name, const QString &player2Name);

private:
    QLabel *playerLifeLabel;
    QProgressBar *playerHealthBar;
    QProgressBar *playerShieldBar;
    QLabel *playerLivesLabel;
    QLabel *playerRocketLabel;

    QLabel *dummyLifeLabel;
    QProgressBar *dummyHealthBar;
    QProgressBar *dummyShieldBar;
    QLabel *dummyLivesLabel;
    QLabel *dummyRocketLabel;
};

#endif // UI_H
