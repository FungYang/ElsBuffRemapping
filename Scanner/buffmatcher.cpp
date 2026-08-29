#include "buffmatcher.h"

#include <QDebug>


BuffMatcher::BuffMatcher(
    QObject* parent
    )
    : QObject(parent)
{
}


void BuffMatcher::start(
    const QList<Buff>& buffs
    )
{
    m_templates.clear();


    for(const Buff& buff : buffs)
    {
        if(!buff.enabled)
            continue;


        if(buff.imagePath.isEmpty())
            continue;


        BuffTemplate templ;


        templ.id =
            buff.id;


        templ.image.load(
            buff.imagePath
            );


        templ.targetSize =
            buff.overlayRect.size();


        if(templ.image.isNull())
        {
            qDebug()
            << "Cannot load:"
            << buff.imagePath;

            continue;
        }


        m_templates.append(
            templ
            );


        qDebug()
            << "Template loaded:"
            << buff.imagePath
            << "size:"
            << templ.targetSize;
    }


    m_running = true;
}


void BuffMatcher::stop()
{
    m_running = false;

    m_templates.clear();
}


void BuffMatcher::setPixelTolerance(
    int value
    )
{
    m_pixelTolerance =
        qBound(
            0,
            value,
            255
            );


    qDebug()
        << "Pixel tolerance:"
        << m_pixelTolerance;
}


void BuffMatcher::setFastTolerance(
    int value
    )
{
    m_fastTolerance =
        qBound(
            0.0,
            static_cast<double>(value),
            100.0
            );


    qDebug()
        << "Fast tolerance:"
        << m_fastTolerance;
}


void BuffMatcher::setMatchTolerance(
    int value
    )
{
    m_matchThreshold =
        qBound(
            0.0,
            static_cast<double>(value),
            100.0
            );


    qDebug()
        << "Match threshold:"
        << m_matchThreshold;
}


void BuffMatcher::match(
    const QImage& area,
    const QPoint& globalOffset
    )
{
    if(!m_running)
        return;


    if(area.isNull())
        return;


    for(const BuffTemplate& templ : m_templates)
    {
        double score = 0.0;


        // qDebug()
        //     << "MATCH DEBUG:"
        //     << "area:" << area.size()
        //     << "template:" << templ.image.size()
        //     << "offset:" << globalOffset;


        QRect found =
            findMatch(
                area,
                templ.image,
                score
                );


        if(found.isNull())
            continue;


        if(score < m_matchThreshold)
            continue;


        QImage cropped =
            area.copy(
                found
                );


        QImage resized =
            cropped.scaled(
                templ.targetSize,
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation
                );


        QRect globalRect =
            found.translated(
                globalOffset
                );


        qDebug()
            << "MATCH:"
            << templ.id
            << score
            << "% at"
            << globalRect;


        emit buffFound(
            templ.id,
            resized,
            globalRect
            );
    }
}


double BuffMatcher::compareImages(
    const QImage& source,
    const QImage& templ,
    int offsetX,
    int offsetY
    )
{
    if(source.isNull() ||
        templ.isNull())
    {
        return 0.0;
    }


    const int width =
        templ.width();


    const int height =
        templ.height();


    if(width <= 0 ||
        height <= 0)
    {
        return 0.0;
    }


    if(offsetX < 0 ||
        offsetY < 0 ||
        offsetX + width > source.width() ||
        offsetY + height > source.height())
    {
        return 0.0;
    }


    const int total =
        width * height;


    /*
     * FAST FILTER
     *
     * Stessa logica di prima: fino a m_fastTolerance %
     * dei 16 campioni possono essere diversi.
     * La soglia viene calcolata UNA VOLTA sola prima del
     * ciclo, cosi' dentro si fa solo un confronto intero
     * invece di una divisione ad ogni campione diverso.
     */


    constexpr int sampleCount = 16;


    const int maxDifferentSamples =
        static_cast<int>(
            (m_fastTolerance / 100.0) *
            sampleCount
            );


    const int sampleX[sampleCount] =
        {
            0,
            width / 4,
            width / 2,
            (width * 3) / 4,

            width - 1,
            width / 4,
            width / 2,
            (width * 3) / 4,

            0,
            width / 4,
            width / 2,
            (width * 3) / 4,

            width - 1,
            width / 4,
            width / 2,
            (width * 3) / 4
        };


    const int sampleY[sampleCount] =
        {
            0,
            0,
            0,
            0,

            height / 4,
            height / 4,
            height / 4,
            height / 4,

            height / 2,
            height / 2,
            height / 2,
            height / 2,

            (height * 3) / 4,
            (height * 3) / 4,
            (height * 3) / 4,
            (height * 3) / 4
        };


    int differentSamples = 0;


    for(int i = 0;
         i < sampleCount;
         ++i)
    {
        const QRgb* sourceLine =
            reinterpret_cast<const QRgb*>(
                source.constScanLine(
                    offsetY + sampleY[i]
                    )
                );


        const QRgb* templateLine =
            reinterpret_cast<const QRgb*>(
                templ.constScanLine(
                    sampleY[i]
                    )
                );


        const QRgb sourcePixel =
            sourceLine[
                offsetX + sampleX[i]
        ];


        const QRgb templatePixel =
            templateLine[
                sampleX[i]
        ];


        const int dr =
            qAbs(
                qRed(sourcePixel)
                -
                qRed(templatePixel)
                );


        const int dg =
            qAbs(
                qGreen(sourcePixel)
                -
                qGreen(templatePixel)
                );


        const int db =
            qAbs(
                qBlue(sourcePixel)
                -
                qBlue(templatePixel)
                );


        if(dr > m_pixelTolerance ||
            dg > m_pixelTolerance ||
            db > m_pixelTolerance)
        {
            ++differentSamples;


            if(differentSamples > maxDifferentSamples)
            {
                return 0.0;
            }
        }
    }


    /*
     * CONFRONTO COMPLETO
     *
     * Stessa idea: la soglia massima di pixel diversi
     * viene calcolata UNA VOLTA sola come intero prima
     * del ciclo, cosi' dentro il doppio for si fa solo
     * un confronto tra interi invece di una divisione
     * double ad ogni pixel diverso trovato.
     */

    const double maxDifferentRatio =
        1.0 -
        (
            m_matchThreshold / 100.0
            );


    const int maxDifferentPixels =
        static_cast<int>(
            maxDifferentRatio *
            total
            );


    int differentPixels = 0;


    for(int y = 0;
         y < height;
         ++y)
    {
        const QRgb* sourceLine =
            reinterpret_cast<const QRgb*>(
                source.constScanLine(
                    offsetY + y
                    )
                );


        const QRgb* templateLine =
            reinterpret_cast<const QRgb*>(
                templ.constScanLine(y)
                );


        for(int x = 0;
             x < width;
             ++x)
        {
            const QRgb sourcePixel =
                sourceLine[
                    offsetX + x
            ];


            const QRgb templatePixel =
                templateLine[x];


            const int dr =
                qAbs(
                    qRed(sourcePixel)
                    -
                    qRed(templatePixel)
                    );


            const int dg =
                qAbs(
                    qGreen(sourcePixel)
                    -
                    qGreen(templatePixel)
                    );


            const int db =
                qAbs(
                    qBlue(sourcePixel)
                    -
                    qBlue(templatePixel)
                    );


            if(dr > m_pixelTolerance ||
                dg > m_pixelTolerance ||
                db > m_pixelTolerance)
            {
                ++differentPixels;


                /*
                 * Non puo' piu' raggiungere
                 * la soglia richiesta:
                 * calcoliamo il punteggio finale
                 * SOLO qui, all'uscita, non ad ogni
                 * iterazione.
                 */
                if(differentPixels > maxDifferentPixels)
                {
                    const double ratio =
                        static_cast<double>(differentPixels) /
                        static_cast<double>(total);

                    return
                        (1.0 - ratio)
                        * 100.0;
                }
            }
        }
    }


    const double differentRatio =
        static_cast<double>(
            differentPixels
            )
        /
        static_cast<double>(
            total
            );


    return
        (1.0 - differentRatio)
        * 100.0;
}


QRect BuffMatcher::findMatch(
    const QImage& source,
    const QImage& templ,
    double& bestScore
    )
{
    bestScore = 0.0;


    QRect best;


    if(
        source.width() < templ.width() ||
        source.height() < templ.height()
        )
    {
        return QRect();
    }


    for(int y = 0;
         y <= source.height() - templ.height();
         ++y)
    {
        for(int x = 0;
             x <= source.width() - templ.width();
             ++x)
        {
            const double score =
                compareImages(
                    source,
                    templ,
                    x,
                    y
                    );


            if(score > bestScore)
            {
                bestScore =
                    score;


                best =
                    QRect(
                        x,
                        y,
                        templ.width(),
                        templ.height()
                        );


                // qDebug()
                //     << "NEW BEST:"
                //     << bestScore
                //     << "% at"
                //     << best;


                if(
                    bestScore >= m_matchThreshold
                    )
                {
                    return best;
                }
            }
        }
    }


    // qDebug()
    //     << "FIND MATCH RESULT:"
    //     << "bestScore:"
    //     << bestScore
    //     << "bestRect:"
    //     << best;


    return best;
}

int BuffMatcher::pixelTolerance() const
{
    return m_pixelTolerance;
}


double BuffMatcher::fastTolerance() const
{
    return m_fastTolerance;
}


double BuffMatcher::matchTolerance() const
{
    return m_matchTolerance;
}