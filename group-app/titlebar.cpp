#include "titlebar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>

TitleBar::TitleBar(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *titlebar = new QHBoxLayout(this);

    QLabel *title = new QLabel();
    title->setText("Title");
    title->setStyleSheet("QLabel { color: rgb(9, 12, 10); font-size: 32px; font-family: JetBrains Mono; font-weight: bold; }");

    titlebar->addStretch();
    titlebar->addWidget(title);
    titlebar->addStretch();
}
