#include "CameraUI.h"

CameraUI::CameraUI(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	InitWidget();
}

CameraUI::~CameraUI()
{}

void CameraUI::InitWidget()
{
	QStringList data_list;
	data_list << "自动曝光" << "手动曝光";
	ui.comboBox->addItems(data_list);
}
