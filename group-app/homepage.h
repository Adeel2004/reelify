// page2.h
#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);

signals:
    void goToPage1();
    void goToSettings();

private:
    QPushButton *buttonPage2;
};

#endif // HOMEPAGE_H
