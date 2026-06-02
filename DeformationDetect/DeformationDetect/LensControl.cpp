#include "LensControl.h"

LensControl::LensControl(QString in_port_name,QString in_port_number, QObject *parent)
{
	port_name = in_port_name;
	port_num = in_port_number;
	serialPort = new QSerialPort;
}

LensControl::~LensControl()
{
	if (serialPort)
	{
		double serialPort;
	}
}

bool LensControl::OpenPort()
{
	qDebug() << "openPort:" << QThread::currentThreadId();
	// 设置串口参数
	serialPort->setPortName(port_num); // 请替换为你的串口名
	serialPort->setBaudRate(QSerialPort::Baud9600);
	serialPort->setDataBits(QSerialPort::Data8);
	serialPort->setParity(QSerialPort::NoParity);
	serialPort->setStopBits(QSerialPort::OneStop);
	serialPort->setFlowControl(QSerialPort::NoFlowControl);

	// 打开串口
	if (!serialPort->open(QIODevice::ReadWrite)) {
		qDebug() << "Error: Serial port could not be opened";
		emit open_port_signal(false);
		return false;
	}
	qDebug() << "Successful: Serial port opened!!!";
	// 连接信号槽，当有数据可读时触发readData()槽函数
	connect(serialPort, &QSerialPort::readyRead, this, &LensControl::read_data);

	emit open_port_signal(true);
	/*QString set_data = "B0 01 A0 01 3F 3C 3F 3F 9B";
	QByteArray data = QByteArray::fromHex(set_data.toLatin1().data());
	SendData(data);*/
	return true;
}

bool LensControl::OpenPort(QString port_number)
{
	qDebug() << "openPort(port_num):" << QThread::currentThreadId();
	// 设置串口参数
	serialPort->setPortName(port_number); // 请替换为你的串口名
	serialPort->setBaudRate(QSerialPort::Baud9600);
	serialPort->setDataBits(QSerialPort::Data8);
	serialPort->setParity(QSerialPort::NoParity);
	serialPort->setStopBits(QSerialPort::OneStop);
	serialPort->setFlowControl(QSerialPort::NoFlowControl);

	// 打开串口
	if (!serialPort->open(QIODevice::ReadWrite)) {
		qDebug() << "Error: Serial port could not be opened";
		emit open_port_signal(false);
		return false;
	}
	qDebug() << "Successful: Serial port opened!!!";
	// 连接信号槽，当有数据可读时触发readData()槽函数
	connect(serialPort, &QSerialPort::readyRead, this, &LensControl::read_data);

	emit open_port_signal(true);
	/*QString set_data = "B0 01 A0 01 3F 3C 3F 3F 9B";
	QByteArray data = QByteArray::fromHex(set_data.toLatin1().data());
	SendData(data);*/
	return true;
}

bool LensControl::ClosePort()
{
	serialPort->close();
	return true;
}

bool LensControl::SendData(QByteArray send_data)
{
	QString s_d;
	s_d.append(send_data.toHex());
	//qDebug() << s_d;

	// 设置RS485控制引脚
	serialPort->setDataTerminalReady(false);
	serialPort->setRequestToSend(true);
	qint64 bytesWritten = serialPort->write(send_data);
	if (bytesWritten == -1) {
		qDebug() << "发送数据失败：" << serialPort->errorString();
		return false;
	}
	else {
		qDebug() << "成功发送" << bytesWritten << "字节的数据";
		//qDebug() << send_data;
		// 接收数据
		//QByteArray receivedData = serialPort->readAll();
		//if (!receivedData.isEmpty()) {
		//	QString r_d;
		//	r_d.append(receivedData.toHex());
		//	//qDebug() << "接收到数据：" << QString::fromLatin1(receivedData);
		//	//qDebug() << "接收到数据：" << r_d;
		//	emit receive_data_signal(r_d);
		//	if (s_d =="ff010055000056")
		//	{
		//		emit receive_focus_data_signal(r_d);
		//	}
		//}
	}

	return true;
}

bool LensControl::ReciveData(QByteArray recv_data)
{
	// 接收数据
	QByteArray receivedData = serialPort->readAll();
	if (!receivedData.isEmpty()) {
		qDebug() << "接收到数据：" << receivedData;
	}
	return true;
}

void LensControl::read_data()
{
	QByteArray receivedData = serialPort->readAll();
	if (!receivedData.isEmpty()) {
		//qDebug() << "接收到数据：" << receivedData;
		QString r_d;
		r_d.append(receivedData.toHex());
		//qDebug() << "接收到数据：" << QString::fromLatin1(receivedData);
		//qDebug() << "接收到数据：" << r_d;
		emit receive_data_signal(r_d);
	}
}

