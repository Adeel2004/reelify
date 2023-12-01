// login.h
#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QString>
#include <QJsonValue>

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);

signals:
    void goToPage2();

private:
    QPushButton *loginbtn;
    QLineEdit *loginuser;
    QLineEdit *loginpassword;
    void handleLoginButtonClicked();
};

#endif // LOGIN_H
