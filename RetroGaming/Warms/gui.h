#ifndef GUI_H
#define GUI_H

#include <QWidget>
#include <QWidget>
#include <QScreen>
#include <QApplication>


class GUI : public QWidget
{
private:
    Q_OBJECT









public:
    GUI(QWidget *parent = nullptr);
    void adjustWidgetSize();
    ~GUI();
};
#endif // GUI_H
