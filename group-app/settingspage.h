#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QPushButton>

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(QWidget *parent = nullptr);
signals:
    void goToFeed();
private:
};

#endif // SETTINGSPAGE_H
