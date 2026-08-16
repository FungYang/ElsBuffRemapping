#pragma once

#include <QDialog>
#include <QListWidget>
#include <QPushButton>

#include "../Core/screenmanager.h"


class ScreenSelectorDialog : public QDialog
{
    Q_OBJECT

public:

    explicit ScreenSelectorDialog(
        ScreenManager* manager,
        QWidget* parent = nullptr
        );


private slots:

    void acceptSelection();


private:

    ScreenManager* m_screenManager = nullptr;


    QListWidget* m_list = nullptr;

    QPushButton* m_okButton = nullptr;


    QList<QScreen*> m_screens;
};