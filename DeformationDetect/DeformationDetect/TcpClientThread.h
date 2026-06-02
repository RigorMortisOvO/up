#ifndef TCPCLIENTTHREAD_H
#define TCPCLIENTTHREAD_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <QNetworkProxy>
#include <QElapsedTimer>
#include <QDateTime>

class CTcpClientThread : public QObject
{
    Q_OBJECT
public:
    explicit CTcpClientThread(
            QString id,
            QString ip,
            unsigned short port,
            QObject *parent = nullptr);
    ~CTcpClientThread();
    inline bool isConnected(){ return m_is_connected; }

private:
    // socket attribute
    QString m_id;
    QString m_hostIP;
    unsigned short m_port;
    QTcpSocket *m_pSocket;
    // status
    bool m_is_connected;
    // timer for connection
	QTimer *m_timer;
	//QTimer *penma_timer;

private:
    void init();
    bool connectHost();
    //bool sendMsg();
	float hex_to_float(unsigned char bytes[]);
	int  recive_num = 0;


signals:
    void signalConnected(QString);
    void signalMsgRevieved(QString);
    void signalMsgWritten(QString, qint64);
    void signalDisconnected(QString);

	void connect_signal(bool);


public slots:
    void onConnected();
    void onRecieved();
    void onSend(QString msg);
    void onWritten(qint64 bytes);
    void onDisconnected();
    void onTimeOut();
    // start
    void onStarted();
    // quit
    void deleteLater();
    void release();

	void send_tcp_data(QString data);
	
	void send_img_data(QByteArray data);


};

#endif // TCPCLIENTTHREAD_H
