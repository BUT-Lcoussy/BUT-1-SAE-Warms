#include "gui.h"

GUI::GUI(QWidget *parent)
    : QWidget(parent)
{
    adjustWidgetSize();



}

GUI::~GUI() {}


void GUI::adjustWidgetSize() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int screenWidth = screenGeometry.width();
    int screenHeight = screenGeometry.height();

    int widgetWidth = static_cast<int>(screenWidth * 0.8);
    int widgetHeight = static_cast<int>(screenHeight * 0.8);

    this->resize(widgetWidth, widgetHeight);
}

