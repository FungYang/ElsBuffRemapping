#include "debugscanneroverlay.h"

#include <QPainter>


DebugScannerOverlay::DebugScannerOverlay(
    QWidget* parent
    )
    : QWidget(parent)
{
    setWindowFlags(
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::Tool
        );

    setAttribute(
        Qt::WA_TransparentForMouseEvents
        );

    setStyleSheet(
        "background-color: rgba(255, 0, 0, 30);"
        "border: 5px solid red;"
        );

    resize(200, 200);
}


void DebugScannerOverlay::paintEvent(
    QPaintEvent*
    )
{
    QPainter painter(this);

    painter.setPen(
        QPen(
            Qt::red,
            5
            )
        );

    painter.setBrush(
        QColor(
            255,
            0,
            0,
            30
            )
        );

    painter.drawRect(
        2,
        2,
        width() - 4,
        height() - 4
        );
}