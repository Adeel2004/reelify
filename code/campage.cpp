#include "campage.h"

#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include <QDebug>
#include "filemanager.h"

CamPage::CamPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *uploadlayout = new QHBoxLayout();
    titlebar = new TitleBar();
    MenuBar *menubar = new MenuBar();
    layout->addWidget(titlebar);


    uploadBtn = new QPushButton();
    uploadBtn->setText(tr("Upload Video"));
    connect(uploadBtn, &QPushButton::clicked, this, &CamPage::uploadVideo);
    uploadBtn->setMinimumSize(250, 80);
    uploadlayout->addStretch();
    uploadlayout->addWidget(uploadBtn);
    uploadlayout->addStretch();
    layout->addLayout(uploadlayout);

    layout->addStretch();
    layout->addWidget(menubar);

    titlebar->setTitle(tr("Camera"));

    connect(menubar->settings, &QPushButton::clicked, this, &CamPage::goToSettings);
    connect(menubar->feed, &QPushButton::clicked, this, &CamPage::goToFeed);
    connect(menubar->personalfeed, &QPushButton::clicked, this, &CamPage::goToPersonalFeed);
}

void CamPage::uploadVideo()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Video"), "/home/jana", tr("Video Files (*.mp4 *.avi *.mkv);;All Files (*)"));
    if(!fileName.isEmpty())
    {
        FileManager *fileMgr = new FileManager();
        QDir destinationDirectory = fileMgr->getVideosDir();

        QString baseName = QFileInfo(fileName).fileName();

        QString destinationPath = destinationDirectory.filePath(baseName);

        if (QFile::rename(fileName, destinationPath)) {
            qDebug() << "File moved successfully to:" << destinationPath;
        } else {
            qDebug() << "Error moving the file!";
        }
    }
}

void CamPage::translate()
{
    uploadBtn->setText(tr("Upload Video"));
    titlebar->setTitle(tr("Camera"));
}
