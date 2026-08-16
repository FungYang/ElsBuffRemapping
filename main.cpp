#include "mainwindow.h"

#include <QApplication>

#include "Core/screenmanager.h"

#include "UI/screenselectordialog.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName(
        "BuffOverlay"
        );

    QCoreApplication::setApplicationName(
        "BuffOverlay"
        );

    ScreenManager screenManager;

    qDebug() << "Before selector";


    ScreenSelectorDialog selector(
        &screenManager
        );


    if(selector.exec() != QDialog::Accepted)
    {
        return 0;
    }


    qDebug()
        << "After selector";


    MainWindow w(
        &screenManager
        );


    qDebug()
        << "MainWindow created";


    w.show();


    return QApplication::exec();
}