#include "MainWindow.hpp"
#include "ScalePixmap.hpp"
#include "ui_MainWindow.h" // 包含生成的 UI 头文件

MainWindow::MainWindow (QWidget *parent) : QMainWindow (parent) {
    setWindowFlags (Qt::FramelessWindowHint); // 无边框窗口
    setAttribute (
        Qt::WA_TranslucentBackground); // 启用窗口半透明背景，使窗口背景可透明，以便实现自定义圆角或阴影效果
    setMinimumSize (864, 486); // 设置窗口最小大小为 864x486

    setupUI ();    // 初始化用户界面
    loadStyles (); // 加载自定义样式表
}

MainWindow::~MainWindow () {}

void MainWindow::setupUI () {
    mUI = new Ui::MainWindow;
    mUI->setupUi (this); // 使用 UI 文件设置界面

    // 设置窗口按钮的主窗口引用
    mUI->windowButtons->setMainWindow (this);

    loadStyles (); // 加载自定义样式表

    // 加载默认背景图片
    background.load (":/Images/Background.png");
}

void MainWindow::loadStyles () {}

void MainWindow::mousePressEvent (QMouseEvent *event) {
    if (event->button () == Qt::LeftButton) {
        if (event->y () < 50) {
            isDragging = true;
            dragPosition = event->globalPos () - frameGeometry ().topLeft ();
            event->accept ();
        }
    }
}

void MainWindow::mouseMoveEvent (QMouseEvent *event) {
    if (isDragging && event->buttons () & Qt::LeftButton) {
        if (mUI->windowButtons->isWindowMaximized ()) {
            QSize windowSize = size ();

            // 计算鼠标在窗口中的相对位置比例
            double ratioX =
                static_cast<double> (dragPosition.x ()) / windowSize.width ();

            mUI->windowButtons->restoreWindow ();
            QSize newSize = size ();

            // 根据新窗口大小重新计算 dragPosition
            dragPosition = QPoint (static_cast<int> (ratioX * newSize.width ()),
                                   static_cast<int> (dragPosition.y ()));
        }
        move (event->globalPos () - dragPosition);
        event->accept ();
    }
}

void MainWindow::mouseReleaseEvent (QMouseEvent *event) {
    Q_UNUSED (event);
    isDragging = false;
}

void MainWindow::mouseDoubleClickEvent (QMouseEvent *event) {
    if (event->button () == Qt::LeftButton) {
        if (event->y () < 50) {
            if (!mUI->windowButtons->isWindowMaximized ()) {
                mUI->windowButtons->maximizeWindow ();
            } else {
                mUI->windowButtons->restoreWindow ();
            }
            event->accept ();
        }
    }
}
void MainWindow::paintEvent (QPaintEvent *event) {
    QPainter painter (this);
    painter.setRenderHint (QPainter::Antialiasing);

    // 绘制背景图片（缩放至窗口大小）
    if (!background.isNull ()) {
        QPixmap scaledBkgnd = scalePixmap (background, size ());
        painter.drawPixmap (rect (), scaledBkgnd);
    }

    int cornerSize = 10;              // 像素块大小，可根据窗口尺寸调整
    QColor pixelColor (0, 0, 0, 256); // 半透明黑色，与背景叠加
    int w = width ();
    int h = height ();

    // 左上角
    painter.fillRect (0, 0, 2 * cornerSize, cornerSize, pixelColor);
    painter.fillRect (0, 0, cornerSize, 2 * cornerSize, pixelColor);
    // 右上角
    painter.fillRect (w - 2 * cornerSize, 0, 2 * cornerSize, cornerSize,
                      pixelColor);
    painter.fillRect (w - cornerSize, 0, cornerSize, 2 * cornerSize,
                      pixelColor);
    // 左下角
    painter.fillRect (0, h - cornerSize, 2 * cornerSize, cornerSize,
                      pixelColor);
    painter.fillRect (0, h - 2 * cornerSize, cornerSize, 2 * cornerSize,
                      pixelColor);
    // 右下角
    painter.fillRect (w - 2 * cornerSize, h - cornerSize, 2 * cornerSize,
                      cornerSize, pixelColor);
    painter.fillRect (w - cornerSize, h - 2 * cornerSize, cornerSize,
                      2 * cornerSize, pixelColor);
}
