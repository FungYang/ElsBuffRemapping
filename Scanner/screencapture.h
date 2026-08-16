#pragma once

#include <QImage>
#include <QScreen>
#include <QRect>


class ScreenCapture
{

public:

    static QImage captureScreen(
        QScreen* screen
        );


    static QImage captureRegion(
        QScreen* screen,
        const QRect& area
        );


    static QImage crop(
        const QImage& image,
        const QRect& rect
        );

};