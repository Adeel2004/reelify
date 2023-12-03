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

    // Add pages to stacked widget
    stackedWidget->addWidget(loginPage);
    stackedWidget->addWidget(homePage);
    stackedWidget->addWidget(settingsPage);

    // Connect signal to switch pages
    connect(loginPage, &LoginPage::goToPage2, [=]() {
        stackedWidget->setCurrentIndex(1); // Show Page 2
    });

    connect(homePage, &HomePage::goToPage1, [=]() {
        stackedWidget->setCurrentIndex(0); // Show Page 1
    });

    connect(homePage, &HomePage::goToSettings, [=]() {
        stackedWidget->setCurrentIndex(2);
    });

    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

