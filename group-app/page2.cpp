// page2.cpp
#include "page2.h"
#include <QPushButton>
#include <QScrollArea>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QUrl>

Page2::Page2(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Create a scroll area
    QScrollArea *scrollArea = new QScrollArea(this);
    QWidget *scrollWidget = new QWidget(scrollArea);
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollWidget);

    // Add buttons to the scroll layout
    for (int i = 0; i < 1; i++)
    {
        //QPushButton *btn = new QPushButton("test", scrollWidget);
        //btn->setFixedHeight(30);
        QVideoWidget *videoWidget = new QVideoWidget(this);
        QMediaPlayer *mediaPlayer = new QMediaPlayer(this);

        // Set media content (replace with your video file path)
        //QUrl videoUrl = QUrl::fromLocalFile("/home/dev/uni/User_interfaces/Group-42-UI-Project/group-app/videos/c.mp4");
        //QUrl videoUrl = QUrl::fromLocalFile("videos/c.mp4");
        //QUrl* videoUrl = new QUrl(QUrl::fromLocalFile("videos/c.mp4"));
        QUrl videoUrl = QUrl::fromLocalFile("/home/olly/Documents/Leeds/User Interfaces/group-coursework/cwk3/videos/c.mp4");
        mediaPlayer->setMedia(QMediaContent(videoUrl));

        // Set video output
        mediaPlayer->setVideoOutput(videoWidget);

        // Add video widget to scroll layout
        scrollLayout->addWidget(videoWidget);

        // Play the video
        //mediaPlayer->play();
    }

    // Set the scroll widget as the widget for the scroll area
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);

    layout->addWidget(scrollArea);
    // Add the scroll area to the main layout
}
