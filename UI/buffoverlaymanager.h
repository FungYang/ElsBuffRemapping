#pragma once

#include <QObject>
#include <QHash>
#include <QRect>

#include "../Models/buff.h"
#include "../Scanner/buffstate.h"
#include "../Core/buffoverlaywidget.h"
#include "../Core/buffmanager.h"


class BuffOverlayManager : public QObject
{
    Q_OBJECT

public:

    explicit BuffOverlayManager(
        BuffManager* manager,
        QObject* parent = nullptr
        );


public slots:

    void updateBuff(
        const QUuid& id,
        const BuffState& state
        );

    void clearOverlays();


signals:

    void overlayChanged();



private:

    BuffManager* m_buffManager = nullptr;

    QHash<QUuid, BuffState> m_visibleBuffs;


    QHash<
        QUuid,
        BuffOverlayWidget*
        > m_widgets;

};