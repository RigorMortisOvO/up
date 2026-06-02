#pragma once
#pragma execution_character_set("utf-8")

#include <QDialog>
#include "ui_AddDefPrePoint.h"
#include <QMessageBox>
#include <QHBoxLayout>
#include <QSerialPortInfo>
#include <QPushButton>
#include <QMouseEvent>
#include "LensControl.h"
#include<QSpacerItem>
#include "Global.h"
#include <QIntValidator>
#include <QDomElement>

#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>

static LensControl* m_lens_control;
static QThread* lens_control_thread;
static LensControl* m_yuntai_control;
static QThread* lens_yuntai_thread;

class MyButton : public QPushButton {
	Q_OBJECT

public:
	MyButton(QString comand_name, QWidget *parent = nullptr) : QPushButton(parent) {
		operate_type = comand_name;
	}

public:
	QString operate_type;

protected:
	// 重写鼠标按下事件
	QString data;
	void mousePressEvent(QMouseEvent *event) override {
		// 如果是左键按下
		if (event->button() == Qt::LeftButton) {
			// 执行按下时的操作
			qDebug("Button pressed");
			if (operate_type == "focus_add")
			{
				data = "FF 01 00 20 00 3F 60";
			}
			if (operate_type == "focus_reduce")
			{
				data = "FF 01 00 40 00 3F 80";
			}
			if (operate_type == "zoom_add")
			{
				data = "FF 01 01 00 00 3F 41";
			}
			if (operate_type == "zoom_reduce")
			{
				data = "FF 01 00 80 00 3F C0";
			}
			QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
			if (m_lens_control)
			{
				m_lens_control->SendData(input_data);
				//ui.send_data_lineEdit->setText(data);
				/*	QThread::msleep(1000);
					QString data = "FF 01 00 00 00 00 01";
					QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
					m_lens_control->SendData(input_data);
					ui.send_data_lineEdit->setText(data);*/
			}
		}
		QPushButton::mousePressEvent(event);
	}

	// 重写鼠标释放事件
	void mouseReleaseEvent(QMouseEvent *event) override {
		// 如果是左键释放
		if (event->button() == Qt::LeftButton) {
			// 执行释放时的操作
			qDebug("Button released");
			data = "FF 01 00 00 00 00 01";
			QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
			if (m_lens_control)
			{
				m_lens_control->SendData(input_data);
				//ui.send_data_lineEdit->setText(data);
			}
		}
		QPushButton::mouseReleaseEvent(event);
	}
};


class AddDefPrePoint : public QDialog
{
	Q_OBJECT

public:
	AddDefPrePoint(QWidget *parent = nullptr);
	~AddDefPrePoint();

	void closeEvent(QCloseEvent *event) override {
		sub_window_close();
		sub_window_isopen = true;
		QWidget::closeEvent(event);
	}

private:
	Ui::AddDefPrePointClass ui;

	void init_widget();

	bool is_connected_port = false;
	void init_lens_widget();
	bool InitLensControl();

	void init_yuntai_widget();
	bool InitYunTaiControl();

	void FindAllPort();
	void SendData(QString send_data);

	MyButton *focus_add;
	MyButton *focus_reduce;
	MyButton *zoom_add;
	MyButton *zoom_reduce;

	MyButton *pitch_add;
	MyButton *pitch_reduce;
	MyButton *level_add;
	MyButton *level_reduce;

	//转16进制
	QString to_hex(QString data);
	QString cal_foucs_crc(QString hex);

	//云台校验位
	quint16 cal_yt_crc(const QByteArray &data); 
	std::string to_4digit_hex(int number);
	int pitch_yaw = 0;

	void sub_window_close();

public:
	bool read_focus_flag = false;
	bool read_zoom_flag = false;

	void show_all_prepoint();
	void trans_yuntai_lens(QString curise_name);
signals:
	void add_curise_data_sinal(QString, QString,QString);

	void reconnect_lens_signal(QString);
	void reconnect_yt_signal(QString);

public slots:
	void on_confirm_btn_clicked();
	void on_cancel_btn_clicked();

	//焦距控制
	void on_open_focus_port_btn_clicked();
	void on_focus_preset_btn_clicked();
	void on_focus_invok_btn_clicked();
	void on_focus_delete_btn_clicked();
	void on_read_focus_btn_clicked();
	void on_set_focus_btn_clicked();
	void on_read_zoom_btn_clicked();
	void on_set_zoom_btn_clicked();
	void receive_data_slot(QString recv_data);

	//云台控制
	void on_open_ytport_btn_clicked();
	void on_yt_preset_btn_clicked();
	void on_yt_invoke_btn_clicked();
	void on_yt_delete_btn_clicked();
	void on_read_ytpitch_btn_clicked();
	void on_set_ytpitch_btn_clicked();
	void on_read_ytlevel_btn_clicked();
	void on_set_ytlevel_btn_clicked();

	void on_start_test_btn_clicked();

	bool open_lens_port(bool open_flag);
	bool open_yt_port(bool open_flag);

	void receive_yt_slot(QString recv_data);

};
