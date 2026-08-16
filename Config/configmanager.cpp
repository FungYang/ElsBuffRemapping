#include "configmanager.h"


ConfigManager::ConfigManager()
    : settings("config.ini", QSettings::IniFormat)
{

}



QList<Buff> ConfigManager::loadBuffs()
{
    QList<Buff> list;


    int count =
        settings.value(
                    "Buffs/count",
                    0
                    ).toInt();



    for(int i = 0; i < count; i++)
    {
        Buff buff;


        QString group =
            QString("Buffs/%1").arg(i);



        buff.id =
            QUuid(
                settings.value(
                            group + "/id"
                            ).toString()
                );


        buff.name =
            settings.value(
                        group + "/name"
                        ).toString();


        buff.imagePath =
            settings.value(
                        group + "/image"
                        ).toString();



        buff.overlayRect =
            settings.value(
                        group + "/overlay"
                        ).toRect();



        buff.enabled =
            settings.value(
                        group + "/enabled",
                        true
                        ).toBool();

        buff.screenIndex =
            settings.value(
                        group + "/screenIndex",
                        -1
                        ).toInt();



        list.append(buff);
    }


    return list;
}





void ConfigManager::saveBuff(
    const Buff& buff
    )
{
    int index =
        settings.value(
                    "Buffs/count",
                    0
                    ).toInt();



    QString group =
        QString("Buffs/%1").arg(index);



    settings.setValue(
        group + "/id",
        buff.id.toString()
        );


    settings.setValue(
        group + "/name",
        buff.name
        );


    settings.setValue(
        group + "/image",
        buff.imagePath
        );


    settings.setValue(
        group + "/overlay",
        buff.overlayRect
        );


    settings.setValue(
        group + "/enabled",
        buff.enabled
        );


    settings.setValue(
        "Buffs/count",
        index + 1
        );
    settings.setValue(
        group + "/screenIndex",
        buff.screenIndex
        );


    settings.sync();
}





void ConfigManager::saveBuffs(
    const QList<Buff>& buffs
    )
{
    settings.remove(
        "Buffs"
        );


    settings.setValue(
        "Buffs/count",
        buffs.size()
        );



    for(int i = 0; i < buffs.size(); i++)
    {
        QString group =
            QString("Buffs/%1").arg(i);



        const Buff& buff =
            buffs[i];



        settings.setValue(
            group + "/id",
            buff.id.toString()
            );


        settings.setValue(
            group + "/name",
            buff.name
            );


        settings.setValue(
            group + "/image",
            buff.imagePath
            );


        settings.setValue(
            group + "/overlay",
            buff.overlayRect
            );


        settings.setValue(
            group + "/enabled",
            buff.enabled
            );
        settings.setValue(
            group + "/screenIndex",
            buff.screenIndex
            );

    }


    settings.sync();
}





void ConfigManager::deleteBuff(
    const QUuid& id
    )
{
    // implementazione futura
}





QRect ConfigManager::buffAreaGlobal(int currentScreenIndex) const
{
    return settings.value(
                       "Global/buffArea",
                       QRect()
                       ).toRect();
}





void ConfigManager::saveBuffAreaGlobal(
    const QRect& rect,
    int screenIndex
    )
{
    settings.setValue(
        "Global/buffArea",
        rect
        );


    settings.setValue(
        "Global/screenIndex",
        screenIndex
        );


    settings.sync();


    qDebug()
        << "Saved global buff area:"
        << rect
        << "screen:"
        << screenIndex;
}

int ConfigManager::buffAreaScreenIndex() const
{
    return settings.value(
                       "Global/screenIndex",
                       -1
                       ).toInt();
}