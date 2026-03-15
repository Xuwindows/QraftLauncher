#pragma once

#ifndef GETAVATARFROMSKIN_HPP
#define GETAVATARFROMSKIN_HPP

#define STB_IMAGE_IMPLEMENTATION

#include <QPixmap>

QPixmap getAvatarFromSkin (const QPixmap &skin) {
    QRect avatarRect (8, 8, 8, 8);
    QPixmap croppedPixmap = skin.copy (avatarRect);
    return croppedPixmap;
}

#endif