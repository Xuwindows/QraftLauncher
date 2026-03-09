#pragma once

#ifndef SCALEIMAGE_HPP
#define SCALEIMAGE_HPP

#include <QPixmap>

inline bool bigger (const QSize &a, const QSize &b) {
    return a.width () * b.height () > b.width () * a.height ();
}
inline bool smaller (const QSize &a, const QSize &b) {
    return a.width () * b.height () < b.width () * a.height ();
}

static QPixmap scaleImage (QPixmap pixmap, const QSize &targetSize) {
    if (pixmap.isNull ()) {
        return QPixmap ();
    }

    int baseWidth = pixmap.width ();
    int baseHeight = pixmap.height ();
    QSize baseSize (baseWidth, baseHeight);
    const double baseRatio = static_cast<double> (baseWidth) / baseHeight;

    int targetWidth = targetSize.width ();
    int targetHeight = targetSize.height ();

    int scaledWidth, scaledHeight;
    int offsetX = 0, offsetY = 0;

    if (bigger (targetSize, baseSize)) {
        scaledWidth = targetWidth;
        scaledHeight = static_cast<int> (targetWidth / baseRatio);
        offsetY = (targetHeight - scaledHeight) / 2;
    } else if (smaller (targetSize, baseSize)) {
        scaledHeight = targetHeight;
        scaledWidth = static_cast<int> (targetHeight * baseRatio);
        offsetX = (targetWidth - scaledWidth) / 2;
    } else {
        scaledWidth = targetWidth;
        scaledHeight = targetHeight;
    }

    QPixmap scaledPixmap =
        pixmap.scaled (scaledWidth, scaledHeight, Qt::IgnoreAspectRatio,
                       Qt::SmoothTransformation);
    return scaledPixmap;
}

#endif // SCALEIMAGE_HPP
