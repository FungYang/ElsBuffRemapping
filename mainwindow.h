#pragma once

#include <QMainWindow>

#include "Core/buffmanager.h"
#include "Core/buffcreationcontroller.h"
#include "Core/screenmanager.h"
#include "Scanner/buffscannercontroller.h"
#include "UI/buffoverlaymanager.h"


class SelectionOverlay;


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    explicit MainWindow(
        ScreenManager* screenManager,
        QWidget* parent = nullptr
        );


    ~MainWindow();


private slots:

    void refreshBuffList();


private:

    Ui::MainWindow *ui;


    ScreenManager* m_screenManager = nullptr;


    BuffManager m_buffManager;


    BuffCreationController m_buffCreation;


    SelectionOverlay* m_selectionOverlay = nullptr;

    BuffScannerController m_buffScanner;
    BuffOverlayManager m_overlayManager;

};