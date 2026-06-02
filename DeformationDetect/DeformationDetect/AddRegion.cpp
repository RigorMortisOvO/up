#include "AddRegion.h"

AddRegion::AddRegion(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
}

AddRegion::~AddRegion()
{
	emit start_close_add_region_detect_thread_signal();
}

void AddRegion::on_confrim_btn_clicked()
{
	QString region_name = ui.lineEdit->text();
	if (region_name.isEmpty() || region_name.isNull())
	{
		QMessageBox::about(nullptr, "区域名称", "请输入区域名称！！");
		return;
	}
	emit add_child_region_signal(region_name);
	//emit start_close_add_region_detect_thread_signal();
	this->close();
}

void AddRegion::on_cancel_btn_clicked()
{
	ui.lineEdit->clear();
	QString region_name = ui.lineEdit->text();
	//emit start_close_add_region_detect_thread_signal();
	this->close();
}
