#pragma once
#pragma execution_character_set("utf-8")
#include <QDialog>
#include "ui_PointLists.h"
#include <QTableWidget>
#include <QDateTime>
#include <QFileDialog>
#include <QPushButton>
#include <QDomElement>
#include <QDebug>
#include "Global.h"
class PointLists : public QDialog
{
	Q_OBJECT

public:
	PointLists(QWidget *parent = nullptr);
	~PointLists();
	void closeEvent(QCloseEvent *event) override {
		sub_window_isopen = true;
		QWidget::closeEvent(event);
	}

public:
	void init_table_widget();
	QString xml_path;

	bool first_point_flag = true;

signals:
	void update_tree_curise_signal(QString);
	void reduce_tree_curise_signal(QString);

public slots:
	void init_cruise_data();
	void reduice_cruise_data(QString xml_path, QString curise_name);
	void add_cruise_data(QString curise_name, QString yuntai_point, QString lens_point);

	void add_table_cruise_point(QString name, QString yuntai_point, QString lens_point);
	void manual_delete();
private:
	Ui::PointListsClass ui;
};
