#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

/**
 * @class Menu
 * @brief A class representing the main menu of the game.
 */
class Menu : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructs a Menu object.
     * @param parent The parent widget, default is nullptr.
     */
    explicit Menu(QWidget *parent = nullptr);

signals:
    /**
     * @brief Signal emitted when the play button is clicked.
     */
    void playClicked();

    /**
     * @brief Signal emitted when the exit button is clicked.
     */
    void exitClicked();

private:
    QPushButton *playButton; /**< Button to start the game. */
    QPushButton *exitButton; /**< Button to exit the game. */
    QLabel *titleLabel; /**< Title label for the menu. */
    QVBoxLayout *layout; /**< Layout for arranging widgets in the menu. */

    /**
     * @brief Sets up the UI components of the menu.
     */
    void setupUI();
};

#endif // MENU_H
