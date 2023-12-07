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

    titlebar->setTitle("Settings");

    // Dark mode toggle
    QPushButton *darkModeEnable = new QPushButton();
    darkModeEnable->setText("Toggle Dark Mode");
    connect(darkModeEnable, &QPushButton::clicked, this, &SettingsPage::toggleDarkMode);
    layout->addWidget(darkModeEnable);

    // Log out
    QPushButton *logoutButton = new QPushButton();
    logoutButton->setText("Logout");
    connect(logoutButton, &QPushButton::clicked, this, &SettingsPage::logout);
    layout->addWidget(logoutButton);

    // Font Size
    QPushButton *fontSizeToggle = new QPushButton();
    fontSizeToggle->setText("Toggle Font Size");
    connect(fontSizeToggle, &QPushButton::clicked, this, &SettingsPage::toggleFontSize);
    layout->addWidget(fontSizeToggle);

    layout->addStretch();
    layout->addWidget(menubar);
    connect(menubar->feed, &QPushButton::clicked, this, &SettingsPage::goToFeed);
    connect(menubar->cam, &QPushButton::clicked, this, &SettingsPage::goToCam);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &SettingsPage::goToPersonalFeed);
}
