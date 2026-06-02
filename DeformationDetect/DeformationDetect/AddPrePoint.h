#pragma once

#include <QDialog>
#include "ui_AddPrePoint.h"
#include <QFile>
#include "Global.h"
class AddPrePoint : public QDialog
{
	Q_OBJECT

public:
	AddPrePoint(QWidget *parent = nullptr);
	~AddPrePoint();
	void closeEvent(QCloseEvent *event) override {
		sub_window_isopen = true;
		QWidget::closeEvent(event);
	}

private:
	Ui::AddPrePointClass ui;
	QString xml_path;
	QString current_curise;
	QString current_point;
	void init_points(QString xml_path);
	

signals:
	void add_pre_curise_point_signal(QString, QString);

public slots:
	void on_confirm_btn_clicked();
	void on_cancel_btn_clicked();
	void onAlgComboxSelect(int idx);
};
