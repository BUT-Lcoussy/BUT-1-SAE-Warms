#ifndef SALON_H
#define SALON_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <Qlabel>
#include <QVBoxLayout>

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

    QLabel *titleLabel;
    QVBoxLayout *layout;

    void setupUI();
};

#endif // SALON_H
