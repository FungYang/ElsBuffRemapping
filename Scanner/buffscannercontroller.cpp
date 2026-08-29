#include "buffscannercontroller.h"

#include "screencapture.h"


#include <QDebug>
#include <QDateTime>
#include <QElapsedTimer>


BuffScannerController::BuffScannerController(
    BuffManager* buffManager,
    ScreenManager* screenManager,
    QObject* parent
    )
    : QObject(parent),
    m_buffManager(buffManager),
    m_screenManager(screenManager),
    m_matcher(this)
{

    connect(
        &m_timer,
        &QTimer::timeout,
        this,
        &BuffScannerController::scan
        );
    connect(
        &m_matcher,
        &BuffMatcher::buffFound,
        this,
        &BuffScannerController::buffFound
        );


    m_timer.setInterval(
        100
        );
}



void BuffScannerController::start()
{
    if(m_running)
    {
        qDebug()
        << "Scanner already running";

        return;
    }


    QRect area =
        m_buffManager->buffAreaGlobal(
            m_screenManager->currentScreenIndex()
            );


    if(area.isNull() || !area.isValid())
    {
        qDebug()
        << "Cannot start scanner:"
        << "No buff area defined";

        emit startFailed(
            "Buff area not configured"
            );

        return;
    }



    qDebug()
        << "Scanner started"
        << area;

// #ifdef QT_DEBUG

//     if(!m_debugScannerOverlay)
//     {
//         m_debugScannerOverlay =
//             new DebugScannerOverlay();

//         qDebug()
//             << "DEBUG OVERLAY CREATED";
//     }


//     qDebug()
//         << "DEBUG OVERLAY GEOMETRY:"
//         << area;


//     m_debugScannerOverlay->setGeometry(
//         area
//         );

//     m_debugScannerOverlay->show();

//     m_debugScannerOverlay->raise();


//     qDebug()
//         << "DEBUG OVERLAY VISIBLE:"
//         << m_debugScannerOverlay->isVisible()
//         << "GEOMETRY:"
//         << m_debugScannerOverlay->geometry();

// #endif



    m_matcher.start(
        m_buffManager->buffs()
        );


    m_timer.start();


    m_running = true;


    emit started();
}



void BuffScannerController::stop()
{
    if(!m_running)
    {
        qDebug()
        << "Scanner already stopped";

        return;
    }


    qDebug()
        << "Scanner stopped";


    m_timer.stop();


    m_matcher.stop();


    m_running = false;

// #ifdef QT_DEBUG

//     if(m_debugScannerOverlay)
//     {
//         m_debugScannerOverlay->hide();
//     }

// #endif


    emit stopped();
}



void BuffScannerController::scan()
{
    if(m_scanning)
        return;


    m_scanning = true;


    if(!m_screenManager->currentScreen())
    {
        m_scanning = false;
        return;
    }


    QRect area =
        m_buffManager->buffAreaGlobal(
            m_screenManager->currentScreenIndex()
            );


    if(area.isNull())
    {
        m_scanning = false;
        return;
    }


    QElapsedTimer perfTimer;
    perfTimer.start();


    QImage areaImage =
        ScreenCapture::captureRegion(
            m_screenManager->currentScreen(),
            area
            );


    qint64 captureNs = perfTimer.nsecsElapsed();


    if(areaImage.isNull())
    {
        m_scanning = false;
        return;
    }


    m_matcher.match(
        areaImage,
        area.topLeft()
        );


    qint64 totalNs = perfTimer.nsecsElapsed();
    qint64 matchNs = totalNs - captureNs;


    qDebug() << "SCAN CYCLE:"
             << "CAPTURE =" << captureNs / 1000000.0 << "ms"
             << "MATCH ="   << matchNs   / 1000000.0 << "ms"
             << "TOTAL ="   << totalNs   / 1000000.0 << "ms"
             << "(timer interval = 100 ms)";


    qint64 now =
        QDateTime::currentMSecsSinceEpoch();


    for(auto it = m_states.begin();
         it != m_states.end();
         ++it)
    {
        BuffState& state =
            it.value();


        if(now - state.lastSeen > 150)
        {
            if(state.visible)
            {
                state.visible = false;


                emit buffUpdated(
                    state.id,
                    state
                    );
            }
        }
    }


    m_scanning = false;
}

void BuffScannerController::buffFound(
    const QUuid& id,
    const QImage& image,
    const QRect& rect
    )
{
    BuffState& state =
        m_states[id];


    state.id =
        id;


    state.visible =
        true;


    state.detectedRect =
        rect;


    state.image =
        image;


    state.lastSeen =
        QDateTime::currentMSecsSinceEpoch();


    qDebug()
        << "Buff found:"
        << id
        << "rect:"
        << rect
        << "image:"
        << image.size();


    emit buffUpdated(
        id,
        state
        );
}

int BuffScannerController::pixelTolerance() const
{
    return m_matcher.pixelTolerance();
}


double BuffScannerController::fastTolerance() const
{
    return m_matcher.fastTolerance();
}


double BuffScannerController::matchTolerance() const
{
    return m_matcher.matchTolerance();
}


void BuffScannerController::setPixelTolerance(int value)
{
    m_matcher.setPixelTolerance(value);
}


void BuffScannerController::setFastTolerance(double value)
{
    m_matcher.setFastTolerance(value);
}


void BuffScannerController::setMatchTolerance(double value)
{
    m_matcher.setMatchTolerance(value);
}