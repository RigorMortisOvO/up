#include "TcpClientThread.h"

#include <QThread>
#include <QDebug>

#pragma execution_character_set("utf-8")

#define TCP_CONNECT_TIMEOUT 30

CTcpClientThread::CTcpClientThread(QString id,
	QString ip,
	unsigned short port,
	QObject *parent)
{
	// init the members
	m_id = id;
	m_hostIP = ip;
	m_port = port;
	m_is_connected = false;
}

CTcpClientThread::~CTcpClientThread()
{
}

bool CTcpClientThread::connectHost()
{
	m_pSocket->abort();
	//m_pSocket->setProxy(QNetworkProxy::NoProxy);
	m_pSocket->connectToHost(m_hostIP, m_port, QAbstractSocket::ReadWrite, QAbstractSocket::IPv4Protocol);
	if (!m_pSocket->waitForConnected(TCP_CONNECT_TIMEOUT)) {
		/*qDebug() << QString(tr("线程 ")) << QThread::currentThreadId()
				 << QString(tr("连接 %1(%2) 服务器失败...")).arg(m_hostIP).arg(m_port);*/
		if (!m_timer->isActive()) {
			m_timer->start(TCP_CONNECT_TIMEOUT);
		}
		return false;
	}

	qDebug() << QString(tr("线程 ")) << QThread::currentThreadId()
		<< QString(tr("连接 %1(%2) 服务器成功...")).arg(m_hostIP).arg(m_port);
	return true;
}

float CTcpClientThread::hex_to_float(unsigned char bytes[])
{
	//unsigned char bytes[] = { 0xC2, 0xF5, 0x33, 0x33 };

	uint32_t x = bytes[0];
	//for (int i = 1; i < std::size(bytes); ++i) x = (x << 8) | bytes[i];
	for (int i = 1; i < 4; ++i) x = (x << 8) | bytes[i];

	static_assert(sizeof(float) == sizeof(uint32_t), "Float and uint32_t size dont match. Check another int type");

	float f{};
	memcpy(&f, &x, sizeof(x));
	// or since C++20 if available: float f = std::bit_cast<float>(x)

	//qDebug() << f;
	return f;
}

void CTcpClientThread::onConnected()
{
	m_timer->stop();
	m_is_connected = true;
	emit connect_signal(true);
	//emit signalConnected(m_id);
}

void CTcpClientThread::onRecieved()
{

	QByteArray buffer = m_pSocket->readAll();
	//qDebug() << buffer;
	QString msg = QString(buffer);
	QString data = buffer.toHex(' ').data();
	emit signalMsgRevieved(data);

}

void CTcpClientThread::onSend(QString msg)
{
	QByteArray input_data = QByteArray::fromHex(msg.toLatin1().data());
	if (m_is_connected) {
		// m_pSocket->write(msg.toUtf8());
		m_pSocket->write(input_data);
	}
}

void CTcpClientThread::onWritten(qint64 bytes)
{
	emit signalMsgWritten(m_id, bytes);
	//qDebug() << QString(tr("已经发送 %1 字节...")).arg(bytes);
}

void CTcpClientThread::onDisconnected()
{
	//emit signClearMap();
	m_timer->start(TCP_CONNECT_TIMEOUT);
	m_is_connected = false;
	emit connect_signal(false);
	//emit signalDisconnected(m_id);
}

void CTcpClientThread::onTimeOut()
{
	if (!m_is_connected) {
		/* qDebug() << QString(tr("线程 ")) << QThread::currentThreadId()
				  << QString(tr(" 重新连接服务器 %1(%2)...")).arg(m_hostIP).arg(m_port);*/
		connectHost();
	}
}

void CTcpClientThread::init()
{
	// establish the object
	QNetworkProxyFactory::setUseSystemConfiguration(false);
	m_pSocket = new QTcpSocket();
	m_pSocket->setProxy(QNetworkProxy::NoProxy);
	connect(m_pSocket, SIGNAL(connected()), this, SLOT(onConnected()));
	connect(m_pSocket, SIGNAL(readyRead()), this, SLOT(onRecieved()));
	connect(m_pSocket, SIGNAL(bytesWritten(qint64)), this, SLOT(onWritten(qint64)));
	connect(m_pSocket, SIGNAL(disconnected()), this, SLOT(onDisconnected()));

	// for re-connection
	m_timer = new QTimer();
	m_timer->setTimerType(Qt::PreciseTimer);
	connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimeOut()));

	// connect host
	connectHost();
}

void CTcpClientThread::onStarted()
{
	init();
}

void CTcpClientThread::deleteLater()
{
	release();
}

void CTcpClientThread::release()
{
	//disconnected and delete tcp client object
	if (m_pSocket != nullptr) {
		if (m_is_connected) {
			m_pSocket->disconnectFromHost();
		}
		delete m_pSocket;
		m_pSocket = nullptr;
	}

	// delete timer
	if (m_timer != nullptr) {
		m_timer->stop();
		delete m_timer;
		m_timer = nullptr;
	}
}

void CTcpClientThread::send_tcp_data(QString data)
{
	onSend(data);
}

void CTcpClientThread::send_img_data(QByteArray data)
{
	if (m_is_connected) {
		// m_pSocket->write(msg.toUtf8());
		m_pSocket->write(data);
	}
}


