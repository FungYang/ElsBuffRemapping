#pragma once

#include <QObject>
#include <QScreen>
#include <QList>


class ScreenManager : public QObject
{
    Q_OBJECT

public:

    explicit ScreenManager(
        QObject* parent = nullptr
        );


    QList<QScreen*> availableScreens() const;


    void setCurrentScreen(
        int index
        );


    QScreen* currentScreen() const;

    int currentScreenIndex() const;


signals:

    void screenChanged(
        QScreen* screen
        );


private:

    int m_currentScreenIndex = 0;
};