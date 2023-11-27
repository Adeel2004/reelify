#include "main_window.h"

#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QScrollArea>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    main_window w;

    w.show();

    return a.exec();
}
