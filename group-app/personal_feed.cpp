#include "personal_feed.h"

#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>

PersonalFeedPage::PersonalFeedPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);
    layout->addWidget(titlebar);
    layout->addStretch();
    layout->addWidget(menubar);

    titlebar->setTitle("Personal Feed");

    connect(menubar->feed, &QPushButton::clicked, this, &PersonalFeedPage::goToFeed);
    connect(menubar->cam, &QPushButton::clicked, this, &PersonalFeedPage::goToCam);
    connect(menubar->settings, &QPushButton::clicked, this, &PersonalFeedPage::goToSettings);
}
