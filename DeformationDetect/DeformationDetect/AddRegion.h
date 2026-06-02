#pragma once
#pragma execution_character_set("utf-8")
#include <QDialog>
#include "ui_AddRegion.h"
#include <QMessageBox>
class AddRegion : public QDialog
{
	Q_OBJECT

public:
	AddRegion(QWidget *parent = nullptr);
	~AddRegion();

private:
	Ui::AddRegionClass ui;
	
signals:
	void start_close_add_region_detect_thread_signal();
	void add_child_region_signal(QString);
public slots:
	void on_confrim_btn_clicked();
	void on_cancel_btn_clicked();
};
