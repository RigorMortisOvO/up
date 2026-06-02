#pragma once

#include <QWidget>
#include <QMutex>
#include <QPainter>
#include <QPoint>
#include <QColor>
#include <QPen>
#include <QMouseEvent>
#include <qdebug.h>
#include "head.h"
#include <QVector>
#include <QDateTime>
#include <QThread>
#include <QPolygon>
class PlayImage  : public QWidget
{
	Q_OBJECT

public:
	PlayImage(QWidget *parent = nullptr);
	~PlayImage();

public:
	/*void updateImage(const QImage& image);*/
	void updatePixmap(const QPixmap& pixmap);

	//鼠标按下
	void mousePressEvent(QMouseEvent *e);
	//鼠标移动
	void mouseMoveEvent(QMouseEvent *e);
	//鼠标抬起
	void mouseReleaseEvent(QMouseEvent *e);
	//双击
	void mouseDoubleClickEvent(QMouseEvent *event);
	
	//鼠标右键事件
	void rightmouseEvent(QMouseEvent *e);

	//得到画框的起点和终点
	QPoint getStartPoint();
	QPoint getEndPoint();
	void setLineColor(const QColor lineColor);
	void setLineSize(const int lineSize);

	QVector<QPointF> point_list;

	PainterType m_painter_type = P_Ellipse;

	QPoint StartPoint;          //画线起点
	QPoint EndPoint;            //画线终点
	QPoint ReleasePoint;  //抬起终点
	QColor lineColor;               //线条颜色
	int lineSize;                  //5种线型
	bool isPressed;

	bool bLeftClick = false;

	bool m_isopen_pen = false;

	QPolygonF polygon_pts;

signals:
	void StartPointSignal(QPoint p);  //开始坐标的信号
	void StopPointSignal(QPoint p);  //结束坐标的信号
	void ReleasePointSignal(QPoint p); //鼠标抬起信号
	void RgihtMouseSignal(); //鼠标抬起信号
	void RgihtPolygonMouseSignal(QPoint p1, QPoint p2); //鼠标抬起信号

protected:
	void paintEvent(QPaintEvent *event) override;

public slots:
	void pen_type_slot(PainterType painter_type);
	void pen_isopen_slot(bool open_pen);
	void clear();
	void updateImage(QImage image);
private:
	QPixmap m_pixmap;
	QImage m_qimage;
	QMutex m_mutex;
};
