#include "campage.h"

#include "titlebar.h"
#include "menubar.h"
#include <QVBoxLayout>

CamPage::CamPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    TitleBar *titlebar = new TitleBar(this);
    MenuBar *menubar = new MenuBar(this);
    layout->addWidget(titlebar);
    layout->addStretch();
    layout->addWidget(menubar);
}
