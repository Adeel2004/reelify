// login.cpp
#include "login.h"
#include "qlineedit.h"
#include "titlebar.h"
#include "QSpacerItem"
#include "QLabel"
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QMessageBox>
#include <QPair>
#include <QTranslator>
#include <QCoreApplication>

LoginPage::LoginPage(QWidget *parent) : QWidget(parent)
{
    //main_window *mainWindow = qobject_cast<main_window*>(parent);
    //qDebug() << mainWindow->light_small;

    // Create main layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *titlelayout = new QHBoxLayout();
    QHBoxLayout *userlayout = new QHBoxLayout();
    QHBoxLayout *passlayout = new QHBoxLayout();
    QHBoxLayout *buttonlayout = new QHBoxLayout();
    QHBoxLayout *errorlayout = new QHBoxLayout();

    titlebar = new TitleBar();

    titlebar->setTitle(tr("Log in or Sign up!"));

    titlelayout->addStretch();
    titlelayout->addWidget(titlebar);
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
    loginuser->setPlaceholderText(tr("Username"));

    loginuser->setAutoFillBackground(true);
    loginuser->setMaximumWidth(250);
    loginuser->setMinimumHeight(60);
    userlayout->addWidget(loginuser);

    // LineEdit for password input
    loginpassword = new QLineEdit(this);
    loginpassword->setPlaceholderText(tr("Password"));

    // Hide password while typing
    loginpassword->setEchoMode(QLineEdit::Password);
    loginpassword->setAutoFillBackground(true);
    loginpassword->setMaximumWidth(250);
    loginpassword->setMinimumHeight(60);
    passlayout->addWidget(loginpassword);

    // Button to login
    // Doesn't work with keyboard controls :(
    loginbtn = new QPushButton(tr("Login"), this);
    loginbtn->setAutoFillBackground(true);
    loginbtn->setMinimumWidth(125);
    loginbtn->setMinimumHeight(60);
    buttonlayout->addStretch();
    buttonlayout->addWidget(loginbtn);

    // Button to register
    // Doesn't work with keyboard controls :(
    registerbtn = new QPushButton(tr("Register"), this);
    registerbtn->setAutoFillBackground(true);
    registerbtn->setMinimumWidth(125);
    registerbtn->setMinimumHeight(60);
    buttonlayout->addWidget(registerbtn);
    buttonlayout->addStretch();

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
        this->errormsg->setText(tr("Incorrect Credentials"));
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
            this->errormsg->setText(tr("Registered Account"));
        } else if (retVal == 2){
            this->loginuser->clear();
            this->loginpassword->clear();
            this->errormsg->setText(tr("Username is taken"));
        } else {
            this->loginuser->clear();
            this->loginpassword->clear();
            this->errormsg->setText(tr("Error"));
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

void LoginPage::translate()
{
    titlebar->setTitle(tr("Log in or Sign up!"));
    loginuser->setPlaceholderText(tr("Username"));
    loginpassword->setPlaceholderText(tr("Password"));

    loginbtn->setText(tr("Login"));
    registerbtn->setText(tr("Register"));
}
