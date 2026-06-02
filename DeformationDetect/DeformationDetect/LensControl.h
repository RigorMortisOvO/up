#pragma once
#pragma execution_character_set("utf-8")
#include <QObject>
#include <QCoreApplication>
#include <QtSerialPort>
#include <QtSerialport/qserialportinfo.h>
class LensControl :public QObject
{
	Q_OBJECT
public:
	LensControl(QString in_port_name,QString in_port_number,QObject *parent = nullptr);
	~LensControl();
private:
	QString port_num;
	QString port_name;
	QSerialPort *serialPort;
signals:
	void receive_data_signal(QString);
	void receive_focus_data_signal(QString);
	void open_port_signal(bool);

public slots:
	bool OpenPort();
	bool OpenPort(QString port_num);
	bool ClosePort();

	bool SendData(QByteArray send_data);
	bool ReciveData(QByteArray recv_data);
	void read_data();

	
};

