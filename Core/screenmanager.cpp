#include "screenmanager.h"

#include <QGuiApplication>
#include <QDebug>


ScreenManager::ScreenManager(
    QObject* parent
    )
    : QObject(parent)
{
    qDebug()
    << "SCREEN MANAGER CREATED:"
    << this;


    auto screens =
        QGuiApplication::screens();


    if(!screens.isEmpty())
    {
        m_currentScreenIndex = 0;
    }
}



QList<QScreen*> ScreenManager::availableScreens() const
{
    return QGuiApplication::screens();
}



void ScreenManager::setCurrentScreen(
    int index
    )
{
    auto screens =
        QGuiApplication::screens();


    qDebug()
        << "Changing screen to:"
        << index
        << "available:"
        << screens.size();



    if(index < 0 ||
        index >= screens.size())
    {
        qDebug()
        << "Invalid screen index";

        return;
    }



    m_currentScreenIndex = index;



    qDebug()
        << "Current screen now:"
        << screens[index]->name()
        << screens[index]->geometry();



    emit screenChanged(
        screens[index]
        );
}



QScreen* ScreenManager::currentScreen() const
{
    auto screens =
        QGuiApplication::screens();


    if(m_currentScreenIndex >= 0 &&
        m_currentScreenIndex < screens.size())
    {
        qDebug()
        << "Returning screen:"
        << screens[m_currentScreenIndex]->name()
        << screens[m_currentScreenIndex]->geometry();


        return screens[m_currentScreenIndex];
    }


    return nullptr;
}

int ScreenManager::currentScreenIndex() const
{
    return m_currentScreenIndex;
}