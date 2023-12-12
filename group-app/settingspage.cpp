#include "settingspage.h"
#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>
#include <QComboBox>
#include <QLabel>

SettingsPage::SettingsPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);
    layout->addWidget(titlebar);

    titlebar->setTitle(tr("Settings"));

    // Dark mode toggle
    QPushButton *darkModeEnable = new QPushButton();
    darkModeEnable->setText(tr("Toggle Dark Mode"));
    connect(darkModeEnable, &QPushButton::clicked, this, &SettingsPage::toggleDarkMode);
    layout->addWidget(darkModeEnable);

    // Log out
    QPushButton *logoutButton = new QPushButton();
    logoutButton->setText(tr("Logout"));
    connect(logoutButton, &QPushButton::clicked, this, &SettingsPage::logout);
    layout->addWidget(logoutButton);

    // Font Size
    QPushButton *fontSizeToggle = new QPushButton();
    fontSizeToggle->setText(tr("Toggle Font Size"));
    connect(fontSizeToggle, &QPushButton::clicked, this, &SettingsPage::toggleFontSize);
    layout->addWidget(fontSizeToggle);

    QLabel *languageSelectPrompt = new QLabel(tr("Change Language"));
    layout->addWidget(languageSelectPrompt);
    QComboBox *languageSelect = new QComboBox();
    languageSelect->addItem("");
    languageSelect->addItem("English");
    languageSelect->addItem("French");
    languageSelect->addItem("German");

    connect(languageSelect, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsPage::selectLanguage);

    layout->addWidget(languageSelect);

    layout->addStretch();
    layout->addWidget(menubar);
    connect(menubar->feed, &QPushButton::clicked, this, &SettingsPage::goToFeed);
    connect(menubar->cam, &QPushButton::clicked, this, &SettingsPage::goToCam);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &SettingsPage::goToPersonalFeed);
}
