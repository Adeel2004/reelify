// login.h
#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QString>
#include <QJsonValue>
#include <QLabel>
#include "titlebar.h"

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    void translate();


signals:
    void goToHomepage();

private:
    QPushButton *loginbtn;
    QPushButton *registerbtn;
    QLineEdit *loginuser;
    QLineEdit *loginpassword;
    QLabel *errormsg;
    void handleLoginButtonClicked();
    void handleRegisterButtonClicked();

    TitleBar *titlebar;
};

#endif // LOGIN_H
