#pragma once
#include <QDateTime>
#include <QThread>
#include <QObject>
#include <QDebug>

class TimeDisplayThread  : public QObject
{
	Q_OBJECT

public:
	TimeDisplayThread(int interval, QObject *parent=nullptr);
	~TimeDisplayThread();
private:
	int interval_;

signals:
	void display_time_signal(QString);

public slots:
	void show_real_time();
};
