#ifndef LAUNCHER_HPP
#define LAUNCHER_HPP

#include "WindowButtons.hpp"
#include <QApplication>
#include <QDesktopWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMouseEvent>
#include <QParallelAnimationGroup>
#include <QPixmap>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

class Launcher : public QMainWindow {
    Q_OBJECT

  public:
    explicit Launcher (QWidget *parent = nullptr);
    ~Launcher ();

  protected:
    void mousePressEvent (QMouseEvent *event) override;
    void mouseMoveEvent (QMouseEvent *event) override;
    void mouseReleaseEvent (QMouseEvent *event) override;
    void mouseDoubleClickEvent (QMouseEvent *event) override;
    void resizeEvent (QResizeEvent *event) override;

    QPoint dragPosition;
    bool isDragging = false;

  private:
    void setupUI ();
    void loadStyles ();
    void updateBackground ();

    QPixmap originalBackground;

    QWidget *centralWidget;
    QLabel *backgroundLabel;
    QLabel *titleLabel;
    WindowButtons *windowButtons;
};

#endif
