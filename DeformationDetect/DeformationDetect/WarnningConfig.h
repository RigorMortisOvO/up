#pragma once
#pragma execution_character_set("utf-8")
#include <QDialog>
#include "ui_WarnningConfig.h"

#include <QtCore/QDebug>
#include <QtNetwork/QTcpSocket>
#include <QtNetwork/QSslSocket>
#include <QtNetwork/QHostInfo>
#include <QByteArray>
#include <QMessageBox>
#include <QtConcurrent/qtconcurrentrun.h>
#include "Global.h"

#include <QSslSocket>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>

class WarnningConfig : public QDialog
{
	Q_OBJECT

public:
	WarnningConfig(QWidget *parent = nullptr);
	~WarnningConfig();
	void closeEvent(QCloseEvent *event) override {
		sub_window_isopen = true;
		QWidget::closeEvent(event);
	}

	void send_email_user(float x_value, float y_value);

private:
	Ui::WarnningConfigClass ui;

	int EmitEmai();
	void SendData(QByteArray sendIp, QByteArray s_Title, QByteArray s_Content);
	QString WaitAndReadData();
	void sendQQMail(const QString &from, const QString &password, const QString &to, const QString &subject, const QString &body);
	
	QByteArray m_UserName = "";
	QByteArray m_Password = "";
	QTcpSocket * m_pSocket = nullptr;
	QString m_ReceiverData = "";
	QStringList user_name_list;
	float thresh = 0.0;

public slots:
	void on_cancel_btn_clicked();
	void on_confirm_btn_clicked();
	void sent_mul_email_slot();
};
