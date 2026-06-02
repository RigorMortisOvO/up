#pragma once
#pragma execution_character_set("utf-8")

#include <QMainWindow>
#include "ui_LensUI.h"
#include "LensControl.h"
#include <QSerialPortInfo>
#include <QPushButton>
#include <QMouseEvent>

//static LensControl* m_lens_control;
//static QThread* lens_control_thread;

//class MyButton : public QPushButton {
//	Q_OBJECT
//
//public:
//	MyButton(QString comand_name,QWidget *parent = nullptr) : QPushButton(parent) {
//		operate_type = comand_name;
//	}
//
//public:
//	QString operate_type;
//
//protected:
//	// 重写鼠标按下事件
//	QString data;
//	void mousePressEvent(QMouseEvent *event) override {
//		// 如果是左键按下
//		if (event->button() == Qt::LeftButton) {
//			// 执行按下时的操作
//			qDebug("Button pressed");
//			if (operate_type == "foucus_add")
//			{
//				data = "FF 01 00 20 00 3F 60";
//			}
//			if (operate_type == "foucus_reduce")
//			{
//				data = "FF 01 00 40 00 3F 80";
//			}
//			QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
//			if (m_lens_control)
//			{
//				m_lens_control->SendData(input_data);
//				//ui.send_data_lineEdit->setText(data);
//				/*	QThread::msleep(1000);
//					QString data = "FF 01 00 00 00 00 01";
//					QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
//					m_lens_control->SendData(input_data);
//					ui.send_data_lineEdit->setText(data);*/
//			}
//		}
//		QPushButton::mousePressEvent(event);
//	}
//
//	// 重写鼠标释放事件
//	void mouseReleaseEvent(QMouseEvent *event) override {
//		// 如果是左键释放
//		if (event->button() == Qt::LeftButton) {
//			// 执行释放时的操作
//			qDebug("Button released");
//			data = "FF 01 00 00 00 00 01";
//			QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
//			if (m_lens_control)
//			{
//				m_lens_control->SendData(input_data);
//				//ui.send_data_lineEdit->setText(data);
//			}
//		}
//		QPushButton::mouseReleaseEvent(event);
//	}
//};
class LensUI : public QMainWindow
{
	Q_OBJECT

public:
	LensUI(QWidget *parent = nullptr);
	~LensUI();

public:
	////镜头控制
	LensControl* m_lens_control;
	QThread* lens_control_thread;

	bool is_connected_port = false;

	void FindAllPort();
	bool InitLensControl();
	
	
	void SendData(QString send_data);

	void mousePressEvent(QMouseEvent *event) override;
	//MyButton *test_button1;
	//MyButton *test_button2;

public:
	Ui::LensUIClass ui;
signals:
	void read_focus_signal(QString);
public slots:
	void on_open_port_btn_clicked();

	void on_focus_add_btn_clicked();
	void on_focus_reduce_btn_clicked();
	void on_zoom_add_btn_clicked();
	void on_zoom_reduce_btn_clicked();

	void on_foucus_stop_btn_clicked();


	void on_read_locus_btn_clicked();
	void on_set_locus_btn_clicked();

	void receive_data_slot(QString recv_data);

	bool open_port_slot(bool);
	void read_focus_slot();
	void receive_focus_data_slot(QString data);
};
