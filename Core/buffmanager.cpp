#include "buffmanager.h"
#include <QFile>

BuffManager::BuffManager(QObject* parent)
    : QObject(parent)
{
    m_buffs = m_config.loadBuffs();

    qDebug()
        << "Loaded buff count:"
        << m_buffs.size();
}


const QList<Buff>& BuffManager::buffs() const
{
    return m_buffs;
}



void BuffManager::saveBuff(const Buff& buff)
{
    bool found = false;

    for(int i = 0; i < m_buffs.size(); i++)
    {
        if(m_buffs[i].id == buff.id)
        {
            m_buffs[i] = buff;
            found = true;
            break;
        }
    }


    if(!found)
    {
        m_buffs.append(buff);
    }


    m_config.saveBuff(buff);

    emit buffsChanged();
}



void BuffManager::removeBuff(const QUuid& id)
{
    for(int i = 0; i < m_buffs.size(); i++)
    {
        if(m_buffs[i].id == id)
        {
            QString image =
                m_buffs[i].imagePath;


            m_buffs.removeAt(i);


            m_config.saveBuffs(
                m_buffs
                );


            if(!image.isEmpty())
            {
                QFile::remove(
                    image
                    );
            }


            emit buffsChanged();

            return;
        }
    }
}



void BuffManager::updateBuff(const Buff& buff)
{

    for(int i = 0; i < m_buffs.size(); i++)
    {

        if(m_buffs[i].id == buff.id)
        {
            m_buffs[i] = buff;
            break;
        }

    }

    m_config.saveBuffs(
        m_buffs
        );
    emit buffsChanged();
}

void BuffManager::saveBuffAreaGlobal(
    const QRect& rect,
    int screenIndex
    )
{
    m_config.saveBuffAreaGlobal(
        rect,
        screenIndex
        );


    emit buffAreaChanged(
        rect
        );
}

QRect BuffManager::buffAreaGlobal(
    int currentScreenIndex
    ) const
{
    if(
        m_config.buffAreaScreenIndex()
        !=
        currentScreenIndex
        )
    {
        return QRect();
    }


    return m_config.buffAreaGlobal(currentScreenIndex);
}

