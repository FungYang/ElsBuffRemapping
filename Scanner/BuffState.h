#pragma once

#include <QUuid>
#include <QRect>
#include <QImage>


struct BuffState
{
    QUuid id;


    bool visible = false;


    QRect detectedRect;


    QImage image;


    qint64 lastSeen = 0;
};