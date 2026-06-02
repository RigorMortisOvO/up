#pragma once

#include <QWidget>
#include <QtCharts>
#include <QObject>
QT_CHARTS_USE_NAMESPACE
//折线图

#include <QTimer>
#include <QChartView>
#include <QValueAxis>
#include <QLineSeries>
#include <qgraphicsscene.h>
#include <QPointF>
#include "head.h"
#include "Global.h"
#include <QMutex>

#define random(x)(rand()%x)
class GraphWidget : public QObject
{
	Q_OBJECT

public:
	GraphWidget(int index, QObject *parent = nullptr);
	~GraphWidget();
public:
	//折线图板块
	/* 用于模拟生成实时数据的定时器 */
	//QTimer* m_timer;
	QChart *chart;
	/* 图表对象 */
	//QChart* m_chart;
	/* 横纵坐标轴对象 */
	QValueAxis *m_axisX, *m_axisY;
	/* 曲线图对象 */
	QLineSeries* x_lineSeries;
	QLineSeries* y_lineSeries;
	/* 横纵坐标最大显示范围 */
	const int AXIS_MAX_Y = 50, AXIS_MAX_X = 60;
	/* 用来记录数据点数 */
	int pointCount = 0;//代表从零开始画曲线，后续的判定由if语句实现。
	QString sysTime;//定义系统时间变量
	
	float trans_x_value = 0.0, trans_y_value = 0.0;
	QString show_region_name;

	//QString curve_name;
	QList<QPointF> ptx_lists, pty_lists;
	QMutex m_mutex;
private:
	int curve_index;
public:
	void InitChart();
	void SetChartName(QString curve_name);
	bool isMatrixZeroOrOne(const Eigen::Matrix<float, 8, 1> matrix);
	bool cal_real_pts(float&x, float&y);
signals:
	void show_tansformer_value_signal(int, float, float);

public slots:
	void slotTimeout();
	//void show_curve_xy();
	void start_show_curve();
	void curve_data_show_slot(QString pts, std::vector<cv::Point2f> src_feture_pts, std::vector<cv::Point2f> out_feture_pts);
	void curve_data_show_slot(QString pts, std::vector<QPointF> src_feture_pts, std::vector<QPointF> out_feture_pts);
	void curve_data_show_slot(QString pts, std::vector<TransformerData> &cal_result_data_list);
	void send_curve_region_name_slot(QString region_name);
	void show_curve_xy();
	void clear_curve_slot();
private:
};
