#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTranslator>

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

    QTranslator translator;
    QString dark_small = "QWidget { background: #272B37 }"
                   "QPushButton { background: #4B7D4B; color: #FFFFFF; font-family: inter; font-size: 22px; border-radius: 10px; font-weight: bold}"
                   "QLineEdit { background: #333333; color: #98FB98; font-family: inter; font-size: 22px; border-radius: 10px; font-weight: bold }"
                   "QLabel { color: #98FB98; font-family: inter; font-size: 18px }";
    QString light_small = "QWidget { background: #E0E0E0 }"
                    "QPushButton { background: #792063; color: #FFFFFF; font-family: inter; font-size: 22px; border-radius: 10px; font-weight: bold }"
                    "QLineEdit { background: #CCCCCC; color: #792063; font-family: inter; font-size: 22px; border-radius: 10px; font-weight: bold }"
                    "QLabel { color: #792063; font-family: inter; font-size: 18px }";
    QString dark_large = "QWidget { background: #272B37 }"
                         "QPushButton { background: #4B7D4B; color: #FFFFFF; font-family: inter; font-size: 28px; border-radius: 10px; font-weight: bold }"
                         "QLineEdit { background: #333333; color: #98FB98; font-family: inter; font-size: 28px; border-radius: 10px; font-weight: bold }"
                         "QLabel { color: #98FB98; font-family: inter; font-size: 24px }";
    QString light_large = "QWidget { background: #E0E0E0 }"
                          "QPushButton { background: #792063; color: #FFFFFF; font-family: inter; font-size: 28px; border-radius: 10px; font-weight: bold }"
                          "QLineEdit { background: #CCCCCC; color: #792063; font-family: inter; font-size: 28px; border-radius: 10px; font-weight: bold }"
                          "QLabel { color: #792063; font-family: inter; font-size: 24px }";


private:
    Ui::main_window *ui;
};
#endif // MAIN_WINDOW_H
