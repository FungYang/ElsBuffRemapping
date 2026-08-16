#pragma once

#include <QObject>

#include "../Models/buff.h"
#include "../UI/selectionoverlay.h"
#include "../Scanner/screencapture.h"
#include "../Core/buffmanager.h"
#include "../Core/screenmanager.h"


class BuffCreationController : public QObject
{
    Q_OBJECT

public:

    explicit BuffCreationController(
        BuffManager* manager,
        ScreenManager* screenManager,
        QObject* parent = nullptr
        );


    void startCreation();

    void startReconfigure(
        const QUuid& id
        );


signals:

    void creationStarted(
        const Buff& buff
        );


    void creationCancelled();


    void creationFinished(
        const Buff& buff
        );



private slots:

    void cropSelected(
        const QRect& area
        );


    void overlaySelected(
        const QRect& area
        );

    void overlayReconfigured(
        const QRect& area
        );


private:

    enum class CreationStep
    {
        None,
        SelectingCrop,
        EditingOverlay
    };


    CreationStep m_step =
        CreationStep::None;


    Buff m_currentBuff;

    BuffManager* m_buffManager = nullptr;

    SelectionOverlay* m_selector = nullptr;

    ScreenManager* m_screenManager = nullptr;

    QUuid m_editingBuffId;
};