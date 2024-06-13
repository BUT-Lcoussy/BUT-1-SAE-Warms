#include "grapplinghook.h"
#include "player.h"
#include "terrain.h"
#include <iterator>

GrapplingHook::GrapplingHook() {}

void GrapplingHook::startGrapplingHook(Player &player)
{
    timerStep = 0;
    hookPoint = QPoint();
    isStarted = true;
    trajectory = *player.getTrajectoryViseur();
}

inline uint qHashRect(const QRect & r)
{
    return qHash(r.left()) + qHash(r.top()) + qHash(r.width()) + qHash(r.bottom());
}

inline std::vector<QRect> getTiles(QLineF trajectory, Terrain &terrain) {
    std::vector<QRect> list;
    QLineF iter = trajectory;
    QRect currentTile = terrain.getTile(iter.x2(), iter.y2());
    int length = iter.length();
    while (length > 0) {
        iter.setLength(length);
        if (qHashRect(terrain.getTile(iter.x2(), iter.y2())) != qHashRect(currentTile)) {
            list.push_back(currentTile);
        }
        length--;
    }
    return list;
}

void GrapplingHook::updateGrapplingHook(Terrain &terrain, Player &player)
{
    if (!isStarted) {
        return;
    }
    if (hookPoint.isNull()) {
        timerStep+=2;
        listQRectToDraw.clear();
        QLineF checkerCollide = trajectory.unitVector();
        QRect currentTile = terrain.getTile(checkerCollide.x2(), checkerCollide.y2());
        for (int step = 0; step < timerStep; ++step) {
            auto test = terrain.isTileSolid(checkerCollide.x2(), checkerCollide.y2());
            // qDebug() << "rectTile : X " << terrain.getTile(checkerCollide.p1().x(), checkerCollide.p1().y()).x() << "   Y " << terrain.getTile(checkerCollide.p1().x(), checkerCollide.p1().y()).y() << "     " << test;
            // qDebug() << "timerStep : " << timerStep;
            if (test) {
                // QPoint p2 = checkerCollide.p2().toPoint(); &p2
                // qDebug() << "ok 1 !" << p2.x() << "   " << p2.y();
                hookPoint = checkerCollide.p2().toPoint();
                qDebug() << "ok  2 !" << hookPoint.x() << "   " << hookPoint.y();
                timerStep = 0;
                // define a trajectory that we can update
                // this->trajectory.setPoints(this->starterPoint, this->hookPoint);
                break;
            } else {
                if (qHashRect(terrain.getTile(checkerCollide.x2(), checkerCollide.y2())) != qHashRect(currentTile)) {
                    listQRectToDraw.push_back(currentTile);
                }
                currentTile = terrain.getTile(checkerCollide.x2(), checkerCollide.y2());
            }
            checkerCollide.setLength(checkerCollide.length()+1);
            // checkerCollide.translate(checkerCollide.p2());
            // qDebug() << "P1 X " << checkerCollide.p1().x() << "    Y " << checkerCollide.p1().y();
            // qDebug() << "P2 X " << checkerCollide.p2().x() << "    Y " << checkerCollide.p2().y();
            // qDebug() << "newPos : X " << checkerCollide.x1() << "   Y : " << checkerCollide.y1();
        }
        // qDebug() << listQRectToDraw.size();
    } else {
        qDebug() << "is hooked";
        qDebug() << player.getItsCenter().x() << "   " << player.getItsCenter().y() << "    " << hookPoint.x() << "   " << hookPoint.y();
        QLineF trajectoryHooked(player.getItsCenter().x(),player.getItsCenter().y(), hookPoint.x(), hookPoint.y());
        qDebug() << player.getItsCenter().x() << "   " << player.getItsCenter().y() << "    " << hookPoint.x() << "   " << hookPoint.y();
        trajectoryHooked.setLength(trajectoryHooked.length()/10);
        int newX = player.getX()+trajectoryHooked.unitVector().dx()*5, newY = player.getY()+trajectoryHooked.unitVector().dy()*5;
        // qDebug() << "x1 " << trajectoryHooked.x1() << " y1 " << trajectoryHooked.y1() << "x2 " << trajectoryHooked.x2() << " y2 " << trajectoryHooked.y2();
        // qDebug() << "newX " << newX << "   y   " << newY;
        qDebug() << "dX " << trajectoryHooked.unitVector().dx() << "   dy " << trajectoryHooked.unitVector().dy();
        if (!player.checkTerrainCollision(newX, newY, terrain)) {
            qDebug() << "isn't collide : move";
            player.setPosition(newX, newY);
            listQRectToDraw = getTiles(trajectoryHooked, terrain);
            // listQRectToDraw.clear();
        }
    }
}


void GrapplingHook::endGrapplingHook() {
    isStarted = false;
    listQRectToDraw.clear();
    hookPoint = QPoint();
    qDebug() << "ok end";
}

void GrapplingHook::draw(QPainter &painter) {
    for (QRect grapplingHookTiles : listQRectToDraw) {
        painter.drawRect(grapplingHookTiles);
    }

}

bool GrapplingHook::isHooked()
{
    return !hookPoint.isNull();
}

bool GrapplingHook::isThrowed()
{
    return isStarted;
}
