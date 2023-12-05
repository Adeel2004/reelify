#ifndef PERSONAL_FEED_H
#define PERSONAL_FEED_H

#include <QAbstractItemModel>
#include <QWidget>

class PersonalFeedPage : public QWidget
{
    Q_OBJECT

public:
    explicit PersonalFeedPage(QWidget *parent = nullptr);
signals:
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();
private:
};

#endif // PERSONAL_FEED_H
