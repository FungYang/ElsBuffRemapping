#include "screencapture.h"

#include <QGuiApplication>
#include <QPixmap>


QImage ScreenCapture::captureScreen(
    QScreen* screen
    )
{

    if(!screen)
        return QImage();


    return screen->grabWindow(
                     0
                     ).toImage();

}



QImage ScreenCapture::crop(
    const QImage& image,
    const QRect& area
    )
{

    if(image.isNull())
        return QImage();


    QRect validArea =
        area.intersected(
            image.rect()
            );


    return image.copy(
        validArea
        );

}

QImage ScreenCapture::captureRegion(
    QScreen* screen,
    const QRect& area
    )
{
    if(!screen)
        return QImage();


    QPixmap pixmap =
        screen->grabWindow(
            0,
            area.x(),
            area.y(),
            area.width(),
            area.height()
            );


    return pixmap.toImage()
        .convertToFormat(
            QImage::Format_RGB32
            );
}