#include "main_window.h"

#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QScrollArea>
#include <QTranslator>
#include <QDir>
#include <QDebug>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    main_window w;
    w.setMinimumSize(370, 800);
    w.show();

    return a.exec();
}
