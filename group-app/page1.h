// page1.h
#ifndef PAGE1_H
#define PAGE1_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>

class Page1 : public QWidget
{
    Q_OBJECT

public:
    explicit Page1(QWidget *parent = nullptr);

signals:
    void goToPage2();

private:
    QPushButton *loginbtn;
    QLineEdit *loginuser;
    QLineEdit *loginpassword;
    void handleLoginButtonClicked();
};

#endif // PAGE1_H
