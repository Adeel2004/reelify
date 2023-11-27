// page1.cpp
#include "page1.h"
#include "qlineedit.h"
#include "QSpacerItem"

Page1::Page1(QWidget *parent) : QWidget(parent)
{
    // Create main layout
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Set spacing for login menu
    layout->setSpacing(7);
    layout->addStretch();

    // LineEdit for username input
    loginuser = new QLineEdit(this);
    loginuser->setPlaceholderText("Username");
    layout->addWidget(loginuser);

    // LineEdit for password input
    loginpassword = new QLineEdit(this);
    loginpassword->setPlaceholderText("Password");
    // Hide password while typing
    loginpassword->setEchoMode(QLineEdit::Password);
    layout->addWidget(loginpassword);

    // Button to login
    // Doesn't work with keyboard controls :(
    loginbtn = new QPushButton("Login", this);
    layout->addWidget(loginbtn);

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
