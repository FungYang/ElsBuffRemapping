#include "selectionoverlay.h"

#include "resizablerectwidget.h"

#include <QDebug>
#include <QKeyEvent>


SelectionOverlay::SelectionOverlay(
    ScreenManager* screenManager,
    const QRect& initialRect,
    QWidget* parent
    )
    : QWidget(parent),
    m_screenManager(screenManager)
{
    qDebug()
    << "SelectionOverlay start";
    qDebug()
        << "Received initialRect:"
        << initialRect;


    setWindowFlags(
        Qt::Tool |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint
        );


    qDebug()
        << "flags ok";


    setAttribute(
        Qt::WA_TranslucentBackground
        );


    qDebug()
        << "attribute ok";



    if(m_screenManager &&
        m_screenManager->currentScreen())
    {
        QScreen* screen =
            m_screenManager->currentScreen();


        qDebug()
            << "screen:"
            << screen->name();


        setGeometry(
            screen->geometry()
            );
    }


    qDebug()
        << "Overlay geometry:"
        << geometry();



    m_selector =
        new ResizableRectWidget(
            this
            );


    qDebug()
        << "rect widget created";



    // il widget interno copre tutto l'overlay
    m_selector->setGeometry(
        rect()
        );



    if(!initialRect.isNull())
    {
        // coordinate globali -> coordinate locali overlay
        QRect localRect =
            initialRect.translated(
                -geometry().topLeft()
                );


        qDebug()
            << "Initial global rect:"
            << initialRect;


        qDebug()
            << "Overlay origin:"
            << geometry().topLeft();


        qDebug()
            << "Converted local rect:"
            << localRect;



        m_selector->setRectArea(
            localRect
            );
    }



    qDebug()
        << "selector geometry ok";



    show();


    qDebug()
        << "shown";


    activateWindow();

    setFocus();


    qDebug()
        << "SelectionOverlay finished";
}





void SelectionOverlay::keyPressEvent(
    QKeyEvent* event
    )
{
    if(event->key() == Qt::Key_Return)
    {
        QPoint globalTopLeft =
            mapToGlobal(
                m_selector->rectArea().topLeft()
                );


        QRect globalRect(
            globalTopLeft,
            m_selector->rectArea().size()
            );


        qDebug()
            << "Accepted global rect:"
            << globalRect;
        qDebug()
            << "Selector position:"
            << m_selector->pos();

        qDebug()
            << "Area local:"
            << m_selector->rectArea();

        qDebug()
            << "Global:"
            << globalRect;


        emit accepted(
            globalRect
            );


        close();

        return;
    }



    if(event->key() == Qt::Key_Escape)
    {
        emit cancelled();

        close();

        return;
    }


    QWidget::keyPressEvent(event);
}





void SelectionOverlay::setExistingOverlays(
    const QList<QRect>& rects
    )
{
    m_selector->setExistingOverlays(
        rects
        );
}