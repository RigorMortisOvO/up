/********************************************************************************
** Form generated from reading UI file 'AddPrePoint.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDPREPOINT_H
#define UI_ADDPREPOINT_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>

QT_BEGIN_NAMESPACE

class Ui_AddPrePointClass
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_5;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QComboBox *comboBox;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QLineEdit *lineEdit_2;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QLineEdit *lineEdit_3;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_5;
    QLineEdit *lineEdit_4;
    QLabel *label;
    QHBoxLayout *horizontalLayout_6;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *confirm_btn;
    QSpacerItem *horizontalSpacer_6;

    void setupUi(QDialog *AddPrePointClass)
    {
        if (AddPrePointClass->objectName().isEmpty())
            AddPrePointClass->setObjectName(QStringLiteral("AddPrePointClass"));
        AddPrePointClass->resize(970, 349);
        gridLayout = new QGridLayout(AddPrePointClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        gridLayout->setContentsMargins(50, 50, 50, 50);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        label_2 = new QLabel(AddPrePointClass);
        label_2->setObjectName(QStringLiteral("label_2"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(label_2);

        comboBox = new QComboBox(AddPrePointClass);
        comboBox->setObjectName(QStringLiteral("comboBox"));
        comboBox->setMinimumSize(QSize(200, 40));

        horizontalLayout->addWidget(comboBox);


        horizontalLayout_5->addLayout(horizontalLayout);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        label_3 = new QLabel(AddPrePointClass);
        label_3->setObjectName(QStringLiteral("label_3"));

        horizontalLayout_2->addWidget(label_3);

        lineEdit_2 = new QLineEdit(AddPrePointClass);
        lineEdit_2->setObjectName(QStringLiteral("lineEdit_2"));
        lineEdit_2->setEnabled(true);
        lineEdit_2->setMinimumSize(QSize(0, 40));
        lineEdit_2->setReadOnly(true);

        horizontalLayout_2->addWidget(lineEdit_2);


        horizontalLayout_5->addLayout(horizontalLayout_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        label_4 = new QLabel(AddPrePointClass);
        label_4->setObjectName(QStringLiteral("label_4"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);

        horizontalLayout_3->addWidget(label_4);

        lineEdit_3 = new QLineEdit(AddPrePointClass);
        lineEdit_3->setObjectName(QStringLiteral("lineEdit_3"));
        lineEdit_3->setEnabled(true);
        lineEdit_3->setMinimumSize(QSize(0, 40));
        lineEdit_3->setReadOnly(true);

        horizontalLayout_3->addWidget(lineEdit_3);


        horizontalLayout_5->addLayout(horizontalLayout_3);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        label_5 = new QLabel(AddPrePointClass);
        label_5->setObjectName(QStringLiteral("label_5"));

        horizontalLayout_4->addWidget(label_5);

        lineEdit_4 = new QLineEdit(AddPrePointClass);
        lineEdit_4->setObjectName(QStringLiteral("lineEdit_4"));
        lineEdit_4->setEnabled(true);
        lineEdit_4->setMinimumSize(QSize(0, 40));
        lineEdit_4->setReadOnly(true);

        horizontalLayout_4->addWidget(lineEdit_4);


        horizontalLayout_5->addLayout(horizontalLayout_4);


        gridLayout->addLayout(horizontalLayout_5, 0, 0, 1, 1);

        label = new QLabel(AddPrePointClass);
        label->setObjectName(QStringLiteral("label"));
        label->setEnabled(false);

        gridLayout->addWidget(label, 1, 0, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_5);

        cancel_btn = new QPushButton(AddPrePointClass);
        cancel_btn->setObjectName(QStringLiteral("cancel_btn"));

        horizontalLayout_6->addWidget(cancel_btn);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_4);

        confirm_btn = new QPushButton(AddPrePointClass);
        confirm_btn->setObjectName(QStringLiteral("confirm_btn"));

        horizontalLayout_6->addWidget(confirm_btn);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_6);


        gridLayout->addLayout(horizontalLayout_6, 2, 0, 1, 1);

        gridLayout->setRowMinimumHeight(0, 2);
        gridLayout->setRowMinimumHeight(1, 1);
        gridLayout->setRowMinimumHeight(2, 2);

        retranslateUi(AddPrePointClass);

        QMetaObject::connectSlotsByName(AddPrePointClass);
    } // setupUi

    void retranslateUi(QDialog *AddPrePointClass)
    {
        AddPrePointClass->setWindowTitle(QApplication::translate("AddPrePointClass", "\346\267\273\345\212\240\347\273\255\350\210\252\347\202\271\344\275\215", Q_NULLPTR));
        label_2->setText(QApplication::translate("AddPrePointClass", "\347\202\271\344\275\215\345\220\215\347\247\260", Q_NULLPTR));
        label_3->setText(QApplication::translate("AddPrePointClass", "P", Q_NULLPTR));
        label_4->setText(QApplication::translate("AddPrePointClass", "T", Q_NULLPTR));
        label_5->setText(QApplication::translate("AddPrePointClass", "Z", Q_NULLPTR));
        label->setText(QApplication::translate("AddPrePointClass", "\345\217\257\350\276\223\345\205\245\347\202\271\344\275\215\345\220\215\347\247\260\357\274\214PTZ\344\275\215\347\275\256\347\224\261\344\272\221\345\217\260\350\207\252\345\212\250\350\216\267\345\217\226\357\274\214\346\227\240\346\263\225\344\277\256\346\224\271", Q_NULLPTR));
        cancel_btn->setText(QApplication::translate("AddPrePointClass", "\345\217\226\346\266\210", Q_NULLPTR));
        confirm_btn->setText(QApplication::translate("AddPrePointClass", "\347\241\256\345\256\232", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class AddPrePointClass: public Ui_AddPrePointClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDPREPOINT_H
