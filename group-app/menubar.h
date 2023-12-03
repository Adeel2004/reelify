#ifndef MENUBAR_H
#define MENUBAR_H

#include <QAbstractItemModel>
#include <QWidget>

class MenuBar : public QWidget
{
    Q_OBJECT

public:
    explicit MenuBar(QWidget *parent = nullptr);

private:
};

#endif // MENUBAR_H
