#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QAbstractItemModel>
#include <QJsonArray>
#include <QStringList>

class FileManager
{
public:
    explicit FileManager();
    QStringList getVideoFiles();
    QJsonArray getVideoArray();

private:
    QStringList files;
    QJsonArray array;
};

#endif // FILEMANAGER_H
