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


main_window::main_window(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::main_window)
{
    ui->setupUi(this);


    // Central Widget for page to use
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setAutoFillBackground(true);
    centralWidget->setStyleSheet("QWidget { background-color :black;}");
    setCentralWidget(centralWidget);

    QPalette pal;

    pal.setColor(QPalette::Window, Qt::white);
    pal.setColor(QPalette::WindowText, Qt::blue);

    // Stacked widget allows for us to switch between pages
    QStackedWidget *stackedWidget = new QStackedWidget(centralWidget);

    // Create two pages from external files
    Page1 *page1 = new Page1(this);
    Page2 *page2 = new Page2(this);

    // Add pages to stacked widget
    stackedWidget->addWidget(page1);
    stackedWidget->addWidget(page2);

    // Connect signal to switch pages
    connect(page1, &Page1::goToPage2, [=]() {
        stackedWidget->setCurrentIndex(1); // Show Page 2
    });

    connect(page2, &Page2::goToPage1, [=]() {
        stackedWidget->setCurrentIndex(0); // Show Page 1
    });

    // Layout for central widget
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(stackedWidget);
}

main_window::~main_window()
{
    delete ui;
}

