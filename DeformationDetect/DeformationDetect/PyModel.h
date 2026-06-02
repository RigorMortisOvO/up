#pragma once
#pragma execution_character_set("utf-8")
#undef slots
#include <Python.h>
#define slots Q_SLOTS
#include <numpy/arrayobject.h>
#include <object.h>
#include <QObject>
#include "Global.h"
#include <QtDebug>
#include <QDateTime>
#include <QThread>
#include <QTextCodec>
class GBK
{
public:
	// QString(Unicode) -> std::string (GBK)
	static string FromUnicode(const QString& qstr)
	{
		QTextCodec* pCodec = QTextCodec::codecForName("gb2312");
		if (!pCodec)
			return "";
		QByteArray arr = pCodec->fromUnicode(qstr);
		string cstr = arr.data();
		return cstr;
	}

	// std::string (GBK) -> QString(Unicode)
	static QString ToUnicode(const string& cstr)
	{
		QTextCodec* pCodec = QTextCodec::codecForName("gb2312");
		if (!pCodec)
			return "";
		QString qstr = pCodec->toUnicode(cstr.c_str(), cstr.length());
		return qstr;
	}
};



//将全局解释器锁和线程的相关操作用类封装
class PyThreadStateLock 
{
public:
	PyThreadStateLock(void)
	{
		_save = nullptr;
		nStatus = 0;
		nStatus = PyGILState_Check();   //检测当前线程是否拥有GIL
		PyGILState_STATE gstate;
		if (!nStatus)
		{
			gstate = PyGILState_Ensure();   //如果没有GIL，则申请获取GIL
			nStatus = 1;
		}
		_save = PyEval_SaveThread();
		PyEval_RestoreThread(_save);
	}
	~PyThreadStateLock(void)
	{
		_save = PyEval_SaveThread();
		PyEval_RestoreThread(_save);
		if (nStatus)
		{
			PyGILState_Release(gstate);    //释放当前线程的GIL
		}
	}

private:
	PyGILState_STATE gstate;
	PyThreadState *_save;
	int nStatus;

};


class PyModel  : public QThread
{
	Q_OBJECT

public:
	PyModel(QObject *parent=nullptr);
	~PyModel();

private:
	bool init_python_model();
	//int image_count = 12;
	/*PyObject* args_list = nullptr;
	PyObject* args = nullptr;
	PyObject *func = nullptr;
	PyObject *pModule = nullptr;
	PyObject* pResult = nullptr;*/
	bool infer_loop_flag = true;

signals:
	void update_curve_show_signal();
public:
	void run();
public slots:
	int invoke_infer_slot();
};
