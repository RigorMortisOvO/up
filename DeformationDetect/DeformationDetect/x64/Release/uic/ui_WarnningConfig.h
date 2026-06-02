/********************************************************************************
** Form generated from reading UI file 'WarnningConfig.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WARNNINGCONFIG_H
#define UI_WARNNINGCONFIG_H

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

class Ui_WarnningConfigClass
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_7;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer;
    QLineEdit *lineEdit;
    QSpacerItem *verticalSpacer;
    QSpacerItem *horizontalSpacer_8;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_11;
    QLabel *label_5;
    QSpacerItem *horizontalSpacer_12;
    QLineEdit *src_name;
    QSpacerItem *horizontalSpacer_10;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer_13;
    QLabel *label_6;
    QSpacerItem *horizontalSpacer_15;
    QLineEdit *src_word;
    QSpacerItem *horizontalSpacer_14;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_2;
    QVBoxLayout *verticalLayout;
    QLineEdit *mail_user;
    QLabel *label_4;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_6;
    QSpacerItem *verticalSpacer_2;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *confirm_btn;
    QSpacerItem *horizontalSpacer_5;

    void setupUi(QDialog *WarnningConfigClass)
    {
        if (WarnningConfigClass->objectName().isEmpty())
            WarnningConfigClass->setObjectName(QStringLiteral("WarnningConfigClass"));
        WarnningConfigClass->resize(1021, 533);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(WarnningConfigClass->sizePolicy().hasHeightForWidth());
        WarnningConfigClass->setSizePolicy(sizePolicy);
        WarnningConfigClass->setStyleSheet(QStringLiteral("background-color: #F1F5F9;"));
        gridLayout = new QGridLayout(WarnningConfigClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(-1, 30, -1, 30);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_7);

        label_2 = new QLabel(WarnningConfigClass);
        label_2->setObjectName(QStringLiteral("label_2"));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font.setPointSize(12);
        font.setBold(false);
        font.setWeight(50);
        label_2->setFont(font);

        horizontalLayout->addWidget(label_2);

        horizontalSpacer = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lineEdit = new QLineEdit(WarnningConfigClass);
        lineEdit->setObjectName(QStringLiteral("lineEdit"));
        lineEdit->setMinimumSize(QSize(0, 60));

        horizontalLayout->addWidget(lineEdit);

        verticalSpacer = new QSpacerItem(20, 30, QSizePolicy::Minimum, QSizePolicy::Expanding);

        horizontalLayout->addItem(verticalSpacer);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_8);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_11);

        label_5 = new QLabel(WarnningConfigClass);
        label_5->setObjectName(QStringLiteral("label_5"));
        label_5->setFont(font);

        horizontalLayout_4->addWidget(label_5);

        horizontalSpacer_12 = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_12);

        src_name = new QLineEdit(WarnningConfigClass);
        src_name->setObjectName(QStringLiteral("src_name"));
        src_name->setMinimumSize(QSize(0, 60));

        horizontalLayout_4->addWidget(src_name);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_10);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_13);

        label_6 = new QLabel(WarnningConfigClass);
        label_6->setObjectName(QStringLiteral("label_6"));
        label_6->setFont(font);

        horizontalLayout_5->addWidget(label_6);

        horizontalSpacer_15 = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_15);

        src_word = new QLineEdit(WarnningConfigClass);
        src_word->setObjectName(QStringLiteral("src_word"));
        src_word->setMinimumSize(QSize(0, 60));

        horizontalLayout_5->addWidget(src_word);

        horizontalSpacer_14 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_14);


        verticalLayout_2->addLayout(horizontalLayout_5);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);

        label_3 = new QLabel(WarnningConfigClass);
        label_3->setObjectName(QStringLiteral("label_3"));
        label_3->setFont(font);

        horizontalLayout_2->addWidget(label_3);

        horizontalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setSizeConstraint(QLayout::SetFixedSize);
        mail_user = new QLineEdit(WarnningConfigClass);
        mail_user->setObjectName(QStringLiteral("mail_user"));
        mail_user->setMinimumSize(QSize(0, 60));

        verticalLayout->addWidget(mail_user);

        label_4 = new QLabel(WarnningConfigClass);
        label_4->setObjectName(QStringLiteral("label_4"));
        label_4->setEnabled(false);
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(label_4);

        verticalLayout->setStretch(0, 1);

        horizontalLayout_2->addLayout(verticalLayout);

        verticalSpacer_3 = new QSpacerItem(20, 30, QSizePolicy::Minimum, QSizePolicy::Expanding);

        horizontalLayout_2->addItem(verticalSpacer_3);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_9);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_6);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        horizontalLayout_3->addItem(verticalSpacer_2);

        cancel_btn = new QPushButton(WarnningConfigClass);
        cancel_btn->setObjectName(QStringLiteral("cancel_btn"));

        horizontalLayout_3->addWidget(cancel_btn);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        confirm_btn = new QPushButton(WarnningConfigClass);
        confirm_btn->setObjectName(QStringLiteral("confirm_btn"));

        horizontalLayout_3->addWidget(confirm_btn);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_5);


        verticalLayout_2->addLayout(horizontalLayout_3);

        verticalLayout_2->setStretch(0, 1);
        verticalLayout_2->setStretch(1, 1);
        verticalLayout_2->setStretch(2, 1);
        verticalLayout_2->setStretch(3, 1);
        verticalLayout_2->setStretch(4, 1);

        gridLayout->addLayout(verticalLayout_2, 0, 0, 1, 1);


        retranslateUi(WarnningConfigClass);

        QMetaObject::connectSlotsByName(WarnningConfigClass);
    } // setupUi

    void retranslateUi(QDialog *WarnningConfigClass)
    {
        WarnningConfigClass->setWindowTitle(QApplication::translate("WarnningConfigClass", "\346\212\245\350\255\246\350\256\276\347\275\256", Q_NULLPTR));
        label_2->setText(QApplication::translate("WarnningConfigClass", "\345\214\272\345\237\237\344\275\215\347\275\256\345\201\217\347\246\273\345\200\274\350\256\276\347\275\256:", Q_NULLPTR));
        label_5->setText(QApplication::translate("WarnningConfigClass", "   \345\217\221\351\200\201\344\272\272\351\202\256\347\256\261\350\264\246\345\217\267:", Q_NULLPTR));
        label_6->setText(QApplication::translate("WarnningConfigClass", "   \345\217\221\351\200\201\344\272\272\351\202\256\347\256\261\345\257\206\347\240\201:", Q_NULLPTR));
        label_3->setText(QApplication::translate("WarnningConfigClass", "        \350\201\224\347\263\273\344\272\272\351\202\256\347\256\261:", Q_NULLPTR));
        label_4->setText(QApplication::translate("WarnningConfigClass", "\345\210\206\345\217\267\345\210\206\345\211\262\357\274\214\346\224\257\346\214\201\345\217\221\351\200\201\345\244\232\344\272\272", Q_NULLPTR));
        cancel_btn->setText(QApplication::translate("WarnningConfigClass", "\345\217\226\346\266\210", Q_NULLPTR));
        confirm_btn->setText(QApplication::translate("WarnningConfigClass", "\347\241\256\345\256\232", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class WarnningConfigClass: public Ui_WarnningConfigClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WARNNINGCONFIG_H
