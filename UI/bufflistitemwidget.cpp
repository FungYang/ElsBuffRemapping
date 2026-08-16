#include "bufflistitemwidget.h"

#include <QHBoxLayout>
#include <QPixmap>


BuffListItemWidget::BuffListItemWidget(
    const Buff& buff,
    QWidget* parent
    )
    : QWidget(parent),
    m_buff(buff)
{

    m_imageLabel = new QLabel;


    m_imageLabel->setFixedSize(
        48,
        48
        );


    if(!buff.imagePath.isEmpty())
    {
        QPixmap pix(
            buff.imagePath
            );


        m_imageLabel->setPixmap(
            pix.scaled(
                48,
                48,
                Qt::KeepAspectRatio
                )
            );
    }



    m_nameEdit =
        new QLineEdit(
            buff.name
            );



    m_reconfigureButton =
        new QPushButton(
            "Reconfigure"
            );


    m_deleteButton =
        new QPushButton(
            "Delete"
            );

    m_enabledCheck =
        new QCheckBox;



    QHBoxLayout* layout =
        new QHBoxLayout(this);


    layout->addWidget(
        m_imageLabel
        );


    layout->addWidget(
        m_nameEdit
        );


    layout->addWidget(
        m_reconfigureButton
        );


    layout->addWidget(
        m_deleteButton
        );

    m_enabledCheck->setChecked(
        buff.enabled
        );

    layout->addWidget(
        m_enabledCheck
        );



    connect(
        m_deleteButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            emit deleteRequested(
                m_buff.id
                );
        }
        );



    connect(
        m_reconfigureButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            emit reconfigureRequested(
                m_buff.id
                );
        }
        );



    connect(
        m_nameEdit,
        &QLineEdit::editingFinished,
        this,
        &BuffListItemWidget::onNameChanged
        );

    connect(
        m_enabledCheck,
        &QCheckBox::clicked,
        this,
        [this](bool checked)
        {
            m_buff.enabled = checked;

            emit nameChanged(m_buff);
        }
        );

}



void BuffListItemWidget::onNameChanged()
{
    m_buff.name =
        m_nameEdit->text();


    emit nameChanged(
        m_buff
        );
}