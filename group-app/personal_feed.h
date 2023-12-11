#ifndef PERSONAL_FEED_H
#define PERSONAL_FEED_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QMediaPlayer>

class PersonalFeedPage : public QWidget
{
    Q_OBJECT

public:
    explicit PersonalFeedPage(QWidget *parent = nullptr);
    void playVideos();
    void pauseVideos();

signals:
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();
private:
    QMediaPlayer* players[20];
    int playerCount = 0;
};

#endif // PERSONAL_FEED_H
