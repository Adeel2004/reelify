#ifndef TITLEBAR_H
#define TITLEBAR_H

#include <QAbstractItemModel>
#include <QWidget>

class QLabel;

class TitleBar : public QWidget
{
    Q_OBJECT

public:
    explicit TitleBar(QWidget *parent = nullptr);
    void setTitle(const QString &newTitle);
    void translate();

private:
    QLabel *title; //
    QLabel *reelify;
};



#endif // TITLEBAR_H
