#ifndef GRAPPLINGHOOK_H
#define GRAPPLINGHOOK_H

#include <vector>
#include <QSet>
#include <QRect>
#include <QTimer>
#include <QDebug>
#include <QPainter>

class Player;
class Terrain;

/**
 * @class GrapplingHook
 * @brief A class to manage the grappling hook mechanics.
 */
class GrapplingHook : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Constructs a GrapplingHook object.
     */
    GrapplingHook();

    /**
     * @brief Starts the grappling hook.
     * @param player The player using the grappling hook.
     */
    void startGrapplingHook(Player &player);

    /**
     * @brief Updates the state of the grappling hook.
     * @param terrain The terrain where the grappling hook operates.
     * @param player The player using the grappling hook.
     */
    void updateGrapplingHook(Terrain &terrain, Player &player);

    /**
     * @brief Ends the grappling hook.
     */
    void endGrapplingHook();

    /**
     * @brief Draws the grappling hook on the provided QPainter.
     * @param painter The QPainter object to draw the grappling hook on.
     */
    void draw(QPainter &painter);

    /**
     * @brief Checks if the grappling hook is hooked.
     * @return True if the grappling hook is hooked, otherwise false.
     */
    bool isHooked();

    /**
     * @brief Checks if the grappling hook is thrown.
     * @return True if the grappling hook is thrown, otherwise false.
     */
    bool isThrowed();

private:
    int timerStep; /**< The timer step for the grappling hook. */
    bool isStarted; /**< Indicates if the grappling hook is started. */
    QPoint hookPoint; /**< The hook point of the grappling hook. */
    QLineF trajectory; /**< The trajectory of the grappling hook. */
    std::vector<QRect> listQRectToDraw; /**< List of rectangles to draw for the grappling hook. */
};

#endif // GRAPPLINGHOOK_H
