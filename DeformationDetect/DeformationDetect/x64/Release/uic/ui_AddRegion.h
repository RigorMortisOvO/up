/********************************************************************************
** Form generated from reading UI file 'AddRegion.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDREGION_H
#define UI_ADDREGION_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AddRegionClass
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_2;
    QLineEdit *lineEdit;
    QSpacerItem *horizontalSpacer_5;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer;
    QPushButton *confrim_btn;
    QSpacerItem *horizontalSpacer_3;

    void setupUi(QDialog *AddRegionClass)
    {
        if (AddRegionClass->objectName().isEmpty())
            AddRegionClass->setObjectName(QStringLiteral("AddRegionClass"));
        AddRegionClass->resize(771, 269);
        gridLayout = new QGridLayout(AddRegionClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        gridLayout->setContentsMargins(50, 50, 50, 50);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_4);

        label_2 = new QLabel(AddRegionClass);
        label_2->setObjectName(QStringLiteral("label_2"));

        horizontalLayout->addWidget(label_2);

        lineEdit = new QLineEdit(AddRegionClass);
        lineEdit->setObjectName(QStringLiteral("lineEdit"));
        lineEdit->setMinimumSize(QSize(0, 40));
        lineEdit->setSizeIncrement(QSize(0, 0));
        lineEdit->setBaseSize(QSize(0, 0));

        horizontalLayout->addWidget(lineEdit);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_5);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        cancel_btn = new QPushButton(AddRegionClass);
        cancel_btn->setObjectName(QStringLiteral("cancel_btn"));

        horizontalLayout_2->addWidget(cancel_btn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        confrim_btn = new QPushButton(AddRegionClass);
        confrim_btn->setObjectName(QStringLiteral("confrim_btn"));

        horizontalLayout_2->addWidget(confrim_btn);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);


        verticalLayout->addLayout(horizontalLayout_2);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(AddRegionClass);

        QMetaObject::connectSlotsByName(AddRegionClass);
    } // setupUi

    void retranslateUi(QDialog *AddRegionClass)
    {
        AddRegionClass->setWindowTitle(QApplication::translate("AddRegionClass", "\346\267\273\345\212\240\345\214\272\345\237\237", Q_NULLPTR));
        label_2->setText(QApplication::translate("AddRegionClass", "\345\214\272\345\237\237\345\220\215\347\247\260", Q_NULLPTR));
        cancel_btn->setText(QApplication::translate("AddRegionClass", "\345\217\226\346\266\210", Q_NULLPTR));
        confrim_btn->setText(QApplication::translate("AddRegionClass", "\347\241\256\345\256\232", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class AddRegionClass: public Ui_AddRegionClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDREGION_H
