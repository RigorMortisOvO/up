#pragma once
#pragma execution_character_set("utf-8")
#include <QDialog>
#include "ui_LoopDetectConfig.h"
#include <QMessageBox>
#include "Global.h"
class LoopDetectConfig : public QDialog
{
	Q_OBJECT

public:
	LoopDetectConfig(QWidget *parent = nullptr);
	~LoopDetectConfig();
	void closeEvent(QCloseEvent *event) override {
		sub_window_isopen = true;
		QWidget::closeEvent(event);
	}
private:
	Ui::LoopDetectConfigClass ui;
	bool m_loop_detect_flag = false;
signals:
	void start_loop_detect_singal(bool, int);

public slots:
	void on_cancel_btn_clicked();
	void on_confirm_btn_clicked();
	void on_loop_detect_btn_clicked();
};
