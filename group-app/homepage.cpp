// page2.cpp
#include "homepage.h"
#include "qglobal.h"
#include <QPushButton>
#include <QScrollArea>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QUrl>
#include <QSize>
#include <QMediaMetaData>
#include <QLabel>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

HomePage::HomePage(QWidget *parent) : QWidget(parent)
{
    int buttonMinSize = 80;

    QDir dir = QDir::currentPath();
    QDir vidDir = dir;
    QDir metaDir = dir;

    vidDir.cdUp();
    vidDir.cd("group-app/videos/");

    metaDir.cdUp();
    metaDir.cd("group-app/data/");

    QStringList files;
    QByteArray metadata;
    QFile file;
    QJsonParseError err;

    file.setFileName(metaDir.path() + "/meta.json");
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    metadata = file.readAll();
    file.close();

    QJsonDocument metadoc = QJsonDocument::fromJson(metadata, &err);
    QJsonObject metaobj = metadoc.object();

    QJsonArray array = metaobj["files"].toArray();

    foreach( const QFileInfo& entry, vidDir.entryInfoList( QStringList() << "*.wmv", QDir::Files | QDir::NoSymLinks ) ) {
        files.append(entry.absoluteFilePath());
    }

    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *titlebar = new QHBoxLayout(this);
    QHBoxLayout *menubar = new QHBoxLayout(this);

    // Create a scroll area
    QScrollArea *scrollArea = new QScrollArea(this);
    QWidget *scrollWidget = new QWidget(scrollArea);
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollWidget);

    // Add buttons to the scroll layout
    for (int i = 0; i < files.length(); i++)
    {
        QHBoxLayout *h = new QHBoxLayout(this);
        QLabel *user = new QLabel(this);
        QLabel *time = new QLabel(this);
        QVideoWidget *videoWidget = new QVideoWidget(this);
        QMediaPlayer *mediaPlayer = new QMediaPlayer(this);

        user->setText("user: error");
        time->setText("time: error");

        for (auto v : array) {
            if( files[i].contains(v.toObject()["video"].toString()) ){
                user->setText(v.toObject()["user"].toString());
                time->setText(v.toObject()["time"].toString());
            }
        }

        user->setStyleSheet("QLabel { color : rgb(9, 12, 10);} ");
        time->setStyleSheet("QLabel{ color: rgb(9, 12, 10); }");

        QUrl videoUrl = QUrl::fromLocalFile(files[i]);
        mediaPlayer->setMedia(QMediaContent(videoUrl));

        mediaPlayer->setVideoOutput(videoWidget);

        videoWidget->setMinimumSize(370,200);

        //int videoWidgetWidth = parent->width();
        //int videoWidgetHeight = videoWidget->size().height();

        //videoWidget->setFixedSize(videoWidgetWidth, videoWidgetHeight);
        //videoWidget->setFixedWidth(scrollArea->width());

        // Add video widget to scroll layout
        user->setAlignment(Qt::AlignHCenter);
        time->setAlignment(Qt::AlignHCenter);

        h->addStretch();

        h->addWidget(user);
        h->addWidget(time);

        h->addStretch();

        scrollLayout->addLayout(h);
        scrollLayout->addWidget(videoWidget);

        // Play the video
        mediaPlayer->play();
    }

    QPushButton *feed = new QPushButton(this);
    feed->setText("Feed");
    QPushButton *cam = new QPushButton(this);
    cam->setText("Camera");
    QPushButton *personalfeed = new QPushButton(this);
    personalfeed->setText("Personal Feed");
    QPushButton *settings = new QPushButton(this);
    settings->setText("Settings");

    feed->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    cam->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    personalfeed->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");
    settings->setStyleSheet("QPushButton { border: none; border-radius: 3px; background-color :rgb(142, 169, 161); color :rgb(9, 12, 10);}");

    QLabel *title = new QLabel(this);
    title->setText("Title");
    title->setStyleSheet("QLabel { color :rgb(9, 12, 10); font-size: 32px; font-family: JetBrains Mono; font-weight: bold; }");

    titlebar->addStretch();
    titlebar->addWidget(title);
    titlebar->addStretch();

    feed->setMinimumHeight(buttonMinSize);
    cam->setMinimumHeight(buttonMinSize);
    personalfeed->setMinimumHeight(buttonMinSize);
    settings->setMinimumHeight(buttonMinSize);
    feed->setMaximumWidth(feed->height());
    cam->setMaximumWidth(cam->height());
    personalfeed->setMaximumWidth(cam->height());
    settings->setMaximumWidth(settings->height());

    menubar->addWidget(feed);
    menubar->addWidget(cam);
    menubar->addWidget(personalfeed);
    menubar->addWidget(settings);

    // Set the scroll widget as the widget for the scroll area
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);

    // Add the scroll area to the main layout
    layout->addLayout(titlebar);

    layout->addWidget(scrollArea);

    layout->addLayout(menubar);
}
