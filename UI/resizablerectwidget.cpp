#include "resizablerectwidget.h"

#include <QPainter>
#include <QMouseEvent>
#include <QTimer>


ResizableRectWidget::ResizableRectWidget(
    QWidget* parent
    )
    : QWidget(parent)
{
    setMouseTracking(true);

    setAttribute(
        Qt::WA_TransparentForMouseEvents,
        false
        );


    setEnabled(false);

    QTimer::singleShot(
        100,
        this,
        [this]()
        {
            setEnabled(true);
        }
        );


    m_rect =
        QRect(
            200,
            200,
            300,
            150
            );
}



QRect ResizableRectWidget::rectArea() const
{
    return m_rect;
}



void ResizableRectWidget::setRectArea(
    const QRect& rect
    )
{
    qDebug()
    << "Resizable received:"
    << rect;

    m_rect = rect;

    update();

    emit rectChanged(
        m_rect
        );
}



void ResizableRectWidget::paintEvent(
    QPaintEvent*
    )
{
    QPainter painter(this);

    QPen pen(
        Qt::green
        );

    pen.setWidth(
        2
        );

    painter.setPen(
        pen
        );


    for(const QRect& rect : m_existingOverlays)
    {
        painter.drawRect(
            rect.translated(
                -this->pos()
                )
            );
    }


    painter.fillRect(
        m_rect,
        QColor(
            255,
            0,
            0,
            150
            )
        );
}



ResizableRectWidget::Handle
ResizableRectWidget::hitHandle(
    const QPoint& pos
    ) const
{
    const int size = 8;


    bool left =
        abs(
            pos.x() - m_rect.left()
            )
        < size;


    bool right =
        abs(
            pos.x() - m_rect.right()
            )
        < size;


    bool top =
        abs(
            pos.y() - m_rect.top()
            )
        < size;


    bool bottom =
        abs(
            pos.y() - m_rect.bottom()
            )
        < size;



    if(left && top)
        return Handle::TopLeft;


    if(right && top)
        return Handle::TopRight;


    if(left && bottom)
        return Handle::BottomLeft;


    if(right && bottom)
        return Handle::BottomRight;


    if(left)
        return Handle::Left;


    if(right)
        return Handle::Right;


    if(top)
        return Handle::Top;


    if(bottom)
        return Handle::Bottom;


    return Handle::None;
}



void ResizableRectWidget::mousePressEvent(
    QMouseEvent* event
    )
{
    m_handle =
        hitHandle(
            event->pos()
            );


    if(
        m_handle != Handle::None
        )
    {
        m_resizing = true;

        m_lastMouse =
            event->pos();

        return;
    }


    if(
        m_rect.contains(
            event->pos()
            )
        )
    {
        m_dragging = true;


        m_dragOffset =
            event->pos()
            -
            m_rect.topLeft();
    }
}



void ResizableRectWidget::mouseMoveEvent(
    QMouseEvent* event
    )
{
    if(m_dragging)
    {
        m_rect.moveTopLeft(
            event->pos()
            -
            m_dragOffset
            );


        update();


        emit rectChanged(
            m_rect
            );


        return;
    }



    if(m_resizing)
    {
        resizeRect(
            event->pos()
            );
    }
}



void ResizableRectWidget::mouseReleaseEvent(
    QMouseEvent*
    )
{
    m_dragging = false;

    m_resizing = false;

    m_handle =
        Handle::None;
}



void ResizableRectWidget::resizeRect(
    const QPoint& pos
    )
{
    QRect r =
        m_rect;


    switch(m_handle)
    {
    case Handle::Left:
        r.setLeft(
            pos.x()
            );
        break;


    case Handle::Right:
        r.setRight(
            pos.x()
            );
        break;


    case Handle::Top:
        r.setTop(
            pos.y()
            );
        break;


    case Handle::Bottom:
        r.setBottom(
            pos.y()
            );
        break;


    case Handle::TopLeft:
        r.setTopLeft(
            pos
            );
        break;


    case Handle::TopRight:
        r.setTopRight(
            pos
            );
        break;


    case Handle::BottomLeft:
        r.setBottomLeft(
            pos
            );
        break;


    case Handle::BottomRight:
        r.setBottomRight(
            pos
            );
        break;


    default:
        break;
    }


    m_rect =
        r.normalized();


    update();


    emit rectChanged(
        m_rect
        );
}

void ResizableRectWidget::setExistingOverlays(
    const QList<QRect>& rects
    )
{
    m_existingOverlays =
        rects;

    update();
}

void ResizableRectWidget::cancelMouseOperation()
{
    m_dragging = false;
    m_resizing = false;
    m_handle = Handle::None;
}