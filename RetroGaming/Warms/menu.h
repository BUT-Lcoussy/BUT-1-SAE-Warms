#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class Menu : public QWidget
{
    Q_OBJECT

public:
    explicit Menu(QWidget *parent = nullptr);

signals:
    void playClicked();
    void exitClicked();

private:
    QPushButton *playButton;
    QPushButton *exitButton;
    QLabel *titleLabel;
    QVBoxLayout *layout;

    void setupUI();
};

#endif // MENU_H
