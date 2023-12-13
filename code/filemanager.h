#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QAbstractItemModel>
#include <QJsonArray>
#include <QStringList>
#include <QDir>

class FileManager
{
public:
    explicit FileManager();
    QStringList getVideoFiles();
    QJsonArray getVideoArray();
    QDir getVideosDir();

private:
    QStringList files;
    QJsonArray array;

    QDir dir;
    QDir vidDir;
    QDir metaDir;
};

#endif // FILEMANAGER_H
