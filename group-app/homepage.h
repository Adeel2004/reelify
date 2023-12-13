// homepage.h
#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMediaPlayer>
#include "titlebar.h"

class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);
    void playVideos();
    void pauseVideos();
    void translate();

signals:
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();

private:
    QPushButton *buttonPage2;
    QMediaPlayer* players[20];
    int playerCount = 0;
    TitleBar *titlebar;
};

#endif // HOMEPAGE_H
