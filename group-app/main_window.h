#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class main_window; }
QT_END_NAMESPACE

class main_window : public QMainWindow
{
    Q_OBJECT

public:
    main_window(QWidget *parent = nullptr);
    ~main_window();
    int darkModeFlag;
    int fontSizeFlag;
    QString dark = "QWidget { background: #272B37 }"
                   "QPushButton { background: #4B7D4B; color: #FFFFFF; font-family: inter }"
                   "QLineEdit { background: #666666; color: #98FB98; font-family: inter }"
                   "QLabel { color: #98FB98; font-family: inter }";
    QString light = "QWidget { background: #E0E0E0 }"
                    "QPushButton { background: #792063; color: #FFFFFF; font-family: inter }"
                    "QLineEdit { background: #666666; color: #792063; font-family: inter }"
                    "QLabel { color: #792063; font-family: inter }";


private:
    Ui::main_window *ui;
};
#endif // MAIN_WINDOW_H
