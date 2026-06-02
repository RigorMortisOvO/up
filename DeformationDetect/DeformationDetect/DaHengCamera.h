#pragma once
#include <GalaxyIncludes.h>
#include "head.h"
#include "Global.h"

#define MAX_CAMERA_INDEX 8
#define ENUM_TIMEOUT 2000
#define GET_FRAME_TIMEOUT 2000

struct CAMERA_INFO
{
	char mac[20] = "";
	unsigned int macH = 0;
	unsigned int macL = 0;
	char vendor_name[16] = "";
	char model_name[16] = "";
};

class DaHengCamera
{
public:
	DaHengCamera();
	~DaHengCamera();

public:
	int init();
	int release();
	int enumDevice();
	int connectByMac(const char*);
	int connectByIndex(int);
	int setCamParam(const char* name, const char* value, const char* type);
	int setCommand(const char*);
	int grab();
	int trigger();
	int getFrame(cv::Mat& mat);
	int stopGrab();
	int stop();
	int isOffline();

	void setCallBackOffline();

	CAMERA_INFO				stCameraInfo[MAX_CAMERA_INDEX];
	int						macsIndex;
	const QString log_name = "Camera.log";


private:
	CGXDevicePointer                m_objDevicePtr;					// 设备句柄
	CGXFeatureControlPointer        m_objFeatureControlPtr;         // 设备控制器对象
	CGXStreamPointer				m_objStreamPtr;
	GX_DEVICE_OFFLINE_CALLBACK_HANDLE hDeviceOffline = NULL;
	IDeviceOfflineEventHandler* pDeviceOfflineEventHandler = NULL;
	GxIAPICPP::gxdeviceinfo_vector vectorDeviceInfo;

	bool					bGrabFlag;
	bool					bOpenFlag;
	bool					bOfflineFlag;

	bool					bColorCameraFlag = false;


	GX_VALID_BIT_LIST GetBestValudBit(GX_PIXEL_FORMAT_ENTRY);
	bool __IsPixelFormat8(GX_PIXEL_FORMAT_ENTRY);

	int del();
	int close();
	int readOffline();
};

class CSampleDeviceOfflineEventHandler : public IDeviceOfflineEventHandler
{
public:

	CSampleDeviceOfflineEventHandler();
	~CSampleDeviceOfflineEventHandler();

	void DoOnDeviceOfflineEvent(void* pUserParam);
};

