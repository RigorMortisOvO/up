#include "PlayImage.h"

PlayImage::PlayImage(QWidget *parent)
{
	// 适用调色板设置背景色
	QPalette palette(this->palette());
	palette.setColor(QPalette::Background, Qt::black);   //设置背景黑色

	this->setPalette(palette);
	this->setAutoFillBackground(true);

	this->StartPoint = QPoint(0, 0);
	this->EndPoint = QPoint(0, 0);
	this->lineColor = QColor(Qt::red);
	this->lineSize = 5;

	this->setStyleSheet("background-color:none");
	//this->setAttribute(Qt::WA_TranslucentBackground);
}

PlayImage::~PlayImage()
{
	
}
void PlayImage::updateImage(QImage image)
{
	/*updatePixmap(QPixmap::fromImage(image));*/
	//m_mutex.lock();
	m_qimage = image;
	//m_mutex.unlock();
	update();
}

/**
 * @brief        传入QPixmap图片
 * @param pixmap
 */
void PlayImage::updatePixmap(const QPixmap &pixmap)
{
	m_mutex.lock();
	m_pixmap = pixmap;
	m_mutex.unlock();
	update();
}

/**
 * @brief        使用Qpainter显示图片
 * @param event
 */
//void PlayImage::paintEvent(QPaintEvent *event)
//{
//	//QPainter painter(this);
//	if (!m_qimage.isNull())
//	{
//		QPainter* painter = new QPainter(this);
//#if 0
//		// 经过粗略测试，QImage先缩放后转为QPixmap的方式在图像比较小时耗时少，图片越大耗时越大
//		QPixmap pixmap = QPixmap::fromImage(m_image.scaled(this->size(), Qt::KeepAspectRatio));
//		// 先将QImage转换为QPixmap再进行缩放则耗时比较少，并且稳定，不会因为缩放图片大小而产生太大影响
//		QPixmap pixmap1 = QPixmap::fromImage(m_image).scaled(this->size(), Qt::KeepAspectRatio);
//#endif
//		//m_mutex.lock();
//		//QPixmap pixmap = QPixmap::fromImage(m_qimage).scaled(this->size(), Qt::KeepAspectRatio);
//		//m_mutex.unlock();
//		///*	int x = (this->width() - pixmap.width()) / 2;
//		//	int y = (this->height() - pixmap.height()) / 2;*/
//		//int x = this->pos().x();
//		//int y = this->pos().y();
//
//		//painter.drawPixmap(x, y, pixmap);
//		QDateTime time1 = QDateTime::currentDateTime();
//
//		m_mutex.lock();
//		QImage show_image = m_qimage.scaled(this->size(), Qt::KeepAspectRatio);
//		m_mutex.unlock();
//		QRect m_rect(0, 0, this->width(), this->height());
//		painter->drawImage(m_rect, show_image);
//		//QDateTime time2 = QDateTime::currentDateTime();
//		//qint64 usetime = time1.msecsTo(time2);
//		//qDebug() << "painter image used_time:" << usetime;
//		//QThread::msleep(200);
//		painter->end();
//		delete painter;
//		painter = NULL;
//		QCoreApplication::processEvents();
//	}
//	QWidget::paintEvent(event);
//
//
//	QPainter painter(this);
//	QPen pen;
//	pen.setColor(lineColor);
//	pen.setWidth(lineSize);
//	painter.setPen(pen);
//	if (m_painter_type == P_Rect)
//	{
//		painter.drawRect(QRect(StartPoint.x(), StartPoint.y()
//			, EndPoint.x() - StartPoint.x(), EndPoint.y() - StartPoint.y()));
//	}
//	if (m_painter_type == P_Line)
//	{
//		painter.drawLine(StartPoint, EndPoint);
//	}
//	if (m_painter_type == P_Point)
//	{
//		this->lineSize = 5;
//		painter.drawPoint(StartPoint);
//	}
//	if (m_painter_type == P_Ellipse)
//	{
//		this->lineSize = 5;
//		painter.drawEllipse(QRect(StartPoint, EndPoint));
//	}
//	if (m_painter_type == P_Polygon)
//	{
//		QVector<QLineF> lines;
//		for (int i = 0; i < point_list.size() - 1; i++)
//		{
//			QLineF line(QPointF(point_list.at(i).x(), point_list.at(i).y()), QPointF(point_list.at(i + 1).x(), point_list.at(i + 1).y()));
//			lines.push_back(line);
//		}
//		if (point_list.size() > 0)
//		{
//			QLineF line(QPointF(point_list.at(point_list.size() - 1).x(), point_list.at(point_list.size() - 1).y()), EndPoint);
//			lines.push_back(line);
//		}
//		painter.drawLines(lines);
//		/*
//		QPointF start_pt, end_pt;
//		start_pt = point_list.at(0);
//		end_pt = point_list.at(point_list.size()-1);
//		if (point_list.size() > 3 &&(abs(start_pt.x()-end_pt.x()) < 10 || abs(start_pt.y() - end_pt.y()) < 10))
//		{
//			for (int i = 0;i< point_list.size();i++)
//			{
//				polygon_pts.append(point_list.at(i));
//			}
//			painter.drawPolygon(polygon_pts);
//		}*/
//	}
//
//}
void PlayImage::paintEvent(QPaintEvent *event)
{
		//QPainter painter(this);
	if (!m_qimage.isNull())
	{
		QPainter* painter = new QPainter(this);
#if 0
		// 经过粗略测试，QImage先缩放后转为QPixmap的方式在图像比较小时耗时少，图片越大耗时越大
		QPixmap pixmap = QPixmap::fromImage(m_image.scaled(this->size(), Qt::KeepAspectRatio));
		// 先将QImage转换为QPixmap再进行缩放则耗时比较少，并且稳定，不会因为缩放图片大小而产生太大影响
		QPixmap pixmap1 = QPixmap::fromImage(m_image).scaled(this->size(), Qt::KeepAspectRatio);
#endif
		//m_mutex.lock();
		//QPixmap pixmap = QPixmap::fromImage(m_qimage).scaled(this->size(), Qt::KeepAspectRatio);
		//m_mutex.unlock();
		///*	int x = (this->width() - pixmap.width()) / 2;
		//	int y = (this->height() - pixmap.height()) / 2;*/
		//int x = this->pos().x();
		//int y = this->pos().y();

		//painter.drawPixmap(x, y, pixmap);
		QDateTime time1 = QDateTime::currentDateTime();

		m_mutex.lock();
		QImage show_image = m_qimage.scaled(this->size(), Qt::KeepAspectRatio);
		m_mutex.unlock();
		QRect m_rect(0, 0, this->width(), this->height());
		painter->drawImage(m_rect, show_image);
		//QDateTime time2 = QDateTime::currentDateTime();
		//qint64 usetime = time1.msecsTo(time2);
		//qDebug() << "painter image used_time:" << usetime;
		//QThread::msleep(200);
		painter->end();
		delete painter;
		painter = NULL;
		QCoreApplication::processEvents();
	}
	QWidget::paintEvent(event);


	QPainter painter(this);
	QPen pen;
	pen.setColor(lineColor);
	pen.setWidth(lineSize);
	painter.setPen(pen);
	if (m_painter_type == P_Rect)
	{
		painter.drawRect(QRect(StartPoint.x(), StartPoint.y()
			, EndPoint.x() - StartPoint.x(), EndPoint.y() - StartPoint.y()));
	}
	if (m_painter_type == P_Line)
	{
		painter.drawLine(StartPoint, EndPoint);
	}
	if (m_painter_type == P_Point)
	{
		this->lineSize = 5;
		painter.drawPoint(StartPoint);
	}
	if (m_painter_type == P_Ellipse)
	{
		this->lineSize = 5;
		painter.drawEllipse(QRect(StartPoint, EndPoint));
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
		/*
		QPointF start_pt, end_pt;
		start_pt = point_list.at(0);
		end_pt = point_list.at(point_list.size()-1);
		if (point_list.size() > 3 &&(abs(start_pt.x()-end_pt.x()) < 10 || abs(start_pt.y() - end_pt.y()) < 10))
		{
			for (int i = 0;i< point_list.size();i++)
			{
				polygon_pts.append(point_list.at(i));
			}
			painter.drawPolygon(polygon_pts);
		}*/
	}

}

void PlayImage::pen_type_slot(PainterType painter_type)
{
	m_painter_type = painter_type;
	if (painter_type == P_Polygon)
	{
		bLeftClick = true;
	}
}

void PlayImage::pen_isopen_slot(bool open_pen)
{
	m_isopen_pen = open_pen;
}

//鼠标按下
void PlayImage::mousePressEvent(QMouseEvent *e)
{
	if (m_isopen_pen)
	{
		if (e->button() == Qt::LeftButton)
		{
			StartPoint = e->pos();
			EndPoint = e->pos();
			point_list.push_back(QPointF(StartPoint.x(), StartPoint.y()));
			//设置按下flag为true
			isPressed = true;
			//发送开始位置坐标信号给主窗体
			emit StartPointSignal(StartPoint);
			//    qDebug()<<"开始"<<StartPoint;
		}
		if (e->button() == Qt::RightButton)
		{
			emit RgihtMouseSignal();
		}
	}
}

//鼠标移动
void PlayImage::mouseMoveEvent(QMouseEvent *e)
{
	if (m_isopen_pen)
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
	}

}

//鼠标抬起
void PlayImage::mouseReleaseEvent(QMouseEvent *e)
{
	if (m_isopen_pen)
	{
		if (e->button() == Qt::LeftButton)
		{
			isPressed = false;
			ReleasePoint = EndPoint;
			emit ReleasePointSignal(ReleasePoint);
			update();
		}
	}
}

void PlayImage::mouseDoubleClickEvent(QMouseEvent *event)
{
	bLeftClick = false;
	point_list.push_back(point_list[0]);
	update();
	//singalDrawOver();
	if (m_painter_type == P_Polygon)
	{
		for (int i = 0; i < point_list.size(); i++)
		{
			polygon_pts.append(point_list.at(i));
		}
		QPainter painter(this);
		QRectF boundingRect = polygon_pts.boundingRect();
		//painter.drawRect(boundingRect);
		QPoint p1(boundingRect.x(), boundingRect.y());
		QPoint p2(boundingRect.x() + boundingRect.width(), boundingRect.y() + boundingRect.width());
		/*	p1.x() = boundingRect.x();
			p1.y = boundingRect.y();
			p2.x = boundingRect.y()+ boundingRect.width();
			p2.y = boundingRect.y() + boundingRect.width();*/
		emit RgihtPolygonMouseSignal(p1, p2);
	}
}

void PlayImage::rightmouseEvent(QMouseEvent *e)
{

}

void PlayImage::setLineColor(const QColor lineColor)
{
	this->lineColor = lineColor;
}

void PlayImage::setLineSize(const int lineSize)
{
	this->lineSize = lineSize;
}

QPoint PlayImage::getStartPoint()
{
	return StartPoint;
}

QPoint PlayImage::getEndPoint()
{
	return EndPoint;
}

void PlayImage::clear()
{
	StartPoint = QPoint(0, 0);
	EndPoint = QPoint(0, 0);
	point_list.clear();
	polygon_pts.clear();
	update();
}
