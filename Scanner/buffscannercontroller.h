#pragma once

#include <QObject>
#include <QTimer>
#include <QHash>
#include <QUuid>
#include <QImage>


#include "../Core/buffmanager.h"
#include "../Core/screenmanager.h"

#include "buffmatcher.h"
#include "buffstate.h"
#ifdef QT_DEBUG
#include "debugscanneroverlay.h"
#endif


class BuffScannerController : public QObject
{
    Q_OBJECT

public:

    explicit BuffScannerController(
        BuffManager* buffManager,
        ScreenManager* screenManager,
        QObject* parent = nullptr
        );


    void start();


    void stop();
    int pixelTolerance() const;

    double fastTolerance() const;

    double matchTolerance() const;

    void setPixelTolerance(int value);

    void setFastTolerance(double value);

    void setMatchTolerance(double value);



private slots:

    void scan();


    void buffFound(
        const QUuid& id,
        const QImage& image,
        const QRect& rect
        );



private:

    BuffManager* m_buffManager = nullptr;


    ScreenManager* m_screenManager = nullptr;

#ifdef QT_DEBUG
    QWidget* m_debugScannerOverlay = nullptr;
#endif



    BuffMatcher m_matcher;



    QTimer m_timer;



    bool m_scanning = false;


    bool m_running = false;



    QHash<QUuid, BuffState> m_states;



signals:

    void buffUpdated(
        const QUuid& id,
        const BuffState& state
        );


    void started();


    void stopped();


    void startFailed(
        const QString& reason
        );
};