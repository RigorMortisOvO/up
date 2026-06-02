#include "DeformationDetect.h"
#include <QtWidgets/QApplication>
#include <YTControl.h>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc_c.h>
#include <opencv2/opencv.hpp>
using namespace cv;

void calib_pression_test(int c_x,int c_Y,double &real_x,double &real_y) {
	Eigen::Matrix<float, 8, 1> C;
	//1.22494, 0.0187033, 1406, -0.200972, 1.44203, 979, -2.89192e-05, -1.21448e-05
	//0.480676, 0.0803779, 2252, -0.0494003, 0.828353, 942, -8.0938e-05, 4.79658e-05
	C(0, 0) = 0.0803779;
	C(1, 0) = 0.0187033;
	C(2, 0) = 2252;
	C(3, 0) = -0.0494003;
	C(4, 0) = 0.828353;
	C(5, 0) = 942;
	C(6, 0) = -8.0938e-05;
	C(7, 0) = 4.79658e-05;

	Eigen::Matrix<float, 2, 2> D;
	Eigen::Matrix<float, 2, 1> E;
	Eigen::Matrix<float, 2, 1> F;
	D(0, 0) = (float)(C(0, 0) - c_x *C(6, 0));
	D(0, 1) = (float)(C(1, 0) - c_x *C(7, 0));
	D(1, 0) = (float)(C(3, 0) - c_Y *C(6, 0));
	D(1, 1) = (float)(C(4, 0) - c_Y *C(7, 0));

	E(0, 0) = (float)(c_x - C(2, 0));
	E(1, 0) = (float)(c_Y - C(5, 0));

	F = D.colPivHouseholderQr().solve(E);
	real_x = F(0, 0);
	real_y = F(1, 0);
}
void cal_dis() {
	double pt1_x, pt1_y, pt2_x, pt2_y;
	calib_pression_test(1213, 557, pt1_x, pt1_y);
	calib_pression_test(1477, 542, pt2_x, pt2_y);
	double dis = std::sqrtf(pow(pt2_x - pt1_x, 2) + pow(pt2_y - pt1_y, 2));
	qDebug() << "dis" << dis;
}

cv::Mat image_enhance(cv::Mat src, cv::Mat &dst)
{
	//--------------------------------
   //计算Lwmax（亮度最大值）
	float Lwmax = 0;
	//计算Lwaver（亮度平均）
	float Lwaver;
	float sum = 0;

	for (int i = 0; i <= src.rows - 1; ++i) {
		for (int j = 0; j <= src.cols - 1; ++j) {

			cv::Vec3b pix = src.at<cv::Vec3b>(i,j);	//获取像素点的RGB颜色分量

			float Lw = 0.299f * pix[2] + 0.587f * pix[1] + 0.114f * pix[0];

			if (Lw > Lwmax)
			{
				Lwmax = Lw;
			}
			sum += log(0.001f + Lw);
		}
	}
	sum /= src.cols * src.rows;
	//cout << "sum:" << sum << endl;
	Lwaver = exp(sum);
	std::vector<cv::Mat> channels;

	for (int i = 0; i <= src.rows - 1; ++i) {
		for (int j = 0; j <= src.cols - 1; ++j) {

			cv::Vec3b pix = src.at<cv::Vec3b>(i, j);	//获取像素点的RGB颜色分量
			float Lw = 0.299f * pix[2] + 0.587f * pix[1] + 0.114f * pix[0];

			float Lg = log(Lw / Lwaver + 1) / log(Lwmax / Lwaver + 1);
			//cout << "Lg:" << Lg << endl;
			float gain = Lg / Lw;
			//cout << "gain:" << gain << endl;
			dst.at<cv::Vec3b>(i, j)[2] = pix[2] * gain * 255;//B
			dst.at<cv::Vec3b>(i, j)[1] = pix[1] * gain * 255;//G
			dst.at<cv::Vec3b>(i, j)[0] = pix[0] * gain * 255;//R
		}
	}
	return dst;
}

#include <QCoreApplication>

void ReadCruiseData()
{
	//创建QDomDocument对象
	QDomDocument xDoc;
	//指定读取的xml文件路径
	QString xml_path = QCoreApplication::applicationDirPath() + "/xml_data/" + "com.xml";
	qDebug() << xml_path;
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
	QDomElement root = xDoc.documentElement();
	//获取docElem的根节点
	QDomNode node = root.firstChild();
	//!获取第一个子节点，并读取其属性及其值
	while (!node.isNull()) {
		QDomElement  childNode = node.toElement();
		QString point_name = childNode.attribute("name");
		QString node_value = childNode.text();
		qDebug() << point_name;
		qDebug() << node_value;
		//获取下一节点元素
		node = node.nextSibling();
	}
}
int main(int argc, char *argv[])
{
	//cal_dis();
	//ReadCruiseData();

	//// 加载原始图像
	//cv::Mat src = cv::imread("C:/Users/Admin/Desktop/Image_20241016103633587.jpg");
	//cv::Mat out;
	//image_enhance(src, src);

	//// 显示结果
	//cv::namedWindow("src", 0);
	////cv::namedWindow("out", 0);
	//cv::imshow("src", src);
	////cv::imshow("out", out);
	//cv::waitKey(0);
	YTControl m_yt;
	//QString info = "FF 01 00 02 40 00";
	//QByteArray data = QByteArray::fromHex(info.toLatin1().data());
	//qDebug() << data;
	//quint16 crc = m_yt.calculateCRC(data);
	//data.append(qToBigEndian<quint16>(crc)); // 添加CRC校验码到消息末尾
	//qDebug() << crc;

	//qDebug() << data;

	//// 在接收端验证CRC
	//bool isValid = m_yt.validateCRC(data);

	std::vector<std::string> hex_list;
	hex_list.push_back("01");
	hex_list.push_back("00");
	hex_list.push_back("5D");
	hex_list.push_back("00");
	hex_list.push_back("93");
	//std::string hex1 = "1A";
	//std::string hex2 = "2B";
	////std::string crc_str = m_yt.hex_add(hex1, hex2);
	std::string crc_str = m_yt.hex_add(hex_list);
	qDebug() << QString::fromStdString(crc_str);

    QApplication a(argc, argv);
    DeformationDetect w;
	qRegisterMetaType<std::vector<QPointF>>("std::vector<QPointF>");  //注册数据类型
	qRegisterMetaType<std::vector<QPoint>>("std::vector<QPoint>");  //注册数据类型

    w.show();
    return a.exec();
}
