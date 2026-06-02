/********************************************************************************
** Form generated from reading UI file 'LensUI.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LENSUI_H
#define UI_LENSUI_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LensUIClass
{
public:
    QWidget *centralWidget;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QComboBox *comboBox;
    QPushButton *open_port_btn;
    QSpacerItem *horizontalSpacer;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QPushButton *focus_reduce_btn;
    QPushButton *zoom_add_btn;
    QPushButton *zoom_reduce_btn;
    QPushButton *focus_add_btn;
    QSpacerItem *horizontalSpacer_2;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_3;
    QSpinBox *spinBox;
    QPushButton *pushButton_6;
    QPushButton *pushButton_7;
    QPushButton *pushButton_8;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_4;
    QLabel *label_2;
    QLineEdit *locus_local_lineEdit;
    QPushButton *read_locus_btn;
    QPushButton *set_locus_btn;
    QLabel *label_3;
    QLineEdit *lineEdit_2;
    QPushButton *pushButton_11;
    QPushButton *pushButton_12;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_5;
    QPushButton *pushButton_14;
    QLineEdit *lens_value;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_3;
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_6;
    QLabel *label_5;
    QLineEdit *send_data_lineEdit;
    QLabel *label_6;
    QLineEdit *recv_data_lineEdit;
    QPushButton *foucus_stop_btn;
    QGroupBox *groupBox_7;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *LensUIClass)
    {
        if (LensUIClass->objectName().isEmpty())
            LensUIClass->setObjectName(QStringLiteral("LensUIClass"));
        LensUIClass->resize(1109, 1070);
        centralWidget = new QWidget(LensUIClass);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        QSizePolicy sizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(centralWidget->sizePolicy().hasHeightForWidth());
        centralWidget->setSizePolicy(sizePolicy);
        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName(QStringLiteral("groupBox"));
        groupBox->setGeometry(QRect(13, 13, 444, 82));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font.setPointSize(10);
        font.setBold(true);
        font.setWeight(75);
        groupBox->setFont(font);
        groupBox->setFlat(false);
        groupBox->setCheckable(false);
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        label = new QLabel(groupBox);
        label->setObjectName(QStringLiteral("label"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        comboBox = new QComboBox(groupBox);
        comboBox->setObjectName(QStringLiteral("comboBox"));
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(comboBox->sizePolicy().hasHeightForWidth());
        comboBox->setSizePolicy(sizePolicy2);
        comboBox->setMinimumSize(QSize(100, 0));
        comboBox->setMaximumSize(QSize(150, 16777215));

        gridLayout->addWidget(comboBox, 0, 1, 1, 1);

        open_port_btn = new QPushButton(groupBox);
        open_port_btn->setObjectName(QStringLiteral("open_port_btn"));
        sizePolicy2.setHeightForWidth(open_port_btn->sizePolicy().hasHeightForWidth());
        open_port_btn->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(open_port_btn, 0, 3, 1, 1);

        horizontalSpacer = new QSpacerItem(80, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 2, 1, 1);

        groupBox_2 = new QGroupBox(centralWidget);
        groupBox_2->setObjectName(QStringLiteral("groupBox_2"));
        groupBox_2->setGeometry(QRect(13, 176, 552, 82));
        groupBox_2->setFont(font);
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        focus_reduce_btn = new QPushButton(groupBox_2);
        focus_reduce_btn->setObjectName(QStringLiteral("focus_reduce_btn"));

        gridLayout_2->addWidget(focus_reduce_btn, 0, 1, 1, 1);

        zoom_add_btn = new QPushButton(groupBox_2);
        zoom_add_btn->setObjectName(QStringLiteral("zoom_add_btn"));

        gridLayout_2->addWidget(zoom_add_btn, 0, 3, 1, 1);

        zoom_reduce_btn = new QPushButton(groupBox_2);
        zoom_reduce_btn->setObjectName(QStringLiteral("zoom_reduce_btn"));

        gridLayout_2->addWidget(zoom_reduce_btn, 0, 4, 1, 1);

        focus_add_btn = new QPushButton(groupBox_2);
        focus_add_btn->setObjectName(QStringLiteral("focus_add_btn"));

        gridLayout_2->addWidget(focus_add_btn, 0, 0, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 0, 2, 1, 1);

        groupBox_3 = new QGroupBox(centralWidget);
        groupBox_3->setObjectName(QStringLiteral("groupBox_3"));
        groupBox_3->setGeometry(QRect(13, 339, 446, 82));
        groupBox_3->setFont(font);
        gridLayout_3 = new QGridLayout(groupBox_3);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QStringLiteral("gridLayout_3"));
        spinBox = new QSpinBox(groupBox_3);
        spinBox->setObjectName(QStringLiteral("spinBox"));

        gridLayout_3->addWidget(spinBox, 0, 0, 1, 1);

        pushButton_6 = new QPushButton(groupBox_3);
        pushButton_6->setObjectName(QStringLiteral("pushButton_6"));
        sizePolicy2.setHeightForWidth(pushButton_6->sizePolicy().hasHeightForWidth());
        pushButton_6->setSizePolicy(sizePolicy2);

        gridLayout_3->addWidget(pushButton_6, 0, 1, 1, 1);

        pushButton_7 = new QPushButton(groupBox_3);
        pushButton_7->setObjectName(QStringLiteral("pushButton_7"));
        sizePolicy2.setHeightForWidth(pushButton_7->sizePolicy().hasHeightForWidth());
        pushButton_7->setSizePolicy(sizePolicy2);

        gridLayout_3->addWidget(pushButton_7, 0, 2, 1, 1);

        pushButton_8 = new QPushButton(groupBox_3);
        pushButton_8->setObjectName(QStringLiteral("pushButton_8"));
        sizePolicy2.setHeightForWidth(pushButton_8->sizePolicy().hasHeightForWidth());
        pushButton_8->setSizePolicy(sizePolicy2);

        gridLayout_3->addWidget(pushButton_8, 0, 3, 1, 1);

        groupBox_4 = new QGroupBox(centralWidget);
        groupBox_4->setObjectName(QStringLiteral("groupBox_4"));
        groupBox_4->setGeometry(QRect(13, 502, 584, 125));
        groupBox_4->setFont(font);
        gridLayout_4 = new QGridLayout(groupBox_4);
        gridLayout_4->setSpacing(6);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QStringLiteral("gridLayout_4"));
        label_2 = new QLabel(groupBox_4);
        label_2->setObjectName(QStringLiteral("label_2"));

        gridLayout_4->addWidget(label_2, 0, 0, 1, 1);

        locus_local_lineEdit = new QLineEdit(groupBox_4);
        locus_local_lineEdit->setObjectName(QStringLiteral("locus_local_lineEdit"));
        locus_local_lineEdit->setMinimumSize(QSize(200, 0));
        locus_local_lineEdit->setMaximumSize(QSize(200, 16777215));

        gridLayout_4->addWidget(locus_local_lineEdit, 0, 1, 1, 1);

        read_locus_btn = new QPushButton(groupBox_4);
        read_locus_btn->setObjectName(QStringLiteral("read_locus_btn"));

        gridLayout_4->addWidget(read_locus_btn, 0, 2, 1, 1);

        set_locus_btn = new QPushButton(groupBox_4);
        set_locus_btn->setObjectName(QStringLiteral("set_locus_btn"));

        gridLayout_4->addWidget(set_locus_btn, 0, 3, 1, 1);

        label_3 = new QLabel(groupBox_4);
        label_3->setObjectName(QStringLiteral("label_3"));

        gridLayout_4->addWidget(label_3, 1, 0, 1, 1);

        lineEdit_2 = new QLineEdit(groupBox_4);
        lineEdit_2->setObjectName(QStringLiteral("lineEdit_2"));
        sizePolicy2.setHeightForWidth(lineEdit_2->sizePolicy().hasHeightForWidth());
        lineEdit_2->setSizePolicy(sizePolicy2);
        lineEdit_2->setMinimumSize(QSize(200, 0));
        lineEdit_2->setMaximumSize(QSize(200, 16777215));
        lineEdit_2->setSizeIncrement(QSize(200, 0));

        gridLayout_4->addWidget(lineEdit_2, 1, 1, 1, 1);

        pushButton_11 = new QPushButton(groupBox_4);
        pushButton_11->setObjectName(QStringLiteral("pushButton_11"));

        gridLayout_4->addWidget(pushButton_11, 1, 2, 1, 1);

        pushButton_12 = new QPushButton(groupBox_4);
        pushButton_12->setObjectName(QStringLiteral("pushButton_12"));

        gridLayout_4->addWidget(pushButton_12, 1, 3, 1, 1);

        groupBox_6 = new QGroupBox(centralWidget);
        groupBox_6->setObjectName(QStringLiteral("groupBox_6"));
        groupBox_6->setGeometry(QRect(13, 665, 552, 82));
        groupBox_6->setFont(font);
        gridLayout_5 = new QGridLayout(groupBox_6);
        gridLayout_5->setSpacing(6);
        gridLayout_5->setContentsMargins(11, 11, 11, 11);
        gridLayout_5->setObjectName(QStringLiteral("gridLayout_5"));
        pushButton_14 = new QPushButton(groupBox_6);
        pushButton_14->setObjectName(QStringLiteral("pushButton_14"));

        gridLayout_5->addWidget(pushButton_14, 0, 3, 1, 1);

        lens_value = new QLineEdit(groupBox_6);
        lens_value->setObjectName(QStringLiteral("lens_value"));
        sizePolicy2.setHeightForWidth(lens_value->sizePolicy().hasHeightForWidth());
        lens_value->setSizePolicy(sizePolicy2);
        lens_value->setMinimumSize(QSize(200, 0));
        lens_value->setMaximumSize(QSize(200, 16777215));

        gridLayout_5->addWidget(lens_value, 0, 1, 1, 1);

        label_4 = new QLabel(groupBox_6);
        label_4->setObjectName(QStringLiteral("label_4"));

        gridLayout_5->addWidget(label_4, 0, 0, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(80, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_3, 0, 2, 1, 1);

        groupBox_5 = new QGroupBox(centralWidget);
        groupBox_5->setObjectName(QStringLiteral("groupBox_5"));
        groupBox_5->setGeometry(QRect(13, 828, 336, 111));
        groupBox_5->setFont(font);
        gridLayout_6 = new QGridLayout(groupBox_5);
        gridLayout_6->setSpacing(6);
        gridLayout_6->setContentsMargins(11, 11, 11, 11);
        gridLayout_6->setObjectName(QStringLiteral("gridLayout_6"));
        label_5 = new QLabel(groupBox_5);
        label_5->setObjectName(QStringLiteral("label_5"));
        sizePolicy1.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy1);

        gridLayout_6->addWidget(label_5, 0, 0, 1, 2);

        send_data_lineEdit = new QLineEdit(groupBox_5);
        send_data_lineEdit->setObjectName(QStringLiteral("send_data_lineEdit"));

        gridLayout_6->addWidget(send_data_lineEdit, 0, 2, 1, 1);

        label_6 = new QLabel(groupBox_5);
        label_6->setObjectName(QStringLiteral("label_6"));
        sizePolicy1.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy1);

        gridLayout_6->addWidget(label_6, 1, 0, 1, 1);

        recv_data_lineEdit = new QLineEdit(groupBox_5);
        recv_data_lineEdit->setObjectName(QStringLiteral("recv_data_lineEdit"));

        gridLayout_6->addWidget(recv_data_lineEdit, 1, 2, 1, 1);

        foucus_stop_btn = new QPushButton(centralWidget);
        foucus_stop_btn->setObjectName(QStringLiteral("foucus_stop_btn"));
        foucus_stop_btn->setGeometry(QRect(550, 350, 112, 34));
        groupBox_7 = new QGroupBox(centralWidget);
        groupBox_7->setObjectName(QStringLiteral("groupBox_7"));
        groupBox_7->setGeometry(QRect(650, 240, 321, 80));
        LensUIClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(LensUIClass);
        menuBar->setObjectName(QStringLiteral("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1109, 30));
        LensUIClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(LensUIClass);
        mainToolBar->setObjectName(QStringLiteral("mainToolBar"));
        LensUIClass->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(LensUIClass);
        statusBar->setObjectName(QStringLiteral("statusBar"));
        LensUIClass->setStatusBar(statusBar);

        retranslateUi(LensUIClass);

        QMetaObject::connectSlotsByName(LensUIClass);
    } // setupUi

    void retranslateUi(QMainWindow *LensUIClass)
    {
        LensUIClass->setWindowTitle(QApplication::translate("LensUIClass", "\351\225\234\345\244\264\346\216\247\345\210\266", Q_NULLPTR));
        groupBox->setTitle(QApplication::translate("LensUIClass", "\344\270\262\345\217\243\350\256\276\347\275\256", Q_NULLPTR));
        label->setText(QApplication::translate("LensUIClass", "\344\270\262\345\217\243\345\217\267\357\274\232", Q_NULLPTR));
        open_port_btn->setText(QApplication::translate("LensUIClass", "\346\211\223\345\274\200\344\270\262\345\217\243", Q_NULLPTR));
        groupBox_2->setTitle(QApplication::translate("LensUIClass", "\345\237\272\346\234\254\346\216\247\345\210\266", Q_NULLPTR));
        focus_reduce_btn->setText(QApplication::translate("LensUIClass", "\345\217\230\347\204\246-", Q_NULLPTR));
        zoom_add_btn->setText(QApplication::translate("LensUIClass", "\350\201\232\347\204\246+", Q_NULLPTR));
        zoom_reduce_btn->setText(QApplication::translate("LensUIClass", "\350\201\232\347\204\246-", Q_NULLPTR));
        focus_add_btn->setText(QApplication::translate("LensUIClass", "\345\217\230\347\204\246+", Q_NULLPTR));
        groupBox_3->setTitle(QApplication::translate("LensUIClass", "\351\242\204\347\275\256\344\275\215", Q_NULLPTR));
        pushButton_6->setText(QApplication::translate("LensUIClass", "\350\256\276\347\275\256", Q_NULLPTR));
        pushButton_7->setText(QApplication::translate("LensUIClass", "\350\260\203\347\224\250", Q_NULLPTR));
        pushButton_8->setText(QApplication::translate("LensUIClass", "\345\210\240\351\231\244", Q_NULLPTR));
        groupBox_4->setTitle(QApplication::translate("LensUIClass", "\344\275\215\347\275\256\346\216\247\345\210\266", Q_NULLPTR));
        label_2->setText(QApplication::translate("LensUIClass", "\345\217\230\347\204\246\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        read_locus_btn->setText(QApplication::translate("LensUIClass", "\350\257\273\345\217\226", Q_NULLPTR));
        set_locus_btn->setText(QApplication::translate("LensUIClass", "\350\256\276\347\275\256", Q_NULLPTR));
        label_3->setText(QApplication::translate("LensUIClass", "\350\201\232\347\204\246\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        pushButton_11->setText(QApplication::translate("LensUIClass", "\350\257\273\345\217\226", Q_NULLPTR));
        pushButton_12->setText(QApplication::translate("LensUIClass", "\350\256\276\347\275\256", Q_NULLPTR));
        groupBox_6->setTitle(QApplication::translate("LensUIClass", "\347\204\246\350\267\235\350\256\276\347\275\256", Q_NULLPTR));
        pushButton_14->setText(QApplication::translate("LensUIClass", "\350\256\276\347\275\256", Q_NULLPTR));
        lens_value->setText(QString());
        label_4->setText(QApplication::translate("LensUIClass", "\347\204\246\350\267\235\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        groupBox_5->setTitle(QApplication::translate("LensUIClass", "\351\200\232\350\256\257\346\225\260\346\215\256", Q_NULLPTR));
        label_5->setText(QApplication::translate("LensUIClass", "\345\217\221\351\200\201\357\274\232", Q_NULLPTR));
        send_data_lineEdit->setText(QString());
        label_6->setText(QApplication::translate("LensUIClass", "\346\216\245\346\224\266\357\274\232", Q_NULLPTR));
        recv_data_lineEdit->setText(QString());
        foucus_stop_btn->setText(QApplication::translate("LensUIClass", "\345\201\234\346\255\242", Q_NULLPTR));
        groupBox_7->setTitle(QApplication::translate("LensUIClass", "GroupBox", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class LensUIClass: public Ui_LensUIClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LENSUI_H
