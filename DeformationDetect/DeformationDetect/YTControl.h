#pragma once
#pragma execution_character_set("utf-8")
#include <QObject>
#include <QCoreApplication>
#include <QtSerialPort>
#include <QtSerialport/qserialportinfo.h>
#include <QtEndian>
#include <iostream>
#include <sstream>
class YTControl
{

public:
	// 计算CRC校验码
	quint16 calculateCRC(const QByteArray &data);
	// 验证CRC校验码
	bool validateCRC(const QByteArray &data);

	// 十六进制字符串加法
	std::string hex_add(const std::string &hex1, const std::string &hex2);
	std::string hex_add(std::vector<std::string> &hex1);
};

