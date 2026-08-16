#include "screenselectordialog.h"

#include <QVBoxLayout>


ScreenSelectorDialog::ScreenSelectorDialog(
    ScreenManager* manager,
    QWidget* parent
    )
    : QDialog(parent),
    m_screenManager(manager)
{
    qDebug()
    << "Dialog manager:"
    << m_screenManager;

    setWindowTitle(
        "Select Monitor"
        );


    m_list =
        new QListWidget(this);


    m_okButton =
        new QPushButton(
            "OK",
            this
            );


    QVBoxLayout* layout =
        new QVBoxLayout(this);


    layout->addWidget(
        m_list
        );


    layout->addWidget(
        m_okButton
        );


    m_screens =
        m_screenManager->availableScreens();


    for(int i = 0; i < m_screens.size(); i++)
    {
        QScreen* screen =
            m_screens[i];


        QString text =
            QString("Monitor %1 - %2x%3")
                .arg(i + 1)
                .arg(screen->size().width())
                .arg(screen->size().height());


        m_list->addItem(
            text
            );
    }


    if(!m_screens.isEmpty())
    {
        m_list->setCurrentRow(0);
    }


    connect(
        m_okButton,
        &QPushButton::clicked,
        this,
        &ScreenSelectorDialog::acceptSelection
        );
}



void ScreenSelectorDialog::acceptSelection()
{
    int index =
        m_list->currentRow();

    qDebug()
        << "Selected monitor index:"
        << index;
    if(index >= 0 &&
        index < m_screens.size())
    {
        m_screenManager->setCurrentScreen(
            index
            );
    }


    accept();
}