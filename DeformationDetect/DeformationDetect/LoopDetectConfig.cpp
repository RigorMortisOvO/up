#include "LoopDetectConfig.h"

LoopDetectConfig::LoopDetectConfig(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	QString imgPathStr = "D:/wzygq(20221208)/c++project/DeformationDetect/DeformationDetect/Resources/loop_false.png"; // 背景图片文件路径
	QString styleSheet = QString("QPushButton{border-image: url(%1);}").arg(imgPathStr);
	ui.loop_detect_btn->setStyleSheet(styleSheet);
}

LoopDetectConfig::~LoopDetectConfig()
{}

void LoopDetectConfig::on_cancel_btn_clicked()
{

	this->close();
}

void LoopDetectConfig::on_confirm_btn_clicked()
{
	int loop_time = ui.lineEdit->text().toInt();
	if (loop_time == 0 ||loop_time == NULL)
	{
		QMessageBox::about(this, "设置巡航时间", "请输入巡航时间！！");
		return;
	}
	if (m_loop_detect_flag)
	{
		emit start_loop_detect_singal(m_loop_detect_flag, loop_time);
	}
	this->close();
}

void LoopDetectConfig::on_loop_detect_btn_clicked()
{
	if (!m_loop_detect_flag)
	{
		m_loop_detect_flag = true;
		//ui.loop_detect_btn->setStyleSheet("border-image: url(:/DeformationDetect/Resources/loop_false.png);");
		QString imgPathStr = "./Resources/loop_true.png"; // 背景图片文件路径
		QString styleSheet = QString("QPushButton{border-image: url(%1);}").arg(imgPathStr);
		ui.loop_detect_btn->setStyleSheet(styleSheet);

		ui.label_4->clear();
		ui.label_4->setText("关闭自动巡航：");
		return;
	}

	m_loop_detect_flag = false;
	QString imgPathStr = "./Resources/loop_false.png"; // 背景图片文件路径
	QString styleSheet = QString("QPushButton{border-image: url(%1);}").arg(imgPathStr);
	ui.loop_detect_btn->setStyleSheet(styleSheet);
	ui.label_4->clear();
	ui.label_4->setText("开启自动巡航：");
}

