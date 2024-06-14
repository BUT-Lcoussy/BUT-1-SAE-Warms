#ifndef SALON_H
#define SALON_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

/**
 * @class Salon
 * @brief A class representing the lobby where players enter their names before starting the game.
 */
class Salon : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs a Salon object.
     * @param parent The parent widget, default is nullptr.
     */
    explicit Salon(QWidget *parent = nullptr);

signals:
    /**
     * @brief Signal emitted when the start button is clicked.
     * @param player1Name The name of player 1.
     * @param player2Name The name of player 2.
     */
    void startGame(const QString &player1Name, const QString &player2Name);

private slots:
    /**
     * @brief Slot called when the start button is clicked.
     */
    void onStartClicked();

private:
    QLineEdit *player1NameEdit; /**< Line edit for player 1's name. */
    QLineEdit *player2NameEdit; /**< Line edit for player 2's name. */
    QPushButton *startButton; /**< Button to start the game. */

    QLabel *titleLabel; /**< Title label for the lobby. */
    QVBoxLayout *layout; /**< Layout for arranging widgets in the lobby. */

    /**
     * @brief Sets up the UI components of the lobby.
     */
    void setupUI();
};

#endif // SALON_H
