// page2.h
#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

class Page2 : public QWidget
{
    Q_OBJECT

public:
    explicit Page2(QWidget *parent = nullptr);

signals:
    void goToPage1();

private:
    QPushButton *buttonPage2;
};

#endif // HOMEPAGE_H
