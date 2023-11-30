// page1.cpp
#include "login.h"
#include "qlineedit.h"
#include "QSpacerItem"
#include "QLabel"

LoginPage::LoginPage(QWidget *parent) : QWidget(parent)
{   
    // Create main layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *titlelayout = new QHBoxLayout(this);
    QHBoxLayout *userlayout = new QHBoxLayout(this);
    QHBoxLayout *passlayout = new QHBoxLayout(this);
    QHBoxLayout *buttonlayout = new QHBoxLayout(this);

    QLabel *title = new QLabel(this);
    title->setText("Title");
    title->setStyleSheet("QLabel { color :rgb(9, 12, 10); font-size: 32px; font-family: JetBrains Mono; font-weight: bold; }");

    titlelayout->addStretch();
    titlelayout->addWidget(title);
    titlelayout->addStretch();

    layout->addLayout(titlelayout);

    // Set spacing for login menu
    layout->setSpacing(7);
    layout->addStretch();

    layout->addLayout(userlayout);
    layout->addLayout(passlayout);
    layout->addLayout(buttonlayout);

    // LineEdit for username input
    loginuser = new QLineEdit(this);
    loginuser->setPlaceholderText("Username");
    loginuser->setAutoFillBackground(true);
    loginuser->setStyleSheet("QLineEdit { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color : rgb(9, 12, 10);}");
    loginuser->setMaximumWidth(250);
    userlayout->addWidget(loginuser);

    // LineEdit for password input
    loginpassword = new QLineEdit(this);
    loginpassword->setPlaceholderText("Password");
    // Hide password while typing
    loginpassword->setEchoMode(QLineEdit::Password);
    loginpassword->setAutoFillBackground(true);
    loginpassword->setStyleSheet("QLineEdit { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    loginpassword->setMaximumWidth(250);
    passlayout->addWidget(loginpassword);

    // Button to login
    // Doesn't work with keyboard controls :(
    loginbtn = new QPushButton("Login", this);
    loginbtn->setAutoFillBackground(true);
    loginbtn->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    loginbtn->setMaximumWidth(250);
    buttonlayout->addWidget(loginbtn);

    layout->addStretch();

    // Connect login button to handleLoginButtonClicked() function
    connect(loginbtn, &QPushButton::clicked, this, &LoginPage::handleLoginButtonClicked);
}

// onClick login button
// Hard coded username and password for demo
void LoginPage::handleLoginButtonClicked()
{
    if(this->loginuser->text() == "42")
    {
        if(this->loginpassword->text() == "root")
        {
            goToPage2();
        }
    }
}
