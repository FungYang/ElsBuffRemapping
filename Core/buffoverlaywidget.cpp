#include "buffoverlaywidget.h"

#include <QPainter>


BuffOverlayWidget::BuffOverlayWidget(
    const QUuid& id,
    QWidget* parent
    )
    : QWidget(parent),
    m_id(id)
{

    setWindowFlags(
        Qt::Tool |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint
        );


    setAttribute(
        Qt::WA_TranslucentBackground
        );
}



void BuffOverlayWidget::setImage(
    const QImage& image
    )
{
    m_image = image;

    update();
}



void BuffOverlayWidget::showBuff()
{
    show();
}



void BuffOverlayWidget::hideBuff()
{
    hide();
}



void BuffOverlayWidget::paintEvent(
    QPaintEvent*
    )
{
    if(m_image.isNull())
        return;


    QPainter painter(this);


    painter.drawImage(
        rect(),
        m_image
        );
}