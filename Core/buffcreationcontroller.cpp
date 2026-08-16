#include "buffcreationcontroller.h"
#include <QFileInfo>
#include <QDebug>
#include <QDir>


BuffCreationController::BuffCreationController(
    BuffManager* manager,
    ScreenManager* screenManager,
    QObject* parent
    )
    : QObject(parent),
    m_buffManager(manager),
    m_screenManager(screenManager)
{
    qDebug()
    << "Creation manager:"
    << m_screenManager;
}



void BuffCreationController::startCreation()
{
    qDebug() << "START CREATION";

    m_currentBuff = Buff();

    m_currentBuff.id =
        QUuid::createUuid();

    m_currentBuff.screenIndex =
        m_screenManager->currentScreenIndex();


    qDebug() << "Creating selector";


    QScreen* screen =
        m_screenManager->currentScreen();


    QRect initialRect(
        screen->geometry().center()
            - QPoint(14, 14),
        QSize(28, 28)
        );


    m_selector =
        new SelectionOverlay(
            m_screenManager,
            initialRect
            );


    qDebug()
        << "Initial crop selection:"
        << initialRect;


    connect(
        m_selector,
        &SelectionOverlay::accepted,
        this,
        &BuffCreationController::cropSelected
        );


    connect(
        m_selector,
        &SelectionOverlay::cancelled,
        this,
        &BuffCreationController::creationCancelled
        );


    qDebug() << "Creation ready";
}


void BuffCreationController::cropSelected(
    const QRect& area
    )
{
    m_selector->hide();


    QScreen* screen =
        m_screenManager->currentScreen();


    QImage screenshot =
        ScreenCapture::captureScreen(screen);


    QImage buffImage =
        ScreenCapture::crop(
            screenshot,
            area
            );


    QString path =
        "images/buff_" +
        m_currentBuff.id.toString(
            QUuid::WithoutBraces
            )
        +
        ".png";


    QDir dir("images");

    if(!dir.exists())
    {
        dir.mkpath(".");
    }
    bool saved =
        buffImage.save(path);


    qDebug()
        << "Saved:"
        << QFileInfo(path).absoluteFilePath()
        << saved;


    m_currentBuff.imagePath =
        path;



    m_step =
        CreationStep::EditingOverlay;



    m_selector->deleteLater();

    m_selector =
        new SelectionOverlay(
    m_screenManager
);



    QList<QRect> existingOverlays;


    for(const Buff& buff : m_buffManager->buffs())
    {
        if(!buff.overlayRect.isNull())
        {
            existingOverlays.append(
                buff.overlayRect
                );
        }
    }


    m_selector->setExistingOverlays(
        existingOverlays
        );



    connect(
        m_selector,
        &SelectionOverlay::accepted,
        this,
        &BuffCreationController::overlaySelected
        );



    connect(
        m_selector,
        &SelectionOverlay::cancelled,
        this,
        &BuffCreationController::creationCancelled
        );



    m_selector->show();
}


void BuffCreationController::overlaySelected(
    const QRect& area
    )
{
    m_currentBuff.overlayRect =
        area;


    emit creationFinished(
        m_currentBuff
        );


    m_selector->deleteLater();

    m_selector = nullptr;


    m_step =
        CreationStep::None;
}
void BuffCreationController::startReconfigure(
    const QUuid& id
    )
{
    m_editingBuffId = id;


    Buff current;
    bool found = false;


    for(const Buff& buff : m_buffManager->buffs())
    {
        if(buff.id == id)
        {
            current = buff;
            found = true;
            break;
        }
    }


    if(!found)
    {
        qDebug()
        << "Reconfigure failed: buff not found";

        return;
    }


    qDebug()
        << "Reconfigure buff:"
        << current.name;


    qDebug()
        << "Saved overlay rect:"
        << current.overlayRect;


    qDebug()
        << "Buff screen index:"
        << current.screenIndex;


    qDebug()
        << "Current screen index:"
        << m_screenManager->currentScreenIndex();



    if(current.screenIndex !=
        m_screenManager->currentScreenIndex())
    {
        qDebug()
        << "Buff belongs to another screen";

        return;
    }



    QRect initialRect =
        current.overlayRect;



    qDebug()
        << "Passing to SelectionOverlay:"
        << initialRect;



    m_selector =
        new SelectionOverlay(
            m_screenManager,
            initialRect
            );



    QList<QRect> existing;


    for(const Buff& buff : m_buffManager->buffs())
    {
        if(buff.id != id &&
            buff.screenIndex ==
                m_screenManager->currentScreenIndex() &&
            !buff.overlayRect.isNull())
        {
            existing.append(
                buff.overlayRect
                );
        }
    }



    m_selector->setExistingOverlays(
        existing
        );



    connect(
        m_selector,
        &SelectionOverlay::accepted,
        this,
        &BuffCreationController::overlayReconfigured
        );


    connect(
        m_selector,
        &SelectionOverlay::cancelled,
        this,
        &BuffCreationController::creationCancelled
        );
}

void BuffCreationController::overlayReconfigured(
    const QRect& area
    )
{
    for(Buff buff : m_buffManager->buffs())
    {
        if(buff.id == m_editingBuffId)
        {
            buff.overlayRect =
                area;

            m_buffManager->updateBuff(
                buff
                );

            break;
        }
    }


    m_selector->deleteLater();

    m_selector = nullptr;
}
