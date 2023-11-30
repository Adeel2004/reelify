// page1.h
#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>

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
