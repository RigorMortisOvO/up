#include "YTControl.h"

quint16 YTControl::calculateCRC(const QByteArray &data)
{
	quint16 crc = 0xffff;
	for (const char byte : data) {
		crc = crc ^ (static_cast<quint16>(byte) << 8);
		for (int i = 0; i < 8; ++i) {
			if (crc & 0x8000) {
				crc = (crc << 1) ^ 0x1021;
			}
			else {
				crc = crc << 1;
			}
		}
	}
	return crc;
}

bool YTControl::validateCRC(const QByteArray &data)
{
	Q_ASSERT(data.length() >= 2); // CRC校验码通常位于数据的最后两个字节
	quint16 expectedCRC = qFromBigEndian<quint16>((const uchar*)data.constData() + data.length() - 2);
	quint16 calculatedCRC = calculateCRC(data.left(data.length() - 2));
	return (expectedCRC == calculatedCRC);
}

std::string YTControl::hex_add(const std::string &hex1, const std::string &hex2)
{
	unsigned long long num1 = std::stoull(hex1, nullptr, 16);
	unsigned long long num2 = std::stoull(hex2, nullptr, 16);
	unsigned long long result = num1 + num2;
	std::stringstream ss;
	ss << std::hex << result;
	return ss.str();
}

std::string YTControl::hex_add(std::vector<std::string> &hex1)
{
	unsigned long long result = 0;
	for (int i =0;i < hex1.size();i++)
	{
		unsigned long long num = std::stoull(hex1.at(i), nullptr, 16);
		result += num;
	}
	std::stringstream ss;
	ss << std::hex << result;
	return ss.str();
}
