#include "CalibrationIn.h"

CalibrationIn::CalibrationIn()
{

}

CalibrationIn::~CalibrationIn()
{

}

void CalibrationIn::camera_calib()
{
	// 标定图像文件的路径
	ifstream fin("");
	// 标定图像保存结果的文件
	ofstream fout("");

	// 读取每一副图像，从中提取出角点，然后对角点进行亚像素精确化

	std::cout << "开始提取角点.....";

	// 图像数量
	int image_count = 0;
	// 图像尺寸
	cv::Size image_size;
	// 标定板上，每行列的角点数量
	cv::Size board_size = cv::Size(9, 6);
	// 缓存每幅图像上检测到的角点
	std::vector<Point2f> image_points_buf;
	// 保存检测到的所有角点
	std::vector<std::vector<cv::Point2f>> image_points_seq;

	std::string fileName;
	int count = 0;//用于存储角点个数

	while (std::getline(fin, fileName))
	{
		image_count++;
		//用于观察检验输出
		std::cout << "image_count" << image_count << std::endl;
		cv::Mat imageInput = cv::imread(fileName);
		//读入第一张图像
		if (image_count == 1)
		{
			image_size.width = imageInput.cols;
			image_size.height = imageInput.rows;
		}
		//提取角点
		if (0 == cv::findChessboardCorners(imageInput, board_size, image_points_buf))
		{

		}
	}
}

void CalibrationIn::Calibration(std::vector<std::string> vecImgList, /* 输入图像名称 */ std::string sFileNameOut, /* 标定结果文件名称 */ cv::Size iBoardSize, /* 标定板个数 Size(行，列) */ cv::Size iSquareSize)
{
	std::vector<std::vector<cv::Point3f>> objectPoints;   //内角点的3D实际坐标
	std::vector<std::vector<cv::Point2f>> imagePointsSeq; //内角点的2D像素坐标

	cv::Mat cameraMatrix; //相机内参矩阵
	cv::Mat distCoeffs;   //相机畸变参数
	std::vector<cv::Mat> rvecsMat;  //每张图的旋转向量
	std::vector<cv::Mat> tvecsMat;  //每张图的平移向量

	// 计算内角点的实际3D坐标
	objectPoints = Calcu3DRealPos(vecImgList.size(), iBoardSize, iSquareSize);

	// 计算内角点的2D像素坐标
	imagePointsSeq = Calcu2DImgPos(vecImgList, iBoardSize);

	// 相机标定，输出相机的内外参数和畸变参数
	CalibrateCamera(objectPoints, imagePointsSeq, cameraMatrix, distCoeffs, rvecsMat, tvecsMat);

	// 输出结果（重投影误差、内外参数矩阵和畸变参数）
	ResultOutput(sFileNameOut, iBoardSize.width*iBoardSize.height, objectPoints, imagePointsSeq, cameraMatrix, distCoeffs, rvecsMat, tvecsMat);

}

//计算内角点的实际3D坐标并返回，参数：图片的张数
std::vector<std::vector<cv::Point3f>> CalibrationIn::Calcu3DRealPos(int iImgListSize, cv::Size iBoardSize, cv::Size iSquareSize)
{
	std::vector<std::vector<cv::Point3f>> objectPoints;
	//获取内角点的实际3D坐标（根据棋盘平面建立世界坐标系）
	for (int k = 0; k < iImgListSize; k++)
	{
		std::vector<cv::Point3f> tempPoints; //单个图像的内角点3D坐标

		for (int i = 0; i < iBoardSize.height; i++)
		{
			for (int j = 0; j < iBoardSize.width; j++)
			{
				cv::Point3f realPoint;                //单个内角点的坐标
				realPoint.x = j * iSquareSize.width;  //x坐标
				realPoint.y = i * iSquareSize.height; //y坐标
				realPoint.z = 0;                      //Z坐标

				tempPoints.push_back(realPoint);      //将当前内角点加入到列表中
			}
		}
		objectPoints.push_back(tempPoints);           //将当前图片的内角点加入到列表中
	}
	return objectPoints;
}

//提取内角点的2D像素坐标，参数：棋盘图片路径
std::vector<std::vector<cv::Point2f>> CalibrationIn::Calcu2DImgPos(std::vector<std::string> vecImgList,
	cv::Size iBoardSize)
{
	std::vector<std::vector<cv::Point2f>> imagePointsSeq;
	int nImageCount = 0;                   //当前图片索引
	std::vector<cv::Point2f> iImgPointBuf; //单张图片的内角点
	std::string fileName;                  //当前图片的路径

										   //循环遍历每张图片，提取图片内角点，并进行亚像素精确化
	while (vecImgList.size() != nImageCount)
	{
		fileName = vecImgList[nImageCount];       //当前图片路径

		cv::Mat imageInput = cv::imread(fileName);//读入当前图片
		cv::cvtColor(imageInput, imageInput, cv::COLOR_BGR2GRAY);//图像灰度化
		cv::resize(imageInput, imageInput, cv::Size(imageInput.rows / 4, imageInput.cols / 4));
		cv::namedWindow("imageInput", 0);
		cv::imshow("imageInput", imageInput);
		cv::waitKey(0); 
		m_ImgSize = imageInput.size();

		//提取内角点
		cv::findChessboardCorners(imageInput, iBoardSize, iImgPointBuf);

		cv::Mat matViewGray; //用于存储灰度图像
		cv::cvtColor(imageInput, matViewGray, cv::COLOR_BGR2GRAY);//图像灰度化

																  //亚像素精确化
		cv::find4QuadCornerSubpix(matViewGray, iImgPointBuf, cv::Size(10, 10));//第二个参数输入内角点的初始坐标，也用来存储输出的精确的内角点坐标。

		imagePointsSeq.push_back(iImgPointBuf);//保存亚像素内角点坐标

											   //圈出角点坐标
		cv::drawChessboardCorners(imageInput, iBoardSize, iImgPointBuf, false);
		for (int i = 0; i < iImgPointBuf.size(); i++)
		{
			cv::putText(imageInput, to_string(i), iImgPointBuf.at(i), cv::FONT_HERSHEY_PLAIN, 2, cv::Scalar(125, 125, 125), 2, 8);
		}
		//显示内角点提取结果
		cv::namedWindow("camera Calibration", 0);
		cv::imshow("camera Calibration", imageInput);
		cv::waitKey(0);
		nImageCount++;                            //图片索引加1，指向下一张图片
	}
	return imagePointsSeq;
}

//相机标定，输出相机的内外参数和畸变参数
void CalibrationIn::CalibrateCamera(std::vector<std::vector<cv::Point3f>> object_points,
	std::vector<std::vector<cv::Point2f>> image_points_seq,
	cv::Mat& cameraMatrix,
	cv::Mat& distCoeff,
	std::vector<cv::Mat>& rvecsMat,
	std::vector<cv::Mat>& tvecsMat)
{
	//相机标定，输出相机的内外参数和畸变参数
	cv::calibrateCamera(object_points,     //第一个参数：内角点的实际3D坐标
		image_points_seq,  //第二个参数：内角点的2D像素坐标
		m_ImgSize,         //第三个参数：图像的像素大小
		cameraMatrix,      //第四个参数：相机的内参矩阵。
		distCoeff,         //第五个参数：畸变矩阵。0
		rvecsMat,          //第六个参数：旋转向量
		tvecsMat,          //第七个参数：位移向量
		cv::CALIB_THIN_PRISM_MODEL); //第八个参数：flags为标定时所采用的算法;
}

//输出结果（重投影误差、内外参矩阵和畸变系数）
void CalibrationIn::ResultOutput(std::string sFileNameOut,
	int nPointCount, std::vector<std::vector<cv::Point3f>> object_points,
	std::vector<std::vector<cv::Point2f>> image_points_seq,
	cv::Mat cameraMatrix,
	cv::Mat distCoeff,
	std::vector<cv::Mat> rvecsMat,
	std::vector<cv::Mat> tvecsMat)
{
	std::ofstream cfout(sFileNameOut); //输出文件流
	double derr = 0.0;                 //单张图片的重投影误差
	double dtotal_err = 0.0;           //所有图片的重投影误差之和
	std::vector<cv::Point2f>image_points2; //单张图片重投影后的2D像素坐标
	cfout << "每幅图像的标定误差:" << std::endl;
	cfout.precision(16);
	//循环每张图像，计算内角点的重投影2D坐标，并计算重投影误差
	for (int i = 0; i < object_points.size(); i++)
	{
		std::vector<cv::Point3f> tempPointSet = object_points[i]; //单前图片的3D实际坐标

																  //当前图片重投影，得到重投影后的2D像素坐标
		cv::projectPoints(tempPointSet, rvecsMat[i], tvecsMat[i], cameraMatrix, distCoeff, image_points2);

		//计算重投影误差，为了能使用矩阵运算，将数据格式转换为cv::Mat格式
		std::vector<cv::Point2f> tempImagePoint = image_points_seq[i]; //当前图片实际的2D像素坐标
		cv::Mat tempImagePointMat = cv::Mat(1, tempImagePoint.size(), CV_32FC2); //实际像素坐标矩阵（转换为cv::Mat）
		cv::Mat image_points2Mat = cv::Mat(1, image_points2.size(), CV_32FC2);   //投影像素坐标矩阵（转换为cv::Mat）

		for (int j = 0; j < tempImagePoint.size(); j++)
		{
			image_points2Mat.at<cv::Vec2f>(0, j) = cv::Vec2f(image_points2[j].x, image_points2[j].y);    //投影坐标
			tempImagePointMat.at<cv::Vec2f>(0, j) = cv::Vec2f(tempImagePoint[j].x, tempImagePoint[j].y); //实际坐标
		}

		//当前图片的重投影误差，即为两个矩阵的L2范数
		derr = cv::norm(image_points2Mat, tempImagePointMat, cv::NORM_L2);
		derr /= nPointCount; //单个内角点的平均重投影误差
		dtotal_err += derr;  //所有图片的重投影误差之和
		cfout << "第" << i + 1 << "幅图像的平均误差：" << derr << "像素" << std::endl;
	}
	cfout << "总体平均误差：" << dtotal_err / object_points.size() << "像素" << std::endl << std::endl;


	//输出相机内参矩阵和畸变系数
	cfout << "相机内参数矩阵：" << std::endl;
	cfout << cameraMatrix << std::endl << std::endl;
	cfout << "畸变系数：\n";
	cfout << distCoeff << std::endl << std::endl << std::endl;

	//输出相机内参系数
	double *R_P = cameraMatrix.ptr<double>();
	double *T_P = distCoeff.ptr<double>();
	cfout << R_P[0] << " " << R_P[4] << std::endl;
	cfout << R_P[2] << " " << R_P[5] << std::endl;
	cfout << T_P[0] << " " << T_P[1] << " " << T_P[2] << " " << T_P[3] << " " << T_P[4] << " " << T_P[5] << " " << T_P[6] << " " << T_P[7] << " " << T_P[8] << " " << T_P[9] << " " << T_P[10] << " " << T_P[11] << std::endl;


	//用来保存旋转矩阵R
	cv::Mat rotation_matrix = cv::Mat(3, 3, CV_32FC1, cv::Scalar::all(0));

	//利用Rodrigues公式计算旋转矩阵R，并输出旋转矩阵R和平移向量t
	for (int i = 0; i < object_points.size(); i++)
	{
		cfout << "第" << i + 1 << "幅图像的旋转向量：" << std::endl;
		cfout << rvecsMat[i] << std::endl;
		cv::Rodrigues(rvecsMat[i], rotation_matrix); //利用Rodrigues公式计算旋转矩阵R
		cfout << "第" << i + 1 << "幅图像的旋转矩阵：" << std::endl;
		cfout << rotation_matrix << std::endl;
		cfout << "第" << i + 1 << "幅图像的平移向量：" << std::endl;
		cfout << tvecsMat[i] << std::endl << std::endl;
	}
	std::cout << "完成保存" << std::endl;
	cfout << std::endl;
}
