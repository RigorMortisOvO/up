#include "SaveImageThread.h"

SaveImageThread::SaveImageThread(QObject *parent)
	: QThread(parent)
{}

SaveImageThread::~SaveImageThread()
{}

void SaveImageThread::save_src_image(QMap<QString, cv::Mat> image_list)
{
	QList<QString> key_list = image_list.keys();
	if (key_list.size() == 0)
	{
		return;
	}
	try
	{
		for (int i = 0; i < key_list.size(); i++)
		{
			cv::Mat image = image_list[key_list[i]];
			cv::imwrite(key_list[i].toStdString(), image);							
		}
	}
	catch (const std::exception& e)
	{
		/*LoggerSave("system.log", e.what());*/
	}
}

void SaveImageThread::save_image_slot(bool save_image)
{
	is_write_srcimg = save_image;
}

void SaveImageThread::run()
{
	try
	{
		while (!isInterruptionRequested())

		{
			while (simg_save_queue.isEmpty())
			{
				msleep(100);
			}
			if (!simg_save_queue.isEmpty())
			{
				if (is_write_srcimg)
				{
					QMap<QString, cv::Mat> simg_save = simg_save_queue.dequeue();
					save_src_image(simg_save);
				}
			}
			QThread::msleep(50);
		}
	}

	catch (const std::exception& e)
	{
		//LoggerSave("system.log", e.what());
	}

}
