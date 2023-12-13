#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QAbstractItemModel>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <titlebar.h>

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(QWidget *parent = nullptr);
    void translate();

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
    QPushButton *darkModeEnable;
    QPushButton *logoutButton;
    QPushButton *fontSizeToggle;
    QLabel *languageSelectPrompt;
    TitleBar *titlebar;
};

#endif // SETTINGSPAGE_H
