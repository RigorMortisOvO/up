#pragma once
#pragma execution_character_set("utf-8")

#include <QMainWindow>
#include "ui_CalibrationUI.h"
#include "MyLabel.h"
#include <QMessageBox>
#include <QDebug>
#include <vector>
#include <Eigen/Core>
#include <Eigen/Dense>
#include <QDomElement>

using namespace Eigen;

class CalibrationUI : public QMainWindow
{
	Q_OBJECT

public:
	CalibrationUI(QWidget *parent = nullptr);
	~CalibrationUI();
public:
	MyLabel *m_show_label;
	int img_w = 4192;
	int img_h = 2160;
	int calib_point_count = 0;
	std::vector<cv::Point3f> calib_point_lists;
	//cv::Mat mouse_move_img;
	QString cursie_point_name;
	QString xml_path;
	//cv::solvePnP()

	void InitWidget();
	void InitShowLabel();
	void show_image(cv::Mat show_img);
	bool JudgeIsNull(int pt_index, QString x, QString y, QString z);

	void init_calibration();
	void cal_calibration_param();
	void image_coord_trans_camera_coord(cv::Point3f &point);
	void cal_calibration_param(std::vector<cv::Point3f> image_list, std::vector<cv::Point2f> real_list);

	void init_points(QString xml_path);
	void write_calib_param(Eigen::Matrix<float, 8, 1> calib_param);
	void read_calib_param(QString current_curise_name,Eigen::Matrix<float, 8, 1> &calib_param);

	QString transform_foucus_data(QString foucus_data);
private:
	Ui::CalibrationUIClass ui;
	bool is_press_slot = false;
	
	//Eigen::MatrixXf A(8,8);
	Eigen::Matrix<float, 8, 8> A;
	Eigen::Matrix<float, 8, 1> B;
	Eigen::Matrix<float, 8, 1> C;

	Eigen::Matrix3f cam_param;

signals:
	void is_painter_signal(bool);
	void read_lens_focus_signal();

public slots:
	void on_start_calib_btn_clicked();
	void on_next_point_btn_clicked();
	void on_calib_param_btn_clicked();
	void on_finish_calib_btn_clicked();
	void on_delete_points_btn_clicked();

	void StartPointSlot(QPoint);

	void update_calib_image_slot(QImage image);
	void show_image(QImage myImage);

	void on_read_focus_btn_clicked();
	void read_lens_focus_slot(QString data);

};
