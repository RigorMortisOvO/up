#pragma once
#include "head.h"
#include <iostream>
#include <fstream>
#include <iomanip>

class CalibrationIn
{
public:
	CalibrationIn();
	~CalibrationIn();

public:
	void camera_calib();

	cv::Size m_ImgSize;  //图片的像素大小

	/*功能：提取图像的角点信息，对提取的角点进行亚像素化并提取信息，
	标定相机并绘制被标定角点，将标定结束后的文档的结果写入文档。*/
	void Calibration(std::vector<std::string> vecImgList,   // 输入图像名称
		std::string sFileNameOut,              // 标定结果文件名称
		cv::Size iBoardSize,                   // 标定板个数 Size(行，列)
		cv::Size iSquareSize);                 // 实际测量得到的标定板上每个棋盘格的大小


	//计算内角点的实际3D坐标
	/**
	* @brief Calcu3DRealPos
	* @param iImgListSize 【输入】图片张数
	* @param iBoardSize   【输入】 标定板各数 Size（行，列）
	* @param iSquareSize  【输入】 实际测量得到的标定板上每个棋盘格的大小
	* @return 内角点的3D实际坐标vector
	*/
	std::vector<std::vector<cv::Point3f>> Calcu3DRealPos(int iImgListSize,
		cv::Size iBoardSize,
		cv::Size iSquareSize);


	//提取内角点的2D像素坐标
	/**
	* @brief Calcu2DImgPos
	* @param vecImgList 【输入】 输入图像名称
	* @param iBoardSize   【输入】 标定板各数 Size（行，列）
	* @return 内角点的2D像素坐标vector
	*/
	std::vector<std::vector<cv::Point2f>> Calcu2DImgPos(std::vector<std::string> vecImgList,
		cv::Size iBoardSize);

	//相机标定，输出相机的内外参数和畸变参数
	/**
	* @brief CalibrateCamera
	* @param object_points 【输入】内角点的3D实际坐标
	* @param image_points_seq 【输入】内角点的2D像素坐标
	* @param cameraMatrix 【输出】相机内参矩阵
	* @param distCoeff 【输出】相机畸变参数
	* @param rvecsMat 【输出】每张图的旋转向量
	* @param tvecsMat 【输出】每张图的平移向量
	*/
	void CalibrateCamera(std::vector<std::vector<cv::Point3f>> object_points,
		std::vector<std::vector<cv::Point2f>> image_points_seq,
		cv::Mat& cameraMatrix,
		cv::Mat& distCoeff,
		std::vector<cv::Mat>& rvecsMat,
		std::vector<cv::Mat>& tvecsMat);



	//输出结果（重投影误差、内外参矩阵和畸变系数）
	/**
	* @brief ResultOutput
	* @param sFileNameOut 【输入】结果输出的文件名称
	* @param nPointCount 【输入】标定板的角点数
	* @param object_points 【输入】内角点的3D实际坐标
	* @param image_points_seq 【输入】内角点的2D像素坐标
	* @param cameraMatrix 【输出】相机内参矩阵
	* @param distCoeff 【输出】相机畸变参数
	* @param rvecsMat 【输出】每张图的旋转向量
	* @param tvecsMat 【输出】每张图的平移向量
	*/
	void ResultOutput(std::string sFileNameOut,
		int nPointCount,
		std::vector<std::vector<cv::Point3f>> object_points,
		std::vector<std::vector<cv::Point2f>> image_points_seq,
		cv::Mat cameraMatrix,
		cv::Mat distCoeff,
		std::vector<cv::Mat> rvecsMat,
		std::vector<cv::Mat> tvecsMat);
};

