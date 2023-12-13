#include "settingspage.h"
#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>
#include <QComboBox>
#include <QLabel>

SettingsPage::SettingsPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBoxLayout *settings = new QVBoxLayout();
    QHBoxLayout *dark = new QHBoxLayout();
    QHBoxLayout *logout = new QHBoxLayout();
    QHBoxLayout *font = new QHBoxLayout();
    QHBoxLayout *lang = new QHBoxLayout();
    titlebar = new TitleBar();
    MenuBar *menubar = new MenuBar();

    titlebar->setTitle(tr("Settings"));
    layout->addWidget(titlebar);

    // Dark mode toggle
    darkModeEnable = new QPushButton();
    darkModeEnable->setText(tr("Toggle Dark Mode"));
    darkModeEnable->setMinimumSize(250, 80);

    connect(darkModeEnable, &QPushButton::clicked, this, &SettingsPage::toggleDarkMode);
    dark->addStretch();
    dark->addWidget(darkModeEnable);
    dark->addStretch();

    // Log out
    logoutButton = new QPushButton();
    logoutButton->setText(tr("Logout"));
    logoutButton->setMinimumSize(250, 80);

    connect(logoutButton, &QPushButton::clicked, this, &SettingsPage::logout);
    logout->addStretch();
    logout->addWidget(logoutButton);
    logout->addStretch();

    // Font Size
    fontSizeToggle = new QPushButton();
    fontSizeToggle->setText(tr("Toggle Font Size"));
    fontSizeToggle->setMinimumSize(250, 80);

    connect(fontSizeToggle, &QPushButton::clicked, this, &SettingsPage::toggleFontSize);
    font->addStretch();
    font->addWidget(fontSizeToggle);
    font->addStretch();

    QComboBox *languageSelect = new QComboBox();
    languageSelect->addItem("Change Language");
    languageSelect->addItem("English");
    languageSelect->addItem("French");
    languageSelect->addItem("German");
    languageSelect->setMinimumSize(250, 50);

    connect(languageSelect, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsPage::selectLanguage);
    lang->addStretch();
    lang->addWidget(languageSelect);
    lang->addStretch();

    settings->addSpacing(15);
    settings->addLayout(lang);
    settings->addSpacing(15);
    settings->addLayout(dark);
    settings->addSpacing(15);
    settings->addLayout(font);
    settings->addSpacing(15);
    settings->addLayout(logout);

    layout->addLayout(settings);
    layout->addStretch();
    layout->addWidget(menubar);

    connect(menubar->feed, &QPushButton::clicked, this, &SettingsPage::goToFeed);
    connect(menubar->cam, &QPushButton::clicked, this, &SettingsPage::goToCam);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &SettingsPage::goToPersonalFeed);
}

void SettingsPage::translate()
{
    darkModeEnable->setText(tr("Toggle Dark Mode"));
    logoutButton->setText(tr("Logout"));
    fontSizeToggle->setText(tr("Toggle Font Size"));
    titlebar->setTitle(tr("Settings"));
}
