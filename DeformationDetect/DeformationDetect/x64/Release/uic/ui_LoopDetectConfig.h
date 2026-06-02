/********************************************************************************
** Form generated from reading UI file 'LoopDetectConfig.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOOPDETECTCONFIG_H
#define UI_LOOPDETECTCONFIG_H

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

QT_BEGIN_NAMESPACE

class Ui_LoopDetectConfigClass
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_6;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_8;
    QPushButton *loop_detect_btn;
    QSpacerItem *horizontalSpacer_7;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_2;
    QLineEdit *lineEdit;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer;
    QPushButton *confirm_btn;
    QSpacerItem *horizontalSpacer_5;

    void setupUi(QDialog *LoopDetectConfigClass)
    {
        if (LoopDetectConfigClass->objectName().isEmpty())
            LoopDetectConfigClass->setObjectName(QStringLiteral("LoopDetectConfigClass"));
        LoopDetectConfigClass->resize(640, 312);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(LoopDetectConfigClass->sizePolicy().hasHeightForWidth());
        LoopDetectConfigClass->setSizePolicy(sizePolicy);
        LoopDetectConfigClass->setStyleSheet(QStringLiteral("background-color: #F1F5F9;"));
        gridLayout = new QGridLayout(LoopDetectConfigClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        gridLayout->setContentsMargins(-1, 30, -1, 30);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_6);

        label_4 = new QLabel(LoopDetectConfigClass);
        label_4->setObjectName(QStringLiteral("label_4"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);
        QFont font;
        font.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font.setPointSize(11);
        label_4->setFont(font);

        horizontalLayout_3->addWidget(label_4);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_8);

        loop_detect_btn = new QPushButton(LoopDetectConfigClass);
        loop_detect_btn->setObjectName(QStringLiteral("loop_detect_btn"));
        sizePolicy.setHeightForWidth(loop_detect_btn->sizePolicy().hasHeightForWidth());
        loop_detect_btn->setSizePolicy(sizePolicy);
        loop_detect_btn->setMinimumSize(QSize(100, 60));

        horizontalLayout_3->addWidget(loop_detect_btn);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_7);


        gridLayout->addLayout(horizontalLayout_3, 0, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        label_2 = new QLabel(LoopDetectConfigClass);
        label_2->setObjectName(QStringLiteral("label_2"));
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setFont(font);

        horizontalLayout->addWidget(label_2);

        lineEdit = new QLineEdit(LoopDetectConfigClass);
        lineEdit->setObjectName(QStringLiteral("lineEdit"));
        sizePolicy1.setHeightForWidth(lineEdit->sizePolicy().hasHeightForWidth());
        lineEdit->setSizePolicy(sizePolicy1);
        lineEdit->setMinimumSize(QSize(0, 40));
        lineEdit->setFrame(true);
        lineEdit->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(lineEdit);

        label_3 = new QLabel(LoopDetectConfigClass);
        label_3->setObjectName(QStringLiteral("label_3"));
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);
        label_3->setFont(font);

        horizontalLayout->addWidget(label_3);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);


        gridLayout->addLayout(horizontalLayout, 1, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);

        cancel_btn = new QPushButton(LoopDetectConfigClass);
        cancel_btn->setObjectName(QStringLiteral("cancel_btn"));

        horizontalLayout_2->addWidget(cancel_btn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        confirm_btn = new QPushButton(LoopDetectConfigClass);
        confirm_btn->setObjectName(QStringLiteral("confirm_btn"));

        horizontalLayout_2->addWidget(confirm_btn);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_5);


        gridLayout->addLayout(horizontalLayout_2, 2, 0, 1, 1);


        retranslateUi(LoopDetectConfigClass);

        QMetaObject::connectSlotsByName(LoopDetectConfigClass);
    } // setupUi

    void retranslateUi(QDialog *LoopDetectConfigClass)
    {
        LoopDetectConfigClass->setWindowTitle(QApplication::translate("LoopDetectConfigClass", "\350\275\256\345\267\241\346\227\266\351\227\264", Q_NULLPTR));
        label_4->setText(QApplication::translate("LoopDetectConfigClass", "\345\274\200\345\220\257\350\207\252\345\212\250\345\267\241\350\210\252\357\274\232", Q_NULLPTR));
        loop_detect_btn->setText(QString());
        label_2->setText(QApplication::translate("LoopDetectConfigClass", "\351\242\204\347\275\256\347\202\271\344\275\215\345\267\241\350\210\252\357\274\232", Q_NULLPTR));
        label_3->setText(QApplication::translate("LoopDetectConfigClass", "\347\247\222", Q_NULLPTR));
        cancel_btn->setText(QApplication::translate("LoopDetectConfigClass", "\345\217\226\346\266\210", Q_NULLPTR));
        confirm_btn->setText(QApplication::translate("LoopDetectConfigClass", "\347\241\256\345\256\232", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class LoopDetectConfigClass: public Ui_LoopDetectConfigClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOOPDETECTCONFIG_H
