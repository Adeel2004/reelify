#include "menubar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include "homepage.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent) {
//    QHBoxLayout *titlebar = new QHBoxLayout();
    QHBoxLayout *menubarLayout = new QHBoxLayout(this);  // Set the layout for the menubar widget

    feed = new QPushButton();
    QPixmap feed_icon = QPixmap(":/home_icon.png");
    feed->setIcon(QIcon(feed_icon));
    feed->setIconSize(QSize(40,40));

    cam = new QPushButton();
    QPixmap camera_icon = QPixmap(":/camera_icon.png");
    cam->setIcon(QIcon(camera_icon));
    cam->setIconSize(QSize(40,40));

    personalfeed = new QPushButton();
    QPixmap person_icon = QPixmap(":/person_icon.png");
    personalfeed->setIcon(QIcon(person_icon));
    personalfeed->setIconSize(QSize(40,40));

    settings = new QPushButton();
    QPixmap settings_icon = QPixmap(":/settings_icon.png");
    settings->setIcon(QIcon(settings_icon));
    settings->setIconSize(QSize(40,40));

    int buttonMinSize = 80;
    feed->setMinimumHeight(buttonMinSize);
    cam->setMinimumHeight(buttonMinSize);
    personalfeed->setMinimumHeight(buttonMinSize);
    settings->setMinimumHeight(buttonMinSize);

//    menubarLayout->addLayout(titlebar);
    menubarLayout->addWidget(feed);
    menubarLayout->addWidget(cam);
    menubarLayout->addWidget(personalfeed);
    menubarLayout->addWidget(settings);
}
