#pragma once

#ifndef USERINFOWIDGET_HPP
#define USERINFOWIDGET_HPP

#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>

class UserInfoWidget : public QWidget {
    Q_OBJECT
  public:
    explicit UserInfoWidget (QWidget *parent = nullptr);

    // 设置头像（通过 QPixmap）
    void setUserAvatar (const QPixmap &pixmap);
    // 设置用户名和类型（可单独或一起设置）
    void setUserName (const QString &name);
    void setUserType (const QString &type);
    void setUserInfo (const QString &name, const QString &type);

  protected:
    QLabel *userNameLabel;
    QLabel *userTypeLabel;
    QLabel *userAvatarLabel;
};

#endif // USERINFOWIDGET_HPP