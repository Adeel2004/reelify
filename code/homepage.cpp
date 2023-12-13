// page2.cpp
#include "homepage.h"
#include "menubar.h"
#include "titlebar.h"
#include "filemanager.h"
#include "qglobal.h"

#include <QPushButton>
#include <QScrollArea>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QSize>
#include <QMediaMetaData>
#include <QLabel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMediaPlaylist>
#include <QBoxLayout>

HomePage::HomePage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    titlebar = new TitleBar();
    MenuBar *menubar = new MenuBar();

    // Create a scroll area
    QScrollArea *scrollArea = new QScrollArea();
    QWidget *scrollWidget = new QWidget(scrollArea);
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollWidget);

    FileManager *fileMgr = new FileManager();
    QJsonArray array = fileMgr->getVideoArray();
    QStringList files = fileMgr->getVideoFiles();

    // Add buttons to the scroll layout
    for (int i = 0; i < files.length(); i++)
    {
        QHBoxLayout *h = new QHBoxLayout();
        QLabel *user = new QLabel();
        QLabel *time = new QLabel();
        QVideoWidget *videoWidget = new QVideoWidget();
        QMediaPlayer *mediaPlayer = new QMediaPlayer();

        players[i] = mediaPlayer;
        playerCount++;

        user->setText("user: error");
        time->setText("time: error");

        for (auto v : array) {
            if( files[i].contains(v.toObject()["video"].toString()) ){
                user->setText(v.toObject()["user"].toString());
                time->setText(v.toObject()["time"].toString());
            }
        }

        QUrl videoUrl = QUrl::fromLocalFile(files[i]);
        QMediaPlaylist *playlist = new QMediaPlaylist(mediaPlayer);
        playlist->addMedia(videoUrl);
        playlist->setPlaybackMode(QMediaPlaylist::Loop);

        mediaPlayer->setPlaylist(playlist);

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
        mediaPlayer->setMuted(true);
        //mediaPlayer->play();
    }

    // Set the scroll widget as the widget for the scroll area
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);

    // Add the scroll area to the main layout
    layout->addWidget(titlebar);

    titlebar->setTitle(tr("Feed"));

    layout->addWidget(scrollArea);

    //connect(menubar->settings, &QPushButton::clicked, this, &HomePage::goToSettings);
    //connect(menubar->feed, &QPushButton::clicked, this, &HomePage::goToFeed);

    connect(menubar->settings, &QPushButton::clicked, this, &HomePage::goToSettings);
    connect(menubar->cam, &QPushButton::clicked, this, &HomePage::goToCam);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &HomePage::goToPersonalFeed);

    layout->addWidget(menubar);
}

void HomePage::playVideos()
{
    for (int i = 0; i < playerCount-1; i++) {
        players[i]->play();
    }
}

void HomePage::pauseVideos()
{
    for (int i = 0; i < playerCount-1; i++) {
        players[i]->pause();
    }
}

void HomePage::translate()
{
    titlebar->setTitle(tr("Feed"));
}
