// login.cpp
#include "login.h"
#include "qlineedit.h"
#include "QSpacerItem"
#include "QLabel"
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QMessageBox>
#include <QPair>

LoginPage::LoginPage(QWidget *parent) : QWidget(parent)
{
    // Create main layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *titlelayout = new QHBoxLayout(this);
    QHBoxLayout *userlayout = new QHBoxLayout(this);
    QHBoxLayout *passlayout = new QHBoxLayout(this);
    QHBoxLayout *buttonlayout = new QHBoxLayout(this);
    QHBoxLayout *errorlayout = new QHBoxLayout(this);

    QLabel *title = new QLabel(this);
    title->setText(" Welcome to Reelify\nplease login or sign up !");
    title->setStyleSheet("QLabel { color :rgb(9, 12, 10); font-size: 32px; font-family: JetBrains Mono; font-weight: bold; }");

    titlelayout->addStretch();
    titlelayout->addWidget(title);
    titlelayout->addStretch();

    errorlayout->addStretch();

    layout->addLayout(titlelayout);

    // Set spacing for login menu
    layout->setSpacing(7);
    layout->addStretch();

    layout->addLayout(userlayout);
    layout->addLayout(passlayout);
    layout->addLayout(buttonlayout);
    layout->addLayout(errorlayout);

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

    // Button to register
    // Doesn't work with keyboard controls :(
    registerbtn = new QPushButton("Register", this);
    registerbtn->setAutoFillBackground(true);
    registerbtn->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    registerbtn->setMaximumWidth(250);
    buttonlayout->addWidget(registerbtn);

    errormsg = new QLabel(" ", this);
    errorlayout->addWidget(errormsg);
    errorlayout->addStretch();

    layout->addStretch();

    // Connect login button to handleLoginButtonClicked() function
    connect(loginbtn, &QPushButton::clicked, this, &LoginPage::handleLoginButtonClicked);

    // Connect register button to handleRegisterButtonClicked() function
    connect(registerbtn, &QPushButton::clicked, this, &LoginPage::handleRegisterButtonClicked);
}

int registerUser(QString user, QString pass){
    QDir dir = QDir::currentPath();
    QDir dataDir = dir;

    dataDir.cdUp();
    dataDir.cd("group-app/data/");

    QStringList files;
    QByteArray metadata;
    QFile file;
    QJsonParseError err;

    file.setFileName(dataDir.path() + "/user.json");
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    metadata = file.readAll();
    file.close();

    QJsonDocument datadoc = QJsonDocument::fromJson(metadata, &err);
    QJsonObject dataobj = datadoc.object();

    QJsonArray array = dataobj["users"].toArray();

    for (auto v : array) {
        if( v.toObject()["user"].toString() == user ){
            return 2;
        }
    }

    QJsonArray newArr = dataobj["users"].toArray();

    QJsonObject newAccount = QJsonObject();
    newAccount.insert(QString("user"), QJsonValue(user));
    newAccount.insert(QString("pass"), QJsonValue(pass));


    qDebug() << newArr;
    qDebug() << newAccount;

    newArr.push_back(newAccount);

    QJsonObject newDoc = QJsonObject({
        qMakePair(QString("users"), newArr)
    });

    QJsonDocument dataDocNew;
    dataDocNew.setObject(newDoc);
    QByteArray bytes = dataDocNew.toJson( QJsonDocument::Indented );

    if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)){
        QTextStream str( &file );
        str.setCodec( "utf-8" );
        qDebug() << bytes;
        str << bytes;
        file.close();
    } else {
        return 0;
    }

    return 1;
}

int checkLogin(QString user, QString pass){
    QDir dir = QDir::currentPath();
    QDir dataDir = dir;

    dataDir.cdUp();
    dataDir.cd("group-app/data/");

    QStringList files;
    QByteArray metadata;
    QFile file;
    QJsonParseError err;

    file.setFileName(dataDir.path() + "/user.json");
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    metadata = file.readAll();
    file.close();

    QJsonDocument datadoc = QJsonDocument::fromJson(metadata, &err);
    QJsonObject dataobj = datadoc.object();

    QJsonArray array = dataobj["users"].toArray();

    for (auto v : array) {
        if( v.toObject()["user"].toString() == user && v.toObject()["pass"].toString() == pass ){
            return 1;
        }
    }

    return 0;
}

// onClick login button
void LoginPage::handleLoginButtonClicked()
{
    if (checkLogin(this->loginuser->text(), this->loginpassword->text()) == 1){
        this->loginuser->clear();
        this->loginpassword->clear();
        this->errormsg->clear();
        goToHomepage();
    } else {
        this->loginpassword->clear();
        this->errormsg->setText("Incorrect Credentials");
    }

    //if(this->loginuser->text() == "42")
    //{
    //    if(this->loginpassword->text() == "root")
    //    {
    //       goToPage2();
    //    }
    //}
}

// onClick register button
void LoginPage::handleRegisterButtonClicked()
{
    if (this->loginuser->text().isEmpty() == false && this->loginpassword->text().isEmpty() == false){
        int retVal = registerUser(this->loginuser->text(), this->loginpassword->text());
        if (retVal == 1){
            this->errormsg->setText("Registered Account");
        } else if (retVal == 2){
            this->loginuser->clear();
            this->loginpassword->clear();
            this->errormsg->setText("Username is taken");
        } else {
            this->loginuser->clear();
            this->loginpassword->clear();
            this->errormsg->setText("Error");
        }
    }

    //if(this->loginuser->text() == "42")
    //{
    //    if(this->loginpassword->text() == "root")
    //    {
    //       goToPage2();
    //    }
    //}
}
