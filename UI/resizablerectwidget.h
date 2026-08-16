#pragma once

#include <QWidget>
#include <QRect>
#include <QPoint>
#include <QList>


class ResizableRectWidget : public QWidget
{
    Q_OBJECT

public:

    explicit ResizableRectWidget(
        QWidget* parent = nullptr
        );


    QRect rectArea() const;


    void setRectArea(
        const QRect& rect
        );

    void setExistingOverlays(
        const QList<QRect>& rects
        );

    void cancelMouseOperation();


signals:

    void rectChanged(
        const QRect& rect
        );


protected:

    void paintEvent(
        QPaintEvent*
        ) override;


    void mousePressEvent(
        QMouseEvent*
        ) override;


    void mouseMoveEvent(
        QMouseEvent*
        ) override;


    void mouseReleaseEvent(
        QMouseEvent*
        ) override;


private:

    QRect m_rect;


    bool m_dragging = false;


    bool m_resizing = false;


    QPoint m_dragOffset;


    QPoint m_lastMouse;


    enum class Handle
    {
        None,
        Left,
        Right,
        Top,
        Bottom,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };


    Handle m_handle =
        Handle::None;


    Handle hitHandle(
        const QPoint& pos
        ) const;


    void resizeRect(
        const QPoint& pos
        );

    QList<QRect> m_existingOverlays;
};