#include "buffoverlaymanager.h"


BuffOverlayManager::BuffOverlayManager(
    BuffManager* manager,
    QObject* parent
    )
    : QObject(parent),
      m_buffManager(manager)
{
    qDebug()
    << "Overlay manager created";
}



void BuffOverlayManager::updateBuff(
    const QUuid& id,
    const BuffState& state
    )
{
    if(!state.visible)
    {
        m_visibleBuffs.remove(id);

        if(m_widgets.contains(id))
        {
            m_widgets[id]->hide();
        }

        emit overlayChanged();

        return;
    }


    m_visibleBuffs[id] =
        state;


    // Trova il Buff corrispondente
    const Buff* buff = nullptr;

    for(const Buff& candidate : m_buffManager->buffs())
    {
        if(candidate.id == id)
        {
            buff = &candidate;
            break;
        }
    }


    if(!buff)
    {
        qDebug()
        << "OverlayManager:"
        << "Buff not found:"
        << id;

        return;
    }


    BuffOverlayWidget* widget =
        m_widgets.value(id);


    if(!widget)
    {
        widget =
            new BuffOverlayWidget(id);

        m_widgets.insert(
            id,
            widget
            );
    }


    widget->setImage(
        state.image
        );


    widget->resize(
        state.image.size()
        );


    // Posizione salvata dall'utente
    widget->move(
        buff->overlayRect.topLeft()
        );


    widget->show();


    qDebug()
        << "OverlayManager received:"
        << id
        << state.visible
        << state.image.size()
        << "saved rect:"
        << buff->overlayRect;


    emit overlayChanged();
}

void BuffOverlayManager::clearOverlays()
{
    qDebug()
    << "Clearing overlays";

    for(auto it = m_widgets.begin();
         it != m_widgets.end();
         ++it)
    {
        if(it.value())
        {
            it.value()->hide();
            it.value()->deleteLater();
        }
    }

    m_widgets.clear();
    m_visibleBuffs.clear();

    emit overlayChanged();
}