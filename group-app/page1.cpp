// page1.cpp
#include "page1.h"
#include "qlineedit.h"
#include "QSpacerItem"

Page1::Page1(QWidget *parent) : QWidget(parent)
{
    // Create main layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *userlayout = new QHBoxLayout(this);
    QHBoxLayout *passlayout = new QHBoxLayout(this);
    QHBoxLayout *buttonlayout = new QHBoxLayout(this);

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
    loginuser->setStyleSheet("QLineEdit { background-color :white; color :black;}");
    loginuser->setMaximumWidth(250);
    userlayout->addWidget(loginuser);

    // LineEdit for password input
    loginpassword = new QLineEdit(this);
    loginpassword->setPlaceholderText("Password");
    // Hide password while typing
    loginpassword->setEchoMode(QLineEdit::Password);
    loginpassword->setAutoFillBackground(true);
    loginpassword->setStyleSheet("QLineEdit { background-color :white; color :black;}");
    loginpassword->setMaximumWidth(250);
    passlayout->addWidget(loginpassword);

    // Button to login
    // Doesn't work with keyboard controls :(
    loginbtn = new QPushButton("Login", this);
    loginbtn->setAutoFillBackground(true);
    loginbtn->setStyleSheet("QPushButton { background-color :white; color :black;}");
    loginbtn->setMaximumWidth(250);
    buttonlayout->addWidget(loginbtn);

    layout->addStretch();

    // Connect login button to handleLoginButtonClicked() function
    connect(loginbtn, &QPushButton::clicked, this, &Page1::handleLoginButtonClicked);
}

// onClick login button
// Hard coded username and password for demo
void Page1::handleLoginButtonClicked()
{
    if(this->loginuser->text() == "42")
    {
        if(this->loginpassword->text() == "root")
        {
            goToPage2();
        }
    }
}
