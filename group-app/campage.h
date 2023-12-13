#ifndef CAMPAGE_H
#define CAMPAGE_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QPushButton>
#include <titlebar.h>

class CamPage : public QWidget
{
    Q_OBJECT

public:
    explicit CamPage(QWidget *parent = nullptr);
    void uploadVideo();
    void translate();

signals:
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();
private:
    QPushButton *uploadBtn;
    TitleBar *titlebar;
};

#endif // CAMPAGE_H
