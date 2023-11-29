// page2.cpp
#include "page2.h"
#include <QPushButton>
#include <QScrollArea>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QUrl>
#include <QSize>
#include <QMediaMetaData>

Page2::Page2(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Create a scroll area
    QScrollArea *scrollArea = new QScrollArea(this);
    QWidget *scrollWidget = new QWidget(scrollArea);
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollWidget);

    // Add buttons to the scroll layout
    for (int i = 0; i < 5; i++)
    {
        QVideoWidget *videoWidget = new QVideoWidget(this);
        QMediaPlayer *mediaPlayer = new QMediaPlayer(this);

        QUrl videoUrl = QUrl::fromLocalFile("/home/olly/Documents/Leeds/User Interfaces/group-coursework/cwk3/videos/c.mp4");
        mediaPlayer->setMedia(QMediaContent(videoUrl));

        mediaPlayer->setVideoOutput(videoWidget);

        //int videoWidgetWidth = parent->width();
        //int videoWidgetHeight = videoWidget->size().height();

        //videoWidget->setFixedSize(videoWidgetWidth, videoWidgetHeight);
        //videoWidget->setFixedWidth(scrollArea->width());

        // Add video widget to scroll layout
        scrollLayout->addWidget(videoWidget);

        // Play the video
        mediaPlayer->play();
    }

    // Set the scroll widget as the widget for the scroll area
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);

    // Add the scroll area to the main layout
    layout->addWidget(scrollArea);
}
