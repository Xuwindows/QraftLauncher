#pragma once

#ifndef LAUNCHER_HPP
#define LAUNCHER_HPP

#include "UI/WindowButtons.hpp"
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
#include <QResizeEvent>
#include <QVBoxLayout>
#include <QWidget>

class Launcher : public QMainWindow {
    Q_OBJECT

  public:
    explicit Launcher (QWidget *parent = nullptr);
    ~Launcher ();

  protected:
    QPixmap defaultBackground;
    QWidget *centralWidget;
    QLabel *backgroundLabel;
    QLabel *titleLabel;
    WindowButtons *windowButtons;

  private:
    void setupUI ();
    void loadStyles ();
    void mousePressEvent (QMouseEvent *event) override;
    void mouseMoveEvent (QMouseEvent *event) override;
    void mouseReleaseEvent (QMouseEvent *event) override;
    void mouseDoubleClickEvent (QMouseEvent *event) override;
    void resizeEvent (QResizeEvent *event) override;

    QPoint dragPosition;
    bool isDragging = false;
};

#endif
