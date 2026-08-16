#pragma once

#include <QObject>
#include <QImage>
#include <QRect>
#include <QList>
#include <QUuid>

#include "../Models/buff.h"


class BuffMatcher : public QObject
{
    Q_OBJECT

public:

    explicit BuffMatcher(
        QObject* parent = nullptr
        );


    void start(
        const QList<Buff>& buffs
        );


    void stop();


    void match(
        const QImage& area,
        const QPoint& globalOffset
        );
    void setPixelTolerance(int value);
    void setFastTolerance(int value);
    void setMatchTolerance(int value);
    int pixelTolerance() const;

    double fastTolerance() const;

    double matchTolerance() const;


signals:

    void buffFound(
        const QUuid& id,
        const QImage& image,
        const QRect& globalRect
        );


private:


    struct BuffTemplate
    {
        QUuid id;

        QImage image;

        QSize targetSize;
    };


    QList<BuffTemplate> m_templates;


    bool m_running = false;


    double m_matchThreshold = 65.0;



    double compareImages(
        const QImage& source,
        const QImage& templ,
        int offsetX,
        int offsetY
        )
        ;

    QRect findMatch(
        const QImage& source,
        const QImage& templ,
        double& score
        );
    int m_pixelTolerance = 5;
    double m_fastTolerance = 80.0;
    double m_matchTolerance = 70.0;
};