#include "WarnningConfig.h"
#include <QtNetwork>

WarnningConfig::WarnningConfig(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	m_pSocket = new QTcpSocket();
	m_pSocket->connectToHost("smtp.qq.com", 25, QTcpSocket::ReadWrite);  //连接163邮箱
	if (!m_pSocket->waitForConnected()) {
		qDebug() << "无法连接到服务器";
	}
	WaitAndReadData();
	//EmitEmai();
}

WarnningConfig::~WarnningConfig()
{}

int WarnningConfig::EmitEmai()
{
	// 创建TCP套接字
	QTcpSocket socket;
	socket.connectToHost("smtp.qq.com", 25);
	if (!socket.waitForConnected()) {
		qWarning() << "无法连接到服务器";
		return 1;
	}

	// 接收服务器返回的欢迎信息
	if (!socket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的欢迎信息";
		return 1;
	}
	qDebug() << socket.readAll();

	// 开始与服务器进行交互
	socket.write("EHLO client\r\n");
	if (!socket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		return 1;
	}
	qDebug() << socket.readAll();

	// 启动TLS加密通道
	socket.write("STARTTLS\r\n");
	if (!socket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		return 1;
	}
	qDebug() << socket.readAll();

	// 建立加密套接字
	QSslSocket sslSocket;
	sslSocket.setProtocol(QSsl::TlsV1_2);
	sslSocket.setSocketDescriptor(socket.socketDescriptor());
	if (!sslSocket.waitForEncrypted()) {
		qWarning() << "无法建立加密通道";
		//return 1;
	}

	// 发送认证信息
	sslSocket.write("AUTH LOGIN\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();

	// 发送用户名和密码
	QByteArray username = m_UserName;
	QByteArray password = m_Password;
	sslSocket.write(username.toBase64() + "\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();
	sslSocket.write(password.toBase64() + "\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();

	// 设置发件人和收件人
	sslSocket.write("MAIL FROM: <2048790004@qq.com>\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();
	sslSocket.write("RCPT TO: <1746745697@qq.com>\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();

	// 开始发送邮件内容
	sslSocket.write("DATA\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();
	sslSocket.write("From: 2048790004@qq.com\r\n");
	sslSocket.write("To: 1746745697@qq.com\r\n");
	sslSocket.write("Subject: Test\r\n");
	sslSocket.write("Date: " + QDateTime::currentDateTime().toString(Qt::RFC2822Date).toUtf8() + "\r\n");
	sslSocket.write("\r\n");
	sslSocket.write("Hello, world!\r\n");
	sslSocket.write(".\r\n");
	if (!sslSocket.waitForReadyRead()) {
		qWarning() << "未能接收到服务器的响应";
		//return 1;
	}
	qDebug() << sslSocket.readAll();

	// 断开连接
	sslSocket.write("QUIT\r\n");
	if (!sslSocket.waitForDisconnected()) {
		qWarning() << "无法断开与服务器的连接";
		return 1;
	}

	return 0;
}

void WarnningConfig::SendData(QByteArray sendIp, QByteArray s_Title, QByteArray s_Content)
{
	
	m_pSocket->write("helo localhost\r\n");
	WaitAndReadData();
	m_pSocket->write("auth login\r\n");
	WaitAndReadData();
	m_pSocket->write(m_UserName.toBase64() + "\r\n");  //写入用户名
	WaitAndReadData();
	m_pSocket->write(m_Password.toBase64() + "\r\n");  //写入密码
	WaitAndReadData();
	m_pSocket->write("mail from: <" + m_UserName + ">\r\n"); //发送的邮箱
	WaitAndReadData();
	m_pSocket->write("rcpt to: <" + sendIp + ">\r\n"); //接收的邮箱
	WaitAndReadData();
	m_pSocket->write("data\r\n");  //开始写入
	WaitAndReadData();
	m_pSocket->write("from:<" + m_UserName + ">\r\n");  //发送名称
	WaitAndReadData();
	m_pSocket->write("to:<" + sendIp + ">");  //接受名称
	WaitAndReadData();
	m_pSocket->write("data\r\n");
	WaitAndReadData();
	m_pSocket->write("Subject:" + s_Title + "\r\n");  //标题
	m_pSocket->write("\r\n");
	m_pSocket->write(s_Content.append("\r\n")); //内容
	m_pSocket->write(".\r\n");
	WaitAndReadData();
	m_pSocket->write("quit\r\n");
	m_pSocket->disconnect();

}

QString WarnningConfig::WaitAndReadData()
{
	m_pSocket->waitForReadyRead(1000);
	m_ReceiverData = m_pSocket->readAll();
	return m_ReceiverData;
}

void WarnningConfig::sendQQMail(const QString &from, const QString &password, const QString &to, const QString &subject, const QString &body)
{
	//QByteArray data;
	//data.append("ehlo localhost\r\n");
	//data.append("auth login\r\n"); // 身份验证
	//// 这里需要将你的QQ邮箱用户名和密码进行base64编码
	//data.append(QString("=%1\r\n").arg(QString("your_qq_username").toBase64()).toUtf8());
	//data.append(QString("=%1\r\n").arg(QString("your_qq_password").toBase64()).toUtf8());
	//data.append("mail from:<").append(from).append(">\r\n");
	//data.append("rcpt to:<").append(to).append(">\r\n");
	//data.append("data\r\n");
	//data.append("subject: ").append(subject).append("\r\n\r\n").append(body).append("\r\n.\r\n");
	//data.append("quit\r\n");

	//QSslSocket *socket = new QSslSocket(this);
	//connect(socket, &QSslSocket::connected, this, [&]() {
	//	socket->write(data);
	//});
	//connect(socket, &QSslSocket::encrypted, this, [&]() {
	//	socket->waitForEncrypted();
	//	socket->waitForReadyRead();
	//	qDebug() << "Response:" << socket->readAll();
	//});
	//connect(socket, &QSslSocket::sslErrors, this, [&](QList<QSslError> errors) {
	//	for (const QSslError &error : errors) {
	//		qDebug() << "SSL Error:" << error.errorString();
	//	}
	//});
	//socket->connectToHostEncrypted("smtp.qq.com", 465);
}

void WarnningConfig::send_email_user(float x_value, float y_value)
{
	//qDebug() << "mail main thread:" << QThread::currentThreadId();
	if (is_warnning_flag)
	{
		if (x_value > thresh || y_value > thresh)
		{
			QtConcurrent::run(this, &WarnningConfig::sent_mul_email_slot);
			//sent_mul_email_slot();
		}
	}
}

void WarnningConfig::on_cancel_btn_clicked()
{
	this->close();
}

void WarnningConfig::on_confirm_btn_clicked()
{
	QString thresh_value = ui.lineEdit->text();
	if (thresh_value.isEmpty())
	{
		QMessageBox::about(nullptr, "报警预置为空", "请输入报警预置！！");
		return;
	}
	thresh = thresh_value.toFloat();
	QString src_name = ui.mail_user->text();
	if (!src_name.contains("@qq.com"))
	{
		QMessageBox::about(nullptr, "接送邮箱地址", "请输入正确的邮箱！！");
		return;
	}
/*
	m_UserName = "1746745697@qq.com";
	m_Password = "ztyxofvngipldaie";
	QByteArray input_data = QByteArray::fromHex(send_data.toLatin1().data());*/
	QString user_name = ui.src_name->text();
	QString user_word = ui.src_word->text();
	if (user_name.isEmpty())
	{
		QMessageBox::about(nullptr, "", "请输入发送人的邮箱！！");
		return;
	}
	if (user_word.isEmpty())
	{
		QMessageBox::about(nullptr, "", "请输入发送人的登录码！！");
		return;
	}
	m_UserName = user_name.toUtf8();
	m_Password = user_word.toUtf8();
	//user_name_list = ui.mail_user->text().split(";");
	//if (user_name_list.size() == 0)
	//{
	//	QMessageBox::about(nullptr, "接送邮箱地址", "请输入发送的邮箱！！");
	//	return;
	//}
	is_warnning_flag = true;
	this->close();
}

void WarnningConfig::sent_mul_email_slot()
{
	//qDebug() << "mail child thread:" << QThread::currentThreadId();
	/*QString name = "1746745697@qq.com";
	QString word = "ipnvezilpxutbahj";*/

	if (!ui.mail_user->text().contains(";"))
	{
		QString receive_name = ui.mail_user->text();
		//qDebug() << receive_name;
		SendData(receive_name.toUtf8(), "报警", "检测位移大于报警阈值位移!!");
		//sendQQMail("1746745697@qq.com", m_Password,receive_name, "报警", "检测位移大于报警阈值位移!!");
	}
	else
	{
		user_name_list = ui.mail_user->text().split(";");
		if (user_name_list.size() == 0)
		{
			QMessageBox::about(nullptr, "接送邮箱地址", "请输入发送的邮箱！！");
			return;
		}

		for (size_t i = 0; i < user_name_list.size(); i++)
		{
			QString receive_name = user_name_list.at(i);
			SendData(receive_name.toLatin1(), "报警", "检测位移大于报警阈值位移!!");
		}
	}

}
