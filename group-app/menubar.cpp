#include "menubar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include "homepage.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent) {
//    QHBoxLayout *titlebar = new QHBoxLayout();
    QHBoxLayout *menubarLayout = new QHBoxLayout(this);  // Set the layout for the menubar widget

    feed = new QPushButton();
    feed->setText("Feed");
    cam = new QPushButton();
    cam->setText("Camera");
    personalfeed = new QPushButton();
    personalfeed->setText("Personal Feed");
    settings = new QPushButton();
    settings->setText("Settings");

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
