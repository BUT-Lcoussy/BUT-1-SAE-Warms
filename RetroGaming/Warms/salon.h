#ifndef SALON_H
#define SALON_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class Salon : public QWidget {
    Q_OBJECT

public:
    explicit Salon(QWidget *parent = nullptr);

signals:
    void startGame(const QString &player1Name, const QString &player2Name);

private slots:
    void onStartClicked();

private:
    QLineEdit *player1NameEdit;
    QLineEdit *player2NameEdit;
    QPushButton *startButton;
};

#endif // SALON_H
