#pragma once

#include <QObject>
#include <QList>

#include "../Models/buff.h"
#include "../Config/configmanager.h"


class BuffManager : public QObject
{
    Q_OBJECT

public:

    explicit BuffManager(QObject* parent = nullptr);


    const QList<Buff>& buffs() const;


    void saveBuff(const Buff& buff);

    void removeBuff(const QUuid& id);

    void updateBuff(const Buff& buff);

    void saveBuffAreaGlobal(
        const QRect& rect,
        int screenIndex
        );


    QRect buffAreaGlobal(
        int currentScreenIndex
        ) const;

    int buffAreaScreenIndex() const;


signals:

    void buffsChanged();
    void buffAreaChanged(
        const QRect& rect
        );


private:

    QList<Buff> m_buffs;

    ConfigManager m_config;


};