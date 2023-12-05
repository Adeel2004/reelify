#include "main_window.h"
#include "ui_main_window.h"
#include "QWidget"
#include "QLabel"
#include "QScrollArea"
#include "QVBoxLayout"
#include "QPushButton"
#include "QStackedLayout"
#include "QStackedWidget"
#include "login.h"
#include "homepage.h"
#include "settingspage.h"
#include "campage.h"
#include "personal_feed.h"

main_window::main_window(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::main_window)
{
    ui->setupUi(this);

    // Central Widget for page to use
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setAutoFillBackground(true);
    centralWidget->setStyleSheet("QWidget { background-color : rgb(226, 233, 227);}");
    setCentralWidget(centralWidget);

    // Stacked widget allows for us to switch between pages
    QStackedWidget *stackedWidget = new QStackedWidget(centralWidget);

    // Create two pages from external files
    LoginPage *loginPage = new LoginPage(this);
    HomePage *homePage = new HomePage(this);
    SettingsPage *settingsPage = new SettingsPage(this);
    PersonalFeedPage *personalFeedPage = new PersonalFeedPage(this);

    CamPage *camPage = new CamPage(this);

    // Add pages to stacked widget
    stackedWidget->addWidget(loginPage);
    stackedWidget->addWidget(homePage);


    stackedWidget->addWidget(settingsPage);
    stackedWidget->addWidget(camPage);
    stackedWidget->addWidget(personalFeedPage);

    // 0 : login page
    // 1 : home/feed page
    // 2 : settings
    // 3 : cam page (?)
    // 4 : personal feed

    // Connect signal to switch pages

    // Connect home to login (for logout)
    connect(homePage, &HomePage::goToLoginpage, [=]() {
        stackedWidget->setCurrentIndex(0);
    });

    // Connect login to home/feed
    connect(loginPage, &LoginPage::goToHomepage, [=]() {
        stackedWidget->setCurrentIndex(1);
    });

    // Connect home to settings
    connect(homePage, &HomePage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(2);
    });

    // Connect home to cam page
    connect(homePage, &HomePage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(3);
    });

    // Connect home to personal feed
    connect(homePage, &HomePage::goToPersonalFeed, [=]() {
        stackedWidget->setCurrentIndex(4);
    });

    // Connect settings to home/feed
    connect(settingsPage, &SettingsPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(1);
    });

    // Connect settings to cam
    connect(settingsPage, &SettingsPage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(1);
    });

    // Connect settings to personal feed
    connect(settingsPage, &SettingsPage::goToPersonalFeed, [=]() {
        stackedWidget->setCurrentIndex(4);
    });

    // Connect cam to feed
    connect(camPage, &CamPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(1);
    });

    // Connect cam to settings
    connect(camPage, &CamPage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(2);
    });

    // Connect cam to personal feed
    connect(camPage, &CamPage::goToPersonalFeed, [=]() {
        stackedWidget->setCurrentIndex(4);
    });

    // Connect personal feed to home/feed
    connect(personalFeedPage, &PersonalFeedPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(1);
    });

    // Connect personal feed to settings
    connect(personalFeedPage, &PersonalFeedPage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(2);
    });

    // Connect personal feed to cam
    connect(personalFeedPage, &PersonalFeedPage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(3);
    });



    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

