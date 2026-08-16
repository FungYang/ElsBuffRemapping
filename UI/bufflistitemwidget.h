#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>

#include "../Models/buff.h"


class BuffListItemWidget : public QWidget
{
    Q_OBJECT

public:

    explicit BuffListItemWidget(
        const Buff& buff,
        QWidget* parent = nullptr
        );


signals:

    void deleteRequested(const QUuid& id);

    void reconfigureRequested(const QUuid& id);

    void nameChanged(const Buff& buff);



private slots:

    void onNameChanged();


private:

    Buff m_buff;


    QLabel* m_imageLabel;

    QLineEdit* m_nameEdit;

    QPushButton* m_reconfigureButton;

    QPushButton* m_deleteButton;

    QCheckBox* m_enabledCheck;
};