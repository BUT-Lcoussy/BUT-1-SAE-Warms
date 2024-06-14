#ifndef GUI_H
#define GUI_H

#include <QWidget>
#include "game.h"

/**
 * @class Gui
 * @brief A class representing the main GUI for the game.
 */
class Gui : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs a Gui object.
     * @param parent The parent widget, default is nullptr.
     */
    Gui(QWidget *parent = nullptr);

    /**
     * @brief Destructs the Gui object.
     */
    ~Gui();

private:
    Game *game; /**< The main game object. */
};

#endif // GUI_H
