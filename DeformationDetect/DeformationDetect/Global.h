#pragma once
#include <QQueue>
#include "head.h"
#include <QMap>
#include <Eigen/Core>
#include <Eigen/Dense>
#include <QVector>
#include <QPoint>

extern QQueue<QMap<QString,cv::Mat>> simg_save_queue;
extern QString root_path;
extern bool start_save_src_image;
extern bool is_start_detected;
extern std::vector<cv::Point2f> g_src_pts;
extern std::vector<cv::Point2f> g_out_pts;
extern QString g_curve_region_rect[3];
//extern QString g_curve2_region_rect;
//extern QString g_curve3_region_rect;

//初始化巡航点位
extern QString g_init_first_curise_name;
extern Eigen::Matrix<float, 8, 1> current_calib_param;
extern std::vector<cv::Mat> g_infer_images;
extern bool infer_finished_flag; 
extern cv::Mat first_compare_image;
extern bool is_first_image_flag;

struct TransformerData
{
	float x;
	float y;
};
//返回巡航点位
extern std::vector<QMap<QString, TransformerData>> cal_result_data_list;


//绘制所有的矩形
extern  std::vector<QVector<QPoint>> rect_list;
//绘制所有的椭圆
extern std::vector<QVector<QPoint>> ellipse_list;
//绘制所有的矩形
extern  std::vector<QVector<QPoint>> polygon_list;

extern QVector<QPoint> temp_rect;
extern QVector<QPoint> temp_ellipse;
extern QVector<QPoint> temp_polygon;

extern QString python_intput_param;

//界面上显示所有的区域框
extern QMap<QString, QVector<QPoint>> show_all_real_region;

//实时巡航点位名称
extern std::vector<QString> real_curise_name_list;
//实时子区域名称
extern std::vector<QString> real_region_name_list;
////实时巡航点位云台预置位
//extern std::vector<int> real_yuntai_local_list;
////实时巡航点位镜头预置位
//extern std::vector<int> real_lens_local_list;

extern bool sub_window_isopen;

extern double m_scale;
extern double x_move,y_move;
extern QPoint move_pt;

extern const int infer_image_num;

//开始报警数据预警
extern bool is_warnning_flag;

//log
#include <log4cpp/FileAppender.hh>
#include <log4cpp/PatternLayout.hh>
#include <log4cpp/Category.hh>
#include <QCoreApplication>
#ifndef SAVE_LOG
#define SAVE_LOG
void LoggerSave(QString file_and_line, QString log_text);
#endif