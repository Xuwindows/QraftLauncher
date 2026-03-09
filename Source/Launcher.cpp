#include "Launcher.hpp"
#include "ScaleImage.hpp"

Launcher::Launcher (QWidget *parent) : QMainWindow (parent) {
    setWindowFlags (Qt::FramelessWindowHint); // 无边框窗口
    setAttribute (
        Qt::WA_TranslucentBackground); // 启用窗口半透明背景，使窗口背景可透明，以便实现自定义圆角或阴影效果
    setMinimumSize (864, 486); // 设置窗口最小大小为 864x486

    setupUI ();    // 初始化用户界面
    loadStyles (); // 加载自定义样式表
}

Launcher::~Launcher () {}

void Launcher::setupUI () {
    centralWidget = new QWidget (this);
    centralWidget->setObjectName ("centralWidget");
    setCentralWidget (centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout (centralWidget);
    centralWidget->setLayout (mainLayout);

    mainLayout->setContentsMargins (0, 0, 0, 0);
    mainLayout->setSpacing (0);

    backgroundLabel = new QLabel (centralWidget);
    backgroundLabel->setScaledContents (false);
    backgroundLabel->setAlignment (Qt::AlignCenter);
    backgroundLabel->lower ();
    defaultBackground.load (":/Assets/Background.png");
    if (!defaultBackground.isNull ()) {
        backgroundLabel->setPixmap (defaultBackground);
    }

    QWidget *topBar = new QWidget (centralWidget);
    topBar->setFixedHeight (50);
    QHBoxLayout *topLayout = new QHBoxLayout (topBar);
    topLayout->setContentsMargins (10, 0, 10, 0);
    topLayout->setSpacing (0);

    titleLabel = new QLabel (topBar);
    titleLabel->setText ("QraftLauncher"); // 设置标题

    windowButtons = new WindowButtons (topBar);
    windowButtons->setMainWindow (this); // 设置窗口按钮

    topLayout->addWidget (titleLabel); // 添加标题标签
    topLayout->addStretch (1);
    topLayout->addWidget (windowButtons); // 添加窗口按钮

    mainLayout->addWidget (topBar); // 添加顶部栏
    mainLayout->addStretch (1);
}

void Launcher::loadStyles () {
    QString customStyle = R"(
        QMainWindow {
            background: transparent;
            border-radius: 15px;
        }
        QWidget#centralWidget {
            background: transparent;
            border-radius: 15px;
        }
        QPushButton {
            background: transparent;
            border: none;
        }
        QPushButton:hover {
            background: rgba(255, 255, 255, 0.1);
        }
        QPushButton#btnClose:hover {
            background: rgba(232, 80, 80, 0.8);
        }
        QLabel {
            color: white;
            font-family: "Microsoft YaHei", sans-serif;
            font-size: 16px;
            background: transparent;
        }
    )";
    setStyleSheet (customStyle);

    setAttribute (Qt::WA_StyledBackground);
    centralWidget->setAttribute (Qt::WA_ContentsPropagated);
}

void Launcher::mousePressEvent (QMouseEvent *event) {
    if (event->button () == Qt::LeftButton) {
        if (event->y () < 50) {
            isDragging = true;
            dragPosition = event->globalPos () - frameGeometry ().topLeft ();
            event->accept ();
        }
    }
}

void Launcher::mouseMoveEvent (QMouseEvent *event) {
    if (isDragging && event->buttons () & Qt::LeftButton) {
        if (windowButtons->isWindowMaximized ()) {
            QSize windowSize = size ();

            // 计算鼠标在窗口中的相对位置比例
            double ratioX =
                static_cast<double> (dragPosition.x ()) / windowSize.width ();
            double ratioY =
                static_cast<double> (dragPosition.y ()) / windowSize.height ();

            windowButtons->restoreWindow ();
            QSize newSize = size ();

            // 根据新窗口大小重新计算 dragPosition
            dragPosition =
                QPoint (static_cast<int> (ratioX * newSize.width ()),
                        static_cast<int> (ratioY * newSize.height ()));
        }
        move (event->globalPos () - dragPosition);
        event->accept ();
    }
}

void Launcher::mouseReleaseEvent (QMouseEvent *event) {
    Q_UNUSED (event);
    isDragging = false;
}

void Launcher::mouseDoubleClickEvent (QMouseEvent *event) {
    if (event->button () == Qt::LeftButton) {
        if (event->y () < 50) {
            if (!windowButtons->isWindowMaximized ()) {
                windowButtons->maximizeWindow ();
            } else {
                windowButtons->restoreWindow ();
            }
            event->accept ();
        }
    }
}

void Launcher::resizeEvent (QResizeEvent *event) {
    QMainWindow::resizeEvent (event);
    QSize oldSize = event->oldSize ();
    QSize size = event->size ();
    QPixmap scaledPixmap = scaleImage (defaultBackground, size);

    int scaledWidth = scaledPixmap.width ();
    int scaledHeight = scaledPixmap.height ();

    int offsetX = (size.width () - scaledWidth) / 2;
    int offsetY = (size.height () - scaledHeight) / 2;

    backgroundLabel->setGeometry (offsetX, offsetY, scaledWidth, scaledHeight);
    backgroundLabel->setPixmap (scaledPixmap);
}
