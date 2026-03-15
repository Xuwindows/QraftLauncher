#pragma once

#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include "UI/WindowButtons.hpp"
#include <QApplication>
#include <QDesktopWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPainter>
#include <QParallelAnimationGroup>
#include <QPixmap>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QResizeEvent>
#include <QVBoxLayout>
#include <QWidget>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

  public:
    explicit MainWindow (QWidget *parent = nullptr);
    ~MainWindow ();

  protected:
    QPixmap background;
    Ui::MainWindow *mUI; // UI 对象指针

  private:
    void setupUI ();
    void loadStyles ();
    void mousePressEvent (QMouseEvent *event) override;
    void mouseMoveEvent (QMouseEvent *event) override;
    void mouseReleaseEvent (QMouseEvent *event) override;
    void mouseDoubleClickEvent (QMouseEvent *event) override;
    void paintEvent (QPaintEvent *event) override;

    QPoint dragPosition;
    bool isDragging = false;
};

#endif
