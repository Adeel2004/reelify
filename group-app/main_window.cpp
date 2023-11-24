#include "main_window.h"
#include "ui_main_window.h"
#include "QWidget"
#include "QLabel"
#include "QScrollArea"
#include "QVBoxLayout"


main_window::main_window(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::main_window)
{
    ui->setupUi(this);
    //scrollview so all items fit in window
}

main_window::~main_window()
{
    delete ui;
}

