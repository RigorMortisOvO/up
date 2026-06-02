#include "CalibrationUI.h"

CalibrationUI::CalibrationUI(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	InitShowLabel();
	InitWidget();
	init_calibration();

	xml_path = "./Cruise.xml";
	connect(ui.comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onAlgComboxSelect(int)));
	init_points(xml_path);
	cursie_point_name = ui.comboBox->currentText();
}

CalibrationUI::~CalibrationUI()
{}

void CalibrationUI::InitWidget()
{
	/*ui.lineEdit_2->setReadOnly(true);
	ui.lineEdit_3->setReadOnly(true);
	ui.lineEdit_8->setReadOnly(true);
	ui.lineEdit_9->setReadOnly(true);
	ui.lineEdit_11->setReadOnly(true);
	ui.lineEdit_12->setReadOnly(true);
	ui.lineEdit_14->setReadOnly(true);
	ui.lineEdit_15->setReadOnly(true);*/

	ui.next_point_btn->setEnabled(false);
	ui.calib_param_btn->setEnabled(false);
	ui.finish_calib_btn->setEnabled(false);
	ui.delete_points_btn->setEnabled(false);
}

void CalibrationUI::InitShowLabel()
{
	PainterType painter_tpye = PainterType::P_Point;
	m_show_label = new MyLabel(painter_tpye);
	QSizePolicy size_policy = QSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
	m_show_label->setSizePolicy(size_policy);
	//关联开始坐标的信号
	connect(m_show_label, SIGNAL(StartPointSignal(QPoint)),
		this, SLOT(StartPointSlot(QPoint)));

	//关联结束坐标的信号
	connect(m_show_label, SIGNAL(StopPointSignal(QPoint)),
		this, SLOT(StopPointSlot(QPoint)));

	connect(this, SIGNAL(is_painter_signal(bool)),
		m_show_label, SLOT(is_painter_slot(bool)));

	m_show_label->setStyleSheet("border:1px solid rgb(0, 255, 0)");
	ui.verticalLayout->addWidget(m_show_label);
}

void CalibrationUI::show_image(cv::Mat image)
{
	QImage my_image;
	if (image.channels() > 1)
	{
		my_image = QImage((const unsigned char*)(image.data), image.cols, image.rows, QImage::Format_RGB888);
	}
	else
	{
		my_image = QImage((const unsigned char*)(image.data), image.cols, image.rows, QImage::Format_Indexed8);
	}
	my_image = my_image.rgbSwapped();
	my_image = (my_image).scaled(m_show_label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	m_show_label->setPixmap(QPixmap::fromImage(my_image));
	m_show_label->setScaledContents(true); // 确保图像缩放以填满标签
}

void CalibrationUI::on_read_focus_btn_clicked()
{
	emit read_lens_focus_signal();
}

void CalibrationUI::read_lens_focus_slot(QString data)
{
	//qDebug() << "dfaoigd:" << data;
	if (data.size()>14)
	{
		QMessageBox::about(nullptr, "读取相机焦距", "相机焦距获取错误，请重新获取！！");
		return;
	}
	QString head = data.left(8);
	if (head != "ff01005d")
	{
		return;
	}
	
	ui.lineEdit->setText(transform_foucus_data(data));
}


bool CalibrationUI::JudgeIsNull(int pt_index, QString x, QString y, QString z)
{
	if (x.isEmpty() && y.isEmpty() && z.isEmpty())
	{
		QMessageBox::about(nullptr, "特征点坐标", "请选择第" + QString::number(pt_index) + "个点坐标！！");
		return false;
	}
	if (x.isEmpty() || x.isNull())
	{
		QMessageBox::about(nullptr, "特征点坐标", "请选择X坐标！！");
		return false;
	}
	if (y.isEmpty() || y.isNull())
	{
		QMessageBox::about(nullptr, "特征点坐标", "请选择Y坐标！！");
		return false;
	}
	if (z.isEmpty() || z.isNull())
	{
		QMessageBox::about(nullptr, "特征点坐标", "请输入Z坐标！！");
		return false;
	}
	return true;
}

void CalibrationUI::init_calibration()
{
	cam_param(0, 0) = 400.0;
	cam_param(0, 1) = 0;
	cam_param(0, 2) = 2096.0;
	cam_param(1, 0) = 0;
	cam_param(1, 1) = 400.0;
	cam_param(1, 2) = 1080.0;
	cam_param(2, 0) = 0;
	cam_param(2, 1) = 0;
	cam_param(2, 2) = 1;
}

void CalibrationUI::cal_calibration_param()
{
	cv::Point2f pt[4];
	cv::Point2f pt_c, pt_w;
	for (int i = 0; i < 8; i += 2)
	{
		/*cv::Point2f pt_c, pt_w;*/
		if (i == 0)
		{
			pt_c.x = 490; pt_c.y = 897;
			pt_w.x = -63.5; pt_w.y = -331.1;
		}
		if (i == 2)
		{
			pt_c.x = 1299; pt_c.y = 911;
			pt_w.x = 530.6; pt_w.y = -329.4;
		}
		if (i == 4)
		{
			pt_c.x = 1443; pt_c.y = 265;
			pt_w.x = 528.9; pt_w.y = 266.3;
		}
		if (i == 6)
		{
			pt_c.x = 394; pt_c.y = 237;
			pt_w.x = -68.3; pt_w.y = 264.9;
		}
		A(i, 0) = (float)pt_w.x; A(i + 1, 0) = (float)0.0;
		A(i, 1) = (float)pt_w.y; A(i + 1, 1) = (float)0.0;
		A(i, 2) = (float)1.0; A(i + 1, 2) = (float)0.0;
		A(i, 3) = (float)0.0; A(i + 1, 3) = (float)pt_w.x;
		A(i, 4) = (float)0.0; A(i + 1, 4) = (float)pt_w.y;
		A(i, 5) = (float)0.0; A(i + 1, 5) = (float)1.0;
		A(i, 6) = (float)-pt_c.x*pt_w.x; A(i + 1, 6) = (float)-pt_c.y*pt_w.x;
		A(i, 7) = (float)-pt_c.x*pt_w.y; A(i + 1, 7) = (float)-pt_c.y*pt_w.y;

		B(i, 0) = (float)pt_c.x; B(i + 1, 0) = (float)pt_c.y;
		//qDebug() << A(i, 0) << A(i, 1) << A(i, 2) << A(i, 3) << A(i, 4) << A(i, 5) << A(i, 6) << A(i, 7);
		//qDebug() << A(i + 1, 0) << A(i + 1, 1) << A(i + 1, 2) << A(i + 1, 3) << A(i + 1, 4) << A(i + 1, 5) << A(i + 1, 6) << A(i + 1, 7);

	}
	C = A.colPivHouseholderQr().solve(B);
	//C = A.inverse() * B;
	//qDebug() << A(0, 0) << A(1, 0) << A(2, 0) << A(3, 0) << A(4, 0) << A(5, 0) << A(6, 0) << A(7, 0);
	//qDebug() << C(0, 0) << C(1, 0) << C(2, 0) << C(3, 0) << C(4, 0) << C(5, 0) << C(6, 0) << C(7, 0);
	//C(1, 0) = -3.492;
	Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;
	cv::Point temp_pt_c(1443, 265);
	D(0, 0) = (float)(C(0, 0) - temp_pt_c.x*C(6, 0));
	D(0, 1) = (float)(C(1, 0) - temp_pt_c.x*C(7, 0));
	D(1, 0) = (float)(C(3, 0) - temp_pt_c.y*C(6, 0));
	D(1, 1) = (float)(C(4, 0) - temp_pt_c.y*C(7, 0));

	E(0, 0) = (float)(temp_pt_c.x - C(2, 0));
	E(1, 0) = (float)(temp_pt_c.y - C(5, 0));

	F = D.colPivHouseholderQr().solve(E);
	//qDebug() << F(0, 0) << F(1, 0);
}

void CalibrationUI::cal_calibration_param(std::vector<cv::Point3f> image_list, std::vector<cv::Point2f> real_list)
{
	cv::Point2f pt_c, pt_w;
	for (int i = 0; i < 8; i += 2)
	{
		/*cv::Point2f pt_c, pt_w;*/
		if (i == 0)
		{
			pt_c.x = image_list.at(0).x; pt_c.y = image_list.at(0).y;
			pt_w.x = real_list.at(0).x; pt_w.y = real_list.at(0).y;
		}
		if (i == 2)
		{
			pt_c.x = image_list.at(1).x; pt_c.y = image_list.at(1).y;
			pt_w.x = real_list.at(1).x; pt_w.y = real_list.at(1).y;
		}
		if (i == 4)
		{
			pt_c.x = image_list.at(2).x; pt_c.y = image_list.at(2).y;
			pt_w.x = real_list.at(2).x; pt_w.y = real_list.at(2).y;
		}
		if (i == 6)
		{
			pt_c.x = image_list.at(3).x; pt_c.y = image_list.at(3).y;
			pt_w.x = real_list.at(3).x; pt_w.y = real_list.at(3).y;
		}
		A(i, 0) = (float)pt_w.x; A(i + 1, 0) = (float)0.0;
		A(i, 1) = (float)pt_w.y; A(i + 1, 1) = (float)0.0;
		A(i, 2) = (float)1.0; A(i + 1, 2) = (float)0.0;
		A(i, 3) = (float)0.0; A(i + 1, 3) = (float)pt_w.x;
		A(i, 4) = (float)0.0; A(i + 1, 4) = (float)pt_w.y;
		A(i, 5) = (float)0.0; A(i + 1, 5) = (float)1.0;
		A(i, 6) = (float)-pt_c.x*pt_w.x; A(i + 1, 6) = (float)-pt_c.y*pt_w.x;
		A(i, 7) = (float)-pt_c.x*pt_w.y; A(i + 1, 7) = (float)-pt_c.y*pt_w.y;

		B(i, 0) = (float)pt_c.x; B(i + 1, 0) = (float)pt_c.y;
		//qDebug() << A(i, 0) << A(i, 1) << A(i, 2) << A(i, 3) << A(i, 4) << A(i, 5) << A(i, 6) << A(i, 7);
		//qDebug() << A(i + 1, 0) << A(i + 1, 1) << A(i + 1, 2) << A(i + 1, 3) << A(i + 1, 4) << A(i + 1, 5) << A(i + 1, 6) << A(i + 1, 7);

	}
	for (int i = 0;i< real_list.size();i++)
	{
		qDebug() << real_list.at(i).x << "  " << real_list.at(i).y;
	}
	C = A.colPivHouseholderQr().solve(B);
	qDebug() << C(0, 0) << C(1, 0) << C(2, 0) << C(3, 0) << C(4, 0) << C(5, 0) << C(6, 0) << C(7, 0);


	/*Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;

	for (int j = 0;j<image_list.size();j++)
	{
		D(0, 0) = (float)(C(0, 0) - calib_point_lists.at(j).x*C(6, 0));
		D(0, 1) = (float)(C(1, 0) - calib_point_lists.at(j).x*C(7, 0));
		D(1, 0) = (float)(C(3, 0) - calib_point_lists.at(j).y*C(6, 0));
		D(1, 1) = (float)(C(4, 0) - calib_point_lists.at(j).y*C(7, 0));

		E(0, 0) = (float)(calib_point_lists.at(j).x - C(2, 0));
		E(1, 0) = (float)(calib_point_lists.at(j).y - C(5, 0));

		F = D.colPivHouseholderQr().solve(E);
		qDebug() << F(0, 0) << F(1, 0);
	}*/

	write_calib_param(C);
	Eigen::Matrix<float, 8, 1> calib_param;
	read_calib_param(cursie_point_name, calib_param);
	
	Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;

	for (int j = 0;j<image_list.size();j++)
	{
		D(0, 0) = (float)(calib_param(0, 0) - calib_point_lists.at(j).x*calib_param(6, 0));
		D(0, 1) = (float)(calib_param(1, 0) - calib_point_lists.at(j).x*calib_param(7, 0));
		D(1, 0) = (float)(calib_param(3, 0) - calib_point_lists.at(j).y*calib_param(6, 0));
		D(1, 1) = (float)(calib_param(4, 0) - calib_point_lists.at(j).y*calib_param(7, 0));

		E(0, 0) = (float)(calib_point_lists.at(j).x - calib_param(2, 0));
		E(1, 0) = (float)(calib_point_lists.at(j).y - calib_param(5, 0));

		F = D.colPivHouseholderQr().solve(E);
		qDebug() << F(0, 0) << F(1, 0);
	}
}

void CalibrationUI::image_coord_trans_camera_coord(cv::Point3f &point)
{
	float m_fouse = ui.lineEdit->text().toFloat();
	cam_param(0, 0) = cam_param(0, 1)*m_fouse;
	cam_param(1, 1) = cam_param(0, 1)*m_fouse;
	Eigen::Matrix<float, 3, 1>A, B;
	A(0, 0) = point.z*point.x;
	A(1, 0) = point.z*point.y;
	A(2, 0) = point.z;
	B = cam_param.colPivHouseholderQr().solve(A);

	point.x = A(0, 0);
	point.y = A(1, 0);
	point.z = A(2, 0);
}

void CalibrationUI::on_start_calib_btn_clicked()
{
	//Eigen::Matrix<float, 8, 1> calib_param;
	//read_calib_param(cursie_point_name, calib_param);

	QString region_name = ui.comboBox->currentText();
	if (region_name.isEmpty())
	{
		QMessageBox::about(nullptr, "巡航点位", "请输入标定巡航点位名称！！");
		return;
	}
	QString focue_len = ui.lineEdit->text();
	if (focue_len.isEmpty())
	{
		QMessageBox::about(nullptr, "巡航点位", "请输入标定巡航点位焦距！！");
		return;
	}
	//emit is_painter_signal(true);
	//mouse_move_img = cv::imread("C:/Users/Admin/Desktop/image(0725)/Pic_20240725175941432.bmp");
	//img_w = mouse_move_img.cols;
	//img_h = mouse_move_img.rows;
	//show_image(mouse_move_img);
	ui.next_point_btn->setEnabled(true);
	ui.calib_param_btn->setEnabled(true);
	ui.finish_calib_btn->setEnabled(true);
	ui.delete_points_btn->setEnabled(true);
	emit is_painter_signal(true);

}

void CalibrationUI::on_next_point_btn_clicked()
{
	/*if (calib_point_count == 0)
	{
		QMessageBox::about(nullptr, "特征点", "请选取特征点！！");
		return;
	}*/
	is_press_slot = true;
	//emit is_painter_signal(true);
	cv::Point3f temp_point;
	if (calib_point_lists.size() == 0)
	{
		QString point_x = ui.lineEdit_2->text();
		QString point_y = ui.lineEdit_3->text();
		QString point_z = ui.lineEdit_4->text();
		if (JudgeIsNull(1, point_x, point_y, point_z))
		{
			temp_point.x = point_x.toFloat();
			temp_point.y = point_y.toFloat();
			temp_point.z = point_z.toFloat();
			calib_point_lists.push_back(temp_point);
			ui.next_point_btn->setText("添加第二个点");
		}
	}
	if (calib_point_lists.size() == 1)
	{
		QString point_x = ui.lineEdit_8->text();
		QString point_y = ui.lineEdit_9->text();
		QString point_z = ui.lineEdit_10->text();
		if (JudgeIsNull(2, point_x, point_y, point_z))
		{
			temp_point.x = point_x.toFloat();
			temp_point.y = point_y.toFloat();
			temp_point.z = point_z.toFloat();
			calib_point_lists.push_back(temp_point);
			ui.next_point_btn->setText("添加第三个点");
		}
	}
	if (calib_point_lists.size() == 2)
	{
		QString point_x = ui.lineEdit_11->text();
		QString point_y = ui.lineEdit_12->text();
		QString point_z = ui.lineEdit_13->text();
		if (JudgeIsNull(3, point_x, point_y, point_z))
		{
			temp_point.x = point_x.toFloat();
			temp_point.y = point_y.toFloat();
			temp_point.z = point_z.toFloat();
			calib_point_lists.push_back(temp_point);
			ui.next_point_btn->setText("添加第四个点");
		}
	}
	if (calib_point_lists.size() == 3)
	{
		QString point_x = ui.lineEdit_14->text();
		QString point_y = ui.lineEdit_15->text();
		QString point_z = ui.lineEdit_16->text();
		if (JudgeIsNull(4, point_x, point_y, point_z))
		{
			temp_point.x = point_x.toFloat();
			temp_point.y = point_y.toFloat();
			temp_point.z = point_z.toFloat();
			calib_point_lists.push_back(temp_point);
			ui.next_point_btn->setText("点添加完成");
			ui.next_point_btn->setEnabled(false);
			is_press_slot = true;
			emit is_painter_signal(true);
		}
	}
}

void CalibrationUI::on_calib_param_btn_clicked()
{
	if (calib_point_lists.size() < 4)
	{
		QMessageBox::about(nullptr, "标定点数", "标定点数少于4，请继续选择标定点！！");
		return;
	}
	float x1 = 0.0, x2 = 0.0, x3, x4, y1 = 0, y2, y3, y4;
	//cv::Point2f pt1(0, 0), pt2, pt3, pt4;
	y2 = std::sqrtf(pow(calib_point_lists.at(0).x - calib_point_lists.at(1).x, 2) +
		pow(calib_point_lists.at(0).y - calib_point_lists.at(1).y, 2) +
		pow(calib_point_lists.at(0).z - calib_point_lists.at(1).z, 2));

	float L3_1 = pow(calib_point_lists.at(0).x - calib_point_lists.at(2).x, 2) +
		pow(calib_point_lists.at(0).y - calib_point_lists.at(2).y, 2) +
		pow(calib_point_lists.at(0).z - calib_point_lists.at(2).z, 2);

	float L3_2 = pow(calib_point_lists.at(1).x - calib_point_lists.at(2).x, 2) +
		pow(calib_point_lists.at(1).y - calib_point_lists.at(2).y, 2) +
		pow(calib_point_lists.at(1).z - calib_point_lists.at(2).z, 2);
	y3 = (L3_1 - L3_2 + y2 * y2) / (2 * y2);
	x3 = std::sqrt(L3_1 - y3 * y3);

	float L4_1 = pow(calib_point_lists.at(0).x - calib_point_lists.at(3).x, 2) +
		pow(calib_point_lists.at(0).y - calib_point_lists.at(3).y, 2) +
		pow(calib_point_lists.at(0).z - calib_point_lists.at(3).z, 2);

	float L4_2 = pow(calib_point_lists.at(1).x - calib_point_lists.at(3).x, 2) +
		pow(calib_point_lists.at(1).y - calib_point_lists.at(3).y, 2) +
		pow(calib_point_lists.at(1).z - calib_point_lists.at(3).z, 2);
	y4 = (L4_1 - L4_2 + y2 * y2) / (2 * y2);
	x4 = std::sqrt(L4_1 - y4 * y4);

	cv::Point2f pt1(x1, y1), pt2(x2, y2), pt3(x3, y3), pt4(x4, y4);
	std::vector<cv::Point2f>real_pts;
	real_pts.push_back(pt1);
	real_pts.push_back(pt2);
	real_pts.push_back(pt3);
	real_pts.push_back(pt4);

	cal_calibration_param(calib_point_lists, real_pts);
	qDebug() << " start calib";
}

void CalibrationUI::on_finish_calib_btn_clicked()
{
	this->close();
}

void CalibrationUI::on_delete_points_btn_clicked()
{
	ui.lineEdit_2->clear();
	ui.lineEdit_3->clear();
	ui.lineEdit_4->clear();
	ui.lineEdit_8->clear();
	ui.lineEdit_9->clear();
	ui.lineEdit_10->clear();
	ui.lineEdit_11->clear();
	ui.lineEdit_12->clear();
	ui.lineEdit_13->clear();
	ui.lineEdit_14->clear();
	ui.lineEdit_15->clear();
	ui.lineEdit_16->clear();
	calib_point_lists.clear();
}

void CalibrationUI::StartPointSlot(QPoint p)
{
	if (is_press_slot)
	{
		double label_size_w = m_show_label->size().width();
		double label_size_h = m_show_label->size().height();
		double point_x = p.x();
		double point_y = p.y();
		//计算比例 得出原图ROI的宽高 (因为图片显示在label上大小变化了)
		int p_w = (point_x / label_size_w)*img_w;
		int p_h = (point_y / label_size_h)*img_h;


		if (calib_point_lists.size() == 0)
		{
			ui.lineEdit_2->setText(QString::number(p_w));
			ui.lineEdit_3->setText(QString::number(p_h));
		}
		if (calib_point_lists.size() == 1)
		{
			ui.lineEdit_8->setText(QString::number(p_w));
			ui.lineEdit_9->setText(QString::number(p_h));
		}
		if (calib_point_lists.size() == 2)
		{
			ui.lineEdit_11->setText(QString::number(p_w));
			ui.lineEdit_12->setText(QString::number(p_h));
		}
		if (calib_point_lists.size() == 3)
		{
			ui.lineEdit_14->setText(QString::number(p_w));
			ui.lineEdit_15->setText(QString::number(p_h));
		}

		/*	QMessageBox::StandardButton button = QMessageBox::warning(nullptr, "特征点距离", "请输入特征点的距离！",
				QMessageBox::Yes | QMessageBox::No, QMessageBox::NoButton);
			if (button == QMessageBox::StandardButton::Yes) {
				is_press_slot = false;
				emit is_painter_signal(false);
			}
			else if (button == QMessageBox::StandardButton::No) {
				is_press_slot = true;
				emit is_painter_signal(true);
			}*/
	}

}

void CalibrationUI::update_calib_image_slot(QImage image)
{
	show_image(image);
}
void CalibrationUI::show_image(QImage myImage)
{
	if (&myImage == nullptr)
	{
		return;
	}
	//myImage = myImage.rgbSwapped();
	//img_w = myImage.width();
	//img_h = myImage.height();
	myImage = (myImage).scaled(m_show_label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	m_show_label->setPixmap(QPixmap::fromImage(myImage));
	m_show_label->setScaledContents(true); // 确保图像缩放以填满标签
}

void CalibrationUI::init_points(QString xml_path)
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement docElem = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = docElem.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		cursie_point_name = childNode.attribute("name");
		ui.comboBox->addItem(cursie_point_name);

		//获取下一节点元素
		node = node.nextSibling();
	}
}

void CalibrationUI::write_calib_param(Eigen::Matrix<float, 8, 1> calib_param)
{
	cursie_point_name = ui.comboBox->currentText();
	if (cursie_point_name.isEmpty())
	{
		return;
	}
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();
	//获取xDoc中的QDomElement对象
	QDomElement docElem = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = docElem.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		if (cursie_point_name == point_name)
		{
			QDomElement children2 = xDoc.createElement("param");
			children2.setAttribute("name", "标定参数");
			QString param = QString::number(calib_param(0, 0)) + "," + QString::number(calib_param(1, 0)) + "," + QString::number(calib_param(2, 0)) + "," 
				+ QString::number(calib_param(3, 0)) + ","+ QString::number(calib_param(4, 0)) + "," + QString::number(calib_param(5, 0)) + "," 
				+ QString::number(calib_param(6, 0)) + "," + QString::number(calib_param(7, 0));
			children2.appendChild(xDoc.createTextNode(param));
			childNode.appendChild(children2);
			break;
		}

		//获取下一节点元素
		node = node.nextSibling();
	}

	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();
}

void CalibrationUI::read_calib_param(QString current_curise_name,Eigen::Matrix<float, 8, 1> &calib_param)
{
	if (current_curise_name.isEmpty())
	{
		return;
	}
	
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();
	//获取xDoc中的QDomElement对象
	QDomElement docElem = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = docElem.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		if (current_curise_name == point_name)
		{
			QDomNode param_node = childNode.firstChild();
			while (!param_node.isNull()) 
			{
				QDomElement param_child_node = param_node.toElement();
				QString name = param_child_node.attribute("name");
				QString calib_name = QString::fromLocal8Bit("标定参数");
				if (name == "标定参数")
				{
					QStringList param_list = param_child_node.text().split(",");
					for (size_t i = 0; i < param_list.size(); i++)
					{
						calib_param(i, 0) = param_list.at(i).toFloat();
						//qDebug() << calib_param(i, 0);
					}
					break;
				}
				
				param_node = param_node.nextSibling();
			}
			return;
		}
		//获取下一节点元素
		node = node.nextSibling();
	}
	return;
}
void hex_to_string(QString &str) {
	if (str == "A" || str == "a")
	{
		str = "10";
	}
	if (str == "B" || str == "b")
	{
		str = "11";
	}
	if (str == "C" || str == "c")
	{
		str = "12";
	}
	if (str == "D" || str == "d")
	{
		str = "13";
	}
	if (str == "E" || str == "e")
	{
		str = "14";
	}
	if (str == "F" || str == "f")
	{
		str = "15";
	}
}
QString CalibrationUI::transform_foucus_data(QString data)
{
	QString focus_data = data.mid(8, 4);
	QString v1 = focus_data.mid(0, 1);
	QString v2 = focus_data.mid(1, 1);
	QString v3 = focus_data.mid(2, 1);
	QString v4 = focus_data.mid(3, 1);
	hex_to_string(v1);
	hex_to_string(v2);
	hex_to_string(v3);
	hex_to_string(v4);
	
	float focus_value = v1.toFloat()*pow(16, 3) + v2.toFloat()*pow(16, 2)
		+ v3.toFloat()*pow(16, 1) + v4.toFloat()*pow(16, 0);
	focus_value = 0.201*focus_value - 5.72;
	return QString::number(focus_value);
}
