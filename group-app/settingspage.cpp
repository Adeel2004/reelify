#include "settingspage.h"
#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>

SettingsPage::SettingsPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);
    layout->addWidget(titlebar);
    layout->addStretch();
    layout->addWidget(menubar);

    connect(menubar->feed, &QPushButton::clicked, this, &SettingsPage::goToFeed);
}
