#pragma once

#include <QWidget>
#include <QRect>
#include "../Core/screenmanager.h"


class ResizableRectWidget;


class SelectionOverlay : public QWidget
{
    Q_OBJECT

public:

    explicit SelectionOverlay(
        ScreenManager* screenManager,
        const QRect& initialRect = QRect(),
        QWidget* parent = nullptr
        );
    void setExistingOverlays(
        const QList<QRect>& rects
        );


signals:

    void accepted(
        const QRect& area
        );


    void cancelled();


protected:

    void keyPressEvent(
        QKeyEvent* event
        ) override;


private:

    ResizableRectWidget* m_selector;
    ScreenManager* m_screenManager = nullptr;
};