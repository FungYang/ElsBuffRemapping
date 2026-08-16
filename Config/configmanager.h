#pragma once

#include <QSettings>
#include <QList>
#include "../Models/buff.h"
#include "../Models/buffarea.h"
#include <QRect>


class ConfigManager
{
public:

    explicit ConfigManager();

    QList<Buff> loadBuffs();

    void saveBuff(const Buff& buff);

    void saveBuffs(
        const QList<Buff>& buffs
        );

    void deleteBuff(const QUuid& id);

    QRect loadBuffArea();

    void saveBuffArea(const QRect& area);
    void saveBuffAreaGlobal(
        const QRect& rect,
        int screenIndex
        );


    BuffArea loadBuffAreaGlobal();
    QRect buffAreaGlobal(int currentScreenIndex) const;
    int buffAreaScreenIndex() const;


private:

    QSettings settings;
};