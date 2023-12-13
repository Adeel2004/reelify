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
#include <QQmlEngine>

main_window::main_window(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::main_window)
{
    ui->setupUi(this);

//    translator.load(":/group-app_de.qm");
//    QCoreApplication::installTranslator(&translator);

    // Central Widget for page to use
    QWidget *centralWidget = new QWidget();
    centralWidget->setAutoFillBackground(true);
    centralWidget->setStyleSheet(dark_small);
    setCentralWidget(centralWidget);

    // Setup light mode
    darkModeFlag = 0;

    // font size toggle
    fontSizeFlag = 0;

    // Stacked widget allows for us to switch between pages
    QStackedWidget *stackedWidget = new QStackedWidget(centralWidget);

    // Create two pages from external files
    LoginPage *loginPage = new LoginPage();
    HomePage *homePage = new HomePage();
    SettingsPage *settingsPage = new SettingsPage();
    PersonalFeedPage *personalFeedPage = new PersonalFeedPage();
    CamPage *camPage = new CamPage();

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
        if(darkModeFlag == 1 && fontSizeFlag == 0) {
            darkModeFlag = 0;
            centralWidget->setStyleSheet(dark_small);
        } else if (darkModeFlag == 1 && fontSizeFlag == 1) {
            darkModeFlag = 0;
            centralWidget->setStyleSheet(dark_large);
        } else if (darkModeFlag == 0 && fontSizeFlag == 0) {
            darkModeFlag = 1;
            centralWidget->setStyleSheet(light_small);
        } else if (darkModeFlag == 0 && fontSizeFlag == 1){
            darkModeFlag = 1;
            centralWidget->setStyleSheet(light_large);
        }
        ensurePolished();
    });

    // font size toggle
    connect(settingsPage, &SettingsPage::toggleFontSize, [=]() {
        if(darkModeFlag == 0 && fontSizeFlag == 0) {
            fontSizeFlag = 1;
            centralWidget->setStyleSheet(dark_large);
        } else if (darkModeFlag == 0 && fontSizeFlag == 1) {
            fontSizeFlag = 0;
            centralWidget->setStyleSheet(dark_small);
        } else if (darkModeFlag == 1 && fontSizeFlag == 0) {
            fontSizeFlag = 1;
            centralWidget->setStyleSheet(light_large);
        } else if (darkModeFlag == 1 && fontSizeFlag == 1) {
            fontSizeFlag = 0;
            centralWidget->setStyleSheet(light_small);
        }
        ensurePolished();
    });

    // logout
    connect(settingsPage, &SettingsPage::logout, [=]() {
        stackedWidget->setCurrentIndex(login_flag);
    });

    // Connect signal to switch pagesr
    // Connect home to login (for logout)
    connect(homePage, &HomePage::goToLoginpage, [=]() {
        homePage->pauseVideos();
        stackedWidget->setCurrentIndex(login_flag);
    });

    // Connect login to home/feed
    connect(loginPage, &LoginPage::goToHomepage, [=]() {
        homePage->playVideos();
        homePage->playVideos();
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect home to settings
    connect(homePage, &HomePage::goToSettings, [=]() {
        homePage->pauseVideos();
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect home to cam page
    connect(homePage, &HomePage::goToCam, [=]() {
        homePage->pauseVideos();
        stackedWidget->setCurrentIndex(cam_flag);
    });

    // Connect home to personal feed
    connect(homePage, &HomePage::goToPersonalFeed, [=]() {
        homePage->pauseVideos();
        personalFeedPage->playVideos();
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect settings to home/feed
    connect(settingsPage, &SettingsPage::goToFeed, [=]() {
        homePage->playVideos();
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect settings to cam
    connect(settingsPage, &SettingsPage::goToCam, [=]() {
        stackedWidget->setCurrentIndex(cam_flag);
    });

    // Connect settings to personal feed
    connect(settingsPage, &SettingsPage::goToPersonalFeed, [=]() {
        personalFeedPage->playVideos();
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect cam to feed
    connect(camPage, &CamPage::goToFeed, [=]() {
        homePage->playVideos();
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect cam to settings
    connect(camPage, &CamPage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect cam to personal feed
    connect(camPage, &CamPage::goToPersonalFeed, [=]() {
        personalFeedPage->playVideos();
        stackedWidget->setCurrentIndex(personal_feed_flag);
    });

    // Connect personal feed to home/feed
    connect(personalFeedPage, &PersonalFeedPage::goToFeed, [=]() {
        homePage->playVideos();
        personalFeedPage->pauseVideos();
        stackedWidget->setCurrentIndex(feed_flag);
    });

    // Connect personal feed to settings
    connect(personalFeedPage, &PersonalFeedPage::goToSettings, [=]() {
        personalFeedPage->pauseVideos();
        stackedWidget->setCurrentIndex(settings_flag);
    });

    // Connect personal feed to cam
    connect(personalFeedPage, &PersonalFeedPage::goToCam, [=]() {
        personalFeedPage->pauseVideos();
        stackedWidget->setCurrentIndex(cam_flag);
    });

    connect(settingsPage, &SettingsPage::selectLanguage, [=](int index) {
        qDebug() << index;
        // Nothing
        if(index == 1)
        {
            QCoreApplication::removeTranslator(&translator);
        }
        else if(index == 2)
        {
            translator.load(":/group-app_fr.qm");
            QCoreApplication::installTranslator(&translator);
        }
        else if(index == 3)
        {
            translator.load(":/group-app_de.qm");
            QCoreApplication::installTranslator(&translator);
        }
        settingsPage->translate();
        loginPage->translate();
        homePage->translate();
        camPage->translate();
        personalFeedPage->translate();
    });


    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

