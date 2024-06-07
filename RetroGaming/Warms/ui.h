#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "player.h"
#include <qfont.h>

class UI : public QWidget {
    Q_OBJECT

public:
    explicit UI(QWidget *parent = nullptr);
    void updatePlayerInfo(const Player &player, const Player &dummy);

private:
    QLabel *playerLifeLabel;
    QProgressBar *playerHealthBar;
    QLabel *playerLivesLabel;
    QVBoxLayout *playerLayout;

    QLabel *dummyLifeLabel;
    QProgressBar *dummyHealthBar;
    QLabel *dummyLivesLabel;
    QVBoxLayout *dummyLayout;

    QLabel* createHeartLabel(int count);

    QPixmap heartPixmap;
    QFont pixelArtFont;
};

#endif // UI_H
