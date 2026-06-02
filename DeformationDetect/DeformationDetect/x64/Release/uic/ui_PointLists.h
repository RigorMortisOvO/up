/********************************************************************************
** Form generated from reading UI file 'PointLists.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_POINTLISTS_H
#define UI_POINTLISTS_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_PointListsClass
{
public:
    QGridLayout *gridLayout;
    QTableWidget *tableWidget;

    void setupUi(QDialog *PointListsClass)
    {
        if (PointListsClass->objectName().isEmpty())
            PointListsClass->setObjectName(QStringLiteral("PointListsClass"));
        PointListsClass->resize(871, 591);
        QSizePolicy sizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(PointListsClass->sizePolicy().hasHeightForWidth());
        PointListsClass->setSizePolicy(sizePolicy);
        PointListsClass->setStyleSheet(QStringLiteral("background-color: #F1F5F9;"));
        gridLayout = new QGridLayout(PointListsClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        tableWidget = new QTableWidget(PointListsClass);
        tableWidget->setObjectName(QStringLiteral("tableWidget"));
        QSizePolicy sizePolicy1(QSizePolicy::Ignored, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(tableWidget->sizePolicy().hasHeightForWidth());
        tableWidget->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(tableWidget, 0, 0, 1, 1);


        retranslateUi(PointListsClass);

        QMetaObject::connectSlotsByName(PointListsClass);
    } // setupUi

    void retranslateUi(QDialog *PointListsClass)
    {
        PointListsClass->setWindowTitle(QApplication::translate("PointListsClass", "\351\242\204\347\275\256\347\202\271\344\275\215\345\210\227\350\241\250", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class PointListsClass: public Ui_PointListsClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_POINTLISTS_H
