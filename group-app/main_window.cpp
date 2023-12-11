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
#include <QFont>
#include <QDebug>

main_window::main_window(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::main_window)
{
    ui->setupUi(this);

    // Central Widget for page to use
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setAutoFillBackground(true);
    setCentralWidget(centralWidget);

    // Setup light mode
    darkModeFlag = 0;
    centralWidget->setStyleSheet("QWidget { background-color : rgb(226, 233, 227);}");

    // font size toggle
    fontSizeFlag = 0;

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

    int login_flag = 0;
    int feed_flag = 1;
    int settings_flag = 2;
    int cam_flag = 3;
    int personal_feed_flag = 4;

    connect(settingsPage, &SettingsPage::toggleDarkMode, [=]() {
        if(darkModeFlag == 1)
        {
            darkModeFlag = 0;
            centralWidget->setStyleSheet("QWidget { background-color : rgb(226, 233, 227);}");
        } else
        {
            darkModeFlag = 1;
            centralWidget->setStyleSheet("QWidget { background-color : rgb(128, 128, 128);}");
        }
    });

    // font size toggle
    connect(settingsPage, &SettingsPage::toggleFontSize, [=]() {
        qDebug() << ":" << fontSizeFlag;
        if(fontSizeFlag == 0)
        {
            fontSizeFlag = 1;
            QFont appFont = qApp->font();
            appFont.setPointSize(12);
            qApp->setFont(appFont);
        } else
        {
            fontSizeFlag = 0;
            QFont appFont = qApp->font();
            appFont.setPointSize(24);
            qApp->setFont(appFont);
        }
        qDebug() << qApp->font().pointSize();
    });

    // logout
    connect(settingsPage, &SettingsPage::logout, [=]() {
        stackedWidget->setCurrentIndex(login_flag);
    });

    // Connect signal to switch pages
    // Connect home to login (for logout)
    connect(homePage, &HomePage::goToLoginpage, [=]() {
        stackedWidget->setCurrentIndex(login_flag);
    });

    // Connect login to home/feed
    connect(loginPage, &LoginPage::goToHomepage, [=]() {
        homePage->playVideos();
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect home to settings
    connect(homePage, &HomePage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect home to cam page
    connect(homePage, &HomePage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(cam_flag);
    });

    // Connect home to personal feed
    connect(homePage, &HomePage::goToPersonalFeed, [=]() {
        personalFeedPage->playVideos();
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect settings to home/feed
    connect(settingsPage, &SettingsPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect settings to cam
    connect(settingsPage, &SettingsPage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(cam_flag);
    });

    // Connect settings to personal feed
    connect(settingsPage, &SettingsPage::goToPersonalFeed, [=]() {
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect cam to feed
    connect(camPage, &CamPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect cam to settings
    connect(camPage, &CamPage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect cam to personal feed
    connect(camPage, &CamPage::goToPersonalFeed, [=]() {
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect personal feed to home/feed
    connect(personalFeedPage, &PersonalFeedPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect personal feed to settings
    connect(personalFeedPage, &PersonalFeedPage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect personal feed to cam
    connect(personalFeedPage, &PersonalFeedPage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(cam_flag);
    });

    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

