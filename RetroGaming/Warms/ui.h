#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "player.h"

/**
 * @class UI
 * @brief A class representing the user interface for displaying player information.
 */
class UI : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs a UI object.
     * @param parent The parent widget, default is nullptr.
     */
    explicit UI(QWidget *parent = nullptr);

    /**
     * @brief Updates the player information displayed on the UI.
     * @param player The player whose information is to be displayed.
     * @param dummy The dummy player whose information is to be displayed.
     */
    void updatePlayerInfo(const Player &player, const Player &dummy);

    /**
     * @brief Sets the names of the players.
     * @param player1Name The name of player 1.
     * @param player2Name The name of player 2.
     */
    void setPlayerNames(const QString &player1Name, const QString &player2Name);

private:
    QLabel *playerLifeLabel; /**< Label for displaying player 1's life. */
    QProgressBar *playerHealthBar; /**< Progress bar for displaying player 1's health. */
    QProgressBar *playerShieldBar; /**< Progress bar for displaying player 1's shield. */
    QLabel *playerLivesLabel; /**< Label for displaying player 1's lives. */
    QLabel *playerRocketLabel; /**< Label for displaying player 1's rocket ammo. */

    QLabel *dummyLifeLabel; /**< Label for displaying player 2's (dummy's) life. */
    QProgressBar *dummyHealthBar; /**< Progress bar for displaying player 2's health. */
    QProgressBar *dummyShieldBar; /**< Progress bar for displaying player 2's shield. */
    QLabel *dummyLivesLabel; /**< Label for displaying player 2's lives. */
    QLabel *dummyRocketLabel; /**< Label for displaying player 2's rocket ammo. */
};

#endif // UI_H
