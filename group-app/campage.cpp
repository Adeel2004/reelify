#include "campage.h"

#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>

CamPage::CamPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);
    layout->addWidget(titlebar);
    layout->addStretch();
    layout->addWidget(menubar);

    titlebar->setTitle("Cam");

    connect(menubar->settings, &QPushButton::clicked, this, &CamPage::goToSettings);
    connect(menubar->feed, &QPushButton::clicked, this, &CamPage::goToFeed);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &CamPage::goToPersonalFeed);
}
