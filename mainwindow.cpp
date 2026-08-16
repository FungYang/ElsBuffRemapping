#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "UI/bufflistitemwidget.h"
#include "UI/selectionoverlay.h"
#include <QMessageBox>


MainWindow::MainWindow(
    ScreenManager* screenManager,
    QWidget *parent
    )
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_screenManager(screenManager)
    , m_buffManager()
    , m_buffCreation(
          &m_buffManager,
          m_screenManager,
          this
          )
    , m_buffScanner(
          &m_buffManager,
          m_screenManager,
          this
          )
    , m_overlayManager(
          &m_buffManager,
          this
          )
{
    QSettings settings;

    ui->setupUi(this);

    ui->stopPushButton->setEnabled(false);


    const int pixelTolerance =
        settings.value(
                    "matcher/pixelTolerance",
                    m_buffScanner.pixelTolerance()
                    ).toInt();


    const double fastTolerance =
        settings.value(
                    "matcher/fastTolerance",
                    m_buffScanner.fastTolerance()
                    ).toDouble();


    const double matchTolerance =
        settings.value(
                    "matcher/matchTolerance",
                    m_buffScanner.matchTolerance()
                    ).toDouble();


    m_buffScanner.setPixelTolerance(
        pixelTolerance
        );

    m_buffScanner.setFastTolerance(
        fastTolerance
        );

    m_buffScanner.setMatchTolerance(
        matchTolerance
        );


    ui->pixSpinBox->setValue(
        pixelTolerance
        );

    ui->fastSpinBox->setValue(
        fastTolerance
        );

    ui->normSpinBox->setValue(
        matchTolerance
        );
    connect(
        ui->pixSpinBox,
        qOverload<double>(&QDoubleSpinBox::valueChanged),
        this,
        [this](double value)
        {
            const int tolerance =
                static_cast<int>(value);

            m_buffScanner.setPixelTolerance(
                tolerance
                );

            QSettings settings;

            settings.setValue(
                "matcher/pixelTolerance",
                tolerance
                );
        }
        );


    connect(
        ui->fastSpinBox,
        qOverload<double>(&QDoubleSpinBox::valueChanged),
        this,
        [this](double value)
        {
            m_buffScanner.setFastTolerance(
                value
                );

            QSettings settings;

            settings.setValue(
                "matcher/fastTolerance",
                value
                );
        }
        );


    connect(
        ui->normSpinBox,
        qOverload<double>(&QDoubleSpinBox::valueChanged),
        this,
        [this](double value)
        {
            m_buffScanner.setMatchTolerance(
                value
                );

            QSettings settings;

            settings.setValue(
                "matcher/matchTolerance",
                value
                );
        }
        );



    connect(
        &m_buffManager,
        &BuffManager::buffsChanged,
        this,
        &MainWindow::refreshBuffList
        );



    connect(
        &m_buffCreation,
        &BuffCreationController::creationFinished,
        this,
        [this](const Buff& buff)
        {
            qDebug()
            << "Buff saved:"
            << buff.imagePath;


            m_buffManager.saveBuff(
                buff
                );
        }
        );



    connect(
        ui->newPushButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            m_buffCreation.startCreation();
        }
        );
    connect(
        &m_buffScanner,
        &BuffScannerController::started,
        this,
        [this]()
        {
            ui->startPushButton->setEnabled(false);
            ui->stopPushButton->setEnabled(true);
        }
        );


    connect(
        &m_buffScanner,
        &BuffScannerController::stopped,
        this,
        [this]()
        {
            ui->startPushButton->setEnabled(true);
            ui->stopPushButton->setEnabled(false);
        }
        );
    connect(
        &m_buffScanner,
        &BuffScannerController::startFailed,
        this,
        [](const QString& msg)
        {
            QMessageBox::warning(
                nullptr,
                "Scanner",
                msg
                );
        }
        );

    connect(
        ui->startPushButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            qDebug()
            << "START BUTTON CLICKED";

            m_buffScanner.start();
        }
        );


    connect(
        ui->stopPushButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            qDebug()
            << "STOP BUTTON CLICKED";

            m_buffScanner.stop();
        }
        );



    connect(
        ui->buffPushButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            m_selectionOverlay =
                new SelectionOverlay(
                    m_screenManager,
                    m_buffManager.buffAreaGlobal(
                        m_screenManager->currentScreenIndex()
                        )
                    );


            connect(
                m_selectionOverlay,
                &SelectionOverlay::accepted,
                this,
                [this](const QRect& rect)
                {
                    m_buffManager.saveBuffAreaGlobal(
                        rect,
                        m_screenManager->currentScreenIndex()
                        );


                    qDebug()
                        << "Global Buff Area saved:"
                        << rect;
                }
                );


            connect(
                m_selectionOverlay,
                &SelectionOverlay::cancelled,
                this,
                []()
                {
                    qDebug()
                    << "Selection cancelled";
                }
                );


            m_selectionOverlay->show();
        }
        );
    connect(
        &m_buffScanner,
        &BuffScannerController::buffUpdated,
        &m_overlayManager,
        &BuffOverlayManager::updateBuff
        );

    connect(
        &m_buffScanner,
        &BuffScannerController::stopped,
        &m_overlayManager,
        &BuffOverlayManager::clearOverlays
        );


    refreshBuffList();
}



MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::refreshBuffList()
{
    ui->buffListWidget->clear();



    for(const Buff& buff : m_buffManager.buffs())
    {
        QListWidgetItem* item =
            new QListWidgetItem(
                ui->buffListWidget
                );



        BuffListItemWidget* widget =
            new BuffListItemWidget(
                buff
                );



        item->setSizeHint(
            QSize(
                0,
                60
                )
            );



        ui->buffListWidget->setItemWidget(
            item,
            widget
            );



        connect(
            widget,
            &BuffListItemWidget::deleteRequested,
            this,
            [this](const QUuid& id)
            {
                m_buffManager.removeBuff(id);
            }
            );



        connect(
            widget,
            &BuffListItemWidget::nameChanged,
            this,
            [this](const Buff& buff)
            {
                m_buffManager.updateBuff(buff);
            }
            );



        connect(
            widget,
            &BuffListItemWidget::reconfigureRequested,
            this,
            [this](const QUuid& id)
            {
                m_buffCreation.startReconfigure(
                    id
                    );
            }
            );
    }
}

