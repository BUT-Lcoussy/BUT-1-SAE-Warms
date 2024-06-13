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

class GrapplingHook : public QObject
{
    Q_OBJECT
public:
    GrapplingHook();
    void startGrapplingHook(Player &player);
    void updateGrapplingHook(Terrain &terrain, Player &player);
    void endGrapplingHook();
    void draw(QPainter &painter);

    bool isHooked();
    bool isThrowed();

private:
    int timerStep;
    bool isStarted;
    QPoint hookPoint;
    QLineF trajectory;
    std::vector<QRect> listQRectToDraw;
};

#endif // GRAPPLINGHOOK_H
