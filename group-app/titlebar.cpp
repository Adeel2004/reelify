#include "titlebar.h"
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>

TitleBar::TitleBar(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *titlemeta = new QVBoxLayout(this);
    QHBoxLayout *titlebar = new QHBoxLayout(this);
    QHBoxLayout *reelifybar = new QHBoxLayout(this);

    title = new QLabel(); // Declare title as a member variable
    reelify = new QLabel(); // Declare title as a member variable
    reelify->setText("Reelify");
    title->setText(tr("Title"));

    title->setStyleSheet("QLabel { font-size: 28px }");
    reelify->setStyleSheet("QLabel { font-size: 36px; font-family: La Belle Aurore; }");

    titlebar->addStretch();
    titlebar->addWidget(title);
    titlebar->addStretch();

    reelifybar->addStretch();
    reelifybar->addWidget(reelify);
    reelifybar->addStretch();

    titlemeta->addLayout(reelifybar);
    titlemeta->addLayout(titlebar);
}

void TitleBar::setTitle(const QString &newTitle) // Correct the function signature
{
    title->setText(newTitle);
}
