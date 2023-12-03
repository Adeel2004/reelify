#include "menubar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include "homepage.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent) {
//    QHBoxLayout *titlebar = new QHBoxLayout();
    QHBoxLayout *menubarLayout = new QHBoxLayout(this);  // Set the layout for the menubar widget

    QPushButton *feed = new QPushButton();
    feed->setText("Feed");
    QPushButton *cam = new QPushButton();
    cam->setText("Camera");
    QPushButton *personalfeed = new QPushButton();
    personalfeed->setText("Personal Feed");
    settings = new QPushButton();
    settings->setText("Settings");

    feed->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color: rgb(142, 169, 161); color: rgb(9, 12, 10);}");
    cam->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color: rgb(142, 169, 161); color: rgb(9, 12, 10);}");
    personalfeed->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color: rgb(142, 169, 161); color: rgb(9, 12, 10);}");
    settings->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color: rgb(142, 169, 161); color: rgb(9, 12, 10);}");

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
