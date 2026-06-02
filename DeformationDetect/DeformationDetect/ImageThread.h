#pragma once
#include "DaHengCamera.h"
#include <QObject>
#include <QImage>
#include <QThread>
#include "Global.h"
#include <QDateTime>
#include <QMap>
#include "QDebug"
//model
#include "ModelInfer/super_point.h"
#include "ModelInfer/xfeat.h"
#include <QDateTime>
#include <QTimer>
#include "ModelInfer/super_glue.h"
#include "ModelInfer/light_glue.h"
#include <QMutex>
#include <QMessageBox>
#include <QPointF>
#include <QDir>
//#include "Python.h"
//#include <numpy/arrayobject.h>
//#include <object.h>

class ImageThread  : public QObject
{
	Q_OBJECT

public:
	ImageThread(QObject *parent=nullptr);
	~ImageThread();

public:
	bool InitCamera(std::string camera_mac_name, std::string exposure_time, std::string gain_value);
	DaHengCamera* dh_cam;
	bool is_show_image = true;
	QMutex m_mutex;

	bool InitModel();
	void image_infer(cv::Mat image0, cv::Mat image1, std::vector<cv::KeyPoint> &final_keypoint1, std::vector<cv::KeyPoint> &final_keypoint2, float &maxdis);

	void PaintFeaturePoints(cv::Mat &out_image, std::vector<QPointF> input_points);

	QTimer *m_timer;

	string method;
	SuperPoint *newsuperpoint = nullptr;
	SuperPoint *newsuperpoint2 = nullptr;
	SuperGlue *superglue = nullptr;
	LightGlue *lightglue = nullptr;
	XFeat *xfeat = nullptr;

	std::vector<QPointF> src_match_pts;
	std::vector<QPointF> out_match_pts;
	cv::Mat image0;

	//本地图像数据
	QStringList image_filters;
	bool camera_is_open = false;

	//重定位移动12次
	int trans_num = 0;
	bool is_first_trans = true;
	int m_send_count = 0;

signals:
	void show_real_image_signal(QImage, std::vector<QPointF>, std::vector<QPointF>);
	//void show_real_image_signal(QImage);
	void start_infer_signal();

public slots:
	void ImageProcess();
	void CloseCamera();
	void is_show_image_slot(bool show_image);

	void ImageProcessTimer();
	bool transform_12();
	
	void SendData();
};
