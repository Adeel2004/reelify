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

    CamPage *camPage = new CamPage(this);

    // Add pages to stacked widget
    stackedWidget->addWidget(loginPage);
    stackedWidget->addWidget(homePage);


    stackedWidget->addWidget(settingsPage);
    stackedWidget->addWidget(camPage);

    // Connect signal to switch pages

    connect(homePage, &HomePage::goToLoginpage, [=]() {
        stackedWidget->setCurrentIndex(0); // Show Page 1
    });

    connect(loginPage, &LoginPage::goToHomepage, [=]() {
        stackedWidget->setCurrentIndex(1); // Show Page 2
    });

    connect(homePage, &HomePage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(2); // Show Page 1
    });

    connect(settingsPage, &SettingsPage::goToFeed, [=]() {
        stackedWidget->setCurrentIndex(1); // Show Page 1
    });

    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

