#ifndef WINDOW_BUTTONS_HPP
#define WINDOW_BUTTONS_HPP

#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QWidget>

class WindowButtons : public QWidget {
    Q_OBJECT
  public:
    explicit WindowButtons (QWidget *parent = nullptr);
    ~WindowButtons ();

    bool isWindowMaximized ();
    void setWindowMaximized (bool isMaximized);
    void setMainWindow (QMainWindow *mainWindow);
    void restoreWindow ();

  protected:
    QPixmap minPixmap;
    QPixmap maxPixmap;
    QPixmap recoverPixmap;
    QPixmap closePixmap;

  private slots:
    void onMinimizeClicked ();
    void onMaximizeClicked ();
    void onCloseClicked ();

  private:
    void setupUI ();
    void setupConnections ();
    void maximizeWindow ();
    void restoreFromMaximize ();

    QPushButton *btnMinimize;
    QPushButton *btnMaximize;
    QPushButton *btnClose;
    QMainWindow *mainWindow;

    bool isMaximized = false;
};

#endif