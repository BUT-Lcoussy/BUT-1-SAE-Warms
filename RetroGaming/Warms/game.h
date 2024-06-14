#ifndef GAME_H
#define GAME_H

#include <QWidget>
#include "gamewidget.h"
#include <QFontDatabase>

/**
 * @class Game
 * @brief A class representing the main game window.
 */
class Game : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs a Game object.
     * @param parent The parent widget, default is nullptr.
     */
    Game(QWidget *parent = nullptr);

    /**
     * @brief Destructs the Game object.
     */
    ~Game();

private:
    GameWidget *gameWidget; /**< Widget for the main game content. */
};

#endif // GAME_H
