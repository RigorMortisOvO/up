/********************************************************************************
** Form generated from reading UI file 'CalibrationUI.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CALIBRATIONUI_H
#define UI_CALIBRATIONUI_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CalibrationUIClass
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout_3;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout;
    QFrame *frame;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QLineEdit *lineEdit;
    QPushButton *read_focus_btn;
    QHBoxLayout *horizontalLayout_8;
    QPushButton *finish_calib_btn;
    QPushButton *delete_points_btn;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *start_calib_btn;
    QPushButton *next_point_btn;
    QPushButton *calib_param_btn;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_22;
    QComboBox *comboBox;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *label_3;
    QLineEdit *lineEdit_2;
    QSpacerItem *horizontalSpacer_6;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_4;
    QLineEdit *lineEdit_3;
    QSpacerItem *horizontalSpacer_7;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_5;
    QLineEdit *lineEdit_4;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_10;
    QHBoxLayout *horizontalLayout_10;
    QSpacerItem *horizontalSpacer_3;
    QLabel *label_11;
    QLineEdit *lineEdit_8;
    QSpacerItem *horizontalSpacer_8;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_12;
    QLineEdit *lineEdit_9;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_13;
    QLineEdit *lineEdit_10;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_14;
    QHBoxLayout *horizontalLayout_14;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_15;
    QLineEdit *lineEdit_11;
    QSpacerItem *horizontalSpacer_10;
    QHBoxLayout *horizontalLayout_15;
    QLabel *label_16;
    QLineEdit *lineEdit_12;
    QSpacerItem *horizontalSpacer_11;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_17;
    QLineEdit *lineEdit_13;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_18;
    QHBoxLayout *horizontalLayout_18;
    QSpacerItem *horizontalSpacer_5;
    QLabel *label_19;
    QLineEdit *lineEdit_14;
    QSpacerItem *horizontalSpacer_12;
    QHBoxLayout *horizontalLayout_19;
    QLabel *label_20;
    QLineEdit *lineEdit_15;
    QSpacerItem *horizontalSpacer_13;
    QHBoxLayout *horizontalLayout_20;
    QLabel *label_21;
    QLineEdit *lineEdit_16;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *CalibrationUIClass)
    {
        if (CalibrationUIClass->objectName().isEmpty())
            CalibrationUIClass->setObjectName(QStringLiteral("CalibrationUIClass"));
        CalibrationUIClass->resize(1840, 959);
        centralWidget = new QWidget(CalibrationUIClass);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        gridLayout_3 = new QGridLayout(centralWidget);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QStringLiteral("gridLayout_3"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setSpacing(6);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));

        gridLayout_2->addLayout(verticalLayout, 0, 0, 2, 1);

        frame = new QFrame(centralWidget);
        frame->setObjectName(QStringLiteral("frame"));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Raised);
        gridLayout = new QGridLayout(frame);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        label = new QLabel(frame);
        label->setObjectName(QStringLiteral("label"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);

        horizontalLayout_6->addWidget(label);

        lineEdit = new QLineEdit(frame);
        lineEdit->setObjectName(QStringLiteral("lineEdit"));

        horizontalLayout_6->addWidget(lineEdit);

        read_focus_btn = new QPushButton(frame);
        read_focus_btn->setObjectName(QStringLiteral("read_focus_btn"));

        horizontalLayout_6->addWidget(read_focus_btn);


        gridLayout->addLayout(horizontalLayout_6, 0, 1, 1, 1);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QStringLiteral("horizontalLayout_8"));
        finish_calib_btn = new QPushButton(frame);
        finish_calib_btn->setObjectName(QStringLiteral("finish_calib_btn"));

        horizontalLayout_8->addWidget(finish_calib_btn);

        delete_points_btn = new QPushButton(frame);
        delete_points_btn->setObjectName(QStringLiteral("delete_points_btn"));

        horizontalLayout_8->addWidget(delete_points_btn);


        gridLayout->addLayout(horizontalLayout_8, 2, 0, 1, 2);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QStringLiteral("horizontalLayout_7"));
        start_calib_btn = new QPushButton(frame);
        start_calib_btn->setObjectName(QStringLiteral("start_calib_btn"));

        horizontalLayout_7->addWidget(start_calib_btn);

        next_point_btn = new QPushButton(frame);
        next_point_btn->setObjectName(QStringLiteral("next_point_btn"));

        horizontalLayout_7->addWidget(next_point_btn);

        calib_param_btn = new QPushButton(frame);
        calib_param_btn->setObjectName(QStringLiteral("calib_param_btn"));

        horizontalLayout_7->addWidget(calib_param_btn);


        gridLayout->addLayout(horizontalLayout_7, 1, 0, 1, 2);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        label_22 = new QLabel(frame);
        label_22->setObjectName(QStringLiteral("label_22"));
        sizePolicy.setHeightForWidth(label_22->sizePolicy().hasHeightForWidth());
        label_22->setSizePolicy(sizePolicy);

        horizontalLayout_5->addWidget(label_22);

        comboBox = new QComboBox(frame);
        comboBox->setObjectName(QStringLiteral("comboBox"));

        horizontalLayout_5->addWidget(comboBox);


        gridLayout->addLayout(horizontalLayout_5, 0, 0, 1, 1);

        gridLayout->setRowStretch(0, 1);
        gridLayout->setRowStretch(1, 1);
        gridLayout->setRowStretch(2, 1);
        gridLayout->setColumnStretch(0, 1);
        gridLayout->setColumnStretch(1, 1);

        gridLayout_2->addWidget(frame, 0, 1, 1, 1);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        label_2 = new QLabel(centralWidget);
        label_2->setObjectName(QStringLiteral("label_2"));

        horizontalLayout_4->addWidget(label_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label_3 = new QLabel(centralWidget);
        label_3->setObjectName(QStringLiteral("label_3"));
        sizePolicy.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(label_3);

        lineEdit_2 = new QLineEdit(centralWidget);
        lineEdit_2->setObjectName(QStringLiteral("lineEdit_2"));

        horizontalLayout->addWidget(lineEdit_2);


        horizontalLayout_4->addLayout(horizontalLayout);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_6);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        label_4 = new QLabel(centralWidget);
        label_4->setObjectName(QStringLiteral("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);

        horizontalLayout_2->addWidget(label_4);

        lineEdit_3 = new QLineEdit(centralWidget);
        lineEdit_3->setObjectName(QStringLiteral("lineEdit_3"));

        horizontalLayout_2->addWidget(lineEdit_3);


        horizontalLayout_4->addLayout(horizontalLayout_2);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_7);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        label_5 = new QLabel(centralWidget);
        label_5->setObjectName(QStringLiteral("label_5"));
        sizePolicy.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy);

        horizontalLayout_3->addWidget(label_5);

        lineEdit_4 = new QLineEdit(centralWidget);
        lineEdit_4->setObjectName(QStringLiteral("lineEdit_4"));

        horizontalLayout_3->addWidget(lineEdit_4);


        horizontalLayout_4->addLayout(horizontalLayout_3);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QStringLiteral("horizontalLayout_9"));
        label_10 = new QLabel(centralWidget);
        label_10->setObjectName(QStringLiteral("label_10"));

        horizontalLayout_9->addWidget(label_10);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setSpacing(6);
        horizontalLayout_10->setObjectName(QStringLiteral("horizontalLayout_10"));
        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_3);

        label_11 = new QLabel(centralWidget);
        label_11->setObjectName(QStringLiteral("label_11"));
        sizePolicy.setHeightForWidth(label_11->sizePolicy().hasHeightForWidth());
        label_11->setSizePolicy(sizePolicy);

        horizontalLayout_10->addWidget(label_11);

        lineEdit_8 = new QLineEdit(centralWidget);
        lineEdit_8->setObjectName(QStringLiteral("lineEdit_8"));

        horizontalLayout_10->addWidget(lineEdit_8);


        horizontalLayout_9->addLayout(horizontalLayout_10);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_8);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setSpacing(6);
        horizontalLayout_11->setObjectName(QStringLiteral("horizontalLayout_11"));
        label_12 = new QLabel(centralWidget);
        label_12->setObjectName(QStringLiteral("label_12"));
        sizePolicy.setHeightForWidth(label_12->sizePolicy().hasHeightForWidth());
        label_12->setSizePolicy(sizePolicy);

        horizontalLayout_11->addWidget(label_12);

        lineEdit_9 = new QLineEdit(centralWidget);
        lineEdit_9->setObjectName(QStringLiteral("lineEdit_9"));

        horizontalLayout_11->addWidget(lineEdit_9);


        horizontalLayout_9->addLayout(horizontalLayout_11);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_9);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setSpacing(6);
        horizontalLayout_12->setObjectName(QStringLiteral("horizontalLayout_12"));
        label_13 = new QLabel(centralWidget);
        label_13->setObjectName(QStringLiteral("label_13"));
        sizePolicy.setHeightForWidth(label_13->sizePolicy().hasHeightForWidth());
        label_13->setSizePolicy(sizePolicy);

        horizontalLayout_12->addWidget(label_13);

        lineEdit_10 = new QLineEdit(centralWidget);
        lineEdit_10->setObjectName(QStringLiteral("lineEdit_10"));

        horizontalLayout_12->addWidget(lineEdit_10);


        horizontalLayout_9->addLayout(horizontalLayout_12);


        verticalLayout_2->addLayout(horizontalLayout_9);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setSpacing(6);
        horizontalLayout_13->setObjectName(QStringLiteral("horizontalLayout_13"));
        label_14 = new QLabel(centralWidget);
        label_14->setObjectName(QStringLiteral("label_14"));

        horizontalLayout_13->addWidget(label_14);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setSpacing(6);
        horizontalLayout_14->setObjectName(QStringLiteral("horizontalLayout_14"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_4);

        label_15 = new QLabel(centralWidget);
        label_15->setObjectName(QStringLiteral("label_15"));
        sizePolicy.setHeightForWidth(label_15->sizePolicy().hasHeightForWidth());
        label_15->setSizePolicy(sizePolicy);

        horizontalLayout_14->addWidget(label_15);

        lineEdit_11 = new QLineEdit(centralWidget);
        lineEdit_11->setObjectName(QStringLiteral("lineEdit_11"));

        horizontalLayout_14->addWidget(lineEdit_11);


        horizontalLayout_13->addLayout(horizontalLayout_14);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacer_10);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setSpacing(6);
        horizontalLayout_15->setObjectName(QStringLiteral("horizontalLayout_15"));
        label_16 = new QLabel(centralWidget);
        label_16->setObjectName(QStringLiteral("label_16"));
        sizePolicy.setHeightForWidth(label_16->sizePolicy().hasHeightForWidth());
        label_16->setSizePolicy(sizePolicy);

        horizontalLayout_15->addWidget(label_16);

        lineEdit_12 = new QLineEdit(centralWidget);
        lineEdit_12->setObjectName(QStringLiteral("lineEdit_12"));

        horizontalLayout_15->addWidget(lineEdit_12);


        horizontalLayout_13->addLayout(horizontalLayout_15);

        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacer_11);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setSpacing(6);
        horizontalLayout_16->setObjectName(QStringLiteral("horizontalLayout_16"));
        label_17 = new QLabel(centralWidget);
        label_17->setObjectName(QStringLiteral("label_17"));
        sizePolicy.setHeightForWidth(label_17->sizePolicy().hasHeightForWidth());
        label_17->setSizePolicy(sizePolicy);

        horizontalLayout_16->addWidget(label_17);

        lineEdit_13 = new QLineEdit(centralWidget);
        lineEdit_13->setObjectName(QStringLiteral("lineEdit_13"));

        horizontalLayout_16->addWidget(lineEdit_13);


        horizontalLayout_13->addLayout(horizontalLayout_16);


        verticalLayout_2->addLayout(horizontalLayout_13);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setSpacing(6);
        horizontalLayout_17->setObjectName(QStringLiteral("horizontalLayout_17"));
        label_18 = new QLabel(centralWidget);
        label_18->setObjectName(QStringLiteral("label_18"));

        horizontalLayout_17->addWidget(label_18);

        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setSpacing(6);
        horizontalLayout_18->setObjectName(QStringLiteral("horizontalLayout_18"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_18->addItem(horizontalSpacer_5);

        label_19 = new QLabel(centralWidget);
        label_19->setObjectName(QStringLiteral("label_19"));
        sizePolicy.setHeightForWidth(label_19->sizePolicy().hasHeightForWidth());
        label_19->setSizePolicy(sizePolicy);

        horizontalLayout_18->addWidget(label_19);

        lineEdit_14 = new QLineEdit(centralWidget);
        lineEdit_14->setObjectName(QStringLiteral("lineEdit_14"));

        horizontalLayout_18->addWidget(lineEdit_14);


        horizontalLayout_17->addLayout(horizontalLayout_18);

        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_17->addItem(horizontalSpacer_12);

        horizontalLayout_19 = new QHBoxLayout();
        horizontalLayout_19->setSpacing(6);
        horizontalLayout_19->setObjectName(QStringLiteral("horizontalLayout_19"));
        label_20 = new QLabel(centralWidget);
        label_20->setObjectName(QStringLiteral("label_20"));
        sizePolicy.setHeightForWidth(label_20->sizePolicy().hasHeightForWidth());
        label_20->setSizePolicy(sizePolicy);

        horizontalLayout_19->addWidget(label_20);

        lineEdit_15 = new QLineEdit(centralWidget);
        lineEdit_15->setObjectName(QStringLiteral("lineEdit_15"));

        horizontalLayout_19->addWidget(lineEdit_15);


        horizontalLayout_17->addLayout(horizontalLayout_19);

        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_17->addItem(horizontalSpacer_13);

        horizontalLayout_20 = new QHBoxLayout();
        horizontalLayout_20->setSpacing(6);
        horizontalLayout_20->setObjectName(QStringLiteral("horizontalLayout_20"));
        label_21 = new QLabel(centralWidget);
        label_21->setObjectName(QStringLiteral("label_21"));
        sizePolicy.setHeightForWidth(label_21->sizePolicy().hasHeightForWidth());
        label_21->setSizePolicy(sizePolicy);

        horizontalLayout_20->addWidget(label_21);

        lineEdit_16 = new QLineEdit(centralWidget);
        lineEdit_16->setObjectName(QStringLiteral("lineEdit_16"));

        horizontalLayout_20->addWidget(lineEdit_16);


        horizontalLayout_17->addLayout(horizontalLayout_20);


        verticalLayout_2->addLayout(horizontalLayout_17);


        gridLayout_2->addLayout(verticalLayout_2, 1, 1, 1, 1);

        gridLayout_2->setRowStretch(0, 1);
        gridLayout_2->setRowStretch(1, 1);
        gridLayout_2->setColumnStretch(0, 3);
        gridLayout_2->setColumnStretch(1, 2);

        gridLayout_3->addLayout(gridLayout_2, 0, 0, 1, 1);

        CalibrationUIClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(CalibrationUIClass);
        menuBar->setObjectName(QStringLiteral("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1840, 30));
        CalibrationUIClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(CalibrationUIClass);
        mainToolBar->setObjectName(QStringLiteral("mainToolBar"));
        CalibrationUIClass->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(CalibrationUIClass);
        statusBar->setObjectName(QStringLiteral("statusBar"));
        CalibrationUIClass->setStatusBar(statusBar);

        retranslateUi(CalibrationUIClass);

        QMetaObject::connectSlotsByName(CalibrationUIClass);
    } // setupUi

    void retranslateUi(QMainWindow *CalibrationUIClass)
    {
        CalibrationUIClass->setWindowTitle(QApplication::translate("CalibrationUIClass", "CalibrationUI", Q_NULLPTR));
        label->setText(QApplication::translate("CalibrationUIClass", "\347\233\270\346\234\272\347\204\246\350\267\235\357\274\232", Q_NULLPTR));
        read_focus_btn->setText(QApplication::translate("CalibrationUIClass", "\350\257\273\345\217\226\347\204\246\350\267\235", Q_NULLPTR));
        finish_calib_btn->setText(QApplication::translate("CalibrationUIClass", "\347\273\223\346\235\237\346\240\207\345\256\232", Q_NULLPTR));
        delete_points_btn->setText(QApplication::translate("CalibrationUIClass", "\345\210\240\351\231\244\347\202\271", Q_NULLPTR));
        start_calib_btn->setText(QApplication::translate("CalibrationUIClass", "\345\274\200\345\247\213\346\240\207\345\256\232", Q_NULLPTR));
        next_point_btn->setText(QApplication::translate("CalibrationUIClass", "\346\267\273\345\212\240\347\254\254\344\270\200\344\270\252\347\202\271", Q_NULLPTR));
        calib_param_btn->setText(QApplication::translate("CalibrationUIClass", "\346\240\207\345\256\232\345\217\202\346\225\260", Q_NULLPTR));
        label_22->setText(QApplication::translate("CalibrationUIClass", "\345\214\272\345\237\237\345\220\215\347\247\260\357\274\232", Q_NULLPTR));
        label_2->setText(QApplication::translate("CalibrationUIClass", "\346\240\207\345\256\232\347\202\2711\357\274\232", Q_NULLPTR));
        label_3->setText(QApplication::translate("CalibrationUIClass", "X", Q_NULLPTR));
        label_4->setText(QApplication::translate("CalibrationUIClass", "Y", Q_NULLPTR));
        label_5->setText(QApplication::translate("CalibrationUIClass", "Z", Q_NULLPTR));
        label_10->setText(QApplication::translate("CalibrationUIClass", "\346\240\207\345\256\232\347\202\2712\357\274\232", Q_NULLPTR));
        label_11->setText(QApplication::translate("CalibrationUIClass", "X", Q_NULLPTR));
        label_12->setText(QApplication::translate("CalibrationUIClass", "Y", Q_NULLPTR));
        label_13->setText(QApplication::translate("CalibrationUIClass", "Z", Q_NULLPTR));
        label_14->setText(QApplication::translate("CalibrationUIClass", "\346\240\207\345\256\232\347\202\2713\357\274\232", Q_NULLPTR));
        label_15->setText(QApplication::translate("CalibrationUIClass", "X", Q_NULLPTR));
        label_16->setText(QApplication::translate("CalibrationUIClass", "Y", Q_NULLPTR));
        label_17->setText(QApplication::translate("CalibrationUIClass", "Z", Q_NULLPTR));
        label_18->setText(QApplication::translate("CalibrationUIClass", "\346\240\207\345\256\232\347\202\2714\357\274\232", Q_NULLPTR));
        label_19->setText(QApplication::translate("CalibrationUIClass", "X", Q_NULLPTR));
        label_20->setText(QApplication::translate("CalibrationUIClass", "Y", Q_NULLPTR));
        label_21->setText(QApplication::translate("CalibrationUIClass", "Z", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class CalibrationUIClass: public Ui_CalibrationUIClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CALIBRATIONUI_H
