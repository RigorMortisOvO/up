#include "AddPrePoint.h"
#include <QDomElement>

AddPrePoint::AddPrePoint(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	xml_path = "./Cruise.xml";
	connect(ui.comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onAlgComboxSelect(int)));
	init_points(xml_path);
}

AddPrePoint::~AddPrePoint()
{}

void AddPrePoint::init_points(QString xml_path)
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement docElem = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = docElem.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		ui.comboBox->addItem(point_name);

		//获取下一节点元素
		node = node.nextSibling();
	}
}

void AddPrePoint::on_confirm_btn_clicked()
{
	emit add_pre_curise_point_signal(current_curise, current_point);
	this->close();
}

void AddPrePoint::on_cancel_btn_clicked()
{
	this->close();
}

void AddPrePoint::onAlgComboxSelect(int idx)
{
	current_curise = ui.comboBox->itemText(idx);
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QFile file(xml_path);
	//xml文件以只读方式打卡
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	//调用setContent函数设置数据源
	if (!xDoc.setContent(&file)) {
		file.close();
		return;
	}
	file.close();

	//获取xDoc中的QDomElement对象
	QDomElement root = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = root.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
	
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		if (point_name == current_curise)
		{
			QDomNode param_node = childNode.firstChild();
			while (!param_node.isNull())
			{
				QDomElement param_child_node = param_node.toElement();
				QString name = param_child_node.attribute("name");
				QString coord_name =QString::fromLocal8Bit("点位坐标");
				QString calib_name = QString::fromLocal8Bit("标定参数");
				if (name == coord_name)
				{
					current_point = param_child_node.text();
					QStringList point_value = param_child_node.text().split(",");
					ui.lineEdit_2->setText(point_value[0]);
					ui.lineEdit_3->setText(point_value[1]);
					ui.lineEdit_4->setText(point_value[2]);
				}
				if (name == calib_name)
				{
					QStringList param_list = param_child_node.text().split(",");
					for (size_t i = 0; i < param_list.size(); i++)
					{
						current_calib_param(i, 0) = param_list.at(i).toFloat();
						//qDebug() << calib_param(i, 0);
					}
				}
				param_node = param_node.nextSibling();
			}
			return;
		}
		//获取下一节点元素
		node = node.nextSibling();
	}
	emit add_pre_curise_point_signal(current_curise, current_point);
}
