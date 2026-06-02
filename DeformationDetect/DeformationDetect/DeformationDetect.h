#pragma once
#pragma execution_character_set("utf-8")
//#include "../../DeformationDetect//DeformationDetect/graphwidget.h"
//QT_CHARTS_USE_NAMESPACE
//background-color: #F1F5F9;
#define QT_CHARTS_USE_NAMESPACE
#include <QtCharts>
#include <QtWidgets/QMainWindow>
#include "DaHengCamera.h"
#include "head.h"
#include "ui_DeformationDetect.h"
#include <QThread>
#include "CalibrationIn.h"
#include "ImageThread.h"
#include "LensUI.h"

#include <QMenu>
#include <QAction>
#include "TimeDisplayThread.h"

#include <QMouseEvent>
#include <QPoint>
#include "MyLabel.h"
#include <QtConcurrent/qtconcurrentrun.h>
#include <QPushButton>
#include "GraphWidget.h"
#include <QStackedWidget>
#include <QSplitter>
#include <QDockWidget>

#include "CalibrationUI.h"
#include "WarnningConfig.h"
#include "LoopDetectConfig.h"
#include "PlayImage.h"
#include "SaveImageThread.h"
#include "AddRegion.h"
#include "AddDefPrePoint.h"
#include "AddPrePoint.h"
#include "TcpClientThread.h"
#include "PointLists.h"
#include <QIcon>
#include <QDomElement>
#include <QCoreApplication>
#include <QFont>
#include <QPointF>
#include <QPoint>
#include <QWheelEvent>
#include <QProcess>
#include "Python.h"
#include <numpy/arrayobject.h>
#include <object.h>
#include "PyModel.h"
#include "ShowLabel.h"
#include "CameraUI.h"
#define CURVE_NUM 3

//#include <QHideEvent>
#include <QWheelEvent>
#include <QImage>
#include <QScrollBar>
struct CHANGEVALUE
{
	QString region1_x = QString::number(0);
	QString region1_y = QString::number(0);

	QString region2_x = QString::number(0);
	QString region2_y = QString::number(0);

	QString region3_x = QString::number(0);
	QString region3_y = QString::number(0);

	//QString region4_x = QString::number(0);
	//QString region4_y = QString::number(0);

	//QString region5_x = QString::number(0);
	//QString region5_y = QString::number(0);

	//QString region6_x = QString::number(0);
	//QString region6_y = QString::number(0);
};
//struct CURVEDATE {
//	QString region_rect;
//	std::vector<cv::KeyPoint> src_pts;
//	std::vector<cv::KeyPoint> out_pts;
//};

class DeformationDetect : public QMainWindow
{
    Q_OBJECT

public:
    DeformationDetect(QWidget *parent = nullptr);
    ~DeformationDetect();
	void hideEvent(QHideEvent *event) override;
	int main_init_w, main_init_h;
	
private:
	//图像处理
	ImageThread* m_image_process;
	QThread* image_process_thread;

	//模型推理
	PyModel *m_model_infer;
	QThread* model_infer_thread;

	//标定
	CalibrationIn m_camera_in_calib;
		
	TimeDisplayThread* m_time_display;
	QThread* m_time_display_thead;

	//画图线程
	QThread *m_curve_thread_list[CURVE_NUM];
	GraphWidget *m_curve_list[CURVE_NUM];
	
	AddRegion m_add_region;
	AddPrePoint *m_add_pre_point;
	AddDefPrePoint m_add_defpre_point;
	PointLists *m_point_lists;

	//轮巡设置
	LoopDetectConfig *m_loop_detect_config;
	//报警设置
	WarnningConfig *m_warnning_config;
	//视频显示
	//PlayImage *m_play_image;
	//QThread *m_play_image_thread;
	
	//保存原图
	SaveImageThread *m_save_image;

	CHANGEVALUE m_show_text;

	//折叠窗口
	QSplitter *m_splitter;
	QDockWidget *m_dock_widget;
	QMenu *m_menu;

	//当前巡航点位
	QString current_curise;
	QString current_point;
	QString xml_data_root_path = QCoreApplication::applicationDirPath() + "/xml_data/";
	//巡航点位子区域
	//std::vector<QString>curise_region_list;
	QMap<QString, std::vector<QString>>curise_region_list;

	//读取巡航点位标定参数
	void read_calib_param(QString current_curise_name, Eigen::Matrix<float, 8, 1> &calib_param);

//状态标志位
public:
	bool is_show_image = true;
	bool is_start_detect = false;
	//QLabel *image_show_lable;
	ShowLabel *image_show_lable;
	QLabel *label_draw;
	bool start_stop_detect = true;

public:
	void init_main_widget();
	bool OpenCamera(std::string camera_mac_name, std::string exposure_time, std::string gain_value);
	bool CloseCamera();

	void ImageRealProcess();
	bool ModelInfer();
	void show_image(QImage image, QLabel *label);
	

	//DaHengCamera* hd_cam;

	int CameraInCalib();

	bool InitSystemFunc();
	bool InitSystemConfig();
	bool InitPrePointManage();
	void InitSplitterWidget();
	void InitTreeWidget();
	
	void mouseMoveEvent(QMouseEvent* event);
	void InitSelectRoi();
	void InitPlayImage();

	bool InitCurveSys();
	bool InitCurveSys1();
	bool InitCurveSys2();
	bool InitCurveSys3();
	bool InitCurveSys4();
	bool InitCurveSys5();
	bool InitCurveSys6();

	void ShowChangeText(CHANGEVALUE show_text);
	
	//后端通信
	CTcpClientThread *m_backend;
	QThread *m_backend_thread;
	void InitBackendTcp();

	int show_image_width, show_image_height;
	void showEvent(QShowEvent *event) override;

private:
    Ui::DeformationDetectClass ui;
	cv::Mat mouse_move_img;
	MyLabel *label_img;
	QLabel *loop_label;
	//QLabel *show_image_label;
	int label_index = 0;
	bool is_loop_model = true;
	QPoint start_point;
	QPoint end_point;
	/*double img_w = 640;
	double img_h = 480;*/
	double img_w = 4192;
	double img_h = 2160;

	int painter_type = 1;
	int region_start_pt_x = 0;
	int region_start_pt_y = 0;
	int region_end_pt_x = 0;
	int region_end_pt_y = 0;

	bool image_widget_resize = false;
	bool show_calib_image = false;

	//标定界面
	/*int img_w = 4192;
	int img_h = 2160;*/
	int calib_point_count = 0;
	std::vector<cv::Point2f> image_pixel_pts{ cv::Point2f(0.0,0.0), cv::Point2f(0.0,0.0) ,cv::Point2f(0.0,0.0) ,cv::Point2f(0.0,0.0) };
	std::vector<cv::Point2f> real_coord_pts;
	std::vector<float> dis_lists{ 0.0,0.0, 0.0, 0.0, 0.0 };
	int current_x = 0, current_y = 0;
	bool open_calib_widget = false;
	Eigen::Matrix<float, 8, 8> A;
	Eigen::Matrix<float, 8, 1> B;
	Eigen::Matrix<float, 8, 1> C;
	void write_calib_param(Eigen::Matrix<float, 8, 1> calib_param);


	//子区域范围点位
	std::vector<cv::Point2f> region_limit_points;
	double label_size_width;
	double label_size_height;

signals:
	void curve_data_show_signal(QString, std::vector<cv::KeyPoint>, std::vector<cv::KeyPoint>);
	
	void pen_isopen_signal(bool);
	void pen_type_signal(PainterType);
	void save_image_signal(bool);
	void is_show_image_signal(bool);

	void send_backend_signal(QString);
	void send_img_signal(QByteArray);
	void add_curise_data_signal(QString, QString, QString);
	void clear_painter_signal();

	void update_image_signal(QImage);
	void update_calib_image_signal(QImage);
	//void send_fitsrt_curve_region(QString);
	/*void send_fitsrt_curve_region(QString);
	void send_second_curve_region(QString);
	void send_third_curve_region(QString);*/
	void read_focus_signal();
	void read_focus_signal(QString);
	void show_curve_signal();
	void clear_widget_signal();
	void clear_curve_signal();

	void update_region_signal(std::vector<QPoint>);
	void update_all_region_signal();
	void invoke_infer_signal();

public slots:

	void show_image(QImage image);
	void show_image_thread(QImage image);
	void show_mat_image(cv::Mat image, QLabel *label);
	void painter_play_image(QImage image, std::vector<QPointF> src_pts, std::vector<QPointF>out_pts);
	void painter_play_image(QImage image);
	void MaxMinWidget();

	void on_lens_control_clicked();
	void on_camera_calib_clicked();
	void on_snap_image_clicked();
	void on_save_data_clicked();
	void on_camera_config_clicked();
	int on_open_camera_clcked();

	void display_time_slot(QString time);


	//图像选取ROI区域
	void StartPointSlot(QPoint p);
	void StopPointSlot(QPoint p);
	void ReleasePointSlot(QPoint p);
	void PointTextChangeSlot(QString);
	void RgihtMouseSlot();
	void RgihtPolygonMouseSlot(QVector<QPointF> pts);

	void on_add_pre_point_btn_clicked();
	void on_add_defpre_point_btn_clicked();
	void open_pre_piont_lists();

	//设置
	void loop_detect_config();
	void warnning_config();

	//模式选择
	void ModelSelect(int index);

	//选择绘制区域
	void on_paint_polygon_btn_clicked();
	void on_paint_ellipse_btn_clicked();
	void on_paint_rect_btn_clicked();
	void on_paint_line_btn_clicked();
	void on_paint_delete_btn_clicked();
	void on_add_feture_point_btn_clicked();
	void start_close_add_region_detect_thread_slot();

	void display_curve_slot();
	bool update_curise_region();
	void updata_cureve_name();
	void painter_all_region();
	//解析python模型输入参数
	void python_ansys_param(QString &input_param);

	void show_tansformer_value_slot(int curve_index, float x_value, float y_value);

	void start_detect_thread_solt();

	void on_send_tcpdata_btn_clicked();

	void on_show_curve_widget_btn_clicked();

	//树形点击事件
	void checkself(QTreeWidgetItem* item, int index);
	void popMenu(const QPoint&);
	void deleteItem();
	//void mousePressEvent(QMouseEvent* event);
	void userClicked();

	//read and write xml data
	void WriteXmlData();
	void WriteCruiseData();
	void ReadXmlData();
	void ReadCruiseData();

	void add_curise_data_slot(QString curise_name, QString yuntai_point,QString lens_point);
	void updata_tree_curise_data(QString curise_name);
	void update_tree_curise_slot(QString curise_name);
	QString init_tree_curise_region(QString curise_name);
	void update_tree_curise_region(QString curise_name, QString region_name);
	void reduce_tree_curise_slot(QString curise_name);

	void add_pre_curise_point_slot(QString curise_name, QString point);

	//增加子区域
	void on_pushButton_clicked();
	void init_curise_xml_file(QString xml_data);
	void make_curise_xml_file(QString xml_data);
	void add_curise_region(QString region_name);

	//区域点击，显示曲线
	bool region_clicked_cureve_show(QString curise_name, QString region_name,QString &region_rect);

	//读取焦距
	void read_lens_focus_slot();
	void read_lens_focus_slot(QString);

	//区域实时标定
	void on_start_calib_btn_clicked();
	void on_calib_param_btn_clicked();
	void on_finish_calib_btn_clicked();
	void on_delete_points_btn_clicked();
	void delete_all_calib();
	void on_exist_calib_btn_clicked();

	void  on_add_first_point_btn_clicked();
	void  on_add_second_point_btn_clicked();
	void  on_add_third_point_btn_clicked();
	void  on_add_fourth_point_btn_clicked();

	void cal_calibration_param(std::vector<cv::Point2f> image_list, std::vector<cv::Point2f> real_list);

	//开始推理
	void start_infer_slot();
	void update_curve_show_slot();

	void resizeEvent(QResizeEvent *event);

	//检测按钮
	void on_detect_btn_clicked();
};
