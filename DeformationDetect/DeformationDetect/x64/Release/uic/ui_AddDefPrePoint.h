/********************************************************************************
** Form generated from reading UI file 'AddDefPrePoint.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDDEFPREPOINT_H
#define UI_ADDDEFPREPOINT_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AddDefPrePointClass
{
public:
    QGridLayout *gridLayout_3;
    QHBoxLayout *horizontalLayout_7;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLineEdit *lineEdit;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_7;
    QComboBox *comboBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QLineEdit *lineEdit_2;
    QSpacerItem *horizontalSpacer_3;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_8;
    QComboBox *comboBox_4;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QLineEdit *lineEdit_3;
    QSpacerItem *horizontalSpacer_8;
    QPushButton *start_test_btn;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_10;
    QSpacerItem *horizontalSpacer_11;
    QPushButton *open_ytport_btn;
    QComboBox *comboBox_2;
    QLabel *label_14;
    QLabel *label_5;
    QSpacerItem *horizontalSpacer_2;
    QGroupBox *groupBox_3;
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_9;
    QSpinBox *spinBox_2;
    QPushButton *yt_preset_btn;
    QPushButton *yt_invoke_btn;
    QPushButton *yt_delete_btn;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_8;
    QLabel *label_12;
    QLineEdit *locus_local_lineEdit_2;
    QPushButton *read_ytpitch_btn;
    QPushButton *set_ytpitch_btn;
    QLabel *label_13;
    QLineEdit *lineEdit_6;
    QPushButton *read_ytlevel_btn;
    QPushButton *set_ytlevel_btn;
    QGroupBox *groupBox_9;
    QGridLayout *gridLayout_12;
    QLabel *label_16;
    QLineEdit *send_data_lineEdit_2;
    QLabel *label_17;
    QLineEdit *recv_data_lineEdit_2;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox_14;
    QGridLayout *gridLayout_17;
    QLabel *label_20;
    QComboBox *comboBox_3;
    QPushButton *open_focus_port_btn;
    QSpacerItem *horizontalSpacer_14;
    QLabel *label_6;
    QSpacerItem *horizontalSpacer_7;
    QGroupBox *groupBox_10;
    QGroupBox *groupBox_12;
    QGridLayout *gridLayout_16;
    QSpinBox *spinBox_3;
    QPushButton *focus_preset_btn;
    QPushButton *focus_invok_btn;
    QPushButton *focus_delete_btn;
    QGroupBox *groupBox_11;
    QGridLayout *gridLayout_15;
    QLabel *label_18;
    QLineEdit *locus_local_lineEdit_3;
    QPushButton *read_focus_btn;
    QPushButton *set_focus_btn;
    QLabel *label_19;
    QLineEdit *lineEdit_7;
    QPushButton *read_zoom_btn;
    QPushButton *set_zoom_btn;
    QGroupBox *groupBox_16;
    QGridLayout *gridLayout_19;
    QLabel *label_22;
    QLineEdit *send_data_lineEdit_3;
    QLabel *label_23;
    QLineEdit *recv_data_lineEdit_3;
    QHBoxLayout *horizontalLayout_6;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *confirm_btn;
    QSpacerItem *horizontalSpacer_6;

    void setupUi(QDialog *AddDefPrePointClass)
    {
        if (AddDefPrePointClass->objectName().isEmpty())
            AddDefPrePointClass->setObjectName(QStringLiteral("AddDefPrePointClass"));
        AddDefPrePointClass->resize(1229, 774);
        AddDefPrePointClass->setLayoutDirection(Qt::LeftToRight);
        AddDefPrePointClass->setStyleSheet(QLatin1String("border-color: rgb(193, 193, 193);\n"
"\n"
"background-color: #F1F5F9;"));
        gridLayout_3 = new QGridLayout(AddDefPrePointClass);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QStringLiteral("gridLayout_3"));
        gridLayout_3->setContentsMargins(-1, 30, -1, 30);
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QStringLiteral("horizontalLayout_7"));
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName(QStringLiteral("verticalLayout_3"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        label_2 = new QLabel(AddDefPrePointClass);
        label_2->setObjectName(QStringLiteral("label_2"));

        horizontalLayout->addWidget(label_2);

        lineEdit = new QLineEdit(AddDefPrePointClass);
        lineEdit->setObjectName(QStringLiteral("lineEdit"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lineEdit->sizePolicy().hasHeightForWidth());
        lineEdit->setSizePolicy(sizePolicy);
        lineEdit->setMinimumSize(QSize(200, 40));
        lineEdit->setFrame(true);

        horizontalLayout->addWidget(lineEdit);


        verticalLayout_3->addLayout(horizontalLayout);

        label = new QLabel(AddDefPrePointClass);
        label->setObjectName(QStringLiteral("label"));
        label->setEnabled(false);

        verticalLayout_3->addWidget(label);


        horizontalLayout_7->addLayout(verticalLayout_3);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        label_7 = new QLabel(AddDefPrePointClass);
        label_7->setObjectName(QStringLiteral("label_7"));

        horizontalLayout_4->addWidget(label_7);

        comboBox = new QComboBox(AddDefPrePointClass);
        comboBox->setObjectName(QStringLiteral("comboBox"));
        comboBox->setMinimumSize(QSize(0, 40));

        horizontalLayout_4->addWidget(comboBox);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        label_3 = new QLabel(AddDefPrePointClass);
        label_3->setObjectName(QStringLiteral("label_3"));

        horizontalLayout_2->addWidget(label_3);

        lineEdit_2 = new QLineEdit(AddDefPrePointClass);
        lineEdit_2->setObjectName(QStringLiteral("lineEdit_2"));
        sizePolicy.setHeightForWidth(lineEdit_2->sizePolicy().hasHeightForWidth());
        lineEdit_2->setSizePolicy(sizePolicy);
        lineEdit_2->setMinimumSize(QSize(100, 40));
        lineEdit_2->setFrame(false);

        horizontalLayout_2->addWidget(lineEdit_2);


        verticalLayout->addLayout(horizontalLayout_2);


        horizontalLayout_7->addLayout(verticalLayout);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QStringLiteral("verticalLayout_2"));
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        label_8 = new QLabel(AddDefPrePointClass);
        label_8->setObjectName(QStringLiteral("label_8"));

        horizontalLayout_5->addWidget(label_8);

        comboBox_4 = new QComboBox(AddDefPrePointClass);
        comboBox_4->setObjectName(QStringLiteral("comboBox_4"));
        comboBox_4->setMinimumSize(QSize(0, 40));

        horizontalLayout_5->addWidget(comboBox_4);


        verticalLayout_2->addLayout(horizontalLayout_5);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        label_4 = new QLabel(AddDefPrePointClass);
        label_4->setObjectName(QStringLiteral("label_4"));

        horizontalLayout_3->addWidget(label_4);

        lineEdit_3 = new QLineEdit(AddDefPrePointClass);
        lineEdit_3->setObjectName(QStringLiteral("lineEdit_3"));
        sizePolicy.setHeightForWidth(lineEdit_3->sizePolicy().hasHeightForWidth());
        lineEdit_3->setSizePolicy(sizePolicy);
        lineEdit_3->setMinimumSize(QSize(100, 40));
        lineEdit_3->setFrame(false);

        horizontalLayout_3->addWidget(lineEdit_3);


        verticalLayout_2->addLayout(horizontalLayout_3);


        horizontalLayout_7->addLayout(verticalLayout_2);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_8);

        start_test_btn = new QPushButton(AddDefPrePointClass);
        start_test_btn->setObjectName(QStringLiteral("start_test_btn"));

        horizontalLayout_7->addWidget(start_test_btn);


        gridLayout_3->addLayout(horizontalLayout_7, 0, 0, 1, 2);

        groupBox = new QGroupBox(AddDefPrePointClass);
        groupBox->setObjectName(QStringLiteral("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        groupBox_6 = new QGroupBox(groupBox);
        groupBox_6->setObjectName(QStringLiteral("groupBox_6"));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font.setPointSize(10);
        font.setBold(true);
        font.setWeight(75);
        groupBox_6->setFont(font);
        groupBox_6->setFlat(false);
        groupBox_6->setCheckable(false);
        gridLayout_10 = new QGridLayout(groupBox_6);
        gridLayout_10->setSpacing(6);
        gridLayout_10->setContentsMargins(11, 11, 11, 11);
        gridLayout_10->setObjectName(QStringLiteral("gridLayout_10"));
        horizontalSpacer_11 = new QSpacerItem(80, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_10->addItem(horizontalSpacer_11, 0, 2, 1, 1);

        open_ytport_btn = new QPushButton(groupBox_6);
        open_ytport_btn->setObjectName(QStringLiteral("open_ytport_btn"));
        sizePolicy.setHeightForWidth(open_ytport_btn->sizePolicy().hasHeightForWidth());
        open_ytport_btn->setSizePolicy(sizePolicy);

        gridLayout_10->addWidget(open_ytport_btn, 0, 5, 1, 1);

        comboBox_2 = new QComboBox(groupBox_6);
        comboBox_2->setObjectName(QStringLiteral("comboBox_2"));
        sizePolicy.setHeightForWidth(comboBox_2->sizePolicy().hasHeightForWidth());
        comboBox_2->setSizePolicy(sizePolicy);
        comboBox_2->setMinimumSize(QSize(100, 0));
        comboBox_2->setMaximumSize(QSize(150, 16777215));

        gridLayout_10->addWidget(comboBox_2, 0, 1, 1, 1);

        label_14 = new QLabel(groupBox_6);
        label_14->setObjectName(QStringLiteral("label_14"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_14->sizePolicy().hasHeightForWidth());
        label_14->setSizePolicy(sizePolicy1);

        gridLayout_10->addWidget(label_14, 0, 0, 1, 1);

        label_5 = new QLabel(groupBox_6);
        label_5->setObjectName(QStringLiteral("label_5"));
        sizePolicy.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy);
        label_5->setMinimumSize(QSize(50, 50));
        label_5->setMaximumSize(QSize(50, 50));
        label_5->setStyleSheet(QStringLiteral("border-image: url(:/DeformationDetect/Resources/red.png);"));

        gridLayout_10->addWidget(label_5, 0, 3, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_10->addItem(horizontalSpacer_2, 0, 4, 1, 1);


        gridLayout->addWidget(groupBox_6, 0, 0, 1, 1);

        groupBox_3 = new QGroupBox(groupBox);
        groupBox_3->setObjectName(QStringLiteral("groupBox_3"));
        groupBox_3->setFont(font);

        gridLayout->addWidget(groupBox_3, 1, 0, 1, 1);

        groupBox_5 = new QGroupBox(groupBox);
        groupBox_5->setObjectName(QStringLiteral("groupBox_5"));
        groupBox_5->setFont(font);
        gridLayout_9 = new QGridLayout(groupBox_5);
        gridLayout_9->setSpacing(6);
        gridLayout_9->setContentsMargins(11, 11, 11, 11);
        gridLayout_9->setObjectName(QStringLiteral("gridLayout_9"));
        spinBox_2 = new QSpinBox(groupBox_5);
        spinBox_2->setObjectName(QStringLiteral("spinBox_2"));

        gridLayout_9->addWidget(spinBox_2, 0, 0, 1, 1);

        yt_preset_btn = new QPushButton(groupBox_5);
        yt_preset_btn->setObjectName(QStringLiteral("yt_preset_btn"));
        sizePolicy.setHeightForWidth(yt_preset_btn->sizePolicy().hasHeightForWidth());
        yt_preset_btn->setSizePolicy(sizePolicy);

        gridLayout_9->addWidget(yt_preset_btn, 0, 1, 1, 1);

        yt_invoke_btn = new QPushButton(groupBox_5);
        yt_invoke_btn->setObjectName(QStringLiteral("yt_invoke_btn"));
        sizePolicy.setHeightForWidth(yt_invoke_btn->sizePolicy().hasHeightForWidth());
        yt_invoke_btn->setSizePolicy(sizePolicy);

        gridLayout_9->addWidget(yt_invoke_btn, 0, 2, 1, 1);

        yt_delete_btn = new QPushButton(groupBox_5);
        yt_delete_btn->setObjectName(QStringLiteral("yt_delete_btn"));
        sizePolicy.setHeightForWidth(yt_delete_btn->sizePolicy().hasHeightForWidth());
        yt_delete_btn->setSizePolicy(sizePolicy);

        gridLayout_9->addWidget(yt_delete_btn, 0, 3, 1, 1);


        gridLayout->addWidget(groupBox_5, 2, 0, 1, 1);

        groupBox_4 = new QGroupBox(groupBox);
        groupBox_4->setObjectName(QStringLiteral("groupBox_4"));
        groupBox_4->setFont(font);
        gridLayout_8 = new QGridLayout(groupBox_4);
        gridLayout_8->setSpacing(6);
        gridLayout_8->setContentsMargins(11, 11, 11, 11);
        gridLayout_8->setObjectName(QStringLiteral("gridLayout_8"));
        label_12 = new QLabel(groupBox_4);
        label_12->setObjectName(QStringLiteral("label_12"));

        gridLayout_8->addWidget(label_12, 0, 0, 1, 1);

        locus_local_lineEdit_2 = new QLineEdit(groupBox_4);
        locus_local_lineEdit_2->setObjectName(QStringLiteral("locus_local_lineEdit_2"));
        locus_local_lineEdit_2->setMinimumSize(QSize(200, 0));
        locus_local_lineEdit_2->setMaximumSize(QSize(200, 16777215));

        gridLayout_8->addWidget(locus_local_lineEdit_2, 0, 1, 1, 1);

        read_ytpitch_btn = new QPushButton(groupBox_4);
        read_ytpitch_btn->setObjectName(QStringLiteral("read_ytpitch_btn"));

        gridLayout_8->addWidget(read_ytpitch_btn, 0, 2, 1, 1);

        set_ytpitch_btn = new QPushButton(groupBox_4);
        set_ytpitch_btn->setObjectName(QStringLiteral("set_ytpitch_btn"));

        gridLayout_8->addWidget(set_ytpitch_btn, 0, 3, 1, 1);

        label_13 = new QLabel(groupBox_4);
        label_13->setObjectName(QStringLiteral("label_13"));

        gridLayout_8->addWidget(label_13, 1, 0, 1, 1);

        lineEdit_6 = new QLineEdit(groupBox_4);
        lineEdit_6->setObjectName(QStringLiteral("lineEdit_6"));
        sizePolicy.setHeightForWidth(lineEdit_6->sizePolicy().hasHeightForWidth());
        lineEdit_6->setSizePolicy(sizePolicy);
        lineEdit_6->setMinimumSize(QSize(200, 0));
        lineEdit_6->setMaximumSize(QSize(200, 16777215));
        lineEdit_6->setSizeIncrement(QSize(200, 0));

        gridLayout_8->addWidget(lineEdit_6, 1, 1, 1, 1);

        read_ytlevel_btn = new QPushButton(groupBox_4);
        read_ytlevel_btn->setObjectName(QStringLiteral("read_ytlevel_btn"));

        gridLayout_8->addWidget(read_ytlevel_btn, 1, 2, 1, 1);

        set_ytlevel_btn = new QPushButton(groupBox_4);
        set_ytlevel_btn->setObjectName(QStringLiteral("set_ytlevel_btn"));

        gridLayout_8->addWidget(set_ytlevel_btn, 1, 3, 1, 1);


        gridLayout->addWidget(groupBox_4, 3, 0, 1, 1);

        groupBox_9 = new QGroupBox(groupBox);
        groupBox_9->setObjectName(QStringLiteral("groupBox_9"));
        groupBox_9->setFont(font);
        gridLayout_12 = new QGridLayout(groupBox_9);
        gridLayout_12->setSpacing(6);
        gridLayout_12->setContentsMargins(11, 11, 11, 11);
        gridLayout_12->setObjectName(QStringLiteral("gridLayout_12"));
        label_16 = new QLabel(groupBox_9);
        label_16->setObjectName(QStringLiteral("label_16"));
        sizePolicy1.setHeightForWidth(label_16->sizePolicy().hasHeightForWidth());
        label_16->setSizePolicy(sizePolicy1);

        gridLayout_12->addWidget(label_16, 0, 0, 1, 2);

        send_data_lineEdit_2 = new QLineEdit(groupBox_9);
        send_data_lineEdit_2->setObjectName(QStringLiteral("send_data_lineEdit_2"));

        gridLayout_12->addWidget(send_data_lineEdit_2, 0, 2, 1, 1);

        label_17 = new QLabel(groupBox_9);
        label_17->setObjectName(QStringLiteral("label_17"));
        sizePolicy1.setHeightForWidth(label_17->sizePolicy().hasHeightForWidth());
        label_17->setSizePolicy(sizePolicy1);

        gridLayout_12->addWidget(label_17, 1, 0, 1, 1);

        recv_data_lineEdit_2 = new QLineEdit(groupBox_9);
        recv_data_lineEdit_2->setObjectName(QStringLiteral("recv_data_lineEdit_2"));

        gridLayout_12->addWidget(recv_data_lineEdit_2, 1, 2, 1, 1);


        gridLayout->addWidget(groupBox_9, 4, 0, 1, 1);


        gridLayout_3->addWidget(groupBox, 1, 0, 1, 1);

        groupBox_2 = new QGroupBox(AddDefPrePointClass);
        groupBox_2->setObjectName(QStringLiteral("groupBox_2"));
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        groupBox_14 = new QGroupBox(groupBox_2);
        groupBox_14->setObjectName(QStringLiteral("groupBox_14"));
        groupBox_14->setFont(font);
        groupBox_14->setFlat(false);
        groupBox_14->setCheckable(false);
        gridLayout_17 = new QGridLayout(groupBox_14);
        gridLayout_17->setSpacing(6);
        gridLayout_17->setContentsMargins(11, 11, 11, 11);
        gridLayout_17->setObjectName(QStringLiteral("gridLayout_17"));
        label_20 = new QLabel(groupBox_14);
        label_20->setObjectName(QStringLiteral("label_20"));
        sizePolicy1.setHeightForWidth(label_20->sizePolicy().hasHeightForWidth());
        label_20->setSizePolicy(sizePolicy1);

        gridLayout_17->addWidget(label_20, 0, 0, 1, 1);

        comboBox_3 = new QComboBox(groupBox_14);
        comboBox_3->setObjectName(QStringLiteral("comboBox_3"));
        sizePolicy.setHeightForWidth(comboBox_3->sizePolicy().hasHeightForWidth());
        comboBox_3->setSizePolicy(sizePolicy);
        comboBox_3->setMinimumSize(QSize(100, 0));
        comboBox_3->setMaximumSize(QSize(150, 16777215));

        gridLayout_17->addWidget(comboBox_3, 0, 1, 1, 1);

        open_focus_port_btn = new QPushButton(groupBox_14);
        open_focus_port_btn->setObjectName(QStringLiteral("open_focus_port_btn"));
        sizePolicy.setHeightForWidth(open_focus_port_btn->sizePolicy().hasHeightForWidth());
        open_focus_port_btn->setSizePolicy(sizePolicy);

        gridLayout_17->addWidget(open_focus_port_btn, 0, 5, 1, 1);

        horizontalSpacer_14 = new QSpacerItem(80, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_17->addItem(horizontalSpacer_14, 0, 2, 1, 1);

        label_6 = new QLabel(groupBox_14);
        label_6->setObjectName(QStringLiteral("label_6"));
        sizePolicy.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy);
        label_6->setMinimumSize(QSize(50, 50));
        label_6->setMaximumSize(QSize(50, 50));
        label_6->setStyleSheet(QLatin1String("border-image: url(:/DeformationDetect/Resources/red.png);\n"
""));

        gridLayout_17->addWidget(label_6, 0, 3, 1, 1);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_17->addItem(horizontalSpacer_7, 0, 4, 1, 1);


        gridLayout_2->addWidget(groupBox_14, 0, 0, 1, 1);

        groupBox_10 = new QGroupBox(groupBox_2);
        groupBox_10->setObjectName(QStringLiteral("groupBox_10"));
        groupBox_10->setFont(font);

        gridLayout_2->addWidget(groupBox_10, 1, 0, 1, 1);

        groupBox_12 = new QGroupBox(groupBox_2);
        groupBox_12->setObjectName(QStringLiteral("groupBox_12"));
        groupBox_12->setFont(font);
        gridLayout_16 = new QGridLayout(groupBox_12);
        gridLayout_16->setSpacing(6);
        gridLayout_16->setContentsMargins(11, 11, 11, 11);
        gridLayout_16->setObjectName(QStringLiteral("gridLayout_16"));
        spinBox_3 = new QSpinBox(groupBox_12);
        spinBox_3->setObjectName(QStringLiteral("spinBox_3"));

        gridLayout_16->addWidget(spinBox_3, 0, 0, 1, 1);

        focus_preset_btn = new QPushButton(groupBox_12);
        focus_preset_btn->setObjectName(QStringLiteral("focus_preset_btn"));
        sizePolicy.setHeightForWidth(focus_preset_btn->sizePolicy().hasHeightForWidth());
        focus_preset_btn->setSizePolicy(sizePolicy);

        gridLayout_16->addWidget(focus_preset_btn, 0, 1, 1, 1);

        focus_invok_btn = new QPushButton(groupBox_12);
        focus_invok_btn->setObjectName(QStringLiteral("focus_invok_btn"));
        sizePolicy.setHeightForWidth(focus_invok_btn->sizePolicy().hasHeightForWidth());
        focus_invok_btn->setSizePolicy(sizePolicy);

        gridLayout_16->addWidget(focus_invok_btn, 0, 2, 1, 1);

        focus_delete_btn = new QPushButton(groupBox_12);
        focus_delete_btn->setObjectName(QStringLiteral("focus_delete_btn"));
        sizePolicy.setHeightForWidth(focus_delete_btn->sizePolicy().hasHeightForWidth());
        focus_delete_btn->setSizePolicy(sizePolicy);

        gridLayout_16->addWidget(focus_delete_btn, 0, 3, 1, 1);


        gridLayout_2->addWidget(groupBox_12, 2, 0, 1, 1);

        groupBox_11 = new QGroupBox(groupBox_2);
        groupBox_11->setObjectName(QStringLiteral("groupBox_11"));
        groupBox_11->setFont(font);
        gridLayout_15 = new QGridLayout(groupBox_11);
        gridLayout_15->setSpacing(6);
        gridLayout_15->setContentsMargins(11, 11, 11, 11);
        gridLayout_15->setObjectName(QStringLiteral("gridLayout_15"));
        label_18 = new QLabel(groupBox_11);
        label_18->setObjectName(QStringLiteral("label_18"));

        gridLayout_15->addWidget(label_18, 0, 0, 1, 1);

        locus_local_lineEdit_3 = new QLineEdit(groupBox_11);
        locus_local_lineEdit_3->setObjectName(QStringLiteral("locus_local_lineEdit_3"));
        locus_local_lineEdit_3->setMinimumSize(QSize(200, 0));
        locus_local_lineEdit_3->setMaximumSize(QSize(200, 16777215));

        gridLayout_15->addWidget(locus_local_lineEdit_3, 0, 1, 1, 1);

        read_focus_btn = new QPushButton(groupBox_11);
        read_focus_btn->setObjectName(QStringLiteral("read_focus_btn"));

        gridLayout_15->addWidget(read_focus_btn, 0, 2, 1, 1);

        set_focus_btn = new QPushButton(groupBox_11);
        set_focus_btn->setObjectName(QStringLiteral("set_focus_btn"));

        gridLayout_15->addWidget(set_focus_btn, 0, 3, 1, 1);

        label_19 = new QLabel(groupBox_11);
        label_19->setObjectName(QStringLiteral("label_19"));

        gridLayout_15->addWidget(label_19, 1, 0, 1, 1);

        lineEdit_7 = new QLineEdit(groupBox_11);
        lineEdit_7->setObjectName(QStringLiteral("lineEdit_7"));
        sizePolicy.setHeightForWidth(lineEdit_7->sizePolicy().hasHeightForWidth());
        lineEdit_7->setSizePolicy(sizePolicy);
        lineEdit_7->setMinimumSize(QSize(200, 0));
        lineEdit_7->setMaximumSize(QSize(200, 16777215));
        lineEdit_7->setSizeIncrement(QSize(200, 0));

        gridLayout_15->addWidget(lineEdit_7, 1, 1, 1, 1);

        read_zoom_btn = new QPushButton(groupBox_11);
        read_zoom_btn->setObjectName(QStringLiteral("read_zoom_btn"));

        gridLayout_15->addWidget(read_zoom_btn, 1, 2, 1, 1);

        set_zoom_btn = new QPushButton(groupBox_11);
        set_zoom_btn->setObjectName(QStringLiteral("set_zoom_btn"));

        gridLayout_15->addWidget(set_zoom_btn, 1, 3, 1, 1);


        gridLayout_2->addWidget(groupBox_11, 3, 0, 1, 1);

        groupBox_16 = new QGroupBox(groupBox_2);
        groupBox_16->setObjectName(QStringLiteral("groupBox_16"));
        groupBox_16->setFont(font);
        gridLayout_19 = new QGridLayout(groupBox_16);
        gridLayout_19->setSpacing(6);
        gridLayout_19->setContentsMargins(11, 11, 11, 11);
        gridLayout_19->setObjectName(QStringLiteral("gridLayout_19"));
        label_22 = new QLabel(groupBox_16);
        label_22->setObjectName(QStringLiteral("label_22"));
        sizePolicy1.setHeightForWidth(label_22->sizePolicy().hasHeightForWidth());
        label_22->setSizePolicy(sizePolicy1);

        gridLayout_19->addWidget(label_22, 0, 0, 1, 2);

        send_data_lineEdit_3 = new QLineEdit(groupBox_16);
        send_data_lineEdit_3->setObjectName(QStringLiteral("send_data_lineEdit_3"));

        gridLayout_19->addWidget(send_data_lineEdit_3, 0, 2, 1, 1);

        label_23 = new QLabel(groupBox_16);
        label_23->setObjectName(QStringLiteral("label_23"));
        sizePolicy1.setHeightForWidth(label_23->sizePolicy().hasHeightForWidth());
        label_23->setSizePolicy(sizePolicy1);

        gridLayout_19->addWidget(label_23, 1, 0, 1, 1);

        recv_data_lineEdit_3 = new QLineEdit(groupBox_16);
        recv_data_lineEdit_3->setObjectName(QStringLiteral("recv_data_lineEdit_3"));

        gridLayout_19->addWidget(recv_data_lineEdit_3, 1, 2, 1, 1);


        gridLayout_2->addWidget(groupBox_16, 4, 0, 1, 1);


        gridLayout_3->addWidget(groupBox_2, 1, 1, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_5);

        cancel_btn = new QPushButton(AddDefPrePointClass);
        cancel_btn->setObjectName(QStringLiteral("cancel_btn"));

        horizontalLayout_6->addWidget(cancel_btn);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_4);

        confirm_btn = new QPushButton(AddDefPrePointClass);
        confirm_btn->setObjectName(QStringLiteral("confirm_btn"));

        horizontalLayout_6->addWidget(confirm_btn);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_6);


        gridLayout_3->addLayout(horizontalLayout_6, 2, 0, 1, 2);

        gridLayout_3->setRowStretch(1, 1);

        retranslateUi(AddDefPrePointClass);

        QMetaObject::connectSlotsByName(AddDefPrePointClass);
    } // setupUi

    void retranslateUi(QDialog *AddDefPrePointClass)
    {
        AddDefPrePointClass->setWindowTitle(QApplication::translate("AddDefPrePointClass", "\346\267\273\345\212\240\350\207\252\345\256\232\344\271\211\347\202\271\344\275\215", Q_NULLPTR));
        label_2->setText(QApplication::translate("AddDefPrePointClass", "\350\207\252\345\256\232\344\271\211\347\202\271\344\275\215\357\274\232", Q_NULLPTR));
        label->setText(QApplication::translate("AddDefPrePointClass", "\350\276\223\345\205\245\350\207\252\345\256\232\344\271\211\347\202\271\344\275\215\345\220\215\347\247\260", Q_NULLPTR));
        label_7->setText(QApplication::translate("AddDefPrePointClass", "\346\237\245\350\257\242\344\272\221\345\217\260\345\267\241\350\210\252\351\242\204\347\275\256\344\275\215\357\274\232", Q_NULLPTR));
        label_3->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256\344\272\221\345\217\260\345\267\241\350\210\252\351\242\204\347\275\256\344\275\215\357\274\232", Q_NULLPTR));
        label_8->setText(QApplication::translate("AddDefPrePointClass", "\346\237\245\350\257\242\351\225\234\345\244\264\345\267\241\350\210\252\351\242\204\347\275\256\344\275\215\357\274\232", Q_NULLPTR));
        label_4->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256\351\225\234\345\244\264\345\267\241\350\210\252\351\242\204\347\275\256\344\275\215\357\274\232", Q_NULLPTR));
        start_test_btn->setText(QApplication::translate("AddDefPrePointClass", "\345\267\241\350\210\252\347\202\271\344\275\215\350\260\203\350\257\225", Q_NULLPTR));
        groupBox->setTitle(QApplication::translate("AddDefPrePointClass", "\344\272\221\345\217\260\346\216\247\345\210\266", Q_NULLPTR));
        groupBox_6->setTitle(QApplication::translate("AddDefPrePointClass", "\344\270\262\345\217\243\350\256\276\347\275\256", Q_NULLPTR));
        open_ytport_btn->setText(QApplication::translate("AddDefPrePointClass", "\346\211\223\345\274\200\344\270\262\345\217\243", Q_NULLPTR));
        label_14->setText(QApplication::translate("AddDefPrePointClass", "\344\270\262\345\217\243\345\217\267\357\274\232", Q_NULLPTR));
        label_5->setText(QString());
        groupBox_3->setTitle(QApplication::translate("AddDefPrePointClass", "\345\237\272\346\234\254\346\216\247\345\210\266", Q_NULLPTR));
        groupBox_5->setTitle(QApplication::translate("AddDefPrePointClass", "\351\242\204\347\275\256\344\275\215", Q_NULLPTR));
        yt_preset_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        yt_invoke_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\260\203\347\224\250", Q_NULLPTR));
        yt_delete_btn->setText(QApplication::translate("AddDefPrePointClass", "\345\210\240\351\231\244", Q_NULLPTR));
        groupBox_4->setTitle(QApplication::translate("AddDefPrePointClass", "\344\275\215\347\275\256\346\216\247\345\210\266", Q_NULLPTR));
        label_12->setText(QApplication::translate("AddDefPrePointClass", "\344\277\257\344\273\260\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        read_ytpitch_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\257\273\345\217\226", Q_NULLPTR));
        set_ytpitch_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        label_13->setText(QApplication::translate("AddDefPrePointClass", "\346\260\264\345\271\263\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        read_ytlevel_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\257\273\345\217\226", Q_NULLPTR));
        set_ytlevel_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        groupBox_9->setTitle(QApplication::translate("AddDefPrePointClass", "\351\200\232\350\256\257\346\225\260\346\215\256", Q_NULLPTR));
        label_16->setText(QApplication::translate("AddDefPrePointClass", "\345\217\221\351\200\201\357\274\232", Q_NULLPTR));
        send_data_lineEdit_2->setText(QString());
        label_17->setText(QApplication::translate("AddDefPrePointClass", "\346\216\245\346\224\266\357\274\232", Q_NULLPTR));
        recv_data_lineEdit_2->setText(QString());
        groupBox_2->setTitle(QApplication::translate("AddDefPrePointClass", "\351\225\234\345\244\264\346\216\247\345\210\266", Q_NULLPTR));
        groupBox_14->setTitle(QApplication::translate("AddDefPrePointClass", "\344\270\262\345\217\243\350\256\276\347\275\256", Q_NULLPTR));
        label_20->setText(QApplication::translate("AddDefPrePointClass", "\344\270\262\345\217\243\345\217\267\357\274\232", Q_NULLPTR));
        open_focus_port_btn->setText(QApplication::translate("AddDefPrePointClass", "\346\211\223\345\274\200\344\270\262\345\217\243", Q_NULLPTR));
        label_6->setText(QString());
        groupBox_10->setTitle(QApplication::translate("AddDefPrePointClass", "\345\237\272\346\234\254\346\216\247\345\210\266", Q_NULLPTR));
        groupBox_12->setTitle(QApplication::translate("AddDefPrePointClass", "\351\242\204\347\275\256\344\275\215", Q_NULLPTR));
        focus_preset_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        focus_invok_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\260\203\347\224\250", Q_NULLPTR));
        focus_delete_btn->setText(QApplication::translate("AddDefPrePointClass", "\345\210\240\351\231\244", Q_NULLPTR));
        groupBox_11->setTitle(QApplication::translate("AddDefPrePointClass", "\344\275\215\347\275\256\346\216\247\345\210\266", Q_NULLPTR));
        label_18->setText(QApplication::translate("AddDefPrePointClass", "\345\217\230\347\204\246\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        read_focus_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\257\273\345\217\226", Q_NULLPTR));
        set_focus_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        label_19->setText(QApplication::translate("AddDefPrePointClass", "\350\201\232\347\204\246\344\275\215\347\275\256\357\274\232", Q_NULLPTR));
        read_zoom_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\257\273\345\217\226", Q_NULLPTR));
        set_zoom_btn->setText(QApplication::translate("AddDefPrePointClass", "\350\256\276\347\275\256", Q_NULLPTR));
        groupBox_16->setTitle(QApplication::translate("AddDefPrePointClass", "\351\200\232\350\256\257\346\225\260\346\215\256", Q_NULLPTR));
        label_22->setText(QApplication::translate("AddDefPrePointClass", "\345\217\221\351\200\201\357\274\232", Q_NULLPTR));
        send_data_lineEdit_3->setText(QString());
        label_23->setText(QApplication::translate("AddDefPrePointClass", "\346\216\245\346\224\266\357\274\232", Q_NULLPTR));
        recv_data_lineEdit_3->setText(QString());
        cancel_btn->setText(QApplication::translate("AddDefPrePointClass", "\345\217\226\346\266\210", Q_NULLPTR));
        confirm_btn->setText(QApplication::translate("AddDefPrePointClass", "\347\241\256\345\256\232", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class AddDefPrePointClass: public Ui_AddDefPrePointClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDDEFPREPOINT_H
