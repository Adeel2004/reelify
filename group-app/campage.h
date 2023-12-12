#ifndef CAMPAGE_H
#define CAMPAGE_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QPushButton>

class CamPage : public QWidget
{
    Q_OBJECT

public:
    explicit CamPage(QWidget *parent = nullptr);
    void uploadVideo();

signals:
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();
private:
};

#endif // CAMPAGE_H
