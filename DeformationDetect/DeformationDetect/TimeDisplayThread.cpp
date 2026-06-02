#include "TimeDisplayThread.h"

TimeDisplayThread::TimeDisplayThread(int interval, QObject *parent)
	: QObject(parent)
{
	interval_ = interval;
}

TimeDisplayThread::~TimeDisplayThread()
{}

void TimeDisplayThread::show_real_time()
{
	//qDebug() << "child2 thread:" << QThread::currentThreadId();

	while (true)
	{
		QString currect_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
		emit display_time_signal(currect_time);
		QThread::msleep(interval_);
	}

}

