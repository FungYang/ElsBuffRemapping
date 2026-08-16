#pragma once

#include <QWidget>
#include <QImage>
#include <QUuid>

class BuffOverlayWidget : public QWidget
{
    Q_OBJECT

public:

    explicit BuffOverlayWidget(
        const QUuid& id,
        QWidget* parent = nullptr
        );


    void setImage(
        const QImage& image
        );


    void showBuff();


    void hideBuff();


private:

    void paintEvent(
        QPaintEvent* event
        ) override;


private:

    QUuid m_id;

    QImage m_image;
};