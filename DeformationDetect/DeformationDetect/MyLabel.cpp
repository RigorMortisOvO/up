#include "MyLabel.h"

MyLabel::MyLabel(PainterType painter_type, QWidget *parent) :QLabel(parent)
{
	this->StartPoint = QPoint(0, 0);
	this->EndPoint = QPoint(0, 0);
	this->lineColor = QColor(Qt::red);
	this->lineSize = 2;
	m_painter_type = painter_type;
	connect(this, &MyLabel::resizeEvent, this, &MyLabel::onResize);

}

MyLabel::~MyLabel()
{}
void MyLabel::PaintRect(QPoint start, QPoint stop) {
	//外部类绘制的函数
	StartPoint = start;
	EndPoint = stop;
	update();  //更新label显示 调用paintEvent事件
}

void MyLabel::is_painter_slot(bool painter)
{
	is_painter = painter;
}

void MyLabel::pen_type_slot(PainterType painter_type)
{
	m_painter_type = painter_type;
	if (painter_type == P_Polygon)
	{
		bLeftClick = true;
		point_list.clear();
	}
	clearWidget();
}

//绘制事件
void MyLabel::paintEvent(QPaintEvent *event)
{
	QLabel::paintEvent(event);//必须有，才能让背景图片显示出来
	QPainter painter(this);
	painter.translate(move_pt); // 平移
	//painter.translate(current_point); // 平移
	painter.scale(m_scale, m_scale); // 缩放

	if (is_painter)
	{
		QPen pen;
		pen.setColor(lineColor);
		pen.setWidth(lineSize);
		painter.setPen(pen);
		QFont font;
		font.setPointSize(10);
		font.setFamily("Microsoft YaHei"); // 设置字体为微软雅黑
		painter.setFont(font);
		//painter.drawText(rect(), Qt::AlignCenter, QString::fromWCharArray(L"你好，世界!"));

		QList<QString> all_region_name = show_all_real_region.keys();
		for (int j = 0; j < all_region_name.size(); j++)
		{
			QVector<QPoint> data = show_all_real_region[all_region_name.at(j)];

			if (data.size() == 2)
			{
				painter.drawEllipse(QRect(data.at(0), data.at(1)));
			}
			else
			{
				if (data.size() == 4)
				{
					float dis1 = data.at(0).x() - data.at(1).x();
					float dis2 = data.at(0).y() - data.at(3).y();
					float dis3 = data.at(2).x() - data.at(3).x();
					float dis4 = data.at(2).y() - data.at(1).y();
					if (abs(dis1) <= 1 && abs(dis2) <= 1 && abs(dis3) <= 1 && abs(dis4) <= 1)
					{
						painter.drawRect(QRect(data[0].x(), data[0].y()
							, data[2].x() - data[0].x(), data[2].y() - data[0].y()));
					}
					else
					{
						QVector<QLineF> lines;
						for (int i = 0; i < data.size() - 1; i++)
						{
							QLineF line(QPointF(data.at(i).x(), data.at(i).y()), QPointF(data.at(i + 1).x(), data.at(i + 1).y()));
							lines.push_back(line);
						}
						if (point_list.size() > 0)
						{
							QLineF line(QPointF(data.at(data.size() - 1).x(), data.at(data.size() - 1).y()), QPointF(data.at(0).x(), data.at(0).y()));
							lines.push_back(line);
						}
						painter.drawLines(lines);
					}
				}
				else
				{
					QVector<QLineF> lines;
					for (int i = 0; i < data.size() - 1; i++)
					{
						QLineF line(QPointF(data.at(i).x(), data.at(i).y()), QPointF(data.at(i + 1).x(), data.at(i + 1).y()));
						lines.push_back(line);
					}
					if (point_list.size() > 0)
					{
						QLineF line(QPointF(data.at(data.size() - 1).x(), data.at(data.size() - 1).y()), QPointF(data.at(0).x(), data.at(0).y()));
						lines.push_back(line);
					}
					painter.drawLines(lines);
				}
			}
			painter.drawText(data[0].x(), data[0].y(), all_region_name.at(j));
		}

		if (m_painter_type == P_Rect)
		{
			/*QRect rect = QRect(StartPoint.x(), StartPoint.y()
				, EndPoint.x() - StartPoint.x(), EndPoint.y() - StartPoint.y());*/
			painter.drawRect(QRect(StartPoint.x(), StartPoint.y()
				, EndPoint.x() - StartPoint.x(), EndPoint.y() - StartPoint.y()));
			//painter.drawText(rect, Qt::AlignLeft, QString::fromWCharArray(L"你好，世界!"));
			painter.drawText(StartPoint.x(), StartPoint.y(), QString::fromWCharArray(L"你好，世界!"));
		}
		if (temp_rect.size() > 0)
		{
			painter.drawRect(QRect(temp_rect.at(0).x(), temp_rect.at(0).y()
				, temp_rect.at(1).x() - temp_rect.at(0).x(), temp_rect.at(1).y() - temp_rect.at(0).y()));
		}
		if (m_painter_type == P_Line)
		{
			painter.drawLine(StartPoint, EndPoint);
		}
		if (m_painter_type == P_Point)
		{
			this->lineSize = 5;
			/*	int p_x = StartPoint.x()/m_scale - move_pt.x();
				int p_y = StartPoint.y()/m_scale - move_pt.y();*/
		/*	int p_x = (StartPoint.x() - move_pt.x()) / m_scale;
			int p_y = (StartPoint.y() - move_pt.y()) / m_scale;
			painter.drawPoint(QPoint(p_x, p_y));*/
			painter.drawPoint(StartPoint);
		}
		if (m_painter_type == P_Ellipse)
		{
			this->lineSize = 5;
			painter.drawEllipse(QRect(StartPoint, EndPoint));
			painter.drawText(StartPoint.x(), StartPoint.y(), QString::fromWCharArray(L"你好，世界!"));
		}
		if (temp_ellipse.size() > 0)
		{
			painter.drawEllipse(QRect(temp_ellipse.at(0), temp_ellipse.at(1)));
		}
		if (m_painter_type == P_Polygon)
		{
			QVector<QLineF> lines;
			for (int i = 0; i < point_list.size() - 1; i++)
			{
				QLineF line(QPointF(point_list.at(i).x(), point_list.at(i).y()), QPointF(point_list.at(i + 1).x(), point_list.at(i + 1).y()));
				lines.push_back(line);
			}
			if (point_list.size() > 0)
			{
				QLineF line(QPointF(point_list.at(point_list.size() - 1).x(), point_list.at(point_list.size() - 1).y()), EndPoint);
				lines.push_back(line);
			}
			painter.drawLines(lines);
			painter.drawText(StartPoint.x(), StartPoint.y(), QString::fromWCharArray(L"你好，世界!"));
		}

		if (temp_polygon.size() > 0)
		{
			QVector<QLineF> lines;
			for (int i = 0; i < temp_polygon.size() - 1; i++)
			{
				QLineF line(QPointF(temp_polygon.at(i).x(), temp_polygon.at(i).y()), QPointF(temp_polygon.at(i + 1).x(), temp_polygon.at(i + 1).y()));
				lines.push_back(line);
			}
			if (point_list.size() > 0)
			{
				QLineF line(QPointF(temp_polygon.at(temp_polygon.size() - 1).x(), temp_polygon.at(temp_polygon.size() - 1).y()), QPointF(temp_polygon.at(0).x(), temp_polygon.at(0).y()));
				lines.push_back(line);
			}
			painter.drawLines(lines);
		}

	}
}
//鼠标按下
void MyLabel::mousePressEvent(QMouseEvent *e)
{
	//	StartPoint = e->pos();
	//	EndPoint = e->pos();
	//	//设置按下flag为true
	//	isPressed = true;
	//	//发送开始位置坐标信号给主窗体
	//	emit StartPointSignal(StartPoint);
	//	//    qDebug()<<"开始"<<StartPoint;

	if (is_painter)
	{
		if (e->button() == Qt::LeftButton)
		{
			StartPoint = e->pos();
			EndPoint = e->pos();
			point_list.push_back(QPointF(StartPoint.x(), StartPoint.y()));
			//设置按下flag为true
			isPressed = true;
			//发送开始位置坐标信号给主窗体
			if (m_painter_type == P_Point)
			{
				int p_x = (StartPoint.x() - move_pt.x()) / m_scale;
				int p_y = (StartPoint.y() - move_pt.y()) / m_scale;
				StartPoint = QPoint(p_x, p_y);
			}
			emit StartPointSignal(StartPoint);
			//    qDebug()<<"开始"<<StartPoint;
		}
		if (e->button() == Qt::RightButton)
		{
			emit RgihtMouseSignal();
		}
		if (e->button() == Qt::MidButton)
		{
			src_pt = e->pos();
			middle_pressed = true;
		}
	}
}

//鼠标移动
void MyLabel::mouseMoveEvent(QMouseEvent *e)
{
	if (is_painter)
	{
		/*if (e->button() == Qt::LeftButton)
		{*/
		if (isPressed)
		{
			//获得结束点的坐标
			EndPoint = e->pos();
			//发送结束位置坐标信号给主窗体
			//emit StopPointSignal(EndPoint);
			update();  //更新label显示 调用paintEvent事件
			//qDebug()<<"按下移动"<<EndPoint;
		}
		//}
		if (middle_pressed)
		{
			last_pt = e->pos();
			int dx = last_pt.x() - src_pt.x();
			int dy = last_pt.y() - src_pt.y();
			move_pt += QPoint(dx, dy);
			x_move += dx;
			y_move += dy;
			update();
			//src_pt = e->pos();
		}
	}

}

//鼠标抬起
void MyLabel::mouseReleaseEvent(QMouseEvent *e)
{
	if (is_painter)
	{
		if (e->button() == Qt::LeftButton)
		{
			isPressed = false;
			ReleasePoint = EndPoint;
			emit ReleasePointSignal(ReleasePoint);
			update();
		}
		if (e->button() == Qt::MidButton)
		{
			middle_pressed = false;
			last_pt = e->pos();
			int dx = last_pt.x() - src_pt.x();
			int dy = last_pt.y() - src_pt.y();
			move_pt += QPoint(dx, dy);
			update();
			/*x_move += dx;
			y_move += dy;
			update();*/
		}
	}
}

void MyLabel::mouseDoubleClickEvent(QMouseEvent *event)
{
	bLeftClick = false;
	point_list.push_back(point_list[0]);

	if (m_painter_type == P_Polygon)
	{
		emit RgihtPolygonMouseSignal(point_list);
	}
	update();
	//point_list.clear();

	//singalDrawOver();
	//if (m_painter_type == P_Polygon)
	//{
	//	for (int i = 0; i < point_list.size(); i++)
	//	{
	//		polygon_pts.append(point_list.at(i));
	//	}
	//	//QPainter painter(this);
	//	QRectF boundingRect = polygon_pts.boundingRect();
	//	//painter.drawRect(boundingRect);
	//	QPoint p1(boundingRect.x(), boundingRect.y());
	//	QPoint p2(boundingRect.x() + boundingRect.width(), boundingRect.y() + boundingRect.width());
	//	/*	p1.x() = boundingRect.x();
	//		p1.y = boundingRect.y();
	//		p2.x = boundingRect.y()+ boundingRect.width();
	//		p2.y = boundingRect.y() + boundingRect.width();*/
	//	emit RgihtPolygonMouseSignal(point_list);
	//}
}

void MyLabel::wheelEvent(QWheelEvent *event)
{
	double numDegrees = event->angleDelta().y() / 180.0;

	if (numDegrees > 0)
	{
		m_scale *= 1.1;
	}
	else
	{
		m_scale *= 0.9;
	}

	//QList<QString> all_region_name = show_all_real_region.keys();
	//for (int j = 0; j < all_region_name.size(); j++)
	//{
	//	QVector<QPoint> data = show_all_real_region[all_region_name.at(j)];
	//	for (int i = 0;i< data.size();i++)
	//	{
	//		data[i] = QPoint(data[i].x()*m_scale, data[i].y()*m_scale);
	//	/*	temp.x = data[i].x()*m_scale;
	//		temp.y = data[i].y()*m_scale;*/
	//	}
	//	show_all_real_region[all_region_name.at(j)] = data;
	//}
	current_point = event->pos();
	update();
}

void MyLabel::setLineColor(const QColor lineColor)
{
	this->lineColor = lineColor;
}

void MyLabel::setLineSize(const int lineSize)
{
	this->lineSize = lineSize;
}

QPoint MyLabel::getStartPoint()
{
	return StartPoint;
}

QPoint MyLabel::getEndPoint()
{
	return EndPoint;
}

void MyLabel::clearWidget()
{
	StartPoint = QPoint(0, 0);
	EndPoint = QPoint(0, 0);
	point_list.clear();
	polygon_pts.clear();
	update();
}

void MyLabel::updateWidget(std::vector<QPoint>pts)
{
	if (m_painter_type == P_Rect || m_painter_type == P_Ellipse)
	{
		StartPoint = pts.at(0);
		EndPoint = pts.at(1);
		update();
	}
}

void MyLabel::update_wdiget()
{
	update();
}

void MyLabel::onResize(QResizeEvent *event)
{
	QSize newSize = event->size();
	qDebug() << "Size changed to:" << newSize.width() << "x" << newSize.height();
}
