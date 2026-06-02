#include "DeformationDetect.h"
DeformationDetect::DeformationDetect(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	main_init_w = this->geometry().size().width();
	main_init_h = this->geometry().size().height();
	init_main_widget();
	std::string camera_mac_name = "00-21-49-06-1C-AA";
	//OpenCamera(camera_mac_name, "50000", "0");
	//InitLensControl();
	//CameraInCalib();
	//WriteXmlData();
	//WriteCruiseData();
	//ReadCruiseData();
	/*ui.groupBox_6->setStyleSheet("QGroupBox { border: 2px solid black; }");
	ui.groupBox_14->setStyleSheet("QGroupBox { border: 2px solid black; }"); */
	ReadCruiseData();


	ImageRealProcess();
	ModelInfer();
	InitSystemFunc();
	InitSystemConfig();
	InitPrePointManage();
	//InitBackendTcp();
	InitSplitterWidget();
	InitTreeWidget();

	//实时时间显示
	m_time_display = new TimeDisplayThread(1000);
	m_time_display_thead = new QThread();
	m_time_display->moveToThread(m_time_display_thead);
	m_time_display_thead->start();
	connect(m_time_display_thead, SIGNAL(started()), m_time_display, SLOT(show_real_time()));
	connect(m_time_display, SIGNAL(display_time_signal(QString)), this, SLOT(display_time_slot(QString)), Qt::QueuedConnection);
	//qDebug() << "main thread:" << QThread::currentThreadId();
	
	InitSelectRoi();
	InitCurveSys();
	ShowChangeText(m_show_text);

	//ui.widget->setFrameStyle(QFrame::StyledPanel); // 设置边框样式
	//ui.widget->setFrameShadow(QFrame::Raised); // 设置边框阴影

	//巡航lalbe
	loop_label = new QLabel;
	//show_image_label = loop_label;
	//ui.tabWidget->setCurrentIndex(0);
	//ui.image_grid->addWidget(loop_label);
	connect(ui.tabWidget, SIGNAL(tabBarClicked(int)), SLOT(ModelSelect(int)));//当点击第参数个选项卡的时候，发出信号.


	InitPlayImage();
	m_save_image = new SaveImageThread();
	connect(this, SIGNAL(save_image_signal(bool)), m_save_image, SLOT(save_image_slot(bool)));
	m_save_image->start();

	//connect(&m_add_region, SIGNAL(start_detect_thread_signal()), this, SLOT(start_detect_thread_solt()));

	ui.label_15->setText(g_init_first_curise_name);
	current_curise = g_init_first_curise_name;

	//初始化曲线图
	update_curise_region();
	read_calib_param(current_curise, current_calib_param);

	//报警
	m_warnning_config = new WarnningConfig(this);
	//border-image: url(:/DeformationDetect/Resources/task_stop.png);
}

DeformationDetect::~DeformationDetect()
{
	if (label_img)
	{
		delete label_img;
	}
	if (m_image_process == nullptr)
	{
		delete m_image_process;
	}
	if (m_point_lists)
	{
		delete m_point_lists;
	}
}

void DeformationDetect::hideEvent(QHideEvent *event)
{
	qDebug() << "";
	//QThread::msleep(100);
	//painter_all_region();
}

void DeformationDetect::read_calib_param(QString current_curise_name, Eigen::Matrix<float, 8, 1> &calib_param)
{
	if (current_curise_name.isEmpty())
	{
		return;
	}

	//创建QDomDocument对象
	QString xml_path = "./Cruise.xml";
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

void DeformationDetect::init_main_widget()
{
	//ui.centralWidget->setStyleSheet("background-color:rgba(241, 245, 249, 1)");
	//ui.frame_2->setStyleSheet("border: none;background:rgba(255, 255, 255, 1)");
	QFont show_font("AlibabaPuHuiTiM", 10);
	show_font.setBold(true);
	ui.sys_func_btn->setStyleSheet("border: none;color:rgba(49, 101, 253, 1)");
	ui.sys_func_btn->setFont(show_font);
	ui.per_point_manage_btn->setStyleSheet("border: none;color:rgba(49, 101, 253, 1)");
	ui.per_point_manage_btn->setFont(show_font);
	ui.config_btn->setStyleSheet("border: none;color:rgba(49, 101, 253, 1)");
	ui.config_btn->setFont(show_font);

	//位移label显示样式
	QFont sort_font("AlibabaPuHuiTiM", 20);
	sort_font.setBold(true);
	QFont label_font("AlibabaPuHuiTiM", 10);
	label_font.setBold(true);
	QFont line_font("AlibabaPuHuiTiM", 12);
	line_font.setBold(true);

	ui.label_16->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number1.png)");
	ui.label_16->setFont(sort_font);
	ui.label_14->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_14->setFont(label_font);
	ui.region_line1->setStyleSheet("border: none;color:rgba(49, 101, 253, 1);");
	ui.region_line1->setFont(line_font);

	ui.label_26->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number2.png)");
	ui.label_26->setFont(sort_font);
	ui.label_25->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_25->setFont(label_font);
	ui.region_line2->setStyleSheet("border: none;color:rgba(246, 121, 49, 1);");
	ui.region_line2->setFont(line_font);

	ui.label_28->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number1.png)");
	ui.label_28->setFont(sort_font);
	ui.label_27->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_27->setFont(label_font);
	ui.region_line3->setStyleSheet("border: none;color:rgba(49, 101, 253, 1);");
	ui.region_line3->setFont(line_font);

	ui.label_30->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number2.png)");
	ui.label_30->setFont(sort_font);
	ui.label_29->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_29->setFont(label_font);
	ui.region_line4->setStyleSheet("border: none;color:rgba(246, 121, 49, 1);");
	ui.region_line4->setFont(line_font);

	ui.label_33->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number2.png)");
	ui.label_33->setFont(sort_font);
	ui.label_5->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_5->setFont(label_font);
	ui.region_line6->setStyleSheet("border: none;color:rgba(246, 121, 49, 1);");
	ui.region_line6->setFont(line_font);

	ui.label_32->setStyleSheet("border: none;color:rgba(255, 255, 255, 1);image: url(:/DeformationDetect/Resources/number1.png)");
	ui.label_32->setFont(sort_font);
	ui.label_31->setStyleSheet("border: none;color:rgba(25, 36, 75, 1);");
	ui.label_31->setFont(label_font);
	ui.region_line5->setStyleSheet("border: none;color:rgba(49, 101, 253, 1);");
	ui.region_line5->setFont(line_font);
	/*ui.config_btn->setStyleSheet("border: none;");
	ui.config_btn->setStyleSheet("border: none;");
	ui.config_btn->setStyleSheet("border: none;");
	ui.config_btn->setStyleSheet("border: none;");*/
	//ui.label_16->setStyleSheet("width: 76px;height: 84px;background: linear - gradient(180deg, #3165FD 0 % , #1FBCE4 100 % );");
	QFont curise_font("AlibabaPuHuiTiM", 20);
	curise_font.setBold(true);
	ui.label_15->setFont(curise_font);

	//ui.paint_polygon_btn->setStyleSheet("background-image: url(:/DeformationDetect/Resources/ploygon_pre.png);QPushButton:hover{background-image: url(:/DeformationDetect/Resources/ploygon.png};");
	QString styleSheet_polygon = QString("QPushButton{border-image:url(%1); background-color:transparent;border: none; }"  //正常
		"QPushButton:hover{border-image:url(%2); background-color:transparent; }"  //滑过
		"QPushButton:pressed{border-image:url(%3); background-color: #3e759a; }") //按下
		.arg(":/DeformationDetect/Resources/ploygon.png")
		.arg(":/DeformationDetect/Resources/ploygon_pre.png")
		.arg(":/DeformationDetect/Resources/ploygon_pre.png");
	ui.paint_polygon_btn->setStyleSheet(styleSheet_polygon);

	QString styleSheet_ellipse = QString("QPushButton{border-image:url(%1); background-color:transparent;border: none; }"  //正常
		"QPushButton:hover{border-image:url(%2); background-color:transparent; }"  //滑过
		"QPushButton:pressed{border-image:url(%3); background-color: #3e759a; }") //按下
		.arg(":/DeformationDetect/Resources/ellipse.png")
		.arg(":/DeformationDetect/Resources/ellipse_pre.png")
		.arg(":/DeformationDetect/Resources/ellipse_pre.png");
	ui.paint_ellipse_btn->setStyleSheet(styleSheet_ellipse);

	QString styleSheet_rect = QString("QPushButton{border-image:url(%1); background-color:transparent;border: none; }"  //正常
		"QPushButton:hover{border-image:url(%2); background-color:transparent; }"  //滑过
		"QPushButton:pressed{border-image:url(%3); background-color: #3e759a; }") //按下
		.arg(":/DeformationDetect/Resources/rect.png")
		.arg(":/DeformationDetect/Resources/rect_pre.png")
		.arg(":/DeformationDetect/Resources/rect_pre.png");
	ui.paint_rect_btn->setStyleSheet(styleSheet_rect);

	QString styleSheet_line = QString("QPushButton{border-image:url(%1); background-color:transparent;border: none; }"  //正常
		"QPushButton:hover{border-image:url(%2); background-color:transparent; }"  //滑过
		"QPushButton:pressed{border-image:url(%3); background-color: #3e759a; }") //按下
		.arg(":/DeformationDetect/Resources/line.png")
		.arg(":/DeformationDetect/Resources/line_pre.png")
		.arg(":/DeformationDetect/Resources/line_pre.png");
	ui.paint_line_btn->setStyleSheet(styleSheet_line);

	QString styleSheet_delete = QString("QPushButton{border-image:url(%1); background-color:transparent;border: none; }"  //正常
		"QPushButton:hover{border-image:url(%2); background-color:transparent; }"  //滑过
		"QPushButton:pressed{border-image:url(%3); background-color: #3e759a; }") //按下
		.arg(":/DeformationDetect/Resources/delete.png")
		.arg(":/DeformationDetect/Resources/delete_pre.png")
		.arg(":/DeformationDetect/Resources/delete_pre.png");
	ui.paint_delete_btn->setStyleSheet(styleSheet_delete);

	QString styleSheet_pre = QString("QPushButton{color: rgb(49, 101, 253);border-radius: 17px;border: 1px solid #3165FD;}"  //正常
		"QPushButton:hover{background-color:3165FD; }"  //滑过
		"QPushButton:pressed{background-color: #3e759a; }"); //按下;
	ui.add_pre_point_btn->setStyleSheet(styleSheet_pre);

	//#3165FD
	//ui.paint_polygon_btn->setStyleSheet(R"(
	//QPushButton:hover {
	//        border-image: url(:/DeformationDetect/Resources/ploygon_pre.png);;
	//    }
	//  /*QPushButton:pressed {
	//        background-color: #3e759a;
	//    }*/
	//)");

	//标定界面
	ui.frame_5->setHidden(true);
	ui.groupBox->setEnabled(false);
	ui.groupBox_5->setEnabled(false);
	ui.groupBox_2->setEnabled(false);
	ui.groupBox_3->setEnabled(false);
	ui.calib_param_btn->setEnabled(false);
	ui.finish_calib_btn->setEnabled(false);
	ui.delete_points_btn->setEnabled(false);

}

//00-21-49-06-1C-AA
bool DeformationDetect::OpenCamera(std::string camera_mac_name, std::string exposure_time, std::string gain_value)
{
	//hd_cam = new DaHengCamera();
	//hd_cam->init();
	//hd_cam->enumDevice();
	//int openFlag = hd_cam->connectByMac(camera_mac_name.c_str());
	//hd_cam->setCamParam("GevHeartbeatTimeout", "5000", "integer");
	////hk_cam->setCamParam("ExposureAuto", , "integer");
	//hd_cam->setCamParam("ExposureTime", exposure_time.c_str(), "double");
	//hd_cam->setCamParam("TriggerSource", "Software", "enum");
	//hd_cam->setCamParam("TriggerMode", "On", "enum");
	//hd_cam->grab();
	//hd_cam->trigger();

	//cv::Mat srcImage;
	//hd_cam->getFrame(srcImage);
	//cv::imwrite("C:/Users/Admin/Desktop/dh.jpg", srcImage);
	return true;
}

bool DeformationDetect::CloseCamera()
{
	return true;
}

void DeformationDetect::ImageRealProcess()
{
	m_image_process = new ImageThread;
	image_process_thread = new QThread;
	m_image_process->moveToThread(image_process_thread);
	connect(image_process_thread, SIGNAL(started()), m_image_process, SLOT(ImageProcess()));
	connect(image_process_thread, SIGNAL(finished()), m_image_process, SLOT(CloseCamera()));
	connect(m_image_process, SIGNAL(show_real_image_signal(QImage, std::vector<QPointF>, std::vector<QPointF>)), this, SLOT(painter_play_image(QImage, std::vector<QPointF>, std::vector<QPointF>)));
	//connect(m_image_process, SIGNAL(show_real_image_signal(QImage)), this, SLOT(painter_play_image(QImage)),Qt::BlockingQueuedConnection);
	connect(this, SIGNAL(is_show_image_signal(bool)), m_image_process, SLOT(is_show_image_slot(bool)));
	connect(m_image_process, SIGNAL(start_infer_signal()), this, SLOT(start_infer_slot()));
}

bool DeformationDetect::ModelInfer()
{
	m_model_infer = new PyModel;
	//model_infer_thread = new QThread;
	//m_model_infer->moveToThread(model_infer_thread);
	//connect(model_infer_thread, SIGNAL(started()), m_model_infer, SLOT(run_py()));
	//connect(this, SIGNAL(invoke_infer_signal()), m_model_infer, SLOT(invoke_infer_slot()));
	//model_infer_thread->start();
	connect(m_model_infer, SIGNAL(update_curve_show_signal()), this, SLOT(update_curve_show_slot()), Qt::BlockingQueuedConnection);
	return true;
}

void DeformationDetect::write_calib_param(Eigen::Matrix<float, 8, 1> calib_param)
{
	QString  cursie_point_name = "";
	QString xml_path = "";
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
				+ QString::number(calib_param(3, 0)) + "," + QString::number(calib_param(4, 0)) + "," + QString::number(calib_param(5, 0)) + ","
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

//void DeformationDetect::show_real_img()
//{
//	while (true)
//	{
//		if (hd_cam)
//		{
//			cv::Mat imagePtr;
//			hd_cam->trigger();
//			hd_cam->getFrame(imagePtr);
//			QImage my_image;
//			if (imagePtr.channels() > 1)
//			{
//				my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_RGB888);
//			}
//			else
//			{
//				my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_Indexed8);
//			}
//			show_image(my_image, ui.label_7);
//		}
//		QCoreApplication::processEvents();
//	}
//}

void DeformationDetect::show_image(QImage myImage, QLabel *label)
{
	if (myImage.isNull())
	{
		return;
	}
	//myImage = myImage.rgbSwapped();
	myImage = (myImage).scaled(label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	label->setPixmap(QPixmap::fromImage(myImage));
	label->setScaledContents(true);
	//label->resize(ui.image_widget->size());

}

void DeformationDetect::show_image(QImage myImage)
{
	/*if (myImage.isNull())
	{
		return;
	}
	myImage = myImage.rgbSwapped();
	myImage = (myImage).scaled(ui.image_label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	ui.image_label->setPixmap(QPixmap::fromImage(myImage));*/
	/*img_w = myImage.width();
	img_h = myImage.height();*/

	if (&myImage == nullptr)
	{
		return;
	}
	myImage = myImage.rgbSwapped();
	//myImage = (myImage).scaled(label_img->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	//label_img->setPixmap(QPixmap::fromImage(myImage));
	//label_img->setScaledContents(true); // 确保图像缩放以填满标签
	if (label_index == 0)
	{
		if (is_loop_model)
		{
			//ui.image_grid->removeWidget(label_img);
			label_img->setParent(NULL);
			//ui.image_grid->addWidget(loop_label);
			is_loop_model = false;
		}

		myImage = (myImage).scaled(loop_label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
		loop_label->setPixmap(QPixmap::fromImage(myImage));
		loop_label->setScaledContents(true); // 确保图像缩放以填满标签
	}
	if (label_index == 1)
	{
		if (!is_loop_model)
		{
			//ui.image_grid->removeWidget(loop_label);
			loop_label->setParent(NULL);
			//ui.image_grid->addWidget(label_img);
			is_loop_model = true;
		}
		myImage = (myImage).scaled(label_img->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
		label_img->setPixmap(QPixmap::fromImage(myImage));
		label_img->setScaledContents(true); // 确保图像缩放以填满标签
	}

}



void DeformationDetect::MaxMinWidget()
{
	if (label_draw)
	{
		//m_play_image->resize(m_play_image->width() * 1.5, m_play_image->height() * 1.5);
		//m_play_image->resize(m_play_image->width() * 1.5, m_play_image->height() * 1.5);
		//m_play_image->showFullScreen();
		//m_play_image->showMaximized();

		main_init_w = this->geometry().width();
		main_init_h = this->geometry().height();
		
		if (!image_widget_resize)
		{
			//ui.frame->setHidden(true);
			ui.frame->hide();
			ui.dockWidget_2->setHidden(true);
			ui.show_curve_widget_btn->setHidden(true);
			image_widget_resize = true;
			//painter_all_region();
			//emit QWidget::hide();
			this->adjustSize();
			this->resize(main_init_w, main_init_h);
			
		}
		else
		{
			ui.frame->setHidden(false);
			ui.dockWidget_2->setHidden(false);
			ui.show_curve_widget_btn->setHidden(false);
			image_widget_resize = false;
			//painter_all_region();
		}

		painter_all_region();
	}
}

void DeformationDetect::show_mat_image(cv::Mat image, QLabel *label)
{
	/*cv::cvtColor(image, image, COLOR_BGR2RGB);
	QImage img = QImage((const unsigned char*)(image.data), image.cols, image.rows,
		image.cols*image.channels(),
		QImage::Format_RGB888).scaled(label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

	label->clear();
	label->setPixmap(QPixmap::fromImage(img));*/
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
	my_image = (my_image).scaled(label->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	label->setPixmap(QPixmap::fromImage(my_image));
	label->setScaledContents(true); // 确保图像缩放以填满标签
}

void DeformationDetect::painter_play_image(QImage image, std::vector<QPointF> src_pts, std::vector<QPointF> out_pts)
{
	//qDebug() << "main thread:" << QThread::currentThreadId();
	if (image.data_ptr() == nullptr)
	{
		return;
	}
	try
	{
		if (!image.isNull())
		{
			image = image.rgbSwapped();
			//m_play_image->updatePixmap(QPixmap::fromImage(image));

				//image.data_ptr() = NULL;
			//QtConcurrent::run(m_play_image,&PlayImage::updateImage, image);
			//m_play_image->updateImage(image);
			//emit update_image_signal(image);
			//show_image(image, image_show_lable);
			emit update_image_signal(image);
			if (show_calib_image)
			{
				emit update_calib_image_signal(image);
				show_calib_image = false;
			}
			//emit show_curve_signal(src_pts, out_pts);
		}
	}
	catch (const std::exception *e)
	{
		qDebug() << e->what();
	}


}

void DeformationDetect::painter_play_image(QImage image)
{
	//qDebug() << "main thread:" << QThread::currentThreadId();
	if (image.data_ptr() == nullptr)
	{
		return;
	}
	if (!image.isNull())
	{
		image = image.rgbSwapped();
		//m_play_image->updatePixmap(QPixmap::fromImage(image));

			//image.data_ptr() = NULL;
		//QtConcurrent::run(m_play_image,&PlayImage::updateImage, image);
		//m_play_image->updateImage(image);
		emit update_image_signal(image);
		if (show_calib_image)
		{
			emit update_calib_image_signal(image);
			show_calib_image = false;
		}
	}
}

void DeformationDetect::show_image_thread(QImage image)
{
	QImage show_image = image;
	QtConcurrent::run(this, &DeformationDetect::show_image, image);
}

int DeformationDetect::CameraInCalib()
{
	std::vector<std::string> vecImgList; //用来写入五张棋盘图片的路径
	std::string calib_systym_path;
	calib_systym_path = std::string("D:/DeformationDetect/");

	for (int i = 0; i < 13; i++) {
		vecImgList.push_back(calib_systym_path + std::to_string(i) + std::string(".bmp"));
	}

	m_camera_in_calib.Calibration(vecImgList, calib_systym_path + "result.txt", cv::Size(8, 11), cv::Size(10, 10));
	return 0;
}

bool DeformationDetect::InitSystemFunc()
{
	//初始化下拉菜单
	QMenu* menu = new QMenu(this);
	QAction *m_open_camera = new QAction("打开相机", this);
	QAction *m_snap_image = new QAction("图像采集", this);
	QAction *m_camera_calib = new QAction("相机标定", this);
	QAction *m_lens_control = new QAction("镜头控制", this);
	QAction *m_save_data = new QAction("数据保存", this);
	QAction *m_camera_config = new QAction("相机设置", this);

	menu->addAction(m_open_camera);
	menu->addAction(m_snap_image);
	menu->addAction(m_camera_calib);
	menu->addAction(m_lens_control);
	menu->addAction(m_save_data);
	menu->addAction(m_camera_config);
	menu->addSeparator();

	menu->setWindowFlags(menu->windowFlags() | Qt::FramelessWindowHint);
	menu->setAttribute(Qt::WA_TranslucentBackground);
	menu->setStyleSheet(" QMenu {border-radius:5px;font-family:'Microsoft Yahei';font-size:14px;color:#fff;background-color: #0B273B;}"
		" QMenu::item {height:30px; width:86px;padding-left:20px;border: 1px solid none;}"
		"QMenu::item:selected {background-color: #0B273B;\
                        padding-left:20px;border: 1px solid rgb(65,173,255);}");

	//menu->setStyleSheet("background-color: rgba(11, 39, 59,255)");

	ui.sys_func_btn->setMenu(menu);
	//connect(menu, &QMenu::triggered, this, &Widget::slot_action_triggered);
	connect(m_open_camera, SIGNAL(triggered()), this, SLOT(on_open_camera_clcked()));

	connect(m_snap_image, SIGNAL(triggered()), this, SLOT(on_snap_image_clicked()));
	connect(m_camera_calib, SIGNAL(triggered()), this, SLOT(on_camera_calib_clicked()));
	connect(m_lens_control, SIGNAL(triggered()), this, SLOT(on_lens_control_clicked()));
	connect(m_save_data, SIGNAL(triggered()), this, SLOT(on_save_data_clicked()));
	connect(m_camera_config, SIGNAL(triggered()), this, SLOT(on_camera_config_clicked()));

	return true;
}

bool DeformationDetect::InitSystemConfig()
{
	//初始化下拉菜单
	QMenu* menu = new QMenu(this);
	QAction *m_loopdetect_config = new QAction("轮巡设置", this);
	QAction *m_warnning_config = new QAction("报警设置", this);
	menu->addAction(m_loopdetect_config);
	menu->addAction(m_warnning_config);
	menu->addSeparator();

	menu->setWindowFlags(menu->windowFlags() | Qt::FramelessWindowHint);
	menu->setAttribute(Qt::WA_TranslucentBackground);
	menu->setStyleSheet(" QMenu {border-radius:5px;font-family:'Microsoft Yahei';font-size:14px;color:#fff;background-color: #0B273B;}"
		" QMenu::item {height:30px; width:86px;padding-left:20px;border: 1px solid none;}"
		"QMenu::item:selected {background-color: #0B273B;\
                        padding-left:20px;border: 1px solid rgb(65,173,255);}");

	//menu->setStyleSheet("background-color: rgba(11, 39, 59,255)");

	ui.config_btn->setMenu(menu);
	//connect(menu, &QMenu::triggered, this, &Widget::slot_action_triggered);
	connect(m_loopdetect_config, SIGNAL(triggered()), this, SLOT(loop_detect_config()));
	connect(m_warnning_config, SIGNAL(triggered()), this, SLOT(warnning_config()));


	return true;
}

bool DeformationDetect::InitPrePointManage()
{
	//初始化下拉菜单
	QMenu* menu = new QMenu(this);
	QAction *m_self_define = new QAction("自定义", this);
	QAction *m_point_list = new QAction("点位列表", this);
	menu->addAction(m_self_define);
	menu->addAction(m_point_list);
	menu->addSeparator();

	menu->setWindowFlags(menu->windowFlags() | Qt::FramelessWindowHint);
	menu->setAttribute(Qt::WA_TranslucentBackground);
	menu->setStyleSheet(" QMenu {border-radius:5px;font-family:'Microsoft Yahei';font-size:14px;color:#fff;background-color: #0B273B;}"
		" QMenu::item {height:30px; width:86px;padding-left:20px;border: 1px solid none;}"
		"QMenu::item:selected {background-color: #0B273B;\
                        padding-left:20px;border: 1px solid rgb(65,173,255);}");

	//menu->setStyleSheet("background-color: rgba(11, 39, 59,255)");

	ui.per_point_manage_btn->setMenu(menu);
	//connect(menu, &QMenu::triggered, this, &Widget::slot_action_triggered);
	connect(m_self_define, SIGNAL(triggered()), this, SLOT(on_add_defpre_point_btn_clicked()));
	connect(m_point_list, SIGNAL(triggered()), this, SLOT(open_pre_piont_lists()));

	m_point_lists = new PointLists(this);
	//增加巡航点位
	connect(&m_add_defpre_point, SIGNAL(add_curise_data_sinal(QString, QString, QString)), this, SLOT(add_curise_data_slot(QString, QString,QString)));
	connect(this, SIGNAL(add_curise_data_signal(QString, QString, QString)), m_point_lists, SLOT(add_cruise_data(QString, QString, QString)));
	//更新tree巡航点位
	connect(m_point_lists, SIGNAL(update_tree_curise_signal(QString)), this, SLOT(update_tree_curise_slot(QString)));
	m_point_lists->init_cruise_data();

	//添加子区域
	connect(&m_add_region, SIGNAL(add_child_region_signal(QString)), this, SLOT(add_curise_region(QString)));
	connect(&m_add_region, SIGNAL(start_close_add_region_detect_thread_signal()), this, SLOT(start_close_add_region_detect_thread_slot()));

	//删除巡航点位
	connect(m_point_lists, SIGNAL(reduce_tree_curise_signal(QString)), this, SLOT(reduce_tree_curise_slot(QString)));
	return true;
}

void DeformationDetect::InitSplitterWidget()
{
	ui.show_curve_widget_btn->setStyleSheet("border:none;");
	ui.dockWidget_2->setFeatures(QDockWidget::NoDockWidgetFeatures);
	QWidget *titleBar = new QWidget();
	titleBar->setVisible(false);
	ui.dockWidget_2->setTitleBarWidget(titleBar);
	/*m_splitter = new QSplitter(ui.widget);
	m_splitter->addWidget(ui.frame_10);
	m_splitter->addWidget(ui.frame_11);
	m_splitter->setCollapsible(1, true);
	m_splitter->show();*/
	//m_dock_widget = new QDockWidget(ui.widget);
	//m_dock_widget->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetFloatable); //可关闭、可浮动
	//m_dock_widget->setWidget(ui.frame_11);
	////this->addDockWidget(Qt::RightDockWidgetArea, m_dock_widget);
	//this->addDockWidget(Qt::NoDockWidgetArea, m_dock_widget);
	//this->setDockNestingEnabled(true); // 允许嵌套折叠窗口
}

void DeformationDetect::InitTreeWidget()
{
	//QTreeWidgetItem *topItem1 = new QTreeWidgetItem(ui.treeWidget);
	//topItem1->setText(0, "区域位置1");
	//ui.treeWidget->addTopLevelItem(topItem1);

	////隐藏表头    
	ui.treeWidget->setHeaderHidden(false);     //设置展开    
	ui.treeWidget->expandAll();
	ui.treeWidget->setRootIsDecorated(true);
	ui.treeWidget->setColumnCount(1); //列表显示一列
	ui.treeWidget->setHeaderLabel("区域点位");  //列表树标题
	//QTreeWidgetItem *item11 = new QTreeWidgetItem(topItem1);
	//item11->setText(0, "子区域1");
	//item11->setIcon(0,QIcon("./Resources/Distance_3.png"));
	//QTreeWidgetItem *item12 = new QTreeWidgetItem(topItem1);
	//item12->setText(0, "子区域2");
	//item12->setIcon(0, QIcon("./Resources/Distance_3.png"));

	//QTreeWidgetItem *item13 = new QTreeWidgetItem(topItem1);
	//item13->setText(0, "子区域3");
	//item13->setIcon(0, QIcon("./Resources/Distance_3.png"));


	////打开右键菜单属性
	//ui.treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);

	////右键菜单
	//m_menu = new QMenu(ui.treeWidget);
	//m_menu->addAction("添加");
	//m_menu->addAction("删除");

	////响应右键菜单信号槽 
	//QObject::connect(ui.treeWidget, &QTreeWidget::itemClicked, [](QTreeWidgetItem *item, int column) {
	//	if (item->childCount() == 0) { // 判断是否为子节点
	//		qDebug() << "Clicked Item: " << item->text(column);
	//	}
	//});
	ui.treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(ui.treeWidget, SIGNAL(itemClicked(QTreeWidgetItem*, int)), this, SLOT(checkself(QTreeWidgetItem*, int)));//检测点击事件，信号槽机制
	connect(ui.treeWidget, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(popMenu(const QPoint&)));//检测鼠标右键
	//connect(ui.treeWidget, &QTreeWidget::customContextMenuRequested, this, &DeformationDetect::userClicked);
}

bool DeformationDetect::InitCurveSys1()
{

	/*ui.curve1_label->moveToThread(m_curve_thread_list[0]);
	ui.curve2_label->moveToThread(m_curve_thread_list[1]);
	ui.curve3_label->moveToThread(m_curve_thread_list[2]);
	ui.curve4_label->moveToThread(m_curve_thread_list[3]);
	ui.curve5_label->moveToThread(m_curve_thread_list[4]);
	ui.curve6_label->moveToThread(m_curve_thread_list[5]);*/
	//connect(image_process_thread, SIGNAL(finished()), m_image_process, SLOT(CloseCamera()));
	//qDebug() << "curve1 thread:" << QThread::currentThreadId();
	//ui.curve1_label->start_show_curve();
	/*ui.curve2_label->start_show_curve();
	ui.curve3_label->start_show_curve();
	ui.curve4_label->start_show_curve();
	ui.curve5_label->start_show_curve();
	ui.curve6_label->start_show_curve();*/
	return true;
}

bool DeformationDetect::InitCurveSys2()
{
	qDebug() << "curve2 thread:" << QThread::currentThreadId();
	//ui.curve2_label->start_show_curve();
	return true;
}

bool DeformationDetect::InitCurveSys3()
{
	qDebug() << "curve3 thread:" << QThread::currentThreadId();
	//ui.curve3_label->start_show_curve();
	return true;
}

bool DeformationDetect::InitCurveSys4()
{
	qDebug() << "curve4 thread:" << QThread::currentThreadId();
	//ui.curve4_label->start_show_curve();
	return true;
}

bool DeformationDetect::InitCurveSys5()
{
	qDebug() << "curve5 thread:" << QThread::currentThreadId();
	//ui.curve5_label->start_show_curve();
	return true;
}

bool DeformationDetect::InitCurveSys6()
{
	qDebug() << "curve6 thread:" << QThread::currentThreadId();
	//ui.curve6_label->start_show_curve();
	return true;
}

void DeformationDetect::ShowChangeText(CHANGEVALUE show_text)
{
	ui.region_line1->setText(show_text.region1_x);
	ui.region_line2->setText(show_text.region1_y);
	ui.region_line3->setText(show_text.region2_x);
	ui.region_line4->setText(show_text.region2_y);
	ui.region_line5->setText(show_text.region3_x);
	ui.region_line6->setText(show_text.region3_y);

}

void DeformationDetect::InitBackendTcp()
{
	m_backend_thread = new QThread();
	m_backend = new CTcpClientThread("backend", "127.0.0.1", 8080);
	m_backend->moveToThread(m_backend_thread);
	connect(m_backend_thread, SIGNAL(started()), m_backend, SLOT(onStarted()));
	connect(m_backend_thread, SIGNAL(finished()), m_backend, SLOT(deleteLater()));
	connect(this, SIGNAL(send_backend_signal(QString)), m_backend, SLOT(send_tcp_data(QString)));
	connect(this, SIGNAL(send_img_signal(QByteArray)), m_backend, SLOT(send_img_data(QByteArray)));
	m_backend_thread->start();
}

void DeformationDetect::showEvent(QShowEvent *event)
{
	QWidget::showEvent(event);
	show_image_width = ui.image_widget->width();
	show_image_height = ui.image_widget->height();
	//qDebug() << show_image_width << "  " << show_image_height;
	image_show_lable->resize(show_image_width, show_image_height);
	label_draw->resize(show_image_width, show_image_height);
}

void DeformationDetect::mouseMoveEvent(QMouseEvent* event)
{
	/*QPoint pt = event->pos();
	QRect rect = ui.image_label->geometry();
	if (rect.contains(pt)) {
		QPoint PicPoint = QPoint(pt.x() - rect.x(), pt.y() - rect.y());
		QString str = QString("(x:%1,y:%2)").arg(PicPoint.x()).arg(PicPoint.y());
		ui.label_10->setText(str);
		if (mouse_move_img.channels() == 1) {
			int grayValue;
			switch (mouse_move_img.type())
			{
			case 0:
				grayValue = static_cast<int>(mouse_move_img.at<uchar>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 1:
				grayValue = static_cast<int>(mouse_move_img.at<char>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 2:
				grayValue = static_cast<int>(mouse_move_img.at<ushort>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 3:
				grayValue = static_cast<int>(mouse_move_img.at<short>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 4:
				grayValue = static_cast<int>(mouse_move_img.at<int>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 5:
				grayValue = static_cast<int>(mouse_move_img.at<float>(Point(PicPoint.x(), PicPoint.y())));
				break;
			case 6:
				grayValue = static_cast<int>(mouse_move_img.at<double>(Point(PicPoint.x(), PicPoint.y())));
				break;
			}
		}
		else
		{
			int value_B = static_cast<int>(mouse_move_img.at<Vec3b>(Point(PicPoint.x(), PicPoint.y()))[0]);
			int value_G = static_cast<int>(mouse_move_img.at<Vec3b>(Point(PicPoint.x(), PicPoint.y()))[1]);
			int value_R = static_cast<int>(mouse_move_img.at<Vec3b>(Point(PicPoint.x(), PicPoint.y()))[2]);
			QString str = QString("B：%1, G：%2, R：%3").arg(value_B).arg(value_G).arg(value_R);
			ui.label_8->setText(str);
		}
	}*/
}

void DeformationDetect::InitSelectRoi()
{
	PainterType painter_tpye = PainterType::P_Rect;
	label_img = new MyLabel(painter_tpye);
	QSizePolicy size_policy = QSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
	label_img->setSizePolicy(size_policy);
	//关联开始坐标的信号
	connect(label_img, SIGNAL(StartPointSignal(QPoint)),
		this, SLOT(StartPointSlot(QPoint)));

	//关联结束坐标的信号
	connect(label_img, SIGNAL(StopPointSignal(QPoint)),
		this, SLOT(StopPointSlot(QPoint)));

	label_img->setStyleSheet("border:1px solid rgb(0, 255, 0)");

	//label_img->setMaximumSize(ui.frame->geometry().width(), ui.frame->geometry().height());
	//label_img->setMinimumSize(ui.frame->geometry().width(), ui.frame->geometry().height());
	/*label_img->setMaximumSize(640,400);
	label_img->setMinimumSize(640,400);*/
	//mouse_move_img = cv::imread("C:/Users/Admin/Desktop/image(0725)/Pic_20240725175941432.bmp");
	//img_w = mouse_move_img.cols;
	//img_h = mouse_move_img.rows;
	//show_image(mouse_move_img, label_img);
	// 设置标签的大小策略
	//label_img->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	/*ui.image_grid->addWidget(label_img);
	ui.image_grid->setContentsMargins(0, 0, 0, 0);*/


	/*connect(ui->path_btn, SIGNAL(clicked(bool)),
		this, SLOT(open_path_slot()));
	connect(ui->lineEdit_size_h, SIGNAL(textChanged(QString)),
		this, SLOT(PointTextChangeSlot(QString)));
	connect(ui->lineEdit_size_w, SIGNAL(textChanged(QString)),
		this, SLOT(PointTextChangeSlot(QString)));
	connect(ui->lineEdit_start_x, SIGNAL(textChanged(QString)),
		this, SLOT(PointTextChangeSlot(QString)));
	connect(ui->lineEdit_start_y, SIGNAL(textChanged(QString)),
		this, SLOT(PointTextChangeSlot(QString)));*/
}

void DeformationDetect::InitPlayImage()
{
	//ui.image_widget->setFixedSize(1200, 600);
	//m_play_image = new PlayImage();
	//m_play_image->setFixedSize(ui.image_widget->width(), ui.image_widget->height());
	//m_play_image->setStyleSheet("border:1px solid rgb(0, 255, 255)");
	//m_play_image_thread = new QThread();
	//m_play_image->moveToThread(m_play_image_thread);
	//m_play_image_thread->start();
	//m_play_image->setStyleSheet("background-color: rgb(0, 0, 0);border-radius: 12px 12px 0px 0px;border: 1px solid #EFEFF6;");
	//ui.image_grid->addWidget(m_play_image);

	//image_show_lable = new QLabel();
	image_show_lable = new ShowLabel;
	//image_show_lable->setFixedSize(show_image_width,show_image_height)
	image_show_lable->setStyleSheet("border:1px solid rgb(0, 255, 255)");
	connect(this, SIGNAL(update_image_signal(QImage)), image_show_lable, SLOT(updateImage(QImage)));

	PainterType painter_tpye = PainterType::P_Point;
	label_draw = new MyLabel(painter_tpye);

	//测试鼠标点为中心进行缩放
	
	/*double label_size_w = label_draw->size().width();
	double label_size_h = label_draw->size().height();*/

	//label_draw->setFixedSize(show_image_width, show_image_height);
	//关联开始坐标的信号
	connect(label_draw, SIGNAL(StartPointSignal(QPoint)),
		this, SLOT(StartPointSlot(QPoint)));
	//关联结束坐标的信号
	connect(label_draw, SIGNAL(StopPointSignal(QPoint)),
		this, SLOT(StopPointSlot(QPoint)));
	label_draw->setStyleSheet("border:1px solid rgb(0, 255, 0);background-color: transparent;");
	//m_play_image->stackUnder(label_draw);

	QStackedLayout *stackedLayout = new QStackedLayout;
	stackedLayout->setStackingMode(QStackedLayout::StackAll);
	stackedLayout->addWidget(image_show_lable);
	stackedLayout->addWidget(label_draw);
	ui.image_widget->setLayout(stackedLayout);
	
	//connect(this, SIGNAL(update_image_signal(QImage)), m_play_image, SLOT(updateImage(QImage)));

	//关联开始坐标的信号
	connect(label_draw, SIGNAL(StartPointSignal(QPoint)),
		this, SLOT(StartPointSlot(QPoint)));

	//关联结束坐标的信号
	/*connect(m_play_image, SIGNAL(StopPointSignal(QPoint)),
		this, SLOT(StopPointSlot(QPoint)));*/
	connect(label_draw, SIGNAL(ReleasePointSignal(QPoint)),
		this, SLOT(ReleasePointSlot(QPoint)));
	connect(label_draw, SIGNAL(RgihtMouseSignal()),
		this, SLOT(RgihtMouseSlot()));
	connect(label_draw, SIGNAL(RgihtPolygonMouseSignal(QVector<QPointF>)),
		this, SLOT(RgihtPolygonMouseSlot(QVector<QPointF>)));

	connect(this, SIGNAL(pen_isopen_signal(bool)), label_draw, SLOT(is_painter_slot(bool)));
	connect(this, SIGNAL(pen_type_signal(PainterType)), label_draw, SLOT(pen_type_slot(PainterType)));
	connect(this, SIGNAL(clear_widget_signal()), label_draw, SLOT(clearWidget()));
	connect(this, SIGNAL(update_region_signal(std::vector<QPoint>)), label_draw, SLOT(updateWidget(std::vector<QPoint>)));
	connect(this, SIGNAL(update_all_region_signal()), label_draw, SLOT(update_wdiget()));

	QPushButton *button = new QPushButton(" ", label_draw);
	connect(button, SIGNAL(clicked()), this, SLOT(MaxMinWidget()));
	// 设置按钮的浮动特性
	button->setFlat(true);
	button->show();
	// 设置按钮的样式，使其看起来像浮动按钮
	QPalette palette;
	palette.setColor(QPalette::Button, QColor(255, 255, 255, 0)); // 透明
	button->setPalette(palette);
	button->setFixedSize(50, 50); // 设置按钮大小
	// 定位按钮位置
	button->move(5, 5);
	button->setStyleSheet("border-image: url(:/DeformationDetect/Resources/full.png)");
	//button->setStyleSheet("border: 1px solid #EFEFF6;");
}

bool DeformationDetect::InitCurveSys()
{
	for (int i = 0; i < CURVE_NUM; i++)
	{
		m_curve_list[i] = new GraphWidget(i);
		m_curve_thread_list[i] = new QThread();
		m_curve_list[i]->moveToThread(m_curve_thread_list[i]);
		//connect(m_curve_thread_list[i], SIGNAL(started()), m_curve_list[i], SLOT(show_curve_xy()));
		connect(m_curve_list[i], SIGNAL(show_tansformer_value_signal(int, float, float)), this, SLOT(show_tansformer_value_slot(int, float, float)), Qt::BlockingQueuedConnection);
		//connect(this, SIGNAL(started()), m_curve_list[i], SLOT(slotTimeout()));
		connect(this, SIGNAL(show_curve_signal()), m_curve_list[i], SLOT(show_curve_xy()));
		connect(this, SIGNAL(clear_curve_signal()), m_curve_list[i], SLOT(clear_curve_slot()));

	}
	//connect(this, SIGNAL(send_fitsrt_curve_region(QString)), m_curve_list[0], SLOT(send_curve_region_name_slot(QString)),Qt::BlockingQueuedConnection);
	//connect(this, SIGNAL(send_second_curve_region(QString)), m_curve_list[1], SLOT(send_curve_region_name_slot(QString)));
	//connect(this, SIGNAL(send_third_curve_region(QString)), m_curve_list[2], SLOT(send_curve_region_name_slot(QString)));
	//connect(this, SIGNAL(curve_data_show_signal(QString, std::vector<cv::KeyPoint>, std::vector<cv::KeyPoint>)), m_curve_list[0], SLOT(curve_data_show_slot(QString, std::vector<cv::KeyPoint>, std::vector<cv::KeyPoint>)));

	ui.curve_show1->setChart(m_curve_list[0]->chart);                           // 将图表对象设置到graphicsView上进行显示
	ui.curve_show1->setRenderHint(QPainter::Antialiasing);
	ui.curve_show1->setMinimumSize(ui.curve_show1->width(), ui.curve_show1->height());
	ui.curve_show1_2->setChart(m_curve_list[1]->chart);                           // 将图表对象设置到graphicsView上进行显示
	ui.curve_show1_2->setRenderHint(QPainter::Antialiasing);
	ui.curve_show1_3->setChart(m_curve_list[2]->chart);                           // 将图表对象设置到graphicsView上进行显示
	ui.curve_show1_3->setRenderHint(QPainter::Antialiasing);
	//ui.curve_show1_4->setChart(m_curve_list[3]->chart);                           // 将图表对象设置到graphicsView上进行显示
	//ui.curve_show1_4->setRenderHint(QPainter::Antialiasing);
	//ui.curve_show1_5->setChart(m_curve_list[4]->chart);                           // 将图表对象设置到graphicsView上进行显示
	//ui.curve_show1_5->setRenderHint(QPainter::Antialiasing);
	//ui.curve_show1_6->setChart(m_curve_list[5]->chart);                           // 将图表对象设置到graphicsView上进行显示
	//ui.curve_show1_6->setRenderHint(QPainter::Antialiasing);



	return true;
}

void DeformationDetect::on_lens_control_clicked()
{

	/*QString data = "FF 01 00 20 00 3F 60";
	QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
	}*/
	LensUI* m_len_ui = new LensUI();
	emit read_focus_signal();
	connect(this, SIGNAL(read_focus_signal()), m_len_ui, SLOT(read_focus_slot()));
	connect(m_len_ui, SIGNAL(read_focus_signal(QString)), this, SLOT(read_lens_focus_slot(QString)));
	m_len_ui->show();
}

void DeformationDetect::on_camera_calib_clicked()
{
	//CalibrationUI *m_calib_camera = new CalibrationUI();
	////m_calib_camera->cal_calibration_param();
	//show_calib_image = true;
	//connect(this, SIGNAL(update_calib_image_signal(QImage)), m_calib_camera, SLOT(update_calib_image_slot(QImage)));
	//connect(m_calib_camera, SIGNAL(read_lens_focus_signal()), this, SLOT(read_lens_focus_slot()));
	//connect(this, SIGNAL(read_focus_signal(QString)), m_calib_camera, SLOT(read_lens_focus_slot(QString)));
	//m_calib_camera->show();

	if (!open_calib_widget)
	{
		ui.frame_5->setHidden(false);
		ui.widget_3->setHidden(true);
		open_calib_widget = true;
		return;
	}
	ui.frame_5->setHidden(true);
	ui.widget_3->setHidden(false);
	open_calib_widget = false;
}

void DeformationDetect::on_snap_image_clicked()
{
	//show_real_img();
	//image_process_thread->start();
	start_save_src_image = true;
	emit save_image_signal(true);
}

void DeformationDetect::on_save_data_clicked()
{
	//GraphWidget m_graph_show;
	////m_graph_show.show();
	//QStackedWidget *stack = new QStackedWidget(this);
	//

	//GraphWidget *subWindow = new GraphWidget();
	//stack->addWidget(subWindow);

	////setCentralWidget(stack);
	//QGridLayout *grid = new QGridLayout();
	//grid->addWidget(stack);
	//ui.frame_10->setLayout(grid);
	//ui.label_7->start_show_curve();
	//ui.label_13->start_show_curve();
	//ui.label_20->start_show_curve();
	//ui.label_21->start_show_curve();
	//ui.label_22->start_show_curve();
	//ui.label_23->start_show_curve();
	//qDebug() << "main thread:" << QThread::currentThreadId();
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys1);
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys2);
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys3);
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys4);
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys5);
	//QtConcurrent::run(this, &DeformationDetect::InitCurveSys6);

	for (int i = 0; i < CURVE_NUM; i++)
	{
		if (!m_curve_thread_list[i]->isRunning())
		{
			m_curve_thread_list[i]->start();
		}
	}
}

void DeformationDetect::on_camera_config_clicked()
{
	//相机参数设置
	CameraUI *m_cameraUi = new CameraUI(this);
	m_cameraUi->show();
}

int DeformationDetect::on_open_camera_clcked()
{
	if (!image_process_thread->isRunning())
	{
		is_start_detected = true;
		image_process_thread->start();
		is_start_detect = true;
	}
	if (!m_model_infer->isRunning())
	{
		m_model_infer->start();
	}
	emit pen_isopen_signal(true);

	//显示曲线子区域名称
	QList<QString> allKeys = curise_region_list.keys();
	int region_count = allKeys.size();
	QString curise_region1, curise_region2, curise_region3;
	switch (region_count)
	{
	case 0:
		curise_region1 = "";
		curise_region2 = "";
		curise_region3 = "";
		break;
	case 1:
		curise_region1 = allKeys.at(0);
		curise_region2 = "";
		curise_region3 = "";
		break;
	case 2:
		curise_region1 = allKeys.at(0);
		curise_region2 = allKeys.at(1);
		curise_region3 = "";
		break;
	default:
		curise_region1 = allKeys.at(0);
		curise_region2 = allKeys.at(1);
		curise_region3 = allKeys.at(2);
		break;
	}

	//开始曲线显示子线程

	if (!m_curve_thread_list[0]->isRunning())
	{
		m_curve_list[0]->SetChartName(curise_region1);
		m_curve_thread_list[0]->start();
	}
	if (!m_curve_thread_list[1]->isRunning())
	{
		m_curve_list[1]->SetChartName(curise_region2);
		m_curve_thread_list[1]->start();
	}
	if (!m_curve_thread_list[2]->isRunning())
	{
		m_curve_thread_list[2]->start();
		m_curve_list[2]->SetChartName(curise_region3);
	}
	painter_all_region();
	//python 初始化
	//wchar_t wstrHomePath[527] = { 0 };
	//QString  strpyHomePath = "C:/Users/Admin/AppData/Local/Programs/Python/Python38";
	//strpyHomePath.toWCharArray(wstrHomePath);
	//Py_SetPythonHome(wstrHomePath);
	//Py_Initialize();
	//import_array();
	//if (!Py_IsInitialized())
	//{
	//	qDebug() << "python初始化失败";
	//}
	//PyRun_SimpleString("print('hello world') ");

	//PyRun_SimpleString("import sys");
	//PyRun_SimpleString("import torch");
	////PyRun_SimpleString("import torch");
	//PyRun_SimpleString("sys.path.append('D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/py_model/')");
	//PyObject *pModule = PyImport_ImportModule("inference");
	//if (pModule == NULL)
	//{
	//	// 获取异常信息
	//	PyObject *ptype, *pvalue, *ptraceback;
	//	PyErr_Fetch(&ptype, &pvalue, &ptraceback);
	//	PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
	//	// 打印异常信息
	//	if (pvalue) {
	//		PyObject* pStr = PyObject_Str(pvalue);
	//		const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
	//		if (pErrorMsg) {
	//			qDebug() << "Error message: " << pErrorMsg;
	//		}
	//		Py_XDECREF(pStr);
	//	}
	//
	//}
	//if (!pModule)
	//{
	//	qDebug() << "导入SarDataMining.py模块失败";
	//}
	//PyObject *func = PyObject_GetAttrString(pModule, "deploy");
	//if (!func)
	//{
	//	qDebug() << "导入函数模块失败";

	//}

	//cv::Mat image = cv::imread("C:/Users/Admin/Desktop/image(0725)/glass.bmp");
	//cv::Mat image2 = cv::imread("C:/Users/Admin/Desktop/image(0725)/Pic_20241028144331136.bmp");

	//auto sz = image.size();
	//int x = sz.width;
	//int y = sz.height;
	//int z = image.channels();
	//npy_intp Dims[3] = { y, x, z }; //注意这个维度数据！

	//PyArrayObject *PyArray = (PyArrayObject *)PyArray_SimpleNewFromData(3, Dims, NPY_UBYTE, (uchar*)image.data);

	///*int row = image.rows;
	//int col = image.cols;
	//int chn = image.channels();
	//int nElem = row * col * chn;
	//uchar *m = new uchar[nElem];
	//std::memcpy(m, image.data, nElem * sizeof(uchar));
	//npy_intp mdim[3] = { row,col,chn };
	//PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UBYTE, (uchar*)m);
	//PyObject* args = PyTuple_New(1);*/
	//int image_count = 12;
	//PyObject* args_list = PyTuple_New(image_count);
	//for (int i = 0;i < image_count;i++)
	//{
	//	int row = image.rows;
	//	int col = image.cols;
	//	int chn = image.channels();
	//	int nElem = row * col * chn;
	//	uchar *m = new uchar[nElem];
	//	std::memcpy(m, image.data, nElem * sizeof(uchar));
	//	npy_intp mdim[3] = { row,col,chn };
	//	PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UINT8, (uchar*)m);
	//	PyTuple_SetItem(args_list, i, param);
	//}
	//PyObject* args = PyTuple_New(1);
	//PyTuple_SetItem(args, 0, args_list);

	////PyObject* pResult = PyObject_CallFunction(func, NULL);
	//PyObject* pResult = PyObject_CallObject(func, args);
	//if (pResult == NULL)
	//{
	//	// 获取异常信息
	//	PyObject *ptype, *pvalue, *ptraceback;
	//	PyErr_Fetch(&ptype, &pvalue, &ptraceback);
	//	PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
	//	// 打印异常信息
	//	if (pvalue) {
	//		PyObject* pStr = PyObject_Str(pvalue);
	//		const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
	//		if (pErrorMsg) {
	//			qDebug() << "Error message: " << pErrorMsg;
	//		}
	//		Py_XDECREF(pStr);
	//	}
	//	return 0;
	//}

	//int list_len = PyObject_Size(pResult);// 计算返回过来的列表长度
	//qDebug() << "result len:" << list_len;
	//// 解析返回值
	////for (int i = 0; i < list_len; ++i) {  // 已知列表长度有20个，预先不知道的话就使用上面定义的list_len
	////	PyObject* pyTuple = PyList_GetItem(pResult, i);
	////	QString strVal = QString::fromUtf8(PyUnicode_AsUTF8(PyList_GetItem(pyTuple, 0)));
	////	int intVal = PyLong_AsLong(PyList_GetItem(pyTuple, 1));
	////	double floatVal = PyFloat_AsDouble(PyList_GetItem(pyTuple, 2));
	////	qDebug() << strVal << intVal << floatVal;	// 打印
	////}
	//PyObject* repr = PyObject_Repr(pResult);
	//PyObject* str = PyUnicode_AsEncodedString(repr, "utf-8", "strict");
	//char* result = PyBytes_AsString(str);
	//qDebug() << "result:" << result;

	////QProcess process;
	////QString pythonpath = "C:/Users/Admin/AppData/Local/Programs/Python/Python38/python.exe";
	////QString script_path = "D:/PythonProject/DeformationDetect/CY_infer/inference.py";
	////// 启动Python进程
	////process.start("python", QStringList() << script_path);

	////// 等待进程结束
	////if (!process.waitForFinished())
	////{
	////	qDebug() << "Failed to finish process!";
	////	return;
	////}

	////// 获取标准输出
	////QString output = process.readAllStandardOutput();
	////qDebug() << output;
	return 0;
}

void DeformationDetect::display_time_slot(QString time)
{
	ui.label->setText(time);
}

void DeformationDetect::StartPointSlot(QPoint p)
{
	/*if (image_process_thread->isRunning())
	{
		is_start_detected = false;
		image_process_thread->quit();
		image_process_thread->wait();
	}*/
	//emit is_show_image_signal(false);
	if (painter_type != 3)
	{
		temp_rect.clear();
		temp_ellipse.clear();
		temp_polygon.clear();
	}


	start_point = p;

	double label_size_w = label_draw->size().width();
	double label_size_h = label_draw->size().height();
	double point_x = p.x();
	double point_y = p.y();

	int ROI_x = (point_x / label_size_w)*img_w;
	int ROI_y = (point_y / label_size_h)*img_h;

	/*ui.label_10->setText(QString::number(ROI_x));
	ui.label_9->setText(QString::number(ROI_y));*/
	//ui.region_line1->setText(QString::number(ROI_x) + "," + QString::number(ROI_y));
	/*region_start_pt_x = ROI_x;
	region_start_pt_y = ROI_y;*/
	if (painter_type == 3)
	{
		current_x = (point_x / label_size_w)*img_w;
		current_y = (point_y / label_size_h)*img_h;
	}
	if (painter_type == 0 || painter_type == 1)
	{
		region_limit_points.clear();
	}
}

void DeformationDetect::StopPointSlot(QPoint p)
{
	//emit is_show_image_signal(true);

	end_point = p;
	double label_size_w = label_img->size().width();
	double label_size_h = label_img->size().height();
	double point_End_x = p.x();
	double point_End_y = p.y();
	double point_Start_x = start_point.x();
	double point_Start_y = start_point.y();
	//计算比例 得出原图ROI的宽高 (因为图片显示在label上大小变化了)
	int ROI_w = (point_End_x / label_size_w)*img_w;
	int ROI_h = (point_End_y / label_size_h)*img_h;

	/*ui.label_11->setText(QString::number(ROI_w));
	ui.label_12->setText(QString::number(ROI_h));*/

}

void DeformationDetect::ReleasePointSlot(QPoint p)
{
	end_point = p;
	double label_size_w = label_draw->size().width();
	double label_size_h = label_draw->size().height();
	label_size_width = label_draw->size().width();
	label_size_height = label_draw->size().height();
	//qDebug() << "small widget size:" << label_size_w << "  " << label_size_h;
	//double point_End_x = p.x();
	//double point_End_y = p.y();
	//double point_Start_x = start_point.x();
	//double point_Start_y = start_point.y();
	//计算比例 得出原图ROI的宽高 (因为图片显示在label上大小变化了)
	/*int ROI_w = ((point_End_x - point_Start_x) / label_size_w)*img_w;
	int ROI_h = ((point_End_y - point_Start_y) / label_size_h)*img_h;*/
	/*int ROI_w = (point_End_x / label_size_w)*img_w;
	int ROI_h = (point_End_y / label_size_h)*img_h;*/
	//ui.region_line2->setText(QString::number(ROI_w) + "," + QString::number(ROI_h));
	region_start_pt_x = (start_point.x() / label_size_w)*img_w;
	region_start_pt_y = (start_point.y() / label_size_h)*img_h;;
	region_end_pt_x = (end_point.x() / label_size_w)*img_w;;
	region_end_pt_y = (end_point.y() / label_size_h)*img_h;;

	if (painter_type == 0)
	{
		cv::Point2f p1 = cv::Point2f(region_start_pt_x, region_start_pt_y);
		cv::Point2f p2 = cv::Point2f(region_start_pt_x, region_end_pt_y);
		cv::Point2f p3 = cv::Point2f(region_end_pt_x, region_end_pt_y);
		cv::Point2f p4 = cv::Point2f(region_end_pt_x, region_start_pt_y);
		region_limit_points.push_back(p1);
		region_limit_points.push_back(p2);
		region_limit_points.push_back(p3);
		region_limit_points.push_back(p4);
	}
	if (painter_type == 1)
	{
		region_limit_points.push_back(cv::Point2f(region_start_pt_x, region_start_pt_y));
		region_limit_points.push_back(cv::Point2f(region_end_pt_x, region_end_pt_y));
	}
	/*if (painter_type == 4)
	{
		region_limit_points.push_back(cv::Point2f(region_end_pt_x, region_end_pt_y));
	}*/
}

void DeformationDetect::PointTextChangeSlot(QString)
{

}

void DeformationDetect::RgihtMouseSlot()
{

	if (painter_type != 4)
	{
		if (abs(region_start_pt_x - region_end_pt_x) < 3 || abs(region_start_pt_y - region_end_pt_y) < 3)
		{
			return;
		}
	}

	//m_add_region.show();
	//on_camera_calib_clicked();
	ui.frame_5->setHidden(false);
	ui.widget_3->setHidden(true);

	temp_rect.clear();
	temp_ellipse.clear();
	//temp_polygon.clear();

	if (painter_type == 0)
	{
		//std::vector<QPoint> new_pts;
		/*double label_size_w = label_draw->size().width();
		double label_size_h = label_draw->size().height();
		qDebug() << "big widget size:" << label_size_w << "  " << label_size_h;
		qDebug() << "src widget size:" << label_size_width << "  " << label_size_height;

		int start_x = (start_point.x() / label_size_width) * label_size_w;
		int start_y = (start_point.y() / label_size_height)*label_size_h;
		int end_x = (end_point.x() / label_size_width)*label_size_w;
		int end_y = (end_point.y() / label_size_height)*label_size_h;
*/
		temp_rect.push_back(start_point);
		temp_rect.push_back(end_point);
		//new_pts.push_back(QPoint(start_x, start_y));
		//new_pts.push_back(QPoint(end_x, end_y));
		//emit update_region_signal(new_pts);
	}
	if (painter_type == 1)
	{
		temp_ellipse.push_back(start_point);
		temp_ellipse.push_back(end_point);
	}
	emit update_all_region_signal();


}

void DeformationDetect::RgihtPolygonMouseSlot(QVector<QPointF> pts)
{
	temp_polygon.clear();
	region_limit_points.clear();
	for (size_t i = 0; i < pts.size(); i++)
	{
		double label_size_w = label_draw->size().width();
		double label_size_h = label_draw->size().height();
		int x = (pts[i].x() / label_size_w)*img_w;
		int y = (pts[i].y() / label_size_h)*img_h;
		region_limit_points.push_back(cv::Point2f(x, y));
		temp_polygon.push_back(QPoint(pts[i].x(), pts[i].y()));
	}
	
}

void DeformationDetect::on_add_pre_point_btn_clicked()
{
	if (!sub_window_isopen)
	{
		QMessageBox::about(this, "子窗口打开", "已打开多个子窗口，请关闭打开的子窗口!!!");
		return;
	}
	m_add_pre_point = new AddPrePoint(this);
	connect(m_add_pre_point, SIGNAL(add_pre_curise_point_signal(QString, QString)), this, SLOT(add_pre_curise_point_slot(QString, QString)));
	m_add_pre_point->show();
	sub_window_isopen = false;

}

void DeformationDetect::on_add_defpre_point_btn_clicked()
{
	if (!sub_window_isopen)
	{
		QMessageBox::about(this, "子窗口打开", "已打开多个子窗口，请关闭打开的子窗口!!!");
		return;
	}
	m_add_defpre_point.setParent(this);
	m_add_defpre_point.setWindowFlags(m_add_defpre_point.windowFlags()| Qt::Dialog);
	m_add_defpre_point.show();
	m_add_defpre_point.show_all_prepoint();
	sub_window_isopen = false;
}

void DeformationDetect::open_pre_piont_lists()
{
	//QString xml_path = "./Cruise.xml";
	//m_point_lists.init_cruise_data(xml_path);
	if (!sub_window_isopen)
	{
		QMessageBox::about(this, "子窗口打开", "已打开多个子窗口，请关闭打开的子窗口!!!");
		return;
	}
	m_point_lists->show();
	sub_window_isopen = false;

}

void DeformationDetect::loop_detect_config()
{
	if (!sub_window_isopen)
	{
		QMessageBox::about(this, "子窗口打开", "已打开多个子窗口，请关闭打开的子窗口!!!");
		return;
	}
	m_loop_detect_config = new LoopDetectConfig(this);
	m_loop_detect_config->show();
	sub_window_isopen = false;
}

void DeformationDetect::warnning_config()
{
	if (!sub_window_isopen)
	{
		QMessageBox::about(this, "子窗口打开", "已打开多个子窗口，请关闭打开的子窗口!!!");
		return;
	}
	
	m_warnning_config->show();
	sub_window_isopen = false;

}

void DeformationDetect::ModelSelect(int index)
{
	if (index == 1)
	{
		//label_draw->clearWidget();
		emit clear_widget_signal();
		label_index = 1;
		emit pen_isopen_signal(true);
	}
	if (index == 0)
	{
		label_index = 0;
		emit pen_isopen_signal(false);
	}
}

void DeformationDetect::on_paint_polygon_btn_clicked()
{
	QMessageBox *box = new QMessageBox(QMessageBox::Question, "提示", "是否绘制多边形子区域？", QMessageBox::Yes | QMessageBox::No, this);
	box->button(QMessageBox::Yes)->setText("确认");
	box->button(QMessageBox::No)->setText("取消");
	int res = box->exec();
	if (QMessageBox::Yes == res)
	{
		painter_type = 4;
		emit pen_type_signal(P_Polygon);
	}
	delete box;
}

void DeformationDetect::on_paint_ellipse_btn_clicked()
{
	QMessageBox *box = new QMessageBox(QMessageBox::Question, "提示", "是否绘制椭圆子区域？", QMessageBox::Yes | QMessageBox::No, this);
	box->button(QMessageBox::Yes)->setText("确认");
	box->button(QMessageBox::No)->setText("取消");
	int res = box->exec();
	if (QMessageBox::Yes == res)
	{
		painter_type = 1;
		emit pen_type_signal(P_Ellipse);
	}
	delete box;
}

void DeformationDetect::on_paint_rect_btn_clicked()
{
	//m_add_region.show();
	QMessageBox *box = new QMessageBox(QMessageBox::Question, "提示", "是否绘制矩形子区域？", QMessageBox::Yes | QMessageBox::No, this);
	box->button(QMessageBox::Yes)->setText("确认");
	box->button(QMessageBox::No)->setText("取消");
	int res = box->exec();
	if (QMessageBox::Yes == res)
	{
		painter_type = 0;
		emit pen_type_signal(P_Rect);
	}
	/*if (QMessageBox::No == res)
	{
	}*/
	
	delete box;
}

void DeformationDetect::on_paint_line_btn_clicked()
{
	//m_add_region.show();

	//emit pen_type_signal(P_Line);
	//painter_all_region();
	m_scale = 1.0f;
	move_pt = QPoint(0,0);
}

void DeformationDetect::on_paint_delete_btn_clicked()
{
	//label_draw->clearWidget();
	emit clear_widget_signal();
}

void DeformationDetect::on_add_feture_point_btn_clicked()
{

}


void DeformationDetect::start_close_add_region_detect_thread_slot()
{
	/*if (!image_process_thread->isRunning())
	{
		is_start_detected = true;
		image_process_thread->start();
	}*/
	emit clear_widget_signal();
}

void DeformationDetect::display_curve_slot()
{

}

bool DeformationDetect::update_curise_region()
{
	curise_region_list.clear();
	python_intput_param = "";
	real_region_name_list.clear();
	QString xml_curent_path = xml_data_root_path + current_curise + ".xml";
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_curent_path);
	if (!file.exists())
	{
		return false;
	}
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return false;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return false;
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
		//QString region_rect = childNode.text();
		real_region_name_list.push_back(point_name);
		QDomNode cnode = childNode.firstChild();
		std::vector<QString>c_data(2);
		//QVector<QPoint> region_point;
		while (!cnode.isNull())
		{
			QDomElement  child_cnode = cnode.toElement();
			QString child_cnode_name = child_cnode.attribute("name");
			QString child_cnode_value = child_cnode.text();
			if (child_cnode_name == "区域点位")
			{
				c_data.at(0) = child_cnode_value;
				QStringList point_list = child_cnode_value.mid(1, child_cnode_value.size() - 2).split("),(");
				/*	for (int k = 0;k < point_list.size();k++)
					{
						QString temp_x = point_list.at(k).split(",")[0];
						QString temp_y = point_list.at(k).split(",")[1];
						QPoint temp_pt = QPoint(int(temp_x.toInt()*label_size_w / img_w), int(temp_y.toInt()*label_size_h / img_h));
						region_point.push_back(temp_pt);
					}*/
			}
			if (child_cnode_name == "标定参数")
			{
				c_data.at(1) = child_cnode_value;
			}

			//获取下一节点元素
			cnode = cnode.nextSibling();
		}
		curise_region_list.insert(point_name, c_data);
		//show_all_real_region.insert(point_name, region_point);
		/*m_curve_list[2]->SetChartName(point_name);
		m_curve_thread_list[2]->start();*/
		//获取下一节点元素
		node = node.nextSibling();
	}


	QList<QString> allKeys = curise_region_list.keys();
	//QList<QString> allKeys2 = show_all_real_region.keys();
	qDebug() << allKeys;
	//qDebug() << allKeys2;
	//QList<TransformerData> allValues = map.values();
	for (int j = 0; j < allKeys.size(); j++)
	{
		std::vector<QString> data = curise_region_list[allKeys.at(j)];
		qDebug() << "zhi:" << allKeys.at(j) << "  " << data.at(0) << "  " << data.at(1);
	}
	/*for (int j = 0; j < allKeys2.size(); j++)
	{
		QVector<QPoint> data = show_all_real_region[allKeys2.at(j)];
		qDebug() << "zhi:" << allKeys2.at(j) << "  " << data;
	}*/

	//python模型参数输入解析
	python_ansys_param(python_intput_param);
	return true;
}

void DeformationDetect::updata_cureve_name()
{
	//显示曲线子区域名称
	QList<QString> allKeys = curise_region_list.keys();
	int region_count = allKeys.size();
	QString curise_region1, curise_region2, curise_region3;
	switch (region_count)
	{
	case 0:
		curise_region1 = "";
		curise_region2 = "";
		curise_region3 = "";
		break;
	case 1:
		curise_region1 = allKeys.at(0);
		curise_region2 = "";
		curise_region3 = "";
		break;
	case 2:
		curise_region1 = allKeys.at(0);
		curise_region2 = allKeys.at(1);
		curise_region3 = "";
		break;
	default:
		curise_region1 = allKeys.at(0);
		curise_region2 = allKeys.at(1);
		curise_region3 = allKeys.at(2);
		break;
	}

	//开始曲线显示子线程
	m_curve_list[0]->SetChartName(curise_region1);
	m_curve_list[1]->SetChartName(curise_region2);
	m_curve_list[2]->SetChartName(curise_region3);

	/*if (!m_curve_thread_list[0]->isRunning())
	{
		m_curve_thread_list[0]->start();
	}
	if (!m_curve_thread_list[1]->isRunning())
	{
		m_curve_thread_list[1]->start();
	}
	if (!m_curve_thread_list[2]->isRunning())
	{
		m_curve_thread_list[2]->start();
	}*/
}

void DeformationDetect::painter_all_region()
{
	double label_size_w = label_draw->size().width();
	double label_size_h = label_draw->size().height();
	show_all_real_region.clear();
	QList<QString> allKeys = curise_region_list.keys();
	for (int j = 0; j < allKeys.size(); j++)
	{
		std::vector<QString> data = curise_region_list[allKeys.at(j)];
		qDebug() << "zhi:" << allKeys.at(j) << "  " << data.at(0) << "  " << data.at(1);
		QVector<QPoint> region_point;
		QStringList point_list = data.at(0).mid(1, data.at(0).size() - 2).split("),(");
		for (int k = 0; k < point_list.size(); k++)
		{
			QString temp_x = point_list.at(k).split(",")[0];
			QString temp_y = point_list.at(k).split(",")[1];
			QPoint temp_pt = QPoint(int(temp_x.toInt()*label_size_w / img_w), int(temp_y.toInt()*label_size_h / img_h));
			region_point.push_back(temp_pt);
		}
		show_all_real_region.insert(allKeys.at(j), region_point);
	}
	emit update_all_region_signal();

}

void DeformationDetect::python_ansys_param(QString &input_param)
{
	QList<QString> allKeys = curise_region_list.keys();
	int region_count = allKeys.size();
	for (int j = 0; j < allKeys.size(); j++)
	{
		std::vector<QString> data = curise_region_list[allKeys.at(j)];
		//qDebug() << "zhi:" << allKeys.at(j) << "  " << data.at(0) << "  " << data.at(1);
		QString name_data = "'" + allKeys.at(j) + "'";
		QString region_data = "[" + data.at(0) + "]";
		QString calib_data = "[" + data.at(1) + "]";
		QString temp_signal_data = "[" + name_data + "," + region_data + "," + calib_data + "]";
		if (j == 0)
		{
			input_param = temp_signal_data;
		}
		else
		{
			input_param = input_param + ";" + temp_signal_data;
		}
	}
	//input_param = "[" + input_param + "]";
	qDebug() << input_param;
}

void DeformationDetect::show_tansformer_value_slot(int curve_index, float x_value, float y_value)
{
	if (curve_index == 0)
	{
		ui.region_line1->setText(QString::number(x_value));
		ui.region_line2->setText(QString::number(y_value));
	}
	if (curve_index == 1)
	{
		ui.region_line3->setText(QString::number(x_value));
		ui.region_line4->setText(QString::number(y_value));
	}
	if (curve_index == 2)
	{
		ui.region_line5->setText(QString::number(x_value));
		ui.region_line6->setText(QString::number(y_value));
	}
	if (is_warnning_flag)
	{
		//报警发送邮箱数据
		m_warnning_config->send_email_user(x_value,y_value);
	}
}

void DeformationDetect::start_detect_thread_solt()
{
	if (!image_process_thread->isRunning())
	{
		is_start_detected = true;
		image_process_thread->start();
	}
}

void DeformationDetect::on_send_tcpdata_btn_clicked()
{
	/*QString data = ui.lineEdit->text();
	emit send_backend_signal(data);*/

	cv::Mat image = cv::imread("C:/Users/Admin/Desktop/image(0725)/Pic_20240725175941432.bmp");
	QImage my_image;
	if (image.channels() > 1)
	{
		my_image = QImage((const unsigned char*)(image.data), image.cols, image.rows, QImage::Format_RGB888);
	}
	else
	{
		my_image = QImage((const unsigned char*)(image.data), image.cols, image.rows, QImage::Format_Indexed8);
	}

	QDateTime penma_time1 = QDateTime::currentDateTime();
	QByteArray imageData;
	QBuffer buffer(&imageData);
	my_image.save(&buffer, "jpg");
	imageData = imageData.toBase64();
	emit send_img_signal(imageData);
	QDateTime penma_time2 = QDateTime::currentDateTime();
	qint64 usetime = penma_time1.msecsTo(penma_time2);
	qDebug() << "transform and send image data time:" << usetime;

}

void DeformationDetect::on_show_curve_widget_btn_clicked()
{
	if (ui.dockWidget_2->isHidden()) {
		ui.dockWidget_2->show();
	}
	else
	{
		ui.dockWidget_2->setHidden(true);
	}
	image_show_lable->resize(show_image_width, show_image_height);
	label_draw->resize(show_image_width, show_image_height);
}

void DeformationDetect::checkself(QTreeWidgetItem* item, int index)
{
	if (item->parent() == nullptr)
	{
		return;
	}
	if (!is_start_detect)
	{
		QMessageBox::about(this, "巡航点位位移曲线展示", "未开始监测，请先打开监测！！");
		return;
	}
	if (item->parent()->text(index) != NULL)
	{
		qDebug() << item->parent()->text(index);
		qDebug() << current_curise;
		if (item->parent()->text(index) != current_curise)
		{
			QMessageBox::about(this, "巡航点位切换", "该区域巡航点位与正在监测的巡航点位不一致，请切换正在监测巡航点位！！");
			return;
		}
	}
	//qDebug() << index;
	//qDebug() << item->text(index);
	QMessageBox::StandardButton button = QMessageBox::information(nullptr, "区域显示", "是否显示该区域位移曲线图",
		QMessageBox::Yes | QMessageBox::No, QMessageBox::NoButton);
	if (button == QMessageBox::StandardButton::Yes) {
		QString current_show_region_name = item->text(index);
		//region_clicked_cureve_show(current_curise, current_show_region_name, g_curve_region_rect[0]);
		//connect(this, SIGNAL(curve_data_show_signal(QString, std::vector<cv::KeyPoint>, std::vector<cv::KeyPoint>)), m_curve_list[0], SLOT(curve_data_show_slot(QString, std::vector<cv::KeyPoint>, std::vector<cv::KeyPoint>)));
		m_curve_list[0]->SetChartName(current_show_region_name);
		if (!m_curve_thread_list[0]->isRunning())
		{
			m_curve_thread_list[0]->start();
		}

	}
	else if (button == QMessageBox::StandardButton::No) {
		return;
	}
}


void DeformationDetect::popMenu(const QPoint&)
{
	QTreeWidgetItem* curItem = ui.treeWidget->currentItem();  //获取当前被点击的节点
	if (curItem == NULL)return;           //这种情况是右键的位置不在treeItem的范围内，即在空白位置右击
	QString wellName = curItem->text(0);
	QAction deleteWell(QString("删除该区域"), this);//删除
	//QAction reNameWell(QString::fromLocal8Bit("&重命名井"), this);//重命名
	//在界面上删除该item
	connect(&deleteWell, SIGNAL(triggered()), this, SLOT(deleteItem()));
	//connect(&reNameWell, SIGNAL(triggered()), this, SLOT(renameWell()));

	QPoint pos;
	QMenu menu(ui.treeWidget);
	menu.addAction(&deleteWell);
	//menu.addAction(&reNameWell);
	menu.exec(QCursor::pos());  //在当前鼠标位置显示
}

void DeformationDetect::deleteItem()
{
	QTreeWidgetItem* curItem = ui.treeWidget->currentItem();  //获取当前被点击的节点
	if (curItem == NULL)return;           //这种情况是右键的位置不在treeItem的范围内，即在空白位置右击
	if (curItem->parent() == nullptr)
	{
		return;
	}

	if (curItem->parent()->text(0) == NULL)
	{
		qDebug() << curItem->parent()->text(0);
		return;
	}

	QString wellName = curItem->text(0);

	QString xml_path = xml_data_root_path + curItem->parent()->text(0) + ".xml";
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement root = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = root.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		if (point_name == wellName)
		{
			root.removeChild(node);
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
	delete curItem;
	//qDebug() << wellName;

	//曲线显示更新
	update_curise_region();
	painter_all_region();
	updata_cureve_name();
	emit clear_curve_signal();
}

void DeformationDetect::userClicked()
{
	qDebug() << "123";
}

//void DeformationDetect::mousePressEvent(QMouseEvent* event)
//{
//	if (event->button() == Qt::RightButton)
//	{
//		QPoint pos = event->pos();
//
//		QTreeWidgetItem* item = ui.treeWidget->currentItem();  // 获取点击位置对应的树节点
//	}
//
//	//QTreeWidget::mousePressEvent(event);
//}

void DeformationDetect::WriteXmlData()
{
	QDomDocument xDoc;
	QDomProcessingInstruction inStruction;
	//写入xml文件头(xml版本信息和编码信息)
	inStruction = xDoc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
	xDoc.appendChild(inStruction);

	//创建根节点并将其添加到xDoc中
	QDomElement root = xDoc.createElement("root");
	xDoc.appendChild(root);

	//创建子节点1
	QDomElement childNode1 = xDoc.createElement("cruise");
	//为子节点childNode1设置属性及属性值
	childNode1.setAttribute("name", "巡航点位1");
	QDomElement ChildNode1_1 = xDoc.createElement("coord_point");
	ChildNode1_1.setAttribute("name", "巡航点位坐标");
	QDomElement ChildNode1_1_1 = xDoc.createElement("P,T,Z");
	ChildNode1_1_1.appendChild(xDoc.createTextNode("1,1,1"));
	ChildNode1_1.appendChild(ChildNode1_1_1);

	QDomElement ChildNode1_2 = xDoc.createElement("region");
	ChildNode1_2.setAttribute("name", "基坑区域");
	QDomElement ChildNode1_2_1 = xDoc.createElement("X,Y,Z");
	ChildNode1_2_1.appendChild(xDoc.createTextNode("2,2,2"));
	ChildNode1_2.appendChild(ChildNode1_2_1);

	QDomElement ChildNode1_3 = xDoc.createElement("region");
	ChildNode1_3.setAttribute("name", "打桩区域");
	QDomElement ChildNode1_3_1 = xDoc.createElement("X,Y,Z");
	ChildNode1_3_1.appendChild(xDoc.createTextNode("3,3,3"));
	ChildNode1_3.appendChild(ChildNode1_3_1);

	childNode1.appendChild(ChildNode1_1);
	childNode1.appendChild(ChildNode1_2);
	childNode1.appendChild(ChildNode1_3);

	//! 为子节点childNode1添加节点值
	//! 创建QDomText对象并设置其值
	//QDomText nodeVal = xDoc.createTextNode("childNode1 Val");
	//使用QDomElement对象的节点，添加节点值需添加QDomText对象，否则有可能不显示该值
	//childNode1.appendChild(nodeVal);
	//将子节点1添加到根节点中
	root.appendChild(childNode1);

	//! 创建一个多级节点childNode2

	//创建多级节点2
	//QDomElement childNode2 = xDoc.createElement("cruise");
	////为多级节点childNode2设置属性及属性值
	//childNode2.setAttribute("name", "巡航点位1");
	////创建多级节点的子节点1
	//QDomElement cChildNode1 = xDoc.createElement("cChildNode1");
	////设置cChildNode1的属性和值
	//cChildNode1.setAttribute("shuxing1", 1);
	////设置cChildNode1的节点值
	//cChildNode1.appendChild(xDoc.createTextNode("cChildNode1 Val"));
	////将cChildNode1节点添加到多级节点中
	//childNode2.appendChild(cChildNode1);

	////创建多级节点的子节点2
	//QDomElement cChildNode2 = xDoc.createElement("cChildNode2");
	////设置cChildNode2的属性和值
	//cChildNode2.setAttribute("shuxing2", 2);
	////设置cChildNode2的节点值
	//cChildNode2.appendChild(xDoc.createTextNode("cChildNode2 Val"));
	////将cChildNode2节点添加到多级节点中
	//childNode2.appendChild(cChildNode2);

	////将多级节点childNode2添加到根节点中
	//root.appendChild(childNode2);

	//指定xml文件路径
	QFile file("./xmlTest.xml");
	//以只读方式打开，并且会清空文件内容
	if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
		return;
	//使用文本流写入文件
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();
}

void DeformationDetect::WriteCruiseData()
{
	QDomDocument xDoc;
	QDomProcessingInstruction inStruction;
	//写入xml文件头(xml版本信息和编码信息)
	inStruction = xDoc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
	xDoc.appendChild(inStruction);

	//创建根节点并将其添加到xDoc中
	QDomElement root = xDoc.createElement("root");
	xDoc.appendChild(root);

	//创建子节点1
	QDomElement childNode1 = xDoc.createElement("cruise");
	//为子节点childNode1设置属性及属性值
	childNode1.setAttribute("name", "巡航点位1");
	childNode1.appendChild(xDoc.createTextNode("1,1,1"));

	QDomElement childNode2 = xDoc.createElement("cruise");
	//为子节点childNode1设置属性及属性值
	childNode2.setAttribute("name", "巡航点位2");
	childNode2.appendChild(xDoc.createTextNode("2,2,2"));

	QDomElement childNode3 = xDoc.createElement("cruise");
	//为子节点childNode1设置属性及属性值
	childNode3.setAttribute("name", "巡航点位3");
	childNode3.appendChild(xDoc.createTextNode("3,3,3"));

	QDomElement childNode4 = xDoc.createElement("cruise");
	//为子节点childNode1设置属性及属性值
	childNode4.setAttribute("name", "巡航点位4");
	childNode4.appendChild(xDoc.createTextNode("4,4,4"));

	root.appendChild(childNode1);
	root.appendChild(childNode2);
	root.appendChild(childNode3);
	root.appendChild(childNode4);



	//指定xml文件路径
	QFile file("./Cruise.xml");
	//以只读方式打开，并且会清空文件内容
	if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
		return;
	//使用文本流写入文件
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();
}

void DeformationDetect::ReadXmlData()
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file("./xmlTest.xml");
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
	QDomElement  childNode1 = node.toElement();
	//获取childNode1的属性值
	QString attri1 = childNode1.attribute("attruKey");
	//获取childNode1的节点值（既然设置节点值需要插入子节点，那么读取也应读取其子节点）
	QDomNode node1Child = childNode1.firstChild();
	QString node1Val = node1Child.nodeValue();

	//输出属性值和节点值
	qDebug() << "第一个子节点的属性值和节点值";
	qDebug() << attri1 << node1Val;

	//将节点移至下一节点的位置
	node = node.nextSibling();

	//! 获取第二个节点，并使用循环获取其中的各值
	QDomElement  childNode2 = node.toElement();
	qDebug() << "第二节点的读取";
	//获取childNode1的属性值
	QString attri2 = childNode2.attribute("attruKey");
	qDebug() << "第二节点的属性值:" << attri2;

	//获取第二节点中的第一子节点
	QDomNode cChildNode = childNode2.firstChild();
	while (!cChildNode.isNull()) {
		//获取当前子节点的对象
		QDomElement e = cChildNode.toElement();
		if (!e.isNull()) {
			qDebug() << e.firstChild().nodeValue(); // the node really is an element.
		}
		//获取下一节点元素
		cChildNode = cChildNode.nextSibling();
	}
}

void DeformationDetect::ReadCruiseData()
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QString xml_path = QCoreApplication::applicationDirPath() + "/xml_data/" + "com.xml";
	qDebug() << xml_path;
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
	QDomElement root = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = root.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		QString node_value = childNode.text();
		qDebug() << point_name;
		qDebug() << node_value;
		//获取下一节点元素
		node = node.nextSibling();
	}
}

void DeformationDetect::add_curise_data_slot(QString curise_name, QString yuntai_point, QString lens_point)
{
	update_tree_curise_slot(curise_name);
	emit add_curise_data_signal(curise_name, yuntai_point, lens_point);
}

void DeformationDetect::updata_tree_curise_data(QString curise_name)
{
	int index = ui.treeWidget->topLevelItemCount();
	QTreeWidgetItem *topItem = new QTreeWidgetItem(ui.treeWidget);

	topItem->setText(index, curise_name);
	ui.treeWidget->addTopLevelItem(topItem);

	QTreeWidgetItem *item11 = new QTreeWidgetItem(topItem);
	item11->setText(0, "子区域1");
	item11->setIcon(0, QIcon("./Resources/Distance_3.png"));
	QTreeWidgetItem *item12 = new QTreeWidgetItem(topItem);
	item12->setText(0, "子区域2");
	item12->setIcon(0, QIcon("./Resources/Distance_3.png"));

	QTreeWidgetItem *item13 = new QTreeWidgetItem(topItem);
	item13->setText(0, "子区域3");
	item13->setIcon(0, QIcon("./Resources/Distance_3.png"));
}

void DeformationDetect::update_tree_curise_slot(QString curise_name)
{
	init_curise_xml_file(curise_name);
	int index = ui.treeWidget->topLevelItemCount();
	QTreeWidgetItem *topItem = new QTreeWidgetItem();
	topItem->setText(0, curise_name);

	QString xml_curent_path = xml_data_root_path + curise_name + ".xml";
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_curent_path);
	if (!file.exists())
	{
		return;
	}
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement root = xDoc.documentElement();
	QDomNode node = root.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		QTreeWidgetItem *child_item = new QTreeWidgetItem(topItem);
		child_item->setText(0, point_name);
		child_item->setIcon(0, QIcon("./Resources/Distance_3.png"));
		//获取下一节点元素
		node = node.nextSibling();
	}

	ui.treeWidget->addTopLevelItem(topItem);
}

QString DeformationDetect::init_tree_curise_region(QString curise_name)
{
	return "";
	//QString xml_curent_path = xml_data_root_path + current_curise + ".xml";
	////创建QDomDocument对象
	//QDomDocument xDoc;
	////指定读取的xml文件路径
	//QFile file(xml_curent_path);
	//if (!file.exists())
	//{
	//	return;
	//}
	////xml文件以只读方式打卡
	//if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	//	return;
	////调用setContent函数设置数据源
	//if (!xDoc.setContent(&file)) {
	//	file.close();
	//	return;
	//}
	//file.close();

	////获取xDoc中的QDomElement对象
	//QDomElement root = xDoc.documentElement();
	//QDomNode node = root.firstChild();
	////!获取第一个子节点，并读取其属性及其值
	//while (!node.isNull()) {
	//	QDomElement  childNode = node.toElement();
	//	QString point_name = childNode.attribute("name");
	//	QString node_value = childNode.text();
	//	qDebug() << point_name;
	//	qDebug() << node_value;
	//	//获取下一节点元素
	//	node = node.nextSibling();
	//}
}

void DeformationDetect::update_tree_curise_region(QString curise_name, QString region_name)
{
	int count = ui.treeWidget->topLevelItemCount(); //顶层节点数量
	for (int i = 0; i < count; i++)
	{
		QTreeWidgetItem *item = ui.treeWidget->topLevelItem(i);
		QString top_name = item->text(0);
		if (top_name == curise_name)
		{
			QTreeWidgetItem *child_item = new QTreeWidgetItem(item);
			child_item->setText(0, region_name);
			child_item->setIcon(0, QIcon("./Resources/Distance_3.png"));
			break;
		}
	}

}

void DeformationDetect::reduce_tree_curise_slot(QString curise_name)
{
	QString xml_curent_path = xml_data_root_path + curise_name + ".xml";

	//指定读取的xml文件路径
	QFile file(xml_curent_path);
	if (file.exists())
	{
		file.remove();
	}
	int count = ui.treeWidget->topLevelItemCount(); //顶层节点数量
	for (int i = 0; i < count; i++)
	{
		QTreeWidgetItem *item = ui.treeWidget->topLevelItem(i);
		QString top_name = item->text(0);
		if (top_name == curise_name)
		{
			delete item;
			break;
		}
	}

	if (current_curise == curise_name)
	{
		//曲线显示更新
		update_curise_region();
		painter_all_region();
		updata_cureve_name();
		emit clear_curve_signal();
	}
}

void DeformationDetect::add_pre_curise_point_slot(QString curise_name, QString point)
{
	current_curise = curise_name;
	current_point = point;
	ui.label_15->setText(curise_name);
	//曲线显示更新
	update_curise_region();
	painter_all_region();
	updata_cureve_name();

	emit clear_curve_signal();
	m_add_defpre_point.trans_yuntai_lens(curise_name);
}

void DeformationDetect::on_pushButton_clicked()
{
	m_add_region.show();
}

void DeformationDetect::init_curise_xml_file(QString xml_data)
{
	make_curise_xml_file(xml_data);
}

void DeformationDetect::make_curise_xml_file(QString xml_data)
{
	QString xml_curent_path = xml_data_root_path + xml_data + ".xml";
	QFile file(xml_curent_path);
	if (!file.exists())
	{
		//file.remove();
		QDomDocument xDoc;
		QDomProcessingInstruction inStruction;
		//写入xml文件头(xml版本信息和编码信息)
		inStruction = xDoc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
		xDoc.appendChild(inStruction);
		//创建根节点并将其添加到xDoc中
		QDomElement root = xDoc.createElement("cruise");
		root.setAttribute("name", xml_data);
		xDoc.appendChild(root);
		//指定xml文件路径
		QFile file(xml_curent_path);
		//以只读方式打开，并且会清空文件内容
		if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
			return;
		//使用文本流写入文件
		QTextStream outputStream(&file);
		xDoc.save(outputStream, 4); //缩进四格
		file.close();
	}
}

void DeformationDetect::add_curise_region(QString region_name)
{
	/*if (abs(region_start_pt_x - region_end_pt_x) < 10 || abs(region_start_pt_y - region_end_pt_y) < 10)
	{
		QMessageBox::about(this, "添加子区域", "子区域范围太小，请重新绘制区域！！");
		return;
	}*/
	//label_draw->clearWidget();
	emit clear_widget_signal();
	QString xml_curent_path = xml_data_root_path + current_curise + ".xml";
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_curent_path);
	if (!file.exists())
	{
		QMessageBox::about(this, "添加子区域", "该巡航点位不存在！！");
		return;
	}
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement root = xDoc.documentElement();
	QDomElement children = xDoc.createElement("region");
	children.setAttribute("name", region_name);

	QDomElement cchildren1 = xDoc.createElement("param");
	cchildren1.setAttribute("name", "区域点位");
	if (region_limit_points.size() < 2)
	{
		return;
	}
	QString region_pts;
	for (int i = 0; i < region_limit_points.size(); i++)
	{
		QString region_pt1 = "(" + QString::number(region_limit_points.at(i).x) + "," + QString::number(region_limit_points.at(i).y) + ")";
		if (i == 0)
		{
			region_pts = region_pt1;
		}
		else
		{
			region_pts = region_pts + "," + region_pt1;
		}
	}
	/*QString region_pt1 = "(" + QString::number(region_limit_points.at(0).x) + "," + QString::number(region_limit_points.at(0).y) + ")";
	QString region_pt2 = "(" + QString::number(region_limit_points.at(1).x) + "," + QString::number(region_limit_points.at(1).y) + ")";
	QString region_pt3 = "(" + QString::number(region_limit_points.at(2).x) + "," + QString::number(region_limit_points.at(2).y) + ")";
	QString region_pt4 = "(" + QString::number(region_limit_points.at(3).x) + "," + QString::number(region_limit_points.at(3).y) + ")";*/
	//cchildren1.appendChild(xDoc.createTextNode(region_pt1 + "," + region_pt2 + "," + region_pt3 + "," + region_pt4));
	cchildren1.appendChild(xDoc.createTextNode(region_pts));

	QDomElement cchildren2 = xDoc.createElement("param");
	cchildren2.setAttribute("name", "标定参数");
	QString param = QString::number(C(0, 0)) + "," + QString::number(C(1, 0)) + "," + QString::number(C(2, 0)) + ","
		+ QString::number(C(3, 0)) + "," + QString::number(C(4, 0)) + "," + QString::number(C(5, 0)) + ","
		+ QString::number(C(6, 0)) + "," + QString::number(C(7, 0));
	cchildren2.appendChild(xDoc.createTextNode(param));

	children.appendChild(cchildren1);
	children.appendChild(cchildren2);
	root.appendChild(children);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();

	//树形增加子区域显示
	update_tree_curise_region(current_curise, region_name);
}

bool DeformationDetect::region_clicked_cureve_show(QString curise_name, QString region_name, QString &region_rect)
{
	QString xml_curent_path = xml_data_root_path + current_curise + ".xml";
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_curent_path);
	if (!file.exists())
	{
		QMessageBox::about(this, "添加子区域", "该巡航点位不存在！！");
		return false;
	}
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return false;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return false;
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
		if (point_name == region_name)
		{
			region_rect = childNode.text();
			/*QStringList pt_list= region_pt.split(",");
			qDebug() << pt_list;*/
			return true;
		}
		//获取下一节点元素
		node = node.nextSibling();
	}
	return false;
}

void DeformationDetect::read_lens_focus_slot()
{
	emit read_focus_signal();
}

void DeformationDetect::read_lens_focus_slot(QString data)
{
	//qDebug() << "xxxx" << data;
	emit read_focus_signal(data);
}

void DeformationDetect::on_start_calib_btn_clicked()
{
	//if (!is_calib_flag)
	//{
	//	QMessageBox::about(nullptr, "打开相机", "请连接打开相机！！");
	//	return;
	//}
	QString region_name = ui.lineEdit->text();
	if (region_name.isEmpty() || region_name.isNull())
	{
		QMessageBox::about(nullptr, "区域名称", "请输入区域名称！！");
		return;
	}
	//重名判断
	if (real_region_name_list.size() > 0)
	{
		for (int i = 0; i < real_region_name_list.size(); i++)
		{
			if (region_name == real_region_name_list.at(i))
			{
				QMessageBox::about(this, "添加子区域", "子区域名称重复，请重新输入！！");
				return;
			}
		}
	}
	//is_press_slot = true;
	ui.groupBox->setEnabled(true);
	ui.groupBox_5->setEnabled(true);
	ui.groupBox_2->setEnabled(true);
	ui.groupBox_3->setEnabled(true);
	ui.calib_param_btn->setEnabled(true);
	ui.finish_calib_btn->setEnabled(true);
	ui.delete_points_btn->setEnabled(true);

	painter_type = 3;
	emit pen_type_signal(P_Point);
	//emit is_painter_signal(true);
}

void DeformationDetect::on_calib_param_btn_clicked()
{
	if (ui.lineEdit_29->text().isEmpty())
	{
		QMessageBox::about(nullptr, "标定点距离", "请输入标定点2到标定点1距离！！");
		return;
	}
	if (ui.lineEdit_31->text().isEmpty())
	{
		QMessageBox::about(nullptr, "标定点距离", "请输入标定点3到标定点1距离！！");
		return;
	}
	if (ui.lineEdit_33->text().isEmpty())
	{
		QMessageBox::about(nullptr, "标定点距离", "请输入标定点3到标定点2距离！！");
		return;
	}
	if (ui.lineEdit_35->text().isEmpty())
	{
		QMessageBox::about(nullptr, "标定点距离", "请输入标定点4到标定点1距离！！");
		return;
	}
	if (ui.lineEdit_37->text().isEmpty())
	{
		QMessageBox::about(nullptr, "标定点距离", "请输入标定点4到标定点2距离！！");
		return;
	}
	dis_lists[0] = ui.lineEdit_29->text().toFloat();
	dis_lists[1] = ui.lineEdit_31->text().toFloat();
	dis_lists[2] = ui.lineEdit_33->text().toFloat();
	dis_lists[3] = ui.lineEdit_35->text().toFloat();
	dis_lists[4] = ui.lineEdit_37->text().toFloat();
	/*calib_point_lists.push_back(cv::Point3f(1361, 339, 0));
	calib_point_lists.push_back(cv::Point3f(1355, 482, 0));
	calib_point_lists.push_back(cv::Point3f(1562, 332, 0));
	calib_point_lists.push_back(cv::Point3f(1559, 489, 0));*/
	//if (calib_point_lists.size() < 4)
	//{
	//	QMessageBox::about(nullptr, "标定点数", "标定点数少于4，请继续选择标定点！！");
	//	return;
	//}
	float x1 = 0.0, x2 = 0.0, x3, x4, y1 = 0, y2, y3, y4;
	//cv::Point2f pt1(0, 0), pt2, pt3, pt4;
	/*y2 = std::sqrtf(pow(calib_point_lists.at(0).x - calib_point_lists.at(1).x, 2) +
		pow(calib_point_lists.at(0).y - calib_point_lists.at(1).y, 2) +
		pow(calib_point_lists.at(0).z - calib_point_lists.at(1).z, 2));*/
		//y2 = 102.6;
	y2 = dis_lists[0];
	if (!y2)
	{
		QMessageBox::about(nullptr, "标定点距离为0", "请输入标定点2到标定点1距离！！");
		return;
	}
	//float L3_1 = 148.94;
	//float L3_2 = 185.21;
	float L3_1 = dis_lists[1];
	if (!L3_1)
	{
		QMessageBox::about(nullptr, "标定点距离为0", "请输入标定点3到标定点1距离！！");
		return;
	}
	float L3_2 = dis_lists[2];
	if (!L3_2)
	{
		QMessageBox::about(nullptr, "标定点距离为0", "请输入标定点3到标定点2距离！！");
		return;
	}

	y3 = (pow(L3_1, 2) - pow(L3_2, 2) + y2 * y2) / (2 * y2);
	x3 = std::sqrt(pow(L3_1, 2) - y3 * y3);
	/*
		float L4_1 = 185.57;
		float L4_2 = 154.42;*/
	float L4_1 = dis_lists[3];
	if (!L4_1)
	{
		QMessageBox::about(nullptr, "标定点距离为0", "请输入标定点4到标定点1距离！！");
		return;
	}
	float L4_2 = dis_lists[4];
	if (!L4_2)
	{
		QMessageBox::about(nullptr, "标定点距离为0", "请输入标定点4到标定点2距离！！");
		return;
	}
	y4 = (pow(L4_1, 2) - pow(L4_2, 2) + y2 * y2) / (2 * y2);
	x4 = std::sqrt(pow(L4_1, 2) - y4 * y4);

	cv::Point2f pt1(x1, y1), pt2(x2, y2), pt3(x3, y3), pt4(x4, y4);
	std::vector<cv::Point2f>real_pts;
	real_pts.push_back(pt1);
	real_pts.push_back(pt2);
	real_pts.push_back(pt3);
	real_pts.push_back(pt4);

	cal_calibration_param(image_pixel_pts, real_pts);
	qDebug() << " start calib";
}

void DeformationDetect::on_finish_calib_btn_clicked()
{
	//this->close();
	QString region_name = ui.lineEdit->text();
	if (region_name.isEmpty())
	{
		QMessageBox::about(this, "区域点位名称", "请输入区域点位名称");
		return;
	}
	add_curise_region(region_name);
	ui.frame_5->setHidden(true);
	ui.widget_3->setHidden(false);

	//曲线显示更新
	update_curise_region();
	painter_all_region();
	updata_cureve_name();

	//QVector<QPoint> tem_pt;
	//tem_pt.push_back(start_point);
	//tem_pt.push_back(end_point);
	rect_list.push_back(temp_rect);
	ellipse_list.push_back(temp_ellipse);
	polygon_list.push_back(temp_polygon);
	temp_rect.clear();
	temp_ellipse.clear();
	temp_polygon.clear();
	emit update_all_region_signal();

	//标定界面更新
	delete_all_calib();
	ui.lineEdit->clear();
	ui.groupBox->setEnabled(false);
	ui.groupBox_5->setEnabled(false);
	ui.groupBox_2->setEnabled(false);
	ui.groupBox_3->setEnabled(false);
	ui.calib_param_btn->setEnabled(false);
	ui.finish_calib_btn->setEnabled(false);
	ui.delete_points_btn->setEnabled(false);

}

void DeformationDetect::on_delete_points_btn_clicked()
{
	delete_all_calib();
}

void DeformationDetect::delete_all_calib()
{
	ui.lineEdit_2->clear();
	ui.lineEdit_3->clear();
	ui.lineEdit_4->clear();
	ui.lineEdit_7->clear();
	ui.lineEdit_8->clear();
	ui.lineEdit_9->clear();
	ui.lineEdit_10->clear();
	ui.lineEdit_11->clear();

	ui.lineEdit_20->clear();
	ui.lineEdit_21->clear();
	ui.lineEdit_23->clear();
	ui.lineEdit_24->clear();
	ui.lineEdit_25->clear();
	ui.lineEdit_26->clear();
	ui.lineEdit_22->clear();
	ui.lineEdit_27->clear();
	ui.lineEdit_28->clear();

	ui.lineEdit_29->clear();
	ui.lineEdit_31->clear();
	ui.lineEdit_33->clear();
	ui.lineEdit_35->clear();
	ui.lineEdit_37->clear();
}

void DeformationDetect::on_exist_calib_btn_clicked()
{
	ui.frame_5->setHidden(true);
	ui.widget_3->setHidden(false);
	temp_rect.clear();
	temp_ellipse.clear();
	temp_polygon.clear();
	on_paint_delete_btn_clicked();

	//标定界面更新
	delete_all_calib();
	ui.lineEdit->clear();
	ui.groupBox->setEnabled(false);
	ui.groupBox_5->setEnabled(false);
	ui.groupBox_2->setEnabled(false);
	ui.groupBox_3->setEnabled(false);
	ui.calib_param_btn->setEnabled(false);
	ui.finish_calib_btn->setEnabled(false);
	ui.delete_points_btn->setEnabled(false);
}

void DeformationDetect::on_add_first_point_btn_clicked()
{
	ui.lineEdit_2->setText(QString::number(current_x));
	ui.lineEdit_3->setText(QString::number(current_y));
	if (!current_x || !current_y)
	{
		QMessageBox::about(nullptr, "选择像素坐标", "像素坐标为0，请重新选择！！");
		return;
	}
	image_pixel_pts[0] = cv::Point2f(float(current_x), float(current_y));
}

void DeformationDetect::on_add_second_point_btn_clicked()
{
	ui.lineEdit_4->setText(QString::number(current_x));
	ui.lineEdit_7->setText(QString::number(current_y));
	if (!current_x || !current_y)
	{
		QMessageBox::about(nullptr, "选择像素坐标", "像素坐标为0，请重新选择！！");
		return;
	}
	image_pixel_pts[1] = cv::Point2f(float(current_x), float(current_y));
}

void DeformationDetect::on_add_third_point_btn_clicked()
{
	ui.lineEdit_8->setText(QString::number(current_x));
	ui.lineEdit_9->setText(QString::number(current_y));
	if (!current_x || !current_y)
	{
		QMessageBox::about(nullptr, "选择像素坐标", "像素坐标为0，请重新选择！！");
		return;
	}
	image_pixel_pts[2] = cv::Point2f(float(current_x), float(current_y));
}

void DeformationDetect::on_add_fourth_point_btn_clicked()
{
	ui.lineEdit_10->setText(QString::number(current_x));
	ui.lineEdit_11->setText(QString::number(current_y));
	if (!current_x || !current_y)
	{
		QMessageBox::about(nullptr, "选择像素坐标", "像素坐标为0，请重新选择！！");
		return;
	}
	image_pixel_pts[3] = cv::Point2f(float(current_x), float(current_y));
}

void DeformationDetect::cal_calibration_param(std::vector<cv::Point2f> image_list, std::vector<cv::Point2f> real_list)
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
	for (int i = 0; i < real_list.size(); i++)
	{
		qDebug() << real_list.at(i).x << "  " << real_list.at(i).y;
		if (i == 0)
		{
			ui.lineEdit_20->setText(QString::number(real_list.at(i).x));
			ui.lineEdit_21->setText(QString::number(real_list.at(i).y));
		}
		if (i == 1)
		{
			ui.lineEdit_22->setText(QString::number(real_list.at(i).x));
			ui.lineEdit_23->setText(QString::number(real_list.at(i).y));
		}
		if (i == 2)
		{
			ui.lineEdit_24->setText(QString::number(real_list.at(i).x));
			ui.lineEdit_25->setText(QString::number(real_list.at(i).y));
		}
		if (i == 3)
		{
			ui.lineEdit_26->setText(QString::number(real_list.at(i).x));
			ui.lineEdit_27->setText(QString::number(real_list.at(i).y));
		}
	}
	C = A.colPivHouseholderQr().solve(B);
	qDebug() << C(0, 0) << C(1, 0) << C(2, 0) << C(3, 0) << C(4, 0) << C(5, 0) << C(6, 0) << C(7, 0);
	QString calib_result = QString::number(C(0, 0)) + "," + QString::number(C(1, 0)) + "," + QString::number(C(2, 0)) + ","
		+ QString::number(C(3, 0)) + "," + QString::number(C(4, 0)) + "," + QString::number(C(5, 0)) + ","
		+ QString::number(C(6, 0)) + "," + QString::number(C(7, 0));
	ui.lineEdit_28->setText(calib_result);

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

	//write_calib_param(C);
	//Eigen::Matrix<float, 8, 1> calib_param;
	//read_calib_param(cursie_point_name, calib_param);

	Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;

	for (int j = 0; j < image_list.size(); j++)
	{
		D(0, 0) = (float)(C(0, 0) - image_list.at(j).x*C(6, 0));
		D(0, 1) = (float)(C(1, 0) - image_list.at(j).x*C(7, 0));
		D(1, 0) = (float)(C(3, 0) - image_list.at(j).y*C(6, 0));
		D(1, 1) = (float)(C(4, 0) - image_list.at(j).y*C(7, 0));

		E(0, 0) = (float)(image_list.at(j).x - C(2, 0));
		E(1, 0) = (float)(image_list.at(j).y - C(5, 0));

		F = D.colPivHouseholderQr().solve(E);
		qDebug() << F(0, 0) << F(1, 0);
	}
}

void DeformationDetect::start_infer_slot()
{
	emit invoke_infer_signal();
}

void DeformationDetect::update_curve_show_slot()
{
	emit show_curve_signal();
}

void DeformationDetect::resizeEvent(QResizeEvent *event)
{
	double label_size_w = label_draw->size().width();
	double label_size_h = label_draw->size().height();
	painter_all_region();
}

void DeformationDetect::on_detect_btn_clicked()
{
	if (start_stop_detect)
	{
		if (!image_process_thread->isRunning() || image_process_thread->isFinished())
		{
			is_start_detected = true;
			image_process_thread->start();
			is_start_detect = true;
			is_first_image_flag = true;
			emit pen_isopen_signal(true);

			//显示曲线子区域名称
			QList<QString> allKeys = curise_region_list.keys();
			int region_count = allKeys.size();
			QString curise_region1, curise_region2, curise_region3;
			switch (region_count)
			{
			case 0:
				curise_region1 = "";
				curise_region2 = "";
				curise_region3 = "";
				break;
			case 1:
				curise_region1 = allKeys.at(0);
				curise_region2 = "";
				curise_region3 = "";
				break;
			case 2:
				curise_region1 = allKeys.at(0);
				curise_region2 = allKeys.at(1);
				curise_region3 = "";
				break;
			default:
				curise_region1 = allKeys.at(0);
				curise_region2 = allKeys.at(1);
				curise_region3 = allKeys.at(2);
				break;
			}

			//开始曲线显示子线程

			if (!m_curve_thread_list[0]->isRunning())
			{
				m_curve_list[0]->SetChartName(curise_region1);
				m_curve_thread_list[0]->start();
			}
			if (!m_curve_thread_list[1]->isRunning())
			{
				m_curve_list[1]->SetChartName(curise_region2);
				m_curve_thread_list[1]->start();
			}
			if (!m_curve_thread_list[2]->isRunning())
			{
				m_curve_thread_list[2]->start();
				m_curve_list[2]->SetChartName(curise_region3);
			}
			painter_all_region();

			ui.detect_btn->setStyleSheet("border-image: url(://DeformationDetect/Resources/stop_detect.png);");
			start_stop_detect = false;
		}

		if (!m_model_infer->isRunning() || m_model_infer->isFinished())
		{
			is_start_detected = true;
			m_model_infer->start();
		}
	}
	else
	{
		if (image_process_thread->isRunning() || !image_process_thread->isFinished())
		{
			is_start_detected = false;
			is_first_image_flag = false;
			image_process_thread->quit();
			start_stop_detect = true;
			ui.detect_btn->setStyleSheet("border-image: url(://DeformationDetect/Resources/start_detect.png);");
		}
		/*if (m_model_infer->isRunning() || !m_model_infer->isFinished())
		{
			is_start_detected = false;
			m_model_infer->requestInterruption();
			m_model_infer->quit();
		}*/
	}
}

