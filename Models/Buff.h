
#pragma once

#include <QString>
#include <QRect>
#include <QUuid>
#include <QImage>

struct Buff
{
    QUuid id;

    QString name;

    QString imagePath;

    bool enabled = true;


    QRect overlayRect;

    int screenIndex = -1;
};