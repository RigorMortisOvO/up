#include "LensUI.h"

#include <QHBoxLayout>



LensUI::LensUI(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	FindAllPort();

	/*QHBoxLayout *h_layout = new QHBoxLayout(this);
	test_button1 = new MyButton("foucus_add");
	test_button2 = new MyButton("foucus_reduce");
	test_button1->setText("变焦+");
	test_button2->setText("变焦-");
	h_layout->addWidget(test_button1);
	h_layout->addWidget(test_button2);
	ui.groupBox_7->setLayout(h_layout);*/
}

LensUI::~LensUI()
{}


bool LensUI::InitLensControl()
{
	QString port_name = ui.comboBox->currentText();
	m_lens_control = new LensControl("len s",port_name);
	lens_control_thread = new QThread();
	m_lens_control->moveToThread(lens_control_thread);
	connect(lens_control_thread, SIGNAL(started()), m_lens_control, SLOT(OpenPort()));
	connect(lens_control_thread, SIGNAL(finished()), m_lens_control, SLOT(ClosePort()));
	connect(m_lens_control, SIGNAL(receive_data_signal(QString)), this, SLOT(receive_data_slot(QString)));
	connect(m_lens_control, SIGNAL(open_port_signal(bool)), this, SLOT(open_port_slot(bool)));
	connect(m_lens_control, SIGNAL(receive_focus_data_signal(QString)), this, SLOT(receive_focus_data_slot(QString)));
	lens_control_thread->start();
	return true;
}

void LensUI::FindAllPort()
{
	for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
	{
		ui.comboBox->addItem(info.portName());
	}
}

void LensUI::SendData(QString send_data)
{
	ui.send_data_lineEdit->clear();
	ui.recv_data_lineEdit->clear();
	QByteArray input_data = QByteArray::fromHex(send_data.toLatin1().data());
	//QByteArray input_data = QByteArray::fromHex(send_data.toLocal8Bit());
	//qDebug() << input_data;
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit->setText(send_data);
	}
}

void LensUI::mousePressEvent(QMouseEvent *event)
{
	//ui.focus_add_btn::mousePressEvent(event);
}

void LensUI::on_open_port_btn_clicked()
{
	InitLensControl();
}

void LensUI::on_focus_add_btn_clicked()
{
	QString data = "FF 01 00 20 00 3F 60";
	QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit->setText(data);
		/*	QThread::msleep(1000);
			QString data = "FF 01 00 00 00 00 01";
			QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
			m_lens_control->SendData(input_data);
			ui.send_data_lineEdit->setText(data);*/
	}
}

void LensUI::on_focus_reduce_btn_clicked()
{
	
}

void LensUI::on_zoom_add_btn_clicked()
{
	//QString data = "FF 01 01 00 00 3C 3E";
	//聚焦+
	QString data = "FF 01 01 00 00 00 02";
	SendData(data);
	//停止
	QString stop_data = "FF 01 00 00 00 00 01";
	SendData(stop_data);
}

void LensUI::on_zoom_reduce_btn_clicked()
{
	//QString data = "FF 01 00 80 00 3C BD";
	QString data = "FF 01 00 80 00 00 81";
	SendData(data);
	//QThread::msleep(10);
	QString stop_data = "FF 01 00 00 00 00 01";
	SendData(stop_data);
}

void LensUI::on_foucus_stop_btn_clicked()
{
	QString data = "FF 01 00 00 00 00 01";
	QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit->setText(data);
	}
}

void LensUI::on_read_locus_btn_clicked()
{
	QString locus_data = "FF 01 00 55 00 00 56";
	SendData(locus_data);
	//QThread::msleep(50);
	//SendData(locus_data);

}

void LensUI::on_set_locus_btn_clicked()
{

}

void LensUI::receive_data_slot(QString recv_data)
{
	ui.recv_data_lineEdit->clear();
	ui.recv_data_lineEdit->setText(recv_data);
}

bool LensUI::open_port_slot(bool open_port)
{
	if (open_port)
	{
		is_connected_port = true;
		QString set_data = "B0 01 A0 01 3F 3C 3F 3F 9B";
		SendData(set_data);
		return true;
	}
	else
	{
		is_connected_port = false;
		return false;
	}
}

void LensUI::read_focus_slot()
{
	QString locus_data = "FF 01 00 55 00 00 56";
	SendData(locus_data);
	//QThread::msleep(50);
	//SendData(locus_data);
}

void LensUI::receive_focus_data_slot(QString data)
{
	emit read_focus_signal(data);
	//qDebug() << "foucs_dta" << data;
}
