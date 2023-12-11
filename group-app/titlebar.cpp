#include "titlebar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>

TitleBar::TitleBar(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *titlebar = new QHBoxLayout(this);

    title = new QLabel(); // Declare title as a member variable
    title->setText("Title");

    titlebar->addStretch();
    titlebar->addWidget(title);
    titlebar->addStretch();
}

void TitleBar::setTitle(const QString &newTitle) // Correct the function signature
{
    title->setText(newTitle);
}
