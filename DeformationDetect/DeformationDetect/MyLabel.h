#pragma once

#include <QObject>
#include <QObject>
#include <QLabel>
#include <QPainter>
#include <QPoint>
#include <QColor>
#include <QPen>
#include <QMouseEvent>
#include <qdebug.h>
#include "head.h"
#include <QMutex>
#include <QImage>
#include <QPolygonF>
#include "Global.h"
#include <QWheelEvent>
class MyLabel  : public QLabel
{
	Q_OBJECT

public:
	MyLabel(PainterType painter_type,QWidget *parent=nullptr);
	~MyLabel();

public:
	//重写绘制事件
	virtual void paintEvent(QPaintEvent *event) override;
	//鼠标按下
	void mousePressEvent(QMouseEvent *e);
	//鼠标移动
	void mouseMoveEvent(QMouseEvent *e);
	//鼠标抬起
	void mouseReleaseEvent(QMouseEvent *e);
	//双击
	void mouseDoubleClickEvent(QMouseEvent *event);
	//滚动
	void wheelEvent(QWheelEvent *event) override;

	//得到画框的起点和终点
	QPoint getStartPoint();
	QPoint getEndPoint();
	QPoint ReleasePoint;  //抬起终点

	void setLineColor(const QColor lineColor);
	void setLineSize(const int lineSize);

	void PaintRect(QPoint start, QPoint stop);

	PainterType m_painter_type = P_Point;
	bool is_painter = false;
	QMutex m_mutex;
	QImage m_qimage;
	
	QPoint src_pt,last_pt;
	bool middle_pressed = false;
	QPointF current_point;

private:
	QPoint StartPoint;          //画线起点
	QPoint EndPoint;            //画线终点
	QColor lineColor;               //线条颜色
	int lineSize;                  //5种线型
	bool isPressed;

	QPolygonF polygon_pts;
	QVector<QPointF> point_list;
	bool bLeftClick = false;

signals:
	void StartPointSignal(QPoint p);  //开始坐标的信号
	void StopPointSignal(QPoint p);  //结束坐标的信号
	void ReleasePointSignal(QPoint p); //鼠标抬起信号
	void RgihtPolygonMouseSignal(QVector<QPointF> pts);
	void RgihtMouseSignal(); //鼠标抬起信号

public slots:
	void is_painter_slot(bool painter);
	void pen_type_slot(PainterType painter_type);
	void clearWidget();
	void updateWidget(std::vector<QPoint>pts);

	void update_wdiget();
	void onResize(QResizeEvent *event);
};
