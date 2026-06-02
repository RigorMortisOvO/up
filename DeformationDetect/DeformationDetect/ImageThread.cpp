#include "ImageThread.h"

static int num = 0;


ImageThread::ImageThread(QObject *parent)
	: QObject(parent)
{
	std::string camera_mac_name = "00-21-49-06-1C-AA";
	camera_is_open = InitCamera(camera_mac_name, "50000", "0");
	InitModel();
	//init_python_model();
	//string image0_path = "C:/Users/Admin/Desktop/image0.png";
	//string image1_path = "C:/Users/Admin/Desktop/image1.png";
	//cv::Mat image0 = cv::imread(image0_path, cv::IMREAD_GRAYSCALE);
	//cv::Mat image1 = cv::imread(image1_path, cv::IMREAD_GRAYSCALE);
	///*cv::resize(image0, image0, cv::Size(420, 215), cv::INTER_AREA);
	//cv::resize(image1, image1, cv::Size(420, 215), cv::INTER_AREA);*/
	//std::vector<cv::KeyPoint> final_keypoint1, final_keypoint2;
	//float maxdis;
	//image_infer(image0, image1, final_keypoint1, final_keypoint2, maxdis);
	/*QString image0_path = "C:/Users/Admin/Desktop/image(0725)/2024-11-28-22-07-31.102.jpg";
	image0 = cv::imread(image0_path.toStdString());
	cv::resize(image0, image0, cv::Size(int(image0.rows / 8), int(image0.cols /8)), cv::INTER_AREA);*/

	QString save_path = QCoreApplication::applicationDirPath() + "/local_image/";
	QDir directory(save_path);
	image_filters = directory.entryList(QStringList() << "*.jpg" << "*.jpeg" << "*.png" << "*.gif" << "*.bmp", QDir::Files);
}

ImageThread::~ImageThread()
{}

bool ImageThread::InitCamera(std::string camera_mac_name, std::string exposure_time, std::string gain_value)
{
	dh_cam = new DaHengCamera();
	dh_cam->init();
	dh_cam->enumDevice();
	int openFlag = dh_cam->connectByMac(camera_mac_name.c_str());
	if (!openFlag)
	{
		QMessageBox::about(nullptr, "初始化相机", "相机打开失败！！");
		return false;
	}
	bool exposure_flag1 = dh_cam->setCamParam("GevHeartbeatTimeout", "5000", "integer");
	//hk_cam->setCamParam("ExposureAuto", , "integer");
	//bool exposure_flag2 = dh_cam->setCamParam("ExposureTime", exposure_time.c_str(), "double");
	bool exposure_flag2 = dh_cam->setCamParam("ExposureAuto", "Continuous", "enum");
	bool exposure_flag6 = dh_cam->setCamParam("Gain", "0", "double");
	bool exposure_flag3 = dh_cam->setCamParam("TriggerSource", "Software", "enum");
	bool exposure_flag4 = dh_cam->setCamParam("TriggerMode", "On", "enum");
	bool exposure_flag5 = dh_cam->grab();
	return true;
}

cv::Size getSize(cv::Mat img, float &scales, int resized = 640) {
	int h = img.rows;
	int w = img.cols;
	scales = static_cast<double>(resized) / (std::max)(h, w);
	return cv::Size(static_cast<int>(round(w * scales)), static_cast<int>(round(h * scales)));
};

cv::Size getSize(cv::Mat img, float &scales_h, float &scales_w, int resized = 640) {
	int h = img.rows;
	int w = img.cols;
	scales_h = static_cast<double>(resized) / h;
	scales_w = static_cast<double>(resized) / w;
	return cv::Size(static_cast<int>(round(w * scales_w)), static_cast<int>(round(h * scales_h)));
};

bool ImageThread::InitModel()
{
	//num = num + 1;
	string config_path = QCoreApplication::applicationDirPath().toStdString() + "/model/config.yaml";
	//"D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/model/config.yaml";
	string model_dir = QCoreApplication::applicationDirPath().toStdString() + "/model";
	//std::cout << "Building inference engine......" << std::endl;
	Configs configs(config_path, model_dir);
	int width = configs.superglue_config.image_width;
	int height = configs.superglue_config.image_height;


	std::string xfeatModelPath = "./model/xfeat_dualscale.onnx";
	std::string matchingModelPath = "./model/xfeat_matching.onnx";

	method = "superglue";//knn_cv,superglue,lightglue

	if (newsuperpoint == nullptr && newsuperpoint2 == nullptr)
	{
		newsuperpoint = new SuperPoint(configs.superpoint_config);
		if (!newsuperpoint->build()) {
			std::cerr << "Error in SuperPoint building engine. Please check your onnx model path." << std::endl;
		}

		newsuperpoint2 = new SuperPoint(configs.superpoint_config);
		if (!newsuperpoint2->build()) {
			std::cerr << "Error in SuperPoint building engine. Please check your onnx model path." << std::endl;
		}

		superglue = new SuperGlue(configs.superglue_config);
		if (!superglue->build()) {
			std::cerr << "Error in SuperGlue building engine. Please check your onnx model path." << std::endl;
		}

		//xfeat = new XFeat(xfeatModelPath, matchingModelPath);
		/*lightglue = new LightGlue(configs.lightglue_config);
		if (!lightglue->build()) {
			std::cerr << "Error in SuperGlue building engine. Please check your onnx model path." << std::endl;
		}*/
	}
	//if (xfeat == nullptr)
	//{

	//	xfeat = new XFeat(xfeatModelPath, matchingModelPath);
	//	/*lightglue = new LightGlue(configs.lightglue_config);
	//	if (!lightglue->build()) {
	//		std::cerr << "Error in SuperGlue building engine. Please check your onnx model path." << std::endl;
	//	}*/
	//}
	return true;
}

void ImageThread::image_infer(cv::Mat image0, cv::Mat image1, std::vector<cv::KeyPoint> &final_keypoint1, std::vector<cv::KeyPoint> &final_keypoint2, float &maxdis)
{
	//num = num + 1;
	//string config_path = QCoreApplication::applicationDirPath().toStdString() + "/model/config.yaml";
	////"D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/model/config.yaml";
	//string model_dir = QCoreApplication::applicationDirPath().toStdString() + "/model";
	////std::cout << "Building inference engine......" << std::endl;
	//Configs configs(config_path, model_dir);
	//int width = configs.superglue_config.image_width;
	//int height = configs.superglue_config.image_height;


	//std::string xfeatModelPath = "./model/xfeat_dualscale.onnx";
	//std::string matchingModelPath = "./model/matching.onnx";
	if (image1.data == nullptr)
	{
		return;
	}
	string method = "superglue";//knn_cv,superglue,lightglue
	cv::Mat baseimage0;
	cv::Mat baseimage1;
	image0.copyTo(baseimage0);
	image1.copyTo(baseimage1);
	float scales0, scales1;
	int resized = 512;
	cv::Size image0_resize = getSize(image0, scales0, resized);
	cv::Size image1_resize = getSize(image1, scales1, resized);
	cv::resize(image0, image0, image0_resize);
	cv::resize(image1, image1, image1_resize);

	float scales_h_0, scales_w_0;
	float scales_h_1, scales_w_1;
	int resized_1 = 640;
	cv::Size image_resize0 = getSize(image0, scales_h_0, scales_w_0, resized_1);
	cv::Size image_resize1 = getSize(image1, scales_h_1, scales_w_1, resized_1);
	cv::resize(image0, image0, image_resize0);
	cv::resize(image1, image1, image_resize1);

	Eigen::Matrix<double, 259, Eigen::Dynamic> feature_points0, feature_points1;
	if (newsuperpoint != nullptr)
	{
		std::vector<cv::Point2f> src_pts, out_pts;
		cv::KeyPoint src_pt, out_pt;
		if (method == "knn_cv")
		{
			if (!newsuperpoint->infer(image0, feature_points0)) {
				std::cerr << "Failed when extracting features from first image." << std::endl;
			}
			if (!newsuperpoint2->infer(image1, feature_points1)) {
				std::cerr << "Failed when extracting features from first image." << std::endl;
			}

			std::vector<cv::KeyPoint> keypoints0;
			std::vector<cv::KeyPoint> keypoints1;

			for (size_t i = 0; i < feature_points0.cols(); ++i) {
				double score = feature_points0(0, i);
				double x = feature_points0(1, i) / scales0;
				double y = feature_points0(2, i) / scales0;
				keypoints0.emplace_back(x, y, 8, -1, score);
			}
			for (size_t i = 0; i < feature_points1.cols(); ++i) {
				double score = feature_points1(0, i);
				double x = feature_points1(1, i) / scales1;
				double y = feature_points1(2, i) / scales1;
				keypoints1.emplace_back(x, y, 8, -1, score);
			}
			cv::Mat descriptors0 = cv::Mat::zeros(cv::Size(256, feature_points0.cols()), CV_32F);
			cv::Mat descriptors1 = cv::Mat::zeros(cv::Size(256, feature_points1.cols()), CV_32F);
			for (size_t i = 0; i < feature_points0.cols(); ++i) {
				for (size_t j = 3; j < 259; ++j)
				{
					descriptors0.at<float>(i, j - 3) = feature_points0(j, i);
				}
			}
			for (size_t i = 0; i < feature_points1.cols(); ++i) {
				for (size_t j = 3; j < 259; ++j)
				{
					descriptors1.at<float>(i, j - 3) = feature_points1(j, i);
				}
			}

			cv::Ptr<cv::DescriptorMatcher> matcher = cv::DescriptorMatcher::create(cv::DescriptorMatcher::BRUTEFORCE);
			std::vector<std::vector<cv::DMatch> > knn_matches;
			const float ratio_thresh = 0.4f;
			std::vector<cv::DMatch> good_matches;

			matcher->knnMatch(descriptors0, descriptors1, knn_matches, 2);
			for (auto & knn_matche : knn_matches) {
				if (knn_matche[0].distance < ratio_thresh * knn_matche[1].distance) {
					good_matches.push_back(knn_matche[0]);
				}
			}
			cv::Mat img_matches_knn;
			if (good_matches.size() > 0)
			{
				std::vector<double> alldis;
				for (int i = 0; i < good_matches.size(); i++)
				{
					final_keypoint1.push_back(keypoints0[good_matches[i].queryIdx]);
					final_keypoint2.push_back(keypoints1[good_matches[i].trainIdx]);

					/*double x1 = keypoints0[good_matches[i].queryIdx].pt.x / scales0;
					double y1 = keypoints0[good_matches[i].queryIdx].pt.y / scales0;
					double x2 = keypoints1[good_matches[i].trainIdx].pt.x / scales1;
					double y2 = keypoints1[good_matches[i].trainIdx].pt.y / scales1;
					double dis = sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));*/
					src_pt.pt.x = keypoints0[good_matches[i].queryIdx].pt.x;
					src_pt.pt.y = keypoints0[good_matches[i].queryIdx].pt.y;
					out_pt.pt.x = keypoints1[good_matches[i].trainIdx].pt.x;
					out_pt.pt.y = keypoints1[good_matches[i].trainIdx].pt.y;
					src_pts.push_back(cv::Point2f(src_pt.pt.x, src_pt.pt.y));
					out_pts.push_back(cv::Point2f(out_pt.pt.x, out_pt.pt.y));

					double dis = sqrt(pow(src_pt.pt.x - out_pt.pt.x, 2) + pow(src_pt.pt.y - out_pt.pt.y, 2));
					alldis.push_back(dis);
				}

				if (alldis.size() > 0)
				{
					auto max_it = std::max_element(alldis.begin(), alldis.end());
					maxdis = *max_it;
				}
				else
				{
					maxdis = 0;
				}
				//final_keypoint1 = src_pts;
				//final_keypoint2 = out_pts;
				/*cv::drawMatches(baseimage0, keypoints0, baseimage1, keypoints1, good_matches, img_matches_knn, cv::Scalar::all(-1),
					cv::Scalar::all(-1), std::vector<char>(), cv::DrawMatchesFlags::NOT_DRAW_SINGLE_POINTS);
				cv::imwrite("H:/DeformationDetect/DeformationDetect/lightglue_tensorrt/saveimg/match_image.png", img_matches_knn);
				cv::imshow("ddd", img_matches_knn);
				cv::waitKey();*/
			}
		}

		if (method == "superglue")
		{
			if (!newsuperpoint->infer(image0, feature_points0)) {
				std::cerr << "Failed when extracting features from first image." << std::endl;
			}
			if (!newsuperpoint2->infer(image1, feature_points1)) {
				std::cerr << "Failed when extracting features from first image." << std::endl;
			}

			std::vector<cv::KeyPoint> keypoints0;
			std::vector<cv::KeyPoint> keypoints1;

			for (size_t i = 0; i < feature_points0.cols(); ++i) {
				double score = feature_points0(0, i);
				double x = feature_points0(1, i) / scales0;
				double y = feature_points0(2, i) / scales0;
				keypoints0.emplace_back(x, y, 8, -1, score);
			}
			for (size_t i = 0; i < feature_points1.cols(); ++i) {
				double score = feature_points1(0, i);
				double x = feature_points1(1, i) / scales1;
				double y = feature_points1(2, i) / scales1;
				keypoints1.emplace_back(x, y, 8, -1, score);
			}
			std::vector<cv::DMatch> superglue_matches;
			superglue->matching_points(feature_points0, feature_points1, superglue_matches);

			cv::Mat match_image;
			std::vector<double> alldis;
			if (src_pts.size() > 0 || out_pts.size() > 0)
			{
				src_pts.clear();
				out_pts.clear();
			}
			for (size_t i = 0; i < superglue_matches.size(); ++i)
			{
				/*double x1 = keypoints0[superglue_matches[i].queryIdx].pt.x / scales0;
				double y1 = keypoints0[superglue_matches[i].queryIdx].pt.y / scales0;
				double x2 = keypoints1[superglue_matches[i].trainIdx].pt.x / scales1;
				double y2 = keypoints1[superglue_matches[i].trainIdx].pt.y / scales1;*/
				src_pt.pt.x = keypoints0[superglue_matches[i].queryIdx].pt.x;
				src_pt.pt.y = keypoints0[superglue_matches[i].queryIdx].pt.y;
				out_pt.pt.x = keypoints1[superglue_matches[i].trainIdx].pt.x;
				out_pt.pt.y = keypoints1[superglue_matches[i].trainIdx].pt.y;
				src_pts.push_back(cv::Point2f(src_pt.pt.x, src_pt.pt.y));
				out_pts.push_back(cv::Point2f(out_pt.pt.x, out_pt.pt.y));
				final_keypoint2.push_back(out_pt);

				double dis = sqrt(pow(src_pt.pt.x - out_pt.pt.x, 2) + pow(src_pt.pt.y - out_pt.pt.y, 2));
				alldis.push_back(dis);
			}
			if (src_pts.size() != out_pts.size())
				cout << 111 << endl;
			auto max_it = std::max_element(alldis.begin(), alldis.end());
			//std::cout << "max distance:" << *max_it << std::endl;
			//drawKeypoints(baseimage0, keypoints0, baseimage0);
			//drawKeypoints(baseimage1, keypoints1, baseimage1);
			/*cv::imwrite("../saveimg/image0_keypoints.png", baseimage0);
			cv::imwrite("../saveimg/image1_keypoints.png", baseimage1);*/
			//cv::drawMatches(baseimage0, keypoints0, baseimage1, keypoints1, superglue_matches, match_image);
			//final_keypoint1 = src_pts;
			//final_keypoint2 = out_pts;

			//cv::imwrite("../saveimg/match_image.png", match_image);
		/*	cv::namedWindow("show", 0);
			cv::imshow("show", baseimage1);
			cv::waitKey();*/

		}
		if (method == "lightglue" && xfeat != nullptr)
		{
			if (src_match_pts.size() > 0 || out_match_pts.size() > 0)
			{
				src_match_pts.clear();
				out_match_pts.clear();
			}
			cv::Mat mkpts0, feats0, sc0;
			cv::Mat mkpts1, feats1, sc1;
			cv::Mat matches, batch_indexes;
			xfeat->detectAndCompute(image0, mkpts0, feats0, sc0);
			xfeat->detectAndCompute(image1, mkpts1, feats1, sc1);
			// Matching and refine
			xfeat->matchStar(mkpts0, feats0, sc0, mkpts1, feats1, matches, batch_indexes);

			// Get points
			std::vector<cv::Point2f> points0, points1;
			std::vector<cv::Point2f> points2, points3;

			std::vector<double> alldis;

			for (int i = 0; i < matches.rows; i++)
			{
				points0.push_back(cv::Point2f(*((float*)matches.data + i * 4), *((float*)matches.data + i * 4 + 1)));
				points1.push_back(cv::Point2f(*((float*)matches.data + i * 4 + 2), *((float*)matches.data + i * 4 + 3)));
			}
			/*	for (int i = 0; i < points0.size(); i++)
				{
					points2.push_back(cv::Point2f(points0[i].x / scales_w_0, points0[i].y / scales_h_0));
					points3.push_back(cv::Point2f(points1[i].x / scales_w_1, points1[i].y / scales_h_1));
				}*/

				// Visualization
			if (points0.size() == 0 || points1.size() == 0)
			{
				QString save_path = QCoreApplication::applicationDirPath() + "/src_image/" + QDateTime::currentDateTime().toString("yyyy-MM-dd-hh-mm-ss.zzz") + ".jpg";
				cv::imwrite(save_path.toStdString(), baseimage1);
				return;
			}
			cv::Mat drawImage;
			std::vector<cv::KeyPoint> keypoints1, keypoints2;
			double max_it;
			drawImage = xfeat->warpCornersAndDrawMatches(points0, points1, image0, image1, final_keypoint1, final_keypoint2, max_it);
			points2.clear();
			points3.clear();
			for (int i = 0; i < final_keypoint1.size(); i++)
			{
				//points2.push_back(cv::Point2f(final_keypoint1[i].pt.x / (scales_w_0*scales0), final_keypoint1[i].pt.y / (scales_h_0*scales0)));
				//points3.push_back(cv::Point2f(final_keypoint2[i].pt.x / (scales_w_1*scales1), final_keypoint2[i].pt.y / (scales_h_1*scales1)));
				//qDebug() << points2.at(i).x << "" << points2.at(i).y;
				//qDebug() << points3.at(i).x << "" << points3.at(i).y;
				src_match_pts.push_back(QPointF(final_keypoint1[i].pt.x / (scales_w_0*scales0), final_keypoint1[i].pt.y / (scales_h_0*scales0)));

				out_match_pts.push_back(QPointF(final_keypoint2[i].pt.x / (scales_w_1*scales1), final_keypoint2[i].pt.y / (scales_h_1*scales1)));

			}

			//std::cout << "最大位移为:" << max_it << std::endl;
			//cv::imwrite("demo.jpg", drawImage);
			/*cv::namedWindow("show", 0);
			cv::imshow("show", drawImage);
			cv::waitKey(0);*/

			/*for (int i =0;i< final_keypoint1.size();i++)
			{
				points2.push_back(cv::Point2f(final_keypoint1[i].pt.x, final_keypoint1[i].pt.y));
				points3.push_back(cv::Point2f(final_keypoint2[i].pt.x, final_keypoint2[i].pt.y));
			}*/

			//g_src_pts = points2;
			//g_out_pts = points3;
		}

	}

}

void ImageThread::PaintFeaturePoints(cv::Mat &out_image, std::vector<QPointF> input_points)
{
	if (input_points.size() == 0)
	{
		return;
	}
	//cv::drawKeypoints(out_image, input_points, out_image);
	for (int i = 0; i < input_points.size(); i++)
	{
		cv::Point2f temp_point;
		temp_point.x = input_points.at(i).x();
		temp_point.y = input_points.at(i).y();
		cv::circle(out_image, temp_point, 10, cv::Scalar(0, 0, 255), -1, 8);
		string show_text = "x:" + std::to_string(int(temp_point.x)) + ";" + "y:" + std::to_string(int(temp_point.y));
		//cv::putText(out_image, show_text, temp_point, 20, cv::FONT_HERSHEY_SIMPLEX, cv::Scalar(0, 255, 0),2, 8);
	}
}

//bool ImageThread::init_python_model()
//{
//	//python 初始化
//	//wchar_t wstrHomePath[527] = { 0 };
//	//QString  strpyHomePath = "C:/Users/Admin/AppData/Local/Programs/Python/Python38";
//	//strpyHomePath.toWCharArray(wstrHomePath);
//	//Py_SetPythonHome(wstrHomePath);
//	//Py_Initialize();
//	//import_array();
//	//if (!Py_IsInitialized())
//	//{
//	//	qDebug() << "python初始化失败";
//	//	return false;
//	//}
//	//PyRun_SimpleString("print('hello world') ");
//
//	//PyRun_SimpleString("import sys");
//	//PyRun_SimpleString("import torch");
//	////PyRun_SimpleString("import torch");
//	//PyRun_SimpleString("sys.path.append('D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/py_model/')");
//	////PyObject *pModule = PyImport_ImportModule("inference");
//	//if (pModule == NULL)
//	//{
//	//	// 获取异常信息
//	//	PyObject *ptype, *pvalue, *ptraceback;
//	//	PyErr_Fetch(&ptype, &pvalue, &ptraceback);
//	//	PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
//	//	// 打印异常信息
//	//	if (pvalue) {
//	//		PyObject* pStr = PyObject_Str(pvalue);
//	//		const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
//	//		if (pErrorMsg) {
//	//			qDebug() << "Error message: " << pErrorMsg;
//	//		}
//	//		Py_XDECREF(pStr);
//	//	}
//	//
//	//}
//	//if (!pModule)
//	//{
//	//	qDebug() << "导入SarDataMining.py模块失败";
//	//	return false;
//	//}
//	//func = PyObject_GetAttrString(pModule, "deploy");
//	//if (!func)
//	//{
//	//	qDebug() << "导入函数模块失败";
//	//	return false;
//	//}
//	/*args_list = PyTuple_New(image_count);
//	args = PyTuple_New(1);*/
//	return true;
//	//cv::Mat image = cv::imread("C:/Users/Admin/Desktop/image(0725)/glass.bmp");
//	//cv::Mat image2 = cv::imread("C:/Users/Admin/Desktop/image(0725)/Pic_20241028144331136.bmp");
//
//	//auto sz = image.size();
//	//int x = sz.width;
//	//int y = sz.height;
//	//int z = image.channels();
//	//npy_intp Dims[3] = { y, x, z }; //注意这个维度数据！
//
//	//PyArrayObject *PyArray = (PyArrayObject *)PyArray_SimpleNewFromData(3, Dims, NPY_UBYTE, (uchar*)image.data);
//
//	/*int row = image.rows;
//	int col = image.cols;
//	int chn = image.channels();
//	int nElem = row * col * chn;
//	uchar *m = new uchar[nElem];
//	std::memcpy(m, image.data, nElem * sizeof(uchar));
//	npy_intp mdim[3] = { row,col,chn };
//	PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UBYTE, (uchar*)m);
//	PyObject* args = PyTuple_New(1);*/
//	//int image_count = 12;
//	//PyObject* args_list = PyTuple_New(image_count);
//	//for (int i = 0;i < image_count;i++)
//	//{
//	//	int row = image.rows;
//	//	int col = image.cols;
//	//	int chn = image.channels();
//	//	int nElem = row * col * chn;
//	//	uchar *m = new uchar[nElem];
//	//	std::memcpy(m, image.data, nElem * sizeof(uchar));
//	//	npy_intp mdim[3] = { row,col,chn };
//	//	PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UINT8, (uchar*)m);
//	//	PyTuple_SetItem(args_list, i, param);
//	//}
//	//PyObject* args = PyTuple_New(1);
//	//PyTuple_SetItem(args, 0, args_list);
//
//	////PyObject* pResult = PyObject_CallFunction(func, NULL);
//	//PyObject* pResult = PyObject_CallObject(func, args);
//	//if (pResult == NULL)
//	//{
//	//	// 获取异常信息
//	//	PyObject *ptype, *pvalue, *ptraceback;
//	//	PyErr_Fetch(&ptype, &pvalue, &ptraceback);
//	//	PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
//	//	// 打印异常信息
//	//	if (pvalue) {
//	//		PyObject* pStr = PyObject_Str(pvalue);
//	//		const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
//	//		if (pErrorMsg) {
//	//			qDebug() << "Error message: " << pErrorMsg;
//	//		}
//	//		Py_XDECREF(pStr);
//	//	}
//	//	return 0;
//	//}
//
//	//int list_len = PyObject_Size(pResult);// 计算返回过来的列表长度
//	//qDebug() << "result len:" << list_len;
//	//// 解析返回值
//	////for (int i = 0; i < list_len; ++i) {  // 已知列表长度有20个，预先不知道的话就使用上面定义的list_len
//	////	PyObject* pyTuple = PyList_GetItem(pResult, i);
//	////	QString strVal = QString::fromUtf8(PyUnicode_AsUTF8(PyList_GetItem(pyTuple, 0)));
//	////	int intVal = PyLong_AsLong(PyList_GetItem(pyTuple, 1));
//	////	double floatVal = PyFloat_AsDouble(PyList_GetItem(pyTuple, 2));
//	////	qDebug() << strVal << intVal << floatVal;	// 打印
//	////}
//	//PyObject* repr = PyObject_Repr(pResult);
//	//PyObject* str = PyUnicode_AsEncodedString(repr, "utf-8", "strict");
//	//char* result = PyBytes_AsString(str);
//	//qDebug() << "result:" << result;
//
//	////QProcess process;
//	////QString pythonpath = "C:/Users/Admin/AppData/Local/Programs/Python/Python38/python.exe";
//	////QString script_path = "D:/PythonProject/DeformationDetect/CY_infer/inference.py";
//	////// 启动Python进程
//	////process.start("python", QStringList() << script_path);
//
//	////// 等待进程结束
//	////if (!process.waitForFinished())
//	////{
//	////	qDebug() << "Failed to finish process!";
//	////	return;
//	////}
//
//	////// 获取标准输出
//	////QString output = process.readAllStandardOutput();
//	////qDebug() << output;
//	//return 0;
//}

void ImageThread::ImageProcess()
{
	/*m_timer = new QTimer();
	m_timer->setTimerType(Qt::PreciseTimer);
	connect(m_timer, SIGNAL(timeout()), this, SLOT(ImageProcessTimer()));
	m_timer->start(500);*/
	//transform_12();
	try
	{
		int img_num = 0;
		int local_img_num = 0;
		while (is_start_detected)
		{
			//if (dh_cam)
			if (true)
			{
				cv::Mat imagePtr;
				if (dh_cam && camera_is_open)
				{
					dh_cam->trigger();
					dh_cam->getFrame(image0);
					//cv::resize(image0, image0, cv::Size(int(image0.rows/4),int(image0.cols/4) ), cv::INTER_AREA);
				}
				else
				{
					if (image_filters.size() > 1)
					{
						QString image_path = QCoreApplication::applicationDirPath() + "/local_image/" + image_filters.at(local_img_num);
						//QString image_path = "./local_image/" + image_filters.at(img_num);
						image0 = cv::imread(image_path.toStdString());
						if (!image0.data)
						{
							//QMessageBox::about(nullptr, "本地数据", "本地图像读取错误！！");
							return;
						}
						local_img_num += 1;
						if (local_img_num == image_filters.size() - 1)
						{
							local_img_num = 0;
							//return;
						}
					}
					else
					{
						QMessageBox::about(nullptr, "本地数据", "本地图像数据为空!");
						return;
					}
				}
				cv::resize(image0, image0, cv::Size(int(image0.rows / 8), int(image0.cols / 8)), cv::INTER_AREA);
				if (is_first_image_flag)
				{
					first_compare_image = image0;
					is_first_image_flag = false;
				}
				//infer
				//string image0_path = "C:/Users/Admin/Desktop/image(0725)/Pic_20240923122941402.bmp";
				//string image1_path = "C:/Users/Admin/Desktop/image(0725)/glass.bmp";
				/*string image0_path = "C:/Users/Admin/Desktop/image0.png";
				string image1_path = "C:/Users/Admin/Desktop/image1.png";*/
				//cv::Mat image0 = cv::imread(image0_path);
				imagePtr = image0;
				if (imagePtr.data == nullptr || imagePtr.cols == 0)
				{
					continue;
				}
				//cv::Mat image1 = imagePtr;
				//cv::cvtColor(imagePtr, image1, cv::COLOR_BGR2GRAY);
				/*cv::resize(image0, image0, cv::Size(420, 215), cv::INTER_AREA);
				cv::resize(image1, image1, cv::Size(420, 215), cv::INTER_AREA);*/
				//std::vector<cv::KeyPoint> final_keypoint1, final_keypoint2;
				//float maxdis;
				////DateTime time1 = QDateTime::currentDateTime();
				//image_infer(image0, image1, final_keypoint1, final_keypoint2, maxdis);
				//QDateTime time2 = QDateTime::currentDateTime();
				//qint64 usetime = time1.msecsTo(time2);
				//qDebug() <<  "used_time:" << usetime;

				//PaintFeaturePoints(imagePtr, out_match_pts);
				//cv::cvtColor(image1, imagePtr, cv::COLOR_GRAY2BGR);
				//imagePtr = image1;
				cv::resize(imagePtr, imagePtr, cv::Size(420, 215), cv::INTER_AREA);
				QImage my_image;
				QString save_path = QCoreApplication::applicationDirPath() + "/src_image/" + QDateTime::currentDateTime().toString("yyyy-MM-dd-hh-mm-ss.zzz") + ".jpg";
				//qDebug() << save_path;

				QMap <QString, cv::Mat> src_map;
				if (start_save_src_image)
				{
					src_map.insert(save_path, image0);
					if (src_map.size() > 0 && simg_save_queue.size() < 1000)
					{
						simg_save_queue.enqueue(src_map);
					}
				}
				//cv::resize(imagePtr, imagePtr, cv::Size(420, 215), cv::INTER_AREA);
				//QImage my_image;
				if (imagePtr.channels() > 1)
				{
					my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_RGB888);
				}
				else
				{
					my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_Indexed8);
				}
				emit show_real_image_signal(my_image, src_match_pts, out_match_pts);
				//emit show_real_image_signal(my_image);

				if (infer_finished_flag)
				{
					if (img_num < infer_image_num)
					{
						g_infer_images.push_back(image0);
					}
					img_num += 1;
					if (img_num == infer_image_num)
					{
						//emit start_infer_signal();
						img_num = 0;
						infer_finished_flag = false;
					}
				}

				QThread::msleep(100);
				//qDebug() << "children thread:" << QThread::currentThreadId();
			}

			QCoreApplication::processEvents();
		}
	}

	catch (const std::exception *e)
	{
		qDebug() << "imageProcess exception:" << e->what();
	}

}

void ImageThread::CloseCamera()
{

}

void ImageThread::is_show_image_slot(bool show_image)
{
	is_show_image = show_image;
}

void ImageThread::ImageProcessTimer()
{
	//if (dh_cam)
	if (dh_cam)
	{
		if (true)
		{
			cv::Mat imagePtr;
			dh_cam->trigger();
			dh_cam->getFrame(imagePtr);

			//infer
			string image0_path = "C:/Users/Admin/Desktop/image(0725)/Pic_20240923122941402.bmp";
			//string image1_path = "C:/Users/Admin/Desktop/image(0725)/glass.bmp";
			/*string image0_path = "C:/Users/Admin/Desktop/image0.png";
			string image1_path = "C:/Users/Admin/Desktop/image1.png";*/
			cv::Mat image0 = cv::imread(image0_path);
			//imagePtr = cv::imread(image1_path);
			cv::Mat image1 = imagePtr;
			//cv::cvtColor(imagePtr, image1, cv::COLOR_BGR2GRAY);
			/*cv::resize(image0, image0, cv::Size(420, 215), cv::INTER_AREA);
			cv::resize(image1, image1, cv::Size(420, 215), cv::INTER_AREA);*/
			std::vector<cv::KeyPoint> final_keypoint1, final_keypoint2;
			float maxdis;
			QDateTime time1 = QDateTime::currentDateTime();
			image_infer(image0, image1, final_keypoint1, final_keypoint2, maxdis);
			QDateTime time2 = QDateTime::currentDateTime();
			qint64 usetime = time1.msecsTo(time2);
			//qDebug() <<  "used_time:" << usetime;

			//PaintFeaturePoints(imagePtr, g_out_pts);
			//cv::cvtColor(image1, imagePtr, cv::COLOR_GRAY2BGR);
			//imagePtr = image1;
			cv::resize(imagePtr, imagePtr, cv::Size(420, 215), cv::INTER_AREA);
			QImage my_image;
			QString save_path = QCoreApplication::applicationDirPath() + "/src_image/" + QDateTime::currentDateTime().toString("yyyy-MM-dd-hh-mm-ss.zzz") + ".jpg";
			//qDebug() << save_path;

			QMap <QString, cv::Mat> src_map;
			if (start_save_src_image)
			{
				src_map.insert(save_path, imagePtr);
				if (src_map.size() > 0 && simg_save_queue.size() < 1000)
				{
					simg_save_queue.enqueue(src_map);
				}
			}

			if (imagePtr.channels() > 1)
			{
				my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_RGB888);
			}
			else
			{
				my_image = QImage((const unsigned char*)(imagePtr.data), imagePtr.cols, imagePtr.rows, QImage::Format_Indexed8);
			}
			//emit show_real_image_signal(my_image, g_src_pts, g_out_pts);
			//emit show_real_image_signal(my_image);
			//QThread::msleep(200);
		}
	}

	QCoreApplication::processEvents();

}

bool ImageThread::transform_12()
{
	QString image0_path = "C:/Users/Admin/Desktop/Pic_20250313152823878(8).bmp";
	cv::Mat first_img = cv::imread(image0_path.toStdString());
	//if (dh_cam && camera_is_open)
	//{
	//	dh_cam->trigger();
	//	dh_cam->getFrame(first_img);
	//	//cv::resize(image0, image0, cv::Size(int(image0.rows/4),int(image0.cols/4) ), cv::INTER_AREA);
	//}
	//else
	//{
	//	QMessageBox::about(nullptr, "", "相机打开失败!");
	//	return false;
	//}
	cv::Mat second_img;
	int max_pt_num = 0;
	while (trans_num < 12) {
		
		/*dh_cam->trigger();
		dh_cam->getFrame(second_img);*/
		second_img = cv::imread(image0_path.toStdString());
		std::vector<cv::KeyPoint> final_keypoint1, final_keypoint2;
		float maxdis;
		//DateTime time1 = QDateTime::currentDateTime();
		image_infer(first_img, second_img, final_keypoint1, final_keypoint2, maxdis);
		int temp_num = final_keypoint2.size();
		if (temp_num > max_pt_num)
		{
			max_pt_num = temp_num;
			first_compare_image = second_img;
		}
	}
	return true;
}

void ImageThread::SendData()
{
	if (m_send_count>=12)
	{
		qDebug() << "已发送12次移动";
		return;
	}
}
