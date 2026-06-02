#include "GraphWidget.h"

GraphWidget::GraphWidget(int index, QObject *parent)
	: QObject(parent)
{
	InitChart();
	curve_index = index;
	//qDebug() << curve_index;
	
}

GraphWidget::~GraphWidget()
{}

void GraphWidget::InitChart()
{
	//折线图
	/*m_timer = new QTimer(this);
	m_timer->setSingleShot(false);*/
	//QObject::connect(m_timer, SIGNAL(timeout()), this, SLOT(slotTimeout()));
	sysTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
	// 创建横纵坐标轴并设置显示范围
	m_axisX = new QValueAxis();
	m_axisY = new QValueAxis();
	m_axisX->setTitleText("Time:" + sysTime);
	m_axisY->setTitleText("Displacement");
	m_axisX->setMin(0);
	m_axisY->setMin(-50);
	m_axisX->setMax(AXIS_MAX_X);
	m_axisY->setMax(AXIS_MAX_Y);

	m_axisX->setTickCount(5 + 1);//加1是为了凑整，“1”是0的代指，可以自行修改不加1后带来的变化。
	m_axisY->setTickCount(5 + 1);//这两个是设置网格数量
	m_axisX->setGridLineVisible(false);//隐藏网格线
	m_axisY->setGridLineVisible(false);

	// 创建曲线绘制对象
	x_lineSeries = new QLineSeries();
	y_lineSeries = new QLineSeries();
	x_lineSeries->setPointsVisible(false);
	y_lineSeries->setPointsVisible(false);

	chart = new QChart();
	chart->setTheme(QtCharts::QChart::ChartThemeBlueCerulean);

	//chart->setBackgroundVisible(true);
	//m_chart->setBackgroundBrush(Qt::transparent);//设置为透明
	//chart->setBackgroundBrush(Qt::lightGray);
	
	QChart::AnimationOptions aniOptions = QChart::AllAnimations;
	chart->setAnimationOptions(aniOptions);

	// 将图例隐藏
	//chart->legend()->hide();
	// 关联series，这一步很重要，必须要将series关联到QChart才能将数据渲染出来：
	chart->addAxis(m_axisX, Qt::AlignBottom);                      // 将X轴添加到图表上
	chart->addAxis(m_axisY, Qt::AlignLeft);
	chart->addSeries(x_lineSeries);
	chart->addSeries(y_lineSeries);
	chart->setAnimationOptions(QChart::SeriesAnimations);
	// 开启OpenGL，QLineSeries支持GPU绘制，Qt其他有的图表类型是不支持的。
	x_lineSeries->setUseOpenGL(true);
	y_lineSeries->setUseOpenGL(true);
	x_lineSeries->setName("x");
	x_lineSeries->setColor(Qt::red);
	x_lineSeries->setPen(QPen(Qt::red, 2));
	y_lineSeries->setName("y");
	y_lineSeries->setColor(Qt::green);
	y_lineSeries->setPen(QPen(Qt::green, 2));
	// 创建默认的坐标系（笛卡尔坐标）
	//chart->createDefaultAxes();
	// 设置图表标题
	//chart->setTitle(QStringLiteral("Displacement,Time"));
	//chart->setTitle(curve_name);


	x_lineSeries->attachAxis(m_axisX);
	x_lineSeries->attachAxis(m_axisY);
	y_lineSeries->attachAxis(m_axisX);
	y_lineSeries->attachAxis(m_axisY);
	//QChartView *view = new QChartView(chart);
	//// 开启抗锯齿，让显示效果更好
	//view->setRenderHint(QPainter::Antialiasing);
	//view->resize(400, 300);
	//// 显示图表
	//view->show();
	//ui.graphicsView->setChart(chart);                           // 将图表对象设置到graphicsView上进行显示
	//ui.graphicsView->setRenderHint(QPainter::Antialiasing);

}

void GraphWidget::SetChartName(QString curve_name)
{
	show_region_name = curve_name;
	if (chart)
	{
		chart->setTitle(curve_name);
	}
}

void GraphWidget::slotTimeout()
{
	while (true)
	{
		int pointcountx = x_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
		int pointcounty = y_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
		int point_x = rand() % AXIS_MAX_Y;
		int point_y = rand() % AXIS_MAX_Y;
		x_lineSeries->append(QPointF(pointCount, point_x));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
		y_lineSeries->append(QPointF(pointCount, point_y));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
		if (pointcountx > 60)
		{
			x_lineSeries->removePoints(0, x_lineSeries->points().size() - 60);
			y_lineSeries->removePoints(0, y_lineSeries->points().size() - 60);
			QList<QPointF> ptx_lists, pty_lists;
			for (size_t i = 0; i < 60; i++)
			{
				ptx_lists << QPointF(i, x_lineSeries->at(i).y());
				pty_lists << QPointF(i, y_lineSeries->at(i).y());
			}
			x_lineSeries->clear();
			x_lineSeries->replace(ptx_lists);
			y_lineSeries->clear();
			y_lineSeries->replace(pty_lists);
		}
		sysTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
		m_axisX->setTitleText("Time:" + sysTime);
		pointCount++;

		//QThread::msleep(200);
	}
}

//void GraphWidget::show_curve_xy()
//{
//	while (true)
//	{
//		try
//		{
//			//qDebug() << curve_index;
//			if (curve_index == 0)
//			{
//				show_region_name = g_curve_region_rect[0];
//			}
//			if (curve_index == 1)
//			{
//				show_region_name = g_curve_region_rect[1];
//			}
//			if (curve_index == 2)
//			{
//				show_region_name = g_curve_region_rect[2];
//			}
//			//qDebug() <<"current thread:"<< QThread::currentThreadId() <<"   " << "show_region_name:" << show_region_name;
//		/*	std::vector<cv::KeyPoint>src_pts, out_pts;
//			m_mutex.lock();
//			src_pts = g_src_pts;
//			out_pts = g_out_pts;
//			m_mutex.unlock();*/
//			m_mutex.lock();
//			curve_data_show_slot(show_region_name, g_src_pts, g_out_pts);
//			m_mutex.unlock();
//
//			//int pointcountx = x_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
//			//int pointcounty = y_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
//			ptx_lists.append(QPointF(pointCount, trans_x_value));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
//			pty_lists.append(QPointF(pointCount, trans_y_value));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
//			std::vector<float> y_list;
//			y_list.clear();
//			if (ptx_lists.size() > 60 && pty_lists.size() > 60)
//			{
//				ptx_lists.removeFirst();
//				pty_lists.removeFirst();
//				//x_lineSeries->removePoints(0, x_lineSeries->points().size() - 60);
//				//y_lineSeries->removePoints(0, y_lineSeries->points().size() - 60);
//				QList<QPointF> ptx_lists1, pty_lists1;
//				for (size_t i = 0; i < 60; i++)
//				{
//					ptx_lists1 << QPointF(i, ptx_lists.at(i).y());
//					pty_lists1 << QPointF(i, pty_lists.at(i).y());
//					y_list.push_back(abs(ptx_lists.at(i).y()));
//					y_list.push_back(abs(pty_lists.at(i).y()));
//				}
//				ptx_lists.clear();
//				pty_lists.clear();
//				ptx_lists = ptx_lists1;
//				pty_lists = pty_lists1;
//			}
//			float y_max_lend = std::accumulate(y_list.begin(), y_list.end(), 0) / y_list.size();
//			m_axisY->setRange(-y_max_lend, y_max_lend);
//			//x_lineSeries->clear();
//			x_lineSeries->replace(ptx_lists);
//			//y_lineSeries->clear();
//			y_lineSeries->replace(pty_lists);
//
//			if (ptx_lists.size() < 60)
//			{
//				pointCount++;
//			}
//			if (ptx_lists.size() == 60)
//			{
//				pointCount = 60;
//			}
//
//
//			sysTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
//			m_axisX->setTitleText("Time:" + sysTime);
//		}
//		catch (const std::exception *e)
//		{
//			qDebug() << " GraphWidget cureve exception:" << e->what();
//		}
//		emit show_tansformer_value_signal(curve_index, trans_x_value, trans_y_value);
//		QThread::msleep(200);
//	}
//}

void GraphWidget::show_curve_xy()
{
	try
	{
		//qDebug() << curve_index;
	/*	if (curve_index == 0)
		{
			show_region_name = "测试区域1";
		}
		if (curve_index == 1)
		{
			show_region_name = "测试区域2";
		}
		if (curve_index == 2)
		{
			show_region_name = "测试区域3";
		}*/
		if (show_region_name.isEmpty())
		{
			return;
		}
		//qDebug() <<"current children thread "+QString::number(curve_index)+":"<< QThread::currentThreadId() <<"   " << "show_region_name:" << show_region_name;
	/*	std::vector<cv::KeyPoint>src_pts, out_pts;
		m_mutex.lock();
		src_pts = g_src_pts;
		out_pts = g_out_pts;
		m_mutex.unlock();*/
		std::vector<TransformerData>result_list;
		curve_data_show_slot(show_region_name, result_list);
		if (result_list.size() ==0 )
		{
			return;
		}
		for (size_t i = 0;i < result_list.size();i++)
		{
			qDebug() << "x:" << result_list.at(i).x << "  " << "y:" << result_list.at(i).y;
		}

		//int pointcountx = x_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
		//int pointcounty = y_lineSeries->points().size();//随时获得当前序列的点数，用作后面X轴一直递增
		std::vector<float>tem_x_list;
		std::vector<float>tem_y_list;
		for (size_t i = 0; i < result_list.size(); i++)
		{
			ptx_lists.append(QPointF(pointCount, result_list.at(i).x+random(10)));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
			pty_lists.append(QPointF(pointCount, result_list.at(i).y+random(10)));  // 更新显示（随机生成最大Y轴坐标以内的一个数）
			tem_x_list.push_back(result_list.at(i).x + random(10));
			tem_y_list.push_back(result_list.at(i).y + random(10));
		}
		if (result_list.size() > 0)
		{
			trans_x_value = *std::max_element(tem_x_list.begin(), tem_x_list.end());
			trans_y_value = *std::max_element(tem_y_list.begin(), tem_y_list.end());
		}
	
		std::vector<float>y_list;
		y_list.clear();
		if (ptx_lists.size() > 60 && pty_lists.size() > 60)
		{
			//ptx_lists.removeFirst();
			//pty_lists.removeFirst();
			//x_lineSeries->removePoints(0, x_lineSeries->points().size() - 60);
			//y_lineSeries->removePoints(0, y_lineSeries->points().size() - 60);
			QList<QPointF> ptx_lists1, pty_lists1;
			for (size_t i = ptx_lists.size()-60; i < ptx_lists.size(); i++)
			{
				ptx_lists1 << QPointF(i+60- ptx_lists.size(), ptx_lists.at(i).y());
				pty_lists1 << QPointF(i + 60 - ptx_lists.size(), pty_lists.at(i).y());
				y_list.push_back(abs(ptx_lists.at(i).y()));
				y_list.push_back(abs(pty_lists.at(i).y()));
			}
			ptx_lists.clear();
			pty_lists.clear();
			ptx_lists = ptx_lists1;
			pty_lists = pty_lists1;
			float y_max_lend = *std::max_element(y_list.begin(), y_list.end());
			//m_axisY->setRange(-y_max_lend, y_max_lend);
			m_axisY->setMin(-y_max_lend);
			m_axisY->setMax(y_max_lend);
		}
		//x_lineSeries->clear();
		//x_lineSeries->attachAxis(m_axisY);
		x_lineSeries->replace(ptx_lists);
		//y_lineSeries->clear();
		//y_lineSeries->attachAxis(m_axisY);
		y_lineSeries->replace(pty_lists);
		

		if (ptx_lists.size() < 60)
		{
			pointCount++;
		}
		if (ptx_lists.size() == 60)
		{
			pointCount = 60;
		}

		emit show_tansformer_value_signal(curve_index, trans_x_value, trans_y_value);

		sysTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
		m_axisX->setTitleText("Time:" + sysTime);
	}
	catch (const std::exception *e)
	{
		qDebug() << " GraphWidget cureve exception:" << e->what();
	}
}

void GraphWidget::clear_curve_slot()
{
	pointCount = 0;
	ptx_lists.clear();
	pty_lists.clear();
	x_lineSeries->clear();
	y_lineSeries->clear();
}

void GraphWidget::start_show_curve()
{
	//if (m_timer->isActive())
	//{
	//	m_timer->stop();
	//	//  ui->starttime->setText("启动定时器");//提示按个人需要可加可不加
	//}
	//else
	//{

	//	m_timer->start(1000);//更改括号内数值可改变随机数出现速度，计时
	// //   ui->starttime->setText("停止定时器");
	// //pointCount = 0;//此语句将会导致每次暂停后再开启会从零开始。
	//}
	slotTimeout();
}

void GraphWidget::curve_data_show_slot(QString pts, std::vector<cv::Point2f> src_feture_pts, std::vector<cv::Point2f> out_feture_pts)
{
	try
	{
		if (pts.isEmpty() || pts.isNull())
		{
			return;
		}
		QStringList pt_list = pts.split(",");
		int start_pt_x = pt_list.at(0).toInt() < pt_list.at(2).toInt() ? pt_list.at(0).toInt() : pt_list.at(2).toInt();
		int start_pt_y = pt_list.at(1).toInt() < pt_list.at(3).toInt() ? pt_list.at(1).toInt() : pt_list.at(3).toInt();
		int end_pt_x = pt_list.at(0).toInt() > pt_list.at(2).toInt() ? pt_list.at(0).toInt() : pt_list.at(2).toInt();
		int end_pt_y = pt_list.at(1).toInt() > pt_list.at(3).toInt() ? pt_list.at(1).toInt() : pt_list.at(3).toInt();

		//std::vector<float> src_x_list, src_y_list, out_x_list, out_y_list;
		double src_x_list = 0, src_y_list = 0, out_x_list = 0, out_y_list = 0;
		int point_num = 0;

		if (out_feture_pts.size() != src_feture_pts.size())
		{
			qDebug() << "out_feture_pts.size !=  src_feture_pts.size";
			return;
		}

		for (int i = 0; i < out_feture_pts.size(); i++)
		{
			float out_pt_x = out_feture_pts.at(i).x;
			float out_pt_y = out_feture_pts.at(i).y;
			float src_pt_x = src_feture_pts.at(i).x;
			float src_pt_y = src_feture_pts.at(i).y;
			if (out_pt_x >= start_pt_x && out_pt_x <= end_pt_x && out_pt_y >= start_pt_y && out_pt_y <= end_pt_y)
			{
				/*out_x_list.push_back(pt_x);
				out_y_list.push_back(pt_y);
				src_x_list.push_back(src_feture_pts.at(i).pt.x);
				src_y_list.push_back(src_feture_pts.at(i).pt.y);*/
				//cal_real_pts(out_pt_x, out_pt_y);
				//cal_real_pts(src_pt_x, src_pt_y);
				out_x_list += out_pt_x;
				out_y_list += out_pt_y;
				src_x_list += src_pt_x;
				src_y_list += src_pt_y;
				point_num += 1;
				//qDebug() << "fiter out_pts:" << pt_x << " " << pt_y  <<"     "<< "src_pts: " << src_feture_pts.at(i).pt.x<<"  "<< src_feture_pts.at(i).pt.y;
			}
		}


		/*if (src_x_list.size()==0 || out_x_list.size()==0)
		{
			return;
		}*/
		if (point_num == 0)
		{
			return;
		}

		//trans_x_value = std::accumulate(out_x_list.begin(), out_x_list.end(), 0) / out_x_list.size() - std::accumulate(src_x_list.begin(), src_x_list.end(), 0) / src_x_list.size();
		//trans_y_value = std::accumulate(out_y_list.begin(), out_y_list.end(), 0) / out_y_list.size() - std::accumulate(src_y_list.begin(), src_y_list.end(), 0) / src_y_list.size();
		//float x1 =  std::accumulate(out_x_list.begin(), out_x_list.end(), 0) / out_x_list.size();
		//float x2 =  std::accumulate(src_x_list.begin(), src_x_list.end(), 0) / src_x_list.size();
		//float y1 =  std::accumulate(out_y_list.begin(), out_y_list.end(), 0) / out_y_list.size();
		//float y2 =  std::accumulate(src_y_list.begin(), src_y_list.end(), 0) / src_y_list.size();

		float x1 = out_x_list / point_num;
		float x2 = src_x_list / point_num;
		float y1 = out_y_list / point_num;
		float y2 = src_y_list / point_num;

		//转换到实际物理坐标系下
		cal_real_pts(x1, y1);
		cal_real_pts(x2, y2);
		
		trans_x_value = x1 - x2;
		trans_y_value = y1 - y2;

		/*qDebug() << trans_x_value;
		qDebug() << trans_y_value;*/
		/*trans_x_value = roundf(trans_x_value * 10) / 10;
		trans_y_value = roundf(trans_y_value * 10) / 10;*/
		trans_x_value = (float)((int)(trans_x_value * 100)) / 100;
		trans_y_value = (float)((int)(trans_y_value * 100)) / 100;
		//qDebug() << trans_x_value;
		//qDebug() << trans_y_value;
	}

	catch (const std::exception *e)
	{
		qDebug() << "trans x_y value exception:" << e->what();
	}
	return;
}

void GraphWidget::curve_data_show_slot(QString pts, std::vector<QPointF> src_feture_pts, std::vector<QPointF> out_feture_pts)
{
	try
	{
		if (pts.isEmpty() || pts.isNull())
		{
			return;
		}
		QStringList pt_list = pts.split(",");
		int start_pt_x = pt_list.at(0).toInt() < pt_list.at(2).toInt() ? pt_list.at(0).toInt() : pt_list.at(2).toInt();
		int start_pt_y = pt_list.at(1).toInt() < pt_list.at(3).toInt() ? pt_list.at(1).toInt() : pt_list.at(3).toInt();
		int end_pt_x = pt_list.at(0).toInt() > pt_list.at(2).toInt() ? pt_list.at(0).toInt() : pt_list.at(2).toInt();
		int end_pt_y = pt_list.at(1).toInt() > pt_list.at(3).toInt() ? pt_list.at(1).toInt() : pt_list.at(3).toInt();

		//std::vector<float> src_x_list, src_y_list, out_x_list, out_y_list;
		double src_x_list = 0, src_y_list = 0, out_x_list = 0, out_y_list = 0;
		int point_num = 0;

		if (out_feture_pts.size() != src_feture_pts.size())
		{
			qDebug() << "out_feture_pts.size !=  src_feture_pts.size";
			return;
		}

		for (int i = 0; i < out_feture_pts.size(); i++)
		{
			float out_pt_x = out_feture_pts.at(i).x();
			float out_pt_y = out_feture_pts.at(i).y();
			float src_pt_x = src_feture_pts.at(i).x();
			float src_pt_y = src_feture_pts.at(i).y();
			if (out_pt_x >= start_pt_x && out_pt_x <= end_pt_x && out_pt_y >= start_pt_y && out_pt_y <= end_pt_y)
			{
				/*out_x_list.push_back(pt_x);
				out_y_list.push_back(pt_y);
				src_x_list.push_back(src_feture_pts.at(i).pt.x);
				src_y_list.push_back(src_feture_pts.at(i).pt.y);*/
				//cal_real_pts(out_pt_x, out_pt_y);
				//cal_real_pts(src_pt_x, src_pt_y);
				out_x_list += out_pt_x;
				out_y_list += out_pt_y;
				src_x_list += src_pt_x;
				src_y_list += src_pt_y;
				point_num += 1;
				//qDebug() << "fiter out_pts:" << pt_x << " " << pt_y  <<"     "<< "src_pts: " << src_feture_pts.at(i).pt.x<<"  "<< src_feture_pts.at(i).pt.y;
			}
		}


		/*if (src_x_list.size()==0 || out_x_list.size()==0)
		{
			return;
		}*/
		if (point_num == 0)
		{
			return;
		}

		//trans_x_value = std::accumulate(out_x_list.begin(), out_x_list.end(), 0) / out_x_list.size() - std::accumulate(src_x_list.begin(), src_x_list.end(), 0) / src_x_list.size();
		//trans_y_value = std::accumulate(out_y_list.begin(), out_y_list.end(), 0) / out_y_list.size() - std::accumulate(src_y_list.begin(), src_y_list.end(), 0) / src_y_list.size();
		//float x1 =  std::accumulate(out_x_list.begin(), out_x_list.end(), 0) / out_x_list.size();
		//float x2 =  std::accumulate(src_x_list.begin(), src_x_list.end(), 0) / src_x_list.size();
		//float y1 =  std::accumulate(out_y_list.begin(), out_y_list.end(), 0) / out_y_list.size();
		//float y2 =  std::accumulate(src_y_list.begin(), src_y_list.end(), 0) / src_y_list.size();

		float x1 = out_x_list / point_num;
		float x2 = src_x_list / point_num;
		float y1 = out_y_list / point_num;
		float y2 = src_y_list / point_num;

		//转换到实际物理坐标系下
		cal_real_pts(x1, y1);
		cal_real_pts(x2, y2);

		trans_x_value = x1 - x2;
		trans_y_value = y1 - y2;

		/*qDebug() << trans_x_value;
		qDebug() << trans_y_value;*/
		/*trans_x_value = roundf(trans_x_value * 10) / 10;
		trans_y_value = roundf(trans_y_value * 10) / 10;*/
		trans_x_value = (float)((int)(trans_x_value * 100)) / 100;
		trans_y_value = (float)((int)(trans_y_value * 100)) / 100;
		//qDebug() << trans_x_value;
		//qDebug() << trans_y_value;
	}

	catch (const std::exception *e)
	{
		qDebug() << "trans x_y value exception:" << e->what();
	}
	return;
}

void GraphWidget::curve_data_show_slot(QString region_name, std::vector<TransformerData>& result_data_list)
{
	try
	{
		if (region_name.isEmpty() || region_name.isNull())
		{
			return;
		}
		for (size_t i = 0; i < cal_result_data_list.size(); i++)
		{
			QMap<QString, TransformerData> map = cal_result_data_list.at(i);
			QList<QString> allKeys = map.keys();

			for (int j = 0; j < allKeys.size(); j++)
			{
				if (region_name == allKeys.at(j))
				{
					TransformerData xy = map[allKeys.at(j)];
					result_data_list.push_back(xy);
					break;
				}
			}
		}

		/*trans_x_value = x1 - x2;
		trans_y_value = y1 - y2;

		trans_x_value = (float)((int)(trans_x_value * 100)) / 100;
		trans_y_value = (float)((int)(trans_y_value * 100)) / 100;*/
		//qDebug() << trans_x_value;
		//qDebug() << trans_y_value;
	}

	catch (const std::exception *e)
	{
		qDebug() << "trans x_y value exception:" << e->what();
	}
	return;
}

void GraphWidget::send_curve_region_name_slot(QString region_name)
{
	show_region_name = region_name;
}

bool GraphWidget::isMatrixZeroOrOne(Eigen::Matrix<float, 8, 1> matrix) {
	for (int i = 0; i < matrix.rows(); ++i) {
		for (int j = 0; j < matrix.cols(); ++j) {
			if (matrix(i, j) != 0 && matrix(i, j) != 1) {
				return false; // 发现非0或非1的元素，返回false
			}
		}
	}
	return true; // 所有元素都是0或1，返回true
}

bool GraphWidget::cal_real_pts(float&x, float&y)
{
	//转换到实际物理坐标系下
	Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;
	/*current_calib_param(0, 0) = 9.34061;
	current_calib_param(1, 0) = -0.388665;
	current_calib_param(2, 0) = 1660;
	current_calib_param(3, 0) = 1.94955;
	current_calib_param(4, 0) = 1.50458;
	current_calib_param(5, 0) = 383;
	current_calib_param(6, 0) = 0.00424614;
	current_calib_param(7, 0) = -0.000194224;*/
	if (!isMatrixZeroOrOne(current_calib_param))
	{
		D(0, 0) = (float)(current_calib_param(0, 0) - x * current_calib_param(6, 0));
		D(0, 1) = (float)(current_calib_param(1, 0) - x * current_calib_param(7, 0));
		D(1, 0) = (float)(current_calib_param(3, 0) - y * current_calib_param(6, 0));
		D(1, 1) = (float)(current_calib_param(4, 0) - y * current_calib_param(7, 0));

		E(0, 0) = (float)(x - current_calib_param(2, 0));
		E(1, 0) = (float)(y - current_calib_param(5, 0));

		F = D.colPivHouseholderQr().solve(E);
		//qDebug() << F(0, 0) << F(1, 0);
		x = F(0, 0);
		y = F(1, 0);
		return true;
	}
	return false;

}
