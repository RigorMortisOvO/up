#include "PointLists.h"

PointLists::PointLists(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	init_table_widget();
	xml_path = "./Cruise.xml";
	//init_cruise_data(xml_path);
}

PointLists::~PointLists()
{}

void PointLists::init_table_widget()
{
	ui.tableWidget->setColumnCount(4);
	QStringList list;
	list << "点位名称" << "云台预置位" << "镜头预置位" << "操作";
	ui.tableWidget->setHorizontalHeaderLabels(list);
	ui.tableWidget->resizeColumnsToContents();
	ui.tableWidget->resizeRowsToContents();
	//ui.tableWidget->horizontalHeader()->setStretchLastSection(true);

	ui.tableWidget->setColumnWidth(0, 200);
	ui.tableWidget->setColumnWidth(1, 200);
	ui.tableWidget->setColumnWidth(2, 200);
	ui.tableWidget->setColumnWidth(3, 200);
	ui.tableWidget->scrollToBottom();
}

void PointLists::init_cruise_data()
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
		real_curise_name_list.push_back(point_name);
		QDomNode cnode = childNode.firstChild();
		QString yuntai_pt="";
		QString lens_pt="";
		while (!cnode.isNull()) 
		{
			QDomElement  cchildNode = cnode.toElement();
			QString point_name = cchildNode.attribute("name");
			QString point_value = cchildNode.text();
			if (point_name == "云台预置位")
			{
				yuntai_pt = point_value;
				//real_yuntai_local_list.push_back(point_value.toInt());

			}
			if (point_name == "镜头预置位")
			{
				lens_pt = point_value;
				//real_lens_local_list.push_back(point_value.toInt());

			}
			cnode = cnode.nextSibling();
		}


		add_table_cruise_point(point_name, yuntai_pt, lens_pt);
		emit update_tree_curise_signal(point_name);

		//显示第一个巡航点
		if (first_point_flag)
		{
			g_init_first_curise_name = point_name;
			first_point_flag = false;
		}

		//获取下一节点元素
		node = node.nextSibling();
	}

}

void PointLists::reduice_cruise_data(QString xml_path, QString curise_name)
{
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
		if (point_name == curise_name)
		{
			root.removeChild(node);
			real_curise_name_list.erase(std::remove(real_curise_name_list.begin(), real_curise_name_list.end(), point_name), real_curise_name_list.end());
		}
		//获取下一节点元素
		node = node.nextSibling();
	}

	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();

	emit reduce_tree_curise_signal(curise_name);
}

void PointLists::add_cruise_data(QString curise_name, QString yuntai_point, QString lens_point)
{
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
	QDomElement childNode = xDoc.createElement("cruise");
	childNode.setAttribute("name", curise_name);
	//childNode.appendChild(xDoc.createTextNode(point));

	QDomElement paramNode1 = xDoc.createElement("param");
	paramNode1.setAttribute("name", "云台预置位");
	paramNode1.appendChild(xDoc.createTextNode(yuntai_point));

	QDomElement paramNode2 = xDoc.createElement("param");
	paramNode2.setAttribute("name", "镜头预置位");
	paramNode2.appendChild(xDoc.createTextNode(lens_point));

	childNode.appendChild(paramNode1);
	childNode.appendChild(paramNode2);

	root.appendChild(childNode);
	add_table_cruise_point(curise_name, yuntai_point,lens_point);

	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream outputStream(&file);
	xDoc.save(outputStream, 4); //缩进四格
	file.close();
}

void PointLists::add_table_cruise_point(QString name, QString yuntai_point, QString lens_point)
{
	auto col_count = 0;
	const auto row_count = ui.tableWidget->rowCount();
	ui.tableWidget->setRowCount(row_count + 1);

	ui.tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	ui.tableWidget->resizeColumnsToContents();
	ui.tableWidget->resizeRowsToContents();
	ui.tableWidget->scrollToBottom();
	ui.tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	//for (int i = 0; i < ui.tableWidget->columnCount(); i++)
	//{
	//	ui.tableWidget->item(row_count+1, i)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
	//}

	const auto cancel_button = new QPushButton(tr("删除"), ui.tableWidget);
	//QString imgPathStr = "./Resources/delete.png"; // 背景图片文件路径
	//QString styleSheet = QString("QPushButton{border-image: url(%1);}").arg(imgPathStr);
	//cancel_button->setStyleSheet(styleSheet);
	
	//添加
	ui.tableWidget->setItem(row_count, col_count++, new QTableWidgetItem(name));
	ui.tableWidget->setItem(row_count, col_count++, new QTableWidgetItem(yuntai_point));
	ui.tableWidget->setItem(row_count, col_count++, new QTableWidgetItem(lens_point));
	ui.tableWidget->setCellWidget(row_count, col_count++, cancel_button);
	connect(cancel_button, SIGNAL(clicked()), this, SLOT(manual_delete()));

	//ui.tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
	//ui.tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
	//ui.tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
	//ui.tableWidget->verticalHeader()->setSectionResizeMode(row_count, QHeaderView::ResizeToContents);

	ui.tableWidget->item(row_count, 0)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
	ui.tableWidget->item(row_count, 1)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
	ui.tableWidget->item(row_count, 2)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);

}

void PointLists::manual_delete()
{
	//emit update_tree_curise_signal("qqq");

	int client_table_row = ui.tableWidget->currentRow();
	QPushButton *senderObj = qobject_cast<QPushButton*>(sender());
	if (senderObj == nullptr)
	{
		return;
	}

	QModelIndex index = ui.tableWidget->indexAt(QPoint(senderObj->frameGeometry().x(), senderObj->frameGeometry().y()));
	int row = index.row();
	QString curise_name = ui.tableWidget->item(row, 0)->text();
	qDebug() << curise_name;
	reduice_cruise_data(xml_path, curise_name);
	ui.tableWidget->removeRow(row);
}
