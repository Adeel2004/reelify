#ifndef MENUBAR_H
#define MENUBAR_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QPushButton>

class MenuBar : public QWidget
{
    Q_OBJECT

public:
    explicit MenuBar(QWidget *parent = nullptr);
    QPushButton *settings;
    QPushButton *personalfeed;
    QPushButton *cam;
    QPushButton *feed;

private:
};

#endif // MENUBAR_H
