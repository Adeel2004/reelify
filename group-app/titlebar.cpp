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
    title->setText("Title");

    title->setStyleSheet("QLabel { font-size: 28px }");
    reelify->setStyleSheet("QLabel { font-size: 32px; font-family: La Belle Aurore; color: #FFFFFF }");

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
