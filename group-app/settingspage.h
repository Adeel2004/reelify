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
    void goToLoginpage();
    void goToSettings();
    void goToFeed();
    void goToCam();
    void goToPersonalFeed();

    void toggleDarkMode();
    void logout();
    void toggleFontSize();

    void selectLanguage(int index);

private:
};

#endif // SETTINGSPAGE_H
