#include "WindowButtons.hpp"

WindowButtons::WindowButtons (QWidget *parent) : QWidget (parent) {
    setupUI ();
    setupConnections ();
}

WindowButtons::~WindowButtons () {}

void WindowButtons::setupConnections () {
    connect (btnMinimize, &QPushButton::clicked, this,
             &WindowButtons::onMinimizeClicked);
    connect (btnMaximize, &QPushButton::clicked, this,
             &WindowButtons::onMaximizeClicked);
    connect (btnClose, &QPushButton::clicked, this,
             &WindowButtons::onCloseClicked);
}

bool WindowButtons::isWindowMaximized () { return isMaximized; }
void WindowButtons::setWindowMaximized (bool isMaximized) {
    this->isMaximized = isMaximized;
}

void WindowButtons::setMainWindow (QMainWindow *mainWindow) {
    this->mainWindow = mainWindow;
}

void WindowButtons::restoreWindow () {
    if (isMaximized) {
        restore ();
    }
}
void WindowButtons::maximizeWindow () {
    if (!isMaximized) {
        maximize ();
    }
}

void WindowButtons::setupUI () {
    QHBoxLayout *layout = new QHBoxLayout (this);
    setLayout (layout);
    layout->setSpacing (4); // 设置按钮之间的水平间距为 4 像素
    layout->setContentsMargins (0, 0, 0, 0);

    btnMinimize = new QPushButton (this);
    btnMinimize->setFixedSize (QSize (16, 16));
    btnMinimize->setFocusPolicy (Qt::NoFocus);

    btnMaximize = new QPushButton (this);
    btnMaximize->setFixedSize (QSize (16, 16));
    btnMaximize->setFocusPolicy (Qt::NoFocus);

    btnClose = new QPushButton (this);
    btnClose->setFixedSize (QSize (16, 16));
    btnClose->setFocusPolicy (Qt::NoFocus);

    minPixmap = QPixmap (":/Images/WindowMin.png");
    maxPixmap = QPixmap (":/Images/WindowMax.png");
    restorePixmap = QPixmap (":/Images/WindowRecover.png");
    closePixmap = QPixmap (":/Images/WindowClose.png");

    if (!minPixmap.isNull ()) {
        btnMinimize->setIcon (minPixmap);
        btnMinimize->setIconSize (QSize (16, 16));
    }
    if (!maxPixmap.isNull ()) {
        btnMaximize->setIcon (maxPixmap);
        btnMaximize->setIconSize (QSize (16, 16));
    }
    if (!restorePixmap.isNull ()) {
        btnMaximize->setProperty ("recoverIcon",
                                  QVariant::fromValue (restorePixmap));
    }
    if (!closePixmap.isNull ()) {
        btnClose->setIcon (closePixmap);
        btnClose->setIconSize (QSize (16, 16));
    }

    layout->addWidget (btnMinimize);
    layout->addWidget (btnMaximize);
    layout->addWidget (btnClose);
    layout->addStretch (1);
}

void WindowButtons::onMaximizeClicked () {
    if (isMaximized) {
        restore ();
    } else {
        maximize ();
    }
}

void WindowButtons::onCloseClicked () { mainWindow->close (); }

void WindowButtons::maximize () {
    mainWindow->showMaximized ();
    isMaximized = true;

    if (restorePixmap.isNull ()) {
        restorePixmap = QPixmap (":/Images/WindowRestore.png");
    }
    btnMaximize->setIcon (restorePixmap);
}

void WindowButtons::onMinimizeClicked () { mainWindow->showMinimized (); }

void WindowButtons::restore () {
    mainWindow->showNormal ();
    isMaximized = false;

    if (maxPixmap.isNull ()) {
        maxPixmap = QPixmap (":/Images/WindowMax.png");
    }
    btnMaximize->setIcon (maxPixmap);
}
