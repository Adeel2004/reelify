#include "filemanager.h"
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

FileManager::FileManager()
{
    QDir dir = QDir::currentPath();
    vidDir = dir;
    metaDir = dir;

    vidDir.cdUp();
    vidDir.cd("code/");
    vidDir.cd("videos/");

    metaDir.cdUp();
    metaDir.cd("code/");
    metaDir.cd("data/");

    QByteArray metadata;
    QFile file;
    QJsonParseError err;

    file.setFileName(metaDir.path() + "/meta.json");
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    metadata = file.readAll();
    file.close();

    QJsonDocument metadoc = QJsonDocument::fromJson(metadata, &err);
    QJsonObject metaobj = metadoc.object();

    array = metaobj["files"].toArray();

    foreach( const QFileInfo& entry, vidDir.entryInfoList( QStringList() << "*.wmv", QDir::Files | QDir::NoSymLinks ) ) {
        files.append(entry.absoluteFilePath());
    }
}

QStringList FileManager::getVideoFiles()
{
    return files;
}

QJsonArray FileManager::getVideoArray()
{
    return array;
}

QDir FileManager::getVideosDir()
{
    return vidDir;
}

