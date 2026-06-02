#include "PyModel.h"

PyModel::PyModel(QObject *parent)
	: QThread(parent)
{
	//init_python_model();
}

PyModel::~PyModel()
{
	//Py_Finalize();
}

bool PyModel::init_python_model()
{
	//python 初始化
	wchar_t wstrHomePath[527] = { 0 };
	QString  strpyHomePath = "C:/Users/Admin/AppData/Local/Programs/Python/Python3";
	strpyHomePath.toWCharArray(wstrHomePath);
	Py_SetPythonHome(wstrHomePath);
	try
	{
		Py_Initialize();
	}
	catch (const std::exception *e)
	{
		qDebug() << e->what();
	}
	PyEval_InitThreads();   //开启多线程支持
	import_array();
	if (!Py_IsInitialized())
	{
		qDebug() << "python初始化失败";
		return false;
	}
	//PyEval_InitThreads();
	//PyRun_SimpleString("import sys");
	//PyRun_SimpleString("sys.path.append('D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/py_model/')");
	PyEval_ReleaseThread(PyThreadState_Get());
	qDebug() << "Initial Python Success!";
	//PyEval_InitThreads();   //开启多线程支持
	//int nInit = PyEval_ThreadsInitialized();    //检测线程支持是否开启成功
	//if (nInit) {
	//	PyEval_SaveThread();    //因为调用PyEval_InitThreads成功后，当前线程就拥有了GIL，释放当前线程的GIL。
	//}

	////pModule = PyImport_ImportModule("inference");
	//if (pModule == NULL)
	//{
	//	// 获取异常信息
	//	PyObject *ptype, *pvalue, *ptraceback;
	//	PyErr_Fetch(&ptype, &pvalue, &ptraceback);
	//	PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
	//	// 打印异常信息
	//	if (pvalue) {
	//		PyObject* pStr = PyObject_Str(pvalue);
	//		const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
	//		if (pErrorMsg) {
	//			qDebug() << "Error message: " << pErrorMsg;
	//		}
	//		Py_XDECREF(pStr);
	//	}
	//
	//}
	//if (!pModule)
	//{
	//	qDebug() << "导入SarDataMining.py模块失败";
	//	return false;
	//}
	//func = PyObject_GetAttrString(pModule, "deploy");
	//if (!func)
	//{
	//	qDebug() << "导入函数模块失败";
	//	return false;
	//}
	//args_list = PyTuple_New(image_count);
	//args = PyTuple_New(1);
	return true;
}

// 自定义的异常捕获函数
//PyObject *, struct _frame *, int, PyObject *
int handle_python_exception(PyObject *obj, struct _frame *frame, int what, PyObject *arg) {
	//PyObject *exc_type, PyObject *exc_value, PyObject *exc_traceback;
	//PyErr_NormalizeException(&exc_type, &exc_value, &exc_traceback);
	//if (exc_type) {
	//	PyObject *exception_string = PyUnicode_AsEncodedString(exc_type, "utf-8", "strict");
	//	PyObject *value_string = PyUnicode_AsEncodedString(exc_value, "utf-8", "strict");
	//	PyObject *traceback_string = PyUnicode_AsEncodedString(exc_traceback, "utf-8", "strict");

	//	// 打印异常信息
	//	printf("Exception Type: %s\n", PyBytes_AsString(exception_string));
	//	printf("Exception Value: %s\n", PyBytes_AsString(value_string));
	//	printf("Traceback: %s\n", PyBytes_AsString(traceback_string));

	//	// 释放字符串对象
	//	Py_XDECREF(exception_string);
	//	Py_XDECREF(value_string);
	//	Py_XDECREF(traceback_string);
	//}
	LoggerSave("python.log", "python环境初始化失败");
	qDebug() << "qqq";
	return 0;
}


void PyModel::run()
{
	while (infer_loop_flag)
	{
	/*	if (!is_start_detected)
		{
			break;
		}*/
		if (g_infer_images.size() == infer_image_num)
		{
			invoke_infer_slot();

		}
		else
		{
			QThread::msleep(100);
		}
	}
}

//void PyModel::run()
//{
//	while (true)
//	{
//		if (g_infer_images.size() == 11)
//		{
//			try
//			{
//
//				if (g_infer_images.size() < 11)
//				{
//					return;
//				}
//				if (first_compare_image.data == nullptr)
//				{
//					return;
//
//				}
//				g_infer_images.insert(g_infer_images.begin(), first_compare_image);
//				QDateTime time1 = QDateTime::currentDateTime();
//				class PyThreadStateLock PyThreadLock;//获取全局锁
//				PyRun_SimpleString("import sys");
//				PyRun_SimpleString("sys.path.append('D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/py_model/')");
//				PyObject* pModule = NULL;
//				pModule = PyImport_ImportModule("inference0");
//				if (pModule == NULL)
//				{
//					// 获取异常信息
//					PyObject *ptype, *pvalue, *ptraceback;
//					PyErr_Fetch(&ptype, &pvalue, &ptraceback);
//					PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
//					// 打印异常信息
//					if (pvalue) {
//						PyObject* pStr = PyObject_Str(pvalue);
//						const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
//						if (pErrorMsg) {
//							qDebug() << "Error message: " << pErrorMsg;
//						}
//						Py_XDECREF(pStr);
//					}
//
//				}
//				if (!pModule)
//				{
//					qDebug() << "导入SarDataMining.py模块失败";
//					return;
//				}
//				PyObject* func = NULL;
//				func = PyObject_GetAttrString(pModule, "deploy");
//				if (!func)
//				{
//					qDebug() << "导入函数模块失败";
//					return;
//				}
//				PyObject* args_list = PyTuple_New(image_count);
//				PyObject* args = PyTuple_New(1);
//
//				uchar *image_infer_list[12];
//				for (int i = 0; i < g_infer_images.size(); i++)
//				{
//					int row = g_infer_images.at(i).rows;
//					int col = g_infer_images.at(i).cols;
//					int chn = g_infer_images.at(i).channels();
//					int nElem = row * col * chn;
//					//uchar *m = new uchar[nElem];
//					image_infer_list[i] = new uchar[nElem];
//					std::memcpy(image_infer_list[i], g_infer_images.at(i).data, nElem * sizeof(uchar));
//					npy_intp mdim[3] = { row,col,chn };
//					PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UINT8, (uchar*)image_infer_list[i]);
//					PyTuple_SetItem(args_list, i, param);
//					//delete[]m;
//					//delete param;
//				}
//				QDateTime time3 = QDateTime::currentDateTime();
//				PyTuple_SetItem(args, 0, args_list);
//				/*QString qst = "curuse1";
//				QByteArray baq = qst.toLatin1();
//				PyTuple_SetItem(args, 0, Py_BuildValue("s", baq.data()));*/
//				//PyObject* pResult = PyObject_CallFunction(func, NULL);
//				PyObject* pResult = PyObject_CallObject(func, args);
//				QDateTime time4 = QDateTime::currentDateTime();
//				qint64 usetime = time1.msecsTo(time3);
//				qDebug() << "infer used_time:" << usetime;
//				if (pResult == NULL)
//				{
//					// 获取异常信息
//					PyObject *ptype, *pvalue, *ptraceback;
//					PyErr_Fetch(&ptype, &pvalue, &ptraceback);
//					PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
//					// 打印异常信息
//					if (pvalue) {
//						PyObject* pStr = PyObject_Str(pvalue);
//						const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
//						if (pErrorMsg) {
//							qDebug() << "Error message: " << pErrorMsg;
//						}
//						Py_XDECREF(pStr);
//					}
//					infer_finished_flag = false;
//					return;
//				}
//
//				//int list_len = PyObject_Size(pResult);// 计算返回过来的列表长度
//				//qDebug() << "result len:" << list_len;
//				PyObject* repr = PyObject_Repr(pResult);
//				PyObject* str = PyUnicode_AsEncodedString(repr, "utf-8", "strict");
//				char* result = PyBytes_AsString(str);
//				qDebug() << "result:" << result;
//
//				QDateTime time2 = QDateTime::currentDateTime();
//				qint64 usetime2 = time1.msecsTo(time2);
//				qDebug() << "invoke used_time:" << usetime2;
//
//				g_infer_images.clear();
//				std::vector<cv::Mat>().swap(g_infer_images);
//				qDebug() << "g_infer_images capacity:" << g_infer_images.capacity();
//				infer_finished_flag = true;
//				if (pModule)
//				{
//					pModule = nullptr;
//					delete pModule;
//				}
//				if (func)
//				{
//					func = nullptr;
//					delete func;
//				}
//			/*	if (args_list)
//				{
//					args_list = nullptr;
//					delete[] args_list;
//				}*/
//				if (args)
//				{
//					args = nullptr;
//					delete[] args;
//				}
//				if (pResult)
//				{
//					pResult = nullptr;
//					delete pResult;
//				}
//				for (int i = 0;i<image_count;i++)
//				{
//					delete[] image_infer_list[i];
//				}
//				
//
//			}
//			catch (const std::exception * e)
//			{
//				qDebug() << e->what();
//			}
//
//		}
//		else
//		{
//			QThread::msleep(200);
//		}
//	}
//}

PyObject* StringToPyByQt(std::string str)
{
	int sLen = GBK::ToUnicode(str).size();
	wchar_t* wChStr = new wchar_t[sLen + 1];
	GBK::ToUnicode(str).toWCharArray(wChStr);
	wChStr[sLen] = '\0';
	PyObject* pobj = PyUnicode_FromUnicode((const Py_UNICODE*)wChStr, sLen);
	delete wChStr;
	wChStr = NULL;
	return pobj;
}

QString ToUnicode(const string& cstr)
{
	QTextCodec* pCodec = QTextCodec::codecForName("gb2312");
	if (!pCodec)
		return "";
	QString qstr = pCodec->toUnicode(cstr.c_str(), cstr.length());
	return qstr;
}
std::string FromUnicode(const QString& qstr)
{
	QTextCodec* pCodec = QTextCodec::codecForName("gb2312");
	if (!pCodec)
		return "";
	QByteArray arr = pCodec->fromUnicode(qstr);
	string cstr = arr.data();
	return cstr;
}


int PyModel::invoke_infer_slot()
{
	if (g_infer_images.size() < infer_image_num)
	{
		return 0;
	}
	if (first_compare_image.data == nullptr)
	{
		return 0;

	}
	if (python_intput_param.isEmpty())
	{
		return 0;
	}
	g_infer_images.insert(g_infer_images.begin(), first_compare_image);
	QDateTime time1 = QDateTime::currentDateTime();
	//python 初始化
	wchar_t wstrHomePath[527] = { 0 };
	QString  strpyHomePath = "C:/Users/Admin/AppData/Local/Programs/Python/Python38";
	strpyHomePath.toWCharArray(wstrHomePath);
	Py_SetPythonHome(wstrHomePath);
	Py_Initialize();
	//PyEval_SetTrace(handle_python_exception, NULL);

	import_array();
	if (!Py_IsInitialized())
	{
		//qDebug() << "python初始化失败";
		LoggerSave("system.log", "python初始化失败");
		infer_loop_flag = false;
		return 0;
	}
	PyRun_SimpleString("import sys");
	QString re_path = QCoreApplication::applicationDirPath() + "/CY_infer/";
	//PyRun_SimpleString("sys.path.append('D:/wzygq(20221208)/c++project/DeformationDetect/x64/Release/CY_infer/')");
	QString path = "sys.path.append('"+ re_path +"')";
	PyRun_SimpleString(path.toStdString().c_str());

	//class PyThreadStateLock PyThreadLock;//获取全局锁
	PyObject *pModule = PyImport_ImportModule("inference_gaoqiang_1220");
	if (pModule == NULL)
	{
		// 获取异常信息
		PyObject *ptype, *pvalue, *ptraceback;
		PyErr_Fetch(&ptype, &pvalue, &ptraceback);
		PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
		// 打印异常信息
		if (pvalue) {
			PyObject* pStr = PyObject_Str(pvalue);
			const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
			if (pErrorMsg) {
				LoggerSave("system.log", pErrorMsg);
				qDebug() << "Error message: " << pErrorMsg;
			}
			Py_XDECREF(pStr);
		}

	}
	if (!pModule)
	{
		//qDebug() << "导入SarDataMining.py模块失败";
		LoggerSave("system.log", "导入python模块失败");
		infer_loop_flag = false;
		return 0;
	}
	PyObject *func = PyObject_GetAttrString(pModule, "infer");
	if (!func)
	{
		//qDebug() << "导入函数模块失败";
		LoggerSave("system.log", "导入python函数模块失败");
		infer_loop_flag = false;
		return 0;
	}
	PyObject *args_list = PyTuple_New(infer_image_num+1);
	PyObject *args = PyTuple_New(2);

	//uchar *image_infer_list = new uchar[infer_image_num];
	std::vector <uchar*> image_infer_list(infer_image_num+1);

	QDateTime time5 = QDateTime::currentDateTime();
	for (int i = 0; i < g_infer_images.size(); i++)
	{
		cv::Mat in_image = g_infer_images.at(i);
		cv::transpose(in_image, in_image);
		int row = in_image.rows;
		int col = in_image.cols;
		int chn = in_image.channels();
		int nElem = row * col * chn;
		//uchar *m = new uchar[nElem];
		image_infer_list[i] = new uchar[nElem];
		std::memcpy(image_infer_list[i], in_image.data, nElem * sizeof(uchar));
		npy_intp mdim[3] = { row,col,chn };
		PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UINT8, (uchar*)image_infer_list[i]);
		PyTuple_SetItem(args_list, i, param);
		//delete[]m;
		//delete param;
	}
	QDateTime time6 = QDateTime::currentDateTime();
	qint64 trans_usetime = time5.msecsTo(time6);
	qDebug() << "data_transformer used_time:" << trans_usetime;
	/*for (int i = 0; i < g_infer_images.size(); i++)
	{
		int row = g_infer_images.at(i).rows;
		int col = g_infer_images.at(i).cols;
		int chn = g_infer_images.at(i).channels();
		int nElem = row * col * chn;
		uchar *m = new uchar[nElem];
		std::memcpy(m, g_infer_images.at(i).data, nElem * sizeof(uchar));
		npy_intp mdim[3] = { row,col,chn };
		PyObject *param = PyArray_SimpleNewFromData(3, mdim, NPY_UINT8, (uchar*)m);
		PyTuple_SetItem(args_list, i, param);
	}*/
	QDateTime time3 = QDateTime::currentDateTime();
	PyTuple_SetItem(args, 0, args_list);
	//QString qst = "['测试区域1',[(122,200),(1071,194),(1070,300),(3919,2100)],[-52.3342,6653.0285,0,-11.6568,16.0457,0,-0.0159024,0.0193902]];['测试区域2',[(1922,200),(2071,194),(2070,300),(1919,300)],[-52.3342,63.0285,0,-11.6568,16.0457,0,-0.0159024,0.0193902]];['测试区域3',[(58,162),(150,162),(150,300),(50,300)],[-52.3342,63.0285,0,-11.6568,16.0457,0,-0.0159024,0.0193902]]]";
	//处理中文字符串
	std::string second_str = FromUnicode(python_intput_param);
	qDebug() << QString::fromStdString(second_str);
	PyObject* pKeyWord = StringToPyByQt(second_str);
	PyTuple_SetItem(args, 1, pKeyWord);

	/*QString qst = "巡航点位1";
	QByteArray baq = qst.toLatin1();
	PyTuple_SetItem(args, 1, Py_BuildValue("s", baq.data()));*/
	
	//PyObject* pResult = PyObject_CallFunction(func, NULL);
	PyObject *pResult = PyObject_CallObject(func, args);

	QDateTime time4 = QDateTime::currentDateTime();
	qint64 usetime = time3.msecsTo(time4);
	qDebug() << "infer used_time:" << usetime;
	if (pResult == NULL)
	{
		// 获取异常信息
		PyObject *ptype, *pvalue, *ptraceback;
		PyErr_Fetch(&ptype, &pvalue, &ptraceback);
		PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);
		// 打印异常信息
		if (pvalue) {
			PyObject* pStr = PyObject_Str(pvalue);
			const char* pErrorMsg = PyUnicode_AsUTF8(pStr);
			if (pErrorMsg) {
				qDebug() << "Error message: " << pErrorMsg;
			}
			Py_XDECREF(pStr);
		}
		infer_finished_flag = false;
		LoggerSave("system.log", "python返回结果失败");
		infer_loop_flag = false;
		return 0;
	}

	//int list_len = PyObject_Size(pResult);// 计算返回过来的列表长度
	//qDebug() << "result len:" << list_len;
	PyObject* repr = PyObject_Repr(pResult);
	PyObject* str = PyUnicode_AsEncodedString(repr, "utf-8", "strict");
	char* result = PyBytes_AsString(str);
	qDebug() << "result:" << result;

	QDateTime time2 = QDateTime::currentDateTime();
	qint64 usetime2 = time1.msecsTo(time2);
	qDebug() << "invoke used_time:" << usetime2;

	cal_result_data_list.clear();
	QString infer_result = QString(result);
	QStringList x_y_result = infer_result.split("]], [[");
	/*for (int i = 0; i < x_y_result.size(); i++)
	{
		qDebug() << "x_y_result:" << x_y_result.at(i);

	}*/
	QString x_result = x_y_result.at(0).right(x_y_result.at(0).size() - 3);
	QString y_result = x_y_result.at(1).left(x_y_result.at(1).size() - 3);
	//qDebug() << "x_result:" << x_result;
	//qDebug() << "y_result:" << y_result;

	QStringList x_result_list = x_result.split("], [");
	QStringList y_result_list = y_result.split("], [");
	//qDebug() << "result:" << infer_result;
	for (int i = 0; i < x_result_list.size(); i++)
	{
		QMap<QString, TransformerData>temo_data;
		TransformerData x_y;
		//qDebug() << "children result:" << x_result_list.at(i);
		if (x_result_list.at(i).contains("), ("))
		{
			//qDebug() << 123;
			//std::vector<std::vector<QMap<QString, TransformerData>>>
			QString x_str = x_result_list.at(i).mid(1, x_result_list.at(i).size() - 2);
			QString y_str = y_result_list.at(i).mid(1, y_result_list.at(i).size() - 2);
			//qDebug() << x_str;
			QStringList x_list = x_str.split("), (");
			QStringList y_list = y_str.split("), (");
			for (int j = 0;j< x_list.size();j++)
			{
				QStringList x_c_list = x_list.at(j).split(", ");
				QStringList y_c_list = y_list.at(j).split(", ");
				QString region_name = x_c_list.at(0).mid(1, x_c_list.at(0).size() - 2);
				x_y.x = x_c_list.at(1).toFloat();
				x_y.y = y_c_list.at(1).toFloat();
				//qDebug() << x_c_list.at(0).mid(1, x_c_list.at(0).size() - 2) << "  " << x_c_list.at(1).toFloat();
				temo_data.insert(region_name, x_y);
			}
			cal_result_data_list.push_back(temo_data);
		}
		else
		{
			QStringList x_signal_list = x_result_list.at(i).split(", ");
			QStringList y_signal_list = y_result_list.at(i).split(", ");
			QString region_name = x_signal_list[0].mid(2, x_signal_list[0].size() - 3);
			
			x_y.x = x_signal_list[1].left(x_signal_list[0].size() - 1).toFloat();
			x_y.y = y_signal_list[1].left(y_signal_list[0].size() - 1).toFloat();
			//qDebug() << region_name << "  " << x_y.x << " " << x_y.y;
			temo_data.insert(region_name, x_y);
			cal_result_data_list.push_back(temo_data);
		}

	}
	//for (int i = 0; i < cal_result_data_list.size(); i++)
	//{
	//	QMap<QString, TransformerData> map = cal_result_data_list.at(i);
	//	QList<QString> allKeys = map.keys();

	//	qDebug() << allKeys;

	//	//QList<TransformerData> allValues = map.values();

	//	
	//	for (int j = 0;j < allKeys.size();j++)
	//	{
	//		TransformerData xy = map[allKeys.at(j)];
	//		qDebug() <<"zhi:"<< allKeys.at(j) << "  "<< xy.x << "  " << xy.y;
	//	}
	//}
	emit update_curve_show_signal();
	g_infer_images.clear();
	infer_finished_flag = true;
	//
	/*if (pModule)
	{
		pModule = nullptr;
		delete pModule;
	}
	if (func)
	{
		func = nullptr;
		delete func;
	}
	if (args_list)
	{
		args_list = nullptr;
		delete args_list;
	}
	if (args)
	{
		args = nullptr;
		delete args;
	}
	PyGC_Collect();*/

	for (int i = 0; i < infer_image_num; i++)
	{
		delete[] image_infer_list[i];
	}
	//image_infer_list.clear();
	PyGC_Collect();
	return 1;
}
