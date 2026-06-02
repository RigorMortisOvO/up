#pragma once
#pragma execution_character_set("utf-8")
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/opencv.hpp>

//log
#include <log4cpp/FileAppender.hh>
#include <log4cpp/PatternLayout.hh>
#include <log4cpp/Category.hh>
#include <QCoreApplication>

#include <iostream>
using namespace std;
using namespace cv;



enum PainterType
{
	P_Rect = 0,
	P_Ellipse = 1,
	P_Line = 2,
	P_Point = 3,
	P_Polygon = 4,
	
};