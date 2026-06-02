#include "AddDefPrePoint.h"

AddDefPrePoint::AddDefPrePoint(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	init_widget();
	FindAllPort();
	init_lens_widget();
	init_yuntai_widget();
	InitLensControl();
	InitYunTaiControl();
}

AddDefPrePoint::~AddDefPrePoint()
{
	real_curise_name_list.clear();
	qDebug() << "1111";
}

void AddDefPrePoint::init_widget()
{
	ui.groupBox->setEnabled(false);
	ui.groupBox_2->setEnabled(false);
	//ui.lineEdit->setStyleSheet("border: 1px;border-radius:4px;padding: 0 8px;background: gray;");
	QIntValidator *validator = new QIntValidator;
	validator->setRange(0, 100);
	ui.lineEdit_2->setValidator(validator);
	ui.lineEdit_2->setPlaceholderText("请输入0~100的整数");
	ui.lineEdit_3->setValidator(validator);
	ui.lineEdit_3->setPlaceholderText("请输入0~100的整数");

}

void AddDefPrePoint::init_lens_widget()
{
	QHBoxLayout *h_layout = new QHBoxLayout();
	focus_add = new MyButton("focus_add");
	focus_reduce = new MyButton("focus_reduce");
	zoom_add = new MyButton("zoom_add");
	zoom_reduce = new MyButton("zoom_reduce");
	QSpacerItem * sparcer_item = new QSpacerItem(0, 60, QSizePolicy::Expanding, QSizePolicy::Fixed);
	focus_add->setText("变焦+");
	focus_reduce->setText("变焦-");
	zoom_add->setText("聚焦+");
	zoom_reduce->setText("聚焦-");
	h_layout->addWidget(focus_add);
	h_layout->addWidget(focus_reduce);
	h_layout->addSpacerItem(sparcer_item);
	h_layout->addWidget(zoom_add);
	h_layout->addWidget(zoom_reduce);
	h_layout->addSpacing(10);
	ui.groupBox_10->setLayout(h_layout);
}

bool AddDefPrePoint::InitLensControl()
{
	qDebug() << "current_thread_id" << QThread::currentThreadId();
	//QString port_name = ui.comboBox_3->currentText();
	m_lens_control = new LensControl("lens","COM9");
	lens_control_thread = new QThread();
	m_lens_control->moveToThread(lens_control_thread);
	connect(lens_control_thread, SIGNAL(started()), m_lens_control, SLOT(OpenPort()));
	connect(lens_control_thread, SIGNAL(finished()), m_lens_control, SLOT(ClosePort()));
	connect(m_lens_control, SIGNAL(receive_data_signal(QString)), this, SLOT(receive_data_slot(QString)));
	connect(m_lens_control, SIGNAL(open_port_signal(bool)), this, SLOT(open_lens_port(bool)));
	//connect(m_lens_control, SIGNAL(receive_focus_data_signal(QString)), this, SLOT(receive_focus_data_slot(QString)));
	lens_control_thread->start();
	connect(this, SIGNAL(reconnect_lens_signal(QString)), m_lens_control, SLOT(OpenPort(QString)));

	return true;
}

void AddDefPrePoint::init_yuntai_widget()
{
	QHBoxLayout *h_layout = new QHBoxLayout();
	pitch_add = new MyButton("pitch_add");
	pitch_reduce = new MyButton("pitch_reduce");
	level_add = new MyButton("level_add");
	level_reduce = new MyButton("level_reduce");
	QSpacerItem * sparcer_item = new QSpacerItem(0, 60, QSizePolicy::Expanding, QSizePolicy::Fixed);
	pitch_add->setText("俯仰+");
	pitch_reduce->setText("俯仰-");
	level_add->setText("水平+");
	level_reduce->setText("水平-");
	h_layout->addWidget(pitch_add);
	h_layout->addWidget(pitch_reduce);
	h_layout->addSpacerItem(sparcer_item);
	h_layout->addWidget(level_add);
	h_layout->addWidget(level_reduce);
	h_layout->addSpacing(10);
	ui.groupBox_3->setLayout(h_layout);
}

bool AddDefPrePoint::InitYunTaiControl()
{
	//QString port_name = ui.comboBox_2->currentText();
	m_yuntai_control = new LensControl("yuntai", "COM8");
	lens_yuntai_thread = new QThread();
	m_yuntai_control->moveToThread(lens_yuntai_thread);
	connect(lens_yuntai_thread, SIGNAL(started()), m_yuntai_control, SLOT(OpenPort()));
	connect(lens_yuntai_thread, SIGNAL(finished()), m_yuntai_control, SLOT(ClosePort()));
	connect(m_yuntai_control, SIGNAL(receive_data_signal(QString)), this, SLOT(receive_yt_slot(QString)));
	connect(m_yuntai_control, SIGNAL(open_port_signal(bool)), this, SLOT(open_yt_port(bool)));
	//connect(m_lens_control, SIGNAL(receive_focus_data_signal(QString)), this, SLOT(receive_focus_data_slot(QString)));
	lens_yuntai_thread->start();
	connect(this, SIGNAL(reconnect_yt_signal(QString)), m_yuntai_control, SLOT(OpenPort(QString)));
	return true;
}

void AddDefPrePoint::FindAllPort()
{
	for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
	{
		ui.comboBox_3->addItem(info.portName());
		ui.comboBox_2->addItem(info.portName());
	}
}

void AddDefPrePoint::SendData(QString send_data)
{
	ui.send_data_lineEdit_3->clear();
	ui.recv_data_lineEdit_3->clear();
	QByteArray input_data = QByteArray::fromHex(send_data.toLatin1().data());
	//QByteArray input_data = QByteArray::fromHex(send_data.toLocal8Bit());
	//qDebug() << input_data;
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit_3->setText(send_data);
	}
}

QString AddDefPrePoint::to_hex(QString data)
{
	bool ok;
	int dec = data.toInt(&ok);
	if (!ok)
	{
		return "";
	}
	// 将十进制转换为十六进制
	QString hex = QString::number(dec, 16).toUpper();
	QString midHex = hex.rightJustified(2, '0'); //2位数，不足补零
	return midHex;
}

QString AddDefPrePoint::cal_foucs_crc(QString hex)
{
	QStringList hex_list = hex.split(" ");
	unsigned long long result = 0;

	for (size_t i = 1; i < hex_list.size(); i++)
	{
		unsigned long long num = std::stoull(hex_list.at(i).toStdString(), nullptr, 16);
		result += num;
	}
	QString hex_data = QString::number(result, 16).toUpper();
	QString midHex = hex_data.rightJustified(2, '0'); //2位数，不足补零
	return midHex;
}

quint16 AddDefPrePoint::cal_yt_crc(const QByteArray &data) {
	quint16 crc = 0xFFFF;  // 初始值
	for (char byte : data) {
		crc ^= static_cast<quint8>(byte);  // 异或当前字节
		for (int i = 0; i < 8; ++i) {
			if (crc & 0x0001) {  // 最低位为1
				crc = (crc >> 1) ^ 0xA001;  // 右移并异或多项式
			}
			else {  // 最低位为0
				crc >>= 1;
			}
		}
	}
	// 返回低字节在前的结果（例如 0x1234 → 0x3412）
	return (crc << 8) | (crc >> 8);
}

std::string AddDefPrePoint::to_4digit_hex(int number)
{
	// 验证输入范围
	if (number < 0 || number > 0xFFFF) {
		throw std::invalid_argument("Number must be between 0 and 65535");
	}

	std::ostringstream oss;
	oss << std::uppercase << std::hex       // 启用十六进制大写格式
		<< std::setw(4) << std::setfill('0') // 设置宽度和补零
		<< number;

	return oss.str();
}

void AddDefPrePoint::sub_window_close()
{
	//qDebug() << "close event";
	ui.lineEdit->clear();
	ui.lineEdit_2->clear();
	ui.lineEdit_3->clear();
}

void AddDefPrePoint::show_all_prepoint()
{
	ui.comboBox->clear();
	ui.comboBox_4->clear();
	real_curise_name_list.clear();
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QString xml_path = "./Cruise.xml";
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

	//实时巡航点位云台预置位
	std::vector<int> real_yuntai_local_list;
	//实时巡航点位镜头预置位
	std::vector<int> real_lens_local_list;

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
		QString yuntai_pt = "";
		QString lens_pt = "";
		while (!cnode.isNull())
		{
			QDomElement  cchildNode = cnode.toElement();
			QString point_name = cchildNode.attribute("name");
			QString point_value = cchildNode.text();
			if (point_name == "云台预置位")
			{
				real_yuntai_local_list.push_back(point_value.toInt());

			}
			if (point_name == "镜头预置位")
			{
				real_lens_local_list.push_back(point_value.toInt());
			}
			cnode = cnode.nextSibling();
		}
		//获取下一节点元素
		node = node.nextSibling();
	}
	

	if (real_lens_local_list.size() != real_yuntai_local_list.size())
	{
		return;
	}
	for (size_t i = 0;i < real_lens_local_list.size();i++)
	{
		ui.comboBox->addItem(QString::number(real_yuntai_local_list.at(i)));
		ui.comboBox_4->addItem(QString::number(real_lens_local_list.at(i)));
	}
}

void AddDefPrePoint::trans_yuntai_lens(QString curise_name)
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QString xml_path = "./Cruise.xml";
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

	//实时巡航点位云台预置位
	std::vector<int> real_yuntai_local_list;
	//实时巡航点位镜头预置位
	std::vector<int> real_lens_local_list;

	//获取xDoc中的QDomElement对象
	QDomElement docElem = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = docElem.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	QString yuntai_pt = "";
	QString lens_pt = "";

	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		QDomNode cnode = childNode.firstChild();
		if (curise_name == point_name)
		{
			while (!cnode.isNull())
			{
				QDomElement  cchildNode = cnode.toElement();
				QString point_name = cchildNode.attribute("name");
				if (point_name == "云台预置位")
				{
					yuntai_pt = cchildNode.text();

				}
				if (point_name == "镜头预置位")
				{
					lens_pt = cchildNode.text();
				}
				cnode = cnode.nextSibling();
			}
			break;
		}
		//获取下一节点元素
		node = node.nextSibling();
	}
	qDebug() << yuntai_pt << "  " << lens_pt;
	return;
}

void AddDefPrePoint::on_confirm_btn_clicked()
{
	QString curise_data = ui.lineEdit->text();
	if (real_curise_name_list.size()>0)
	{
		for (size_t i = 0;i < real_curise_name_list.size();i++)
		{
			QString temp_name = real_curise_name_list.at(i);
			if (temp_name == curise_data)
			{
				QMessageBox::about(nullptr, "巡航点名称", "巡航点名称重复，请重新输入！！");
				return;
			}
		}
	}
	QString yuntai_point = ui.lineEdit_2->text();
	QString lens_point = ui.lineEdit_3->text();
	if (curise_data.isEmpty())
	{
		QMessageBox::about(nullptr, "巡航点名称", "请输入巡航点名称！！");
		return;
	}
	if (yuntai_point.isEmpty())
	{
		QMessageBox::about(nullptr, "巡航点预置位", "请输入云台预置位！！");
		return;
	}
	if (lens_point.isEmpty())
	{
		QMessageBox::about(nullptr, "巡航点预置位", "请输入镜头预置位！！");
		return;
	}
	for (int i = 0;i < ui.comboBox->count();i++)
	{
		if (yuntai_point == ui.comboBox->itemText(i))
		{
			QMessageBox::about(nullptr, "云台预置位", "云台预置位已存在，请重新输入！！");
			return;
		}
		if (lens_point == ui.comboBox_4->itemText(i))
		{
			QMessageBox::about(nullptr, "镜头预置位", "镜头预置位已存在，请重新输入！！");
			return;
		}
	}

	real_curise_name_list.push_back(curise_data);
	emit add_curise_data_sinal(curise_data, yuntai_point, lens_point);
	this->close();
}

void AddDefPrePoint::on_cancel_btn_clicked()
{
	this->close();
}

void AddDefPrePoint::on_open_focus_port_btn_clicked()
{
	//InitLensControl();
	QString port_name = ui.comboBox_3->currentText();
	//connect(this, SIGNAL(reconnect_lens_signal(QString)), m_lens_control, SLOT(OpenPort(QString)));
	emit reconnect_lens_signal(port_name);
}

void AddDefPrePoint::on_focus_preset_btn_clicked()
{
	QString pre_point_str = ui.spinBox_3->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "FF 01 00 03 00 "  + pre_point_index;
	QString crc = cal_foucs_crc(comand_data);
	comand_data = comand_data + " " + crc;
	ui.send_data_lineEdit_3->setText(comand_data);
	if (m_lens_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_lens_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_focus_invok_btn_clicked()
{
	QString pre_point_str = ui.spinBox_3->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "FF 01 00 07 00 " + pre_point_index;
	QString crc = cal_foucs_crc(comand_data);
	comand_data = comand_data + " " + crc;
	ui.send_data_lineEdit_3->setText(comand_data);
	if (m_lens_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_lens_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_focus_delete_btn_clicked()
{
	QString pre_point_str = ui.spinBox_3->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "FF 01 00 05 00 " + pre_point_index;
	QString crc = cal_foucs_crc(comand_data);
	comand_data = comand_data + " " + crc;
	ui.send_data_lineEdit_3->setText(comand_data);
	if (m_lens_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_lens_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_read_focus_btn_clicked()
{
	QString data = "FF 01 00 55 00 00 56";
	QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit_3->setText(data);
		read_focus_flag = true;
	}
}

void AddDefPrePoint::on_set_focus_btn_clicked()
{
	QString pre_point_str = ui.locus_local_lineEdit_3->text();
	if (pre_point_str.isEmpty())
	{
		return;
	}
	if (!pre_point_str.size()==6)
	{
		return;
	}
	QString data1 = " " + pre_point_str.mid(2,2);
	QString data2 = " " + pre_point_str.mid(4,2);
	QString comand_data = "FF 01 00 4F" + data1+data2;
	QString crc = cal_foucs_crc(comand_data);
	comand_data = comand_data + " " + crc;
	ui.send_data_lineEdit_3->setText(comand_data);
	if (m_lens_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_lens_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_read_zoom_btn_clicked()
{
	QString data = "FF 01 00 56 00 00 57";
	QByteArray input_data = QByteArray::fromHex(data.toLatin1().data());
	if (m_lens_control)
	{
		m_lens_control->SendData(input_data);
		ui.send_data_lineEdit_3->setText(data);
		read_zoom_flag = true;
	}
}

void AddDefPrePoint::on_set_zoom_btn_clicked()
{
	QString pre_point_str = ui.lineEdit_7->text();
	if (pre_point_str.isEmpty())
	{
		return;
	}
	if (!pre_point_str.size() == 6)
	{
		return;
	}
	QString data1 = " " + pre_point_str.mid(2, 2);
	QString data2 = " " + pre_point_str.mid(4, 2);
	QString comand_data = "FF 01 00 4E" + data1 + data2;
	QString crc = cal_foucs_crc(comand_data);
	comand_data = comand_data + " " + crc;
	ui.send_data_lineEdit_3->setText(comand_data);
	if (m_lens_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_lens_control->SendData(input_data);
	}
}

void AddDefPrePoint::receive_data_slot(QString recv_data)
{
	if (recv_data.isEmpty())
	{
		return;
	}
	
	QStringList hexSegments;

	for (int i = 0; i < recv_data.size(); i += 2)
	{
		hexSegments.append(recv_data.mid(i, 2));
	}
	QString overHex = hexSegments.join(" "); //每2位数+空格
	ui.recv_data_lineEdit_3->clear();
	ui.recv_data_lineEdit_3->setText(overHex.toUpper());

	if (hexSegments.size() == 7)
	{
		QString focus_value = "0X" + hexSegments[4] + hexSegments[5];
		if (read_focus_flag)
		{
			ui.locus_local_lineEdit_3->setText(focus_value.toUpper());
			read_focus_flag = false;
		}
		if (read_zoom_flag)
		{
			ui.lineEdit_7->setText(focus_value.toUpper());
			read_zoom_flag = false;
		}
		
	}

}

void AddDefPrePoint::on_open_ytport_btn_clicked()
{
	//InitYunTaiControl();
	//InitLensControl();
	QString port_name = ui.comboBox_2->currentText();
	//connect(this, SIGNAL(reconnect_lens_signal(QString)), m_lens_control, SLOT(OpenPort(QString)));
	emit reconnect_yt_signal(port_name);
}

void AddDefPrePoint::on_yt_preset_btn_clicked()
{
	QString pre_point_str = ui.spinBox_2->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "01 06 00 03 00 " + pre_point_index;
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_yt_invoke_btn_clicked()
{
	QString pre_point_str = ui.spinBox_2->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "01 06 00 07 00 " + pre_point_index;
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_yt_delete_btn_clicked()
{
	QString pre_point_str = ui.spinBox_2->text();
	QString pre_point_index = to_hex(pre_point_str);
	QString comand_data = "01 06 00 05 00 " + pre_point_index;
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_read_ytpitch_btn_clicked()
{
	QString pre_point_str = ui.spinBox_2->text();
	QString comand_data = "01 03 00 53 00 00";
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		pitch_yaw = 0;
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_set_ytpitch_btn_clicked()
{
	QString pitch_angle = ui.locus_local_lineEdit_2->text();
	if (pitch_angle.isEmpty())
	{
		QMessageBox::about(this, "", "俯仰角度数据为空，请输入俯仰角度数据");
	}
	int angle = pitch_angle.toInt();
	if (angle >= 0)
	{
		angle = (360 - angle) * 100;
	}
	else
	{
		angle = abs(angle) * 100;
	}
	QString pre_point_index = QString::fromStdString(to_4digit_hex(angle));
	pre_point_index = pre_point_index.mid(0, 2) + " " + pre_point_index.mid(2, 2);
	QString comand_data = "01 06 00 4D " + pre_point_index;
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_read_ytlevel_btn_clicked()
{
	QString pre_point_str = ui.spinBox_2->text();
	QString comand_data = "01 03 00 51 00 00";
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		pitch_yaw = 1;
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_set_ytlevel_btn_clicked()
{
	QString pitch_angle = ui.lineEdit_6->text();
	if (pitch_angle.isEmpty())
	{
		QMessageBox::about(this, "", "俯仰角度数据为空，请输入俯仰角度数据");
	}
	int angle = pitch_angle.toInt() * 100;
	QString pre_point_index = QString::fromStdString(to_4digit_hex(angle));
	pre_point_index = pre_point_index.mid(0, 2) + " " + pre_point_index.mid(2, 2);
	QString comand_data = "01 06 00 4B " + pre_point_index;
	//QString crc = cal_foucs_crc(comand_data);
	quint16 crc = cal_yt_crc(QByteArray::fromHex(comand_data.toLatin1().data()));
	QString crc_str = QString("%1").arg(crc, 4, 16, QLatin1Char('0')).toUpper();
	crc_str = crc_str.mid(0, 2) + " " + crc_str.mid(2, 2);
	comand_data = comand_data + " " + crc_str;
	ui.send_data_lineEdit_2->setText(comand_data);
	if (m_yuntai_control)
	{
		QByteArray input_data = QByteArray::fromHex(comand_data.toLatin1().data());
		m_yuntai_control->SendData(input_data);
	}
}

void AddDefPrePoint::on_start_test_btn_clicked()
{
	ui.groupBox->setEnabled(true);
	ui.groupBox_2->setEnabled(true);
}

bool AddDefPrePoint::open_lens_port(bool open_flag)
{
	if (open_flag)
	{
		QString set_data = "B0 01 A0 01 3F 3C 3F 3F 9B";
		QByteArray input_data = QByteArray::fromHex(set_data.toLatin1().data());
		m_lens_control->SendData(input_data);
		qDebug() << "lens open successful!";
		ui.label_6->setStyleSheet("border-image: url(:/DeformationDetect/Resources/green.png);");
		return true;
	}
	else
	{
		is_connected_port = false;
		qDebug() << "lens open faild!";
		return false;
	}
}

bool AddDefPrePoint::open_yt_port(bool open_flag)
{
	if (open_flag)
	{
		qDebug() << "yuntai open successful!";
		ui.label_5->setStyleSheet("border-image: url(:/DeformationDetect/Resources/green.png);");
		return true;
	}
	else
	{
		is_connected_port = false;
		qDebug() << "yuntai open faild!";
		return false;
	}
}

void AddDefPrePoint::receive_yt_slot(QString recv_data)
{
	if (recv_data.isEmpty())
	{
		return;
	}

	QStringList hexSegments;

	for (int i = 0; i < recv_data.size(); i += 2)
	{
		hexSegments.append(recv_data.mid(i, 2));
	}
	QString overHex = hexSegments.join(" "); //每2位数+空格
	ui.recv_data_lineEdit_2->clear();
	ui.recv_data_lineEdit_2->setText(overHex.toUpper());

	if (hexSegments.size() == 7)
	{
		if (pitch_yaw == 0)
		{
			int  angle_value = (hexSegments[3].mid(0,1).toInt()*16 + hexSegments[3].mid(1, 1).toInt())*256 + (hexSegments[4].mid(0, 1).toInt() * 16 + hexSegments[4].mid(1, 1).toInt());
			float picht_angle = angle_value / 100;
			ui.recv_data_lineEdit_2->setText(QString::number(picht_angle));
		}
		if (pitch_yaw == 1)
		{
			int  angle_value = (hexSegments[3].mid(0, 1).toInt() * 16 + hexSegments[3].mid(1, 1).toInt()) * 256 + (hexSegments[4].mid(0, 1).toInt() * 16 + hexSegments[4].mid(1, 1).toInt());
			float yaw_angle = angle_value / 100;
			ui.lineEdit_6->setText(QString::number(yaw_angle));
		}
	}
}
