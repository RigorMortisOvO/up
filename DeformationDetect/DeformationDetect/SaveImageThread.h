#pragma once
#include "head.h"
#include <QThread>
#include "Global.h"
#include <QMap>
#include <QDebug>
class SaveImageThread  : public QThread
{
	Q_OBJECT

public:
	SaveImageThread(QObject *parent = nullptr);
	~SaveImageThread();

	bool is_write_srcimg = false;
	cv::Mat src_image;
	void save_src_image(QMap<QString, cv::Mat> image_list);

public slots:
	void save_image_slot(bool save_image);

public:
	void run();
};
