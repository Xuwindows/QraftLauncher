#include "UserInfoWidget.hpp"
#include "GetAvatarFromSkin.hpp"

UserInfoWidget::UserInfoWidget (QWidget *parent) : QWidget (parent) {
    // 创建水平布局，设置边距
    QHBoxLayout *layout = new QHBoxLayout (this);
    layout->setContentsMargins (5, 0, 10, 0);
    layout->setSpacing (5);

    // 创建用户名标签
    userNameLabel = new QLabel ("用户名", this);
    userNameLabel->setStyleSheet ("font-weight: bold; color: white;");

    // 创建用户类型标签
    userTypeLabel = new QLabel ("类型", this);
    userTypeLabel->setStyleSheet ("color: lightgray;");

    // 头像标签：固定大小
    userAvatarLabel = new QLabel (this);
    userAvatarLabel->setFixedSize (8, 8);

    // 添加到布局
    layout->addWidget (userAvatarLabel);
    layout->addWidget (userNameLabel);
    layout->addWidget (userTypeLabel);

    setLayout (layout);
}

void UserInfoWidget::setUserName (const QString &name) {
    userNameLabel->setText (name);
}

void UserInfoWidget::setUserType (const QString &type) {
    userTypeLabel->setText (type);
}

void UserInfoWidget::setUserInfo (const QString &name, const QString &type) {
    userNameLabel->setText (name);
    userTypeLabel->setText (type);
}
void UserInfoWidget::setUserAvatar (const QPixmap &pixmap) {
    userAvatarLabel->clear ();
    userAvatarLabel->setPixmap (pixmap);
}