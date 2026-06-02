#pragma once
#pragma execution_character_set("utf-8")

#include <QObject>
#include <QCoreApplication>
#include <QtSerialPort>
#include <QtSerialport/qserialportinfo.h>
#include <QByteArray>

class YunTaiControl  : public QObject
{
	Q_OBJECT

public:
	YunTaiControl(QString in_port_number,QObject *parent = nullptr);
	~YunTaiControl();

private:
	QString port_num;
	QSerialPort *serialPort;

signals:
	void open_port_signal(bool);

public slots:
	bool OpenPort();
	bool ClosePort();

	bool SendData(QByteArray send_data);
	bool ReciveData(QByteArray recv_data);
};
