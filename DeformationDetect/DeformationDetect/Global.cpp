#include "Global.h"

QQueue<QMap<QString, cv::Mat>> simg_save_queue;
QString root_path = QCoreApplication::applicationDirPath() + "/src_image/";
bool start_save_src_image = false;
bool is_start_detected = true;

//std::vector<cv::KeyPoint> g_src_pts;
//std::vector<cv::KeyPoint> g_out_pts;
std::vector<cv::Point2f> g_src_pts;
std::vector<cv::Point2f> g_out_pts;
QString g_curve_region_rect[3];
//QString g_curve2_region_rect;
//QString g_curve3_region_rect;

QString g_init_first_curise_name;
Eigen::Matrix<float, 8, 1> current_calib_param;
std::vector<cv::Mat> g_infer_images;
bool infer_finished_flag = true;
cv::Mat first_compare_image;
bool is_first_image_flag = false;

std::vector<QMap<QString, TransformerData>> cal_result_data_list;

//绘制所有的矩形
std::vector<QVector<QPoint>> rect_list;
//绘制所有的椭圆
std::vector<QVector<QPoint>> ellipse_list;
//绘制所有的矩形
std::vector<QVector<QPoint>> polygon_list;

QVector<QPoint> temp_rect;
QVector<QPoint> temp_ellipse;
QVector<QPoint> temp_polygon;

QString python_intput_param;
QMap<QString, QVector<QPoint>> show_all_real_region;

//实时巡航点位名称
std::vector<QString> real_curise_name_list;
//实时子区域名称
std::vector<QString> real_region_name_list;
////实时巡航点位云台预置位
//std::vector<int> real_yuntai_local_list;
////实时巡航点位镜头预置位
//std::vector<int> real_lens_local_list;
bool sub_window_isopen = true;

double m_scale = 1.0f;
double x_move = 0.f, y_move = 0.f;
QPoint move_pt;

bool is_warnning_flag = false;

const int infer_image_num = 8;
//log日志
void LoggerSave(QString log_name, QString log_text)
{
	auto file_and_line = QString::number(__LINE__) + " @ " + static_cast<QString>(__FILE__) + "\n\r";

	auto file_path = QCoreApplication::applicationDirPath() + "/" + log_name;
	const QByteArray file_path_array = file_path.toLocal8Bit();
	const char* file_path_data = file_path_array.data();
	log4cpp::FileAppender* appender = new log4cpp::FileAppender("fileAppender", file_path_data, true, 00644);
	log4cpp::PatternLayout* pLayout = new log4cpp::PatternLayout();
	pLayout->setConversionPattern("%d: %p %c %x: %m%n");
	appender->setLayout(pLayout);

	log4cpp::Category& root = log4cpp::Category::getRoot();
	log4cpp::Category& infoCategory = root.getInstance("");
	infoCategory.addAppender(appender);
	infoCategory.setPriority(log4cpp::Priority::INFO);

	log_text = file_and_line + log_text + "\n";
	infoCategory.error(log_text.toLocal8Bit().data());
	log4cpp::Category::shutdown();
}
