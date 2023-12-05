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
#include <menubar.h>
#include <titlebar.h>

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
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);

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

    // Set the scroll widget as the widget for the scroll area
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);

    // Add the scroll area to the main layout
    layout->addWidget(titlebar);

    titlebar->setTitle("Feed");

    layout->addWidget(scrollArea);

    //connect(menubar->settings, &QPushButton::clicked, this, &HomePage::goToSettings);
    //connect(menubar->feed, &QPushButton::clicked, this, &HomePage::goToFeed);

    connect(menubar->settings, &QPushButton::clicked, this, &HomePage::goToSettings);
    connect(menubar->cam, &QPushButton::clicked, this, &HomePage::goToCam);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &HomePage::goToPersonalFeed);

    layout->addWidget(menubar);
}
