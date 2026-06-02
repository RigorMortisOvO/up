#include "DaHengCamera.h"

DaHengCamera::DaHengCamera()
{
}

DaHengCamera::~DaHengCamera()
{
	close();
}

int DaHengCamera::init()
{
	bGrabFlag = false;
	bOpenFlag = false;
	bOfflineFlag = true;
	return true;
}

int DaHengCamera::release()
{
	return del();
}

int DaHengCamera::del()
{
	delete this;
	return true;
}

int DaHengCamera::close()
{
	try {
		if (pDeviceOfflineEventHandler != NULL)
		{
			m_objDevicePtr->UnregisterDeviceOfflineCallback(hDeviceOffline);
			delete pDeviceOfflineEventHandler;
			pDeviceOfflineEventHandler = NULL;
		}
	}
	catch (CGalaxyException& e)
	{
		std::string err_str = e.what();
		//Clog->log("[ERR] Free offline handle! Code:[0x%x]\n", err_str.c_str());
	}
	catch (std::exception& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] Free offline handle! Code:" + QString(err_str.c_str()));
	}
	int ret = stop();

	if (ret)
		LoggerSave(log_name, "[INF] Close success!!");
	else
		LoggerSave(log_name, "[INF] Close failed");

	return ret;
}

int DaHengCamera::enumDevice()
{
	try {
		IGXFactory::GetInstance().Uninit();
		IGXFactory::GetInstance().Init();
		IGXFactory::GetInstance().UpdateDeviceList(ENUM_TIMEOUT, vectorDeviceInfo);

		if (vectorDeviceInfo.size() <= 0)
		{
			LoggerSave(log_name, "[INF] Daheng Find No Devices!");
			return true;
		}
		else
		{
			LoggerSave(log_name, "[INF] Daheng Find %d Devices!"+QString::number(vectorDeviceInfo.size()));
		}

		unsigned int nMac1, nMac2, nMac3, nMac4, nMac5, nMac6, nMacH, nMacL;

		for (macsIndex = 0; macsIndex < vectorDeviceInfo.size(); macsIndex++)
		{
			strcpy_s(stCameraInfo[macsIndex].vendor_name, vectorDeviceInfo[macsIndex].GetVendorName().c_str());
			strcpy_s(stCameraInfo[macsIndex].model_name, vectorDeviceInfo[macsIndex].GetModelName().c_str());
			strcpy_s(stCameraInfo[macsIndex].mac, vectorDeviceInfo[macsIndex].GetMAC().c_str());

			sscanf_s(stCameraInfo[macsIndex].mac, "%x-%x-%x-%x-%x-%x", &nMac1, &nMac2, &nMac3, &nMac4, &nMac5, &nMac6);
			nMacH = (nMac1 << 8) | nMac2;
			nMacL = (nMac3 << 24) | (nMac4 << 16) | (nMac5 << 8) | nMac6;

			stCameraInfo[macsIndex].macH = nMacH;
			stCameraInfo[macsIndex].macL = nMacL;

			//Clog->log("[INF] Daheng Camera Index:%d,%s,%s,%s\n", macsIndex, stCameraInfo[macsIndex].mac, stCameraInfo[macsIndex].vendor_name, stCameraInfo[macsIndex].model_name);
		}

		macsIndex = vectorDeviceInfo.size();
	}
	catch (CGalaxyException& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name ,"[ERR] Daheng Enum Devices fail!"+ QString(err_str.c_str()));
		return false;
	}
	catch (std::exception& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] Daheng Enum Devices fail! "+ QString(err_str.c_str()));
		return false;
	}

	return true;
}

int DaHengCamera::connectByIndex(int index)
{

	if (index < 0 || index >= vectorDeviceInfo.size())
	{
		return false;
	}
	else
	{
		return connectByMac(vectorDeviceInfo[index].GetMAC());
	}
}

int DaHengCamera::connectByMac(const char* mac)
{
	try {
		GxIAPICPP::gxstring camMac(mac);
		m_objDevicePtr = IGXFactory::GetInstance().OpenDeviceByMAC(camMac, GX_ACCESS_EXCLUSIVE);
		m_objFeatureControlPtr = m_objDevicePtr->GetRemoteFeatureControl();

		if (m_objDevicePtr->GetRemoteFeatureControl()->IsImplemented("PixelColorFilter"))
		{
			gxstring strValue = m_objDevicePtr->GetRemoteFeatureControl()->GetEnumFeature("PixelColorFilter")->GetValue();

			if ("None" != strValue)
			{
				bColorCameraFlag = true;
			}
			else {
				bColorCameraFlag = false;
			}
		}

		LoggerSave(log_name, "[INF] Camera connected!!");

		bOpenFlag = true;
		bOfflineFlag = false;

		hDeviceOffline = NULL;
		pDeviceOfflineEventHandler = new CSampleDeviceOfflineEventHandler();
		hDeviceOffline = m_objDevicePtr->RegisterDeviceOfflineCallback(pDeviceOfflineEventHandler, this);
	}
	catch (CGalaxyException& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] Connect device failed!, cam err " + QString(err_str.c_str()));
		return false;
	}
	catch (std::exception& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] Connect device failed!, cam err "+ QString(err_str.c_str()));
		return false;
	}

	return true;
}

int DaHengCamera::grab()
{
	if (bGrabFlag)
	{
		LoggerSave(log_name, "[WRG] Already Grabbing");
		return true;
	}

	if (!bOpenFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not open!");
		return false;
	}

	try
	{
		m_objStreamPtr = m_objDevicePtr->OpenStream(0);

		GX_DEVICE_CLASS_LIST objDeviceClass = m_objDevicePtr->GetDeviceInfo().GetDeviceClass();
		if (GX_DEVICE_CLASS_GEV == objDeviceClass)
		{
			// 判断设备是否支持流通道数据包功能
			if (true == m_objFeatureControlPtr->IsImplemented("GevSCPSPacketSize"))
			{
				// 获取当前网络环境的最优包长值
				int nPacketSize = m_objStreamPtr->GetOptimalPacketSize();
				//nPacketSize = 8192;
				// 将最优包长值设置为当前设备的流通道包长值
				m_objFeatureControlPtr->GetIntFeature("GevSCPSPacketSize")->SetValue(nPacketSize);
				LoggerSave(log_name, "[INF] OptimalPacketSize = " + QString::number(nPacketSize));
			}
		}

		m_objStreamPtr->StartGrab();

		m_objFeatureControlPtr->GetCommandFeature("AcquisitionStart")->Execute();
		LoggerSave(log_name, "[INF] start trigger to get image!");

		bGrabFlag = true;
	}
	catch (CGalaxyException& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] open stream failed!, cam err "+QString(err_str.c_str()));
		return false;
	}
	catch (std::exception& e)
	{
		std::string err_str = e.what();
		LoggerSave(log_name, "[ERR] open stream failed!, cam err "+ QString(err_str.c_str()));
		return false;
	}

	return true;
}

int DaHengCamera::trigger()
{
	return setCommand("TriggerSoftware");
}

int DaHengCamera::setCommand(const char* command)
{
	if (!bOpenFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not open!");
		return false;
	}

	try
	{
		m_objFeatureControlPtr->GetCommandFeature(command)->Execute();
		//LoggerSave(log_name, "[INF] Send command <%s>.\n", command);
	}
	catch (CGalaxyException& e)
	{
		//Clog->log("[ERR] Send command <%s> fail! Code:[%s]\n", command, e.what());
		return false;
	}
	catch (std::exception& e)
	{
		//Clog->log("[ERR] Send command <%s> fail! Code:[%s]\n", command, e.what());
		return false;
	}
	return true;
}

int DaHengCamera::stop()
{
	if (!stopGrab())
		return false;

	if (bOpenFlag) {
		try
		{
			m_objDevicePtr->Close();
		}
		catch (CGalaxyException& e)
		{
			LoggerSave(log_name, "[ERR]Stop camera fail, error code =  " + QString(e.what()));
			return false;
		}
		catch (std::exception& e)
		{
			LoggerSave(log_name, "[ERR]Stop camera fail , error code =  " + QString(e.what()));
			return false;
		}
	}

	return true;
}

int DaHengCamera::stopGrab()
{
	if (bGrabFlag)
	{
		try
		{
			m_objFeatureControlPtr->GetCommandFeature("AcquisitionStop")->Execute();
			m_objStreamPtr->StopGrab();
			m_objStreamPtr->Close();
			bGrabFlag = false;
		}
		catch (CGalaxyException& e)
		{
			LoggerSave(log_name, "[ERR]stop grab failed, error code =  " + QString(e.what()));
			return false;
		}
		catch (std::exception& e)
		{
			LoggerSave(log_name, "[ERR]stop grab failed error info = " + QString(e.what()));
			return false;
		}
	}

	return true;
}

int DaHengCamera::getFrame(cv::Mat& mat)
{
	if (!bOpenFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not open!");
		return false;
	}

	if (!bGrabFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not grabbing");
		return false;
	}

	unsigned char* pBuffer = NULL;

	try {
		CImageDataPointer objImageDataPtr;
		objImageDataPtr = m_objStreamPtr->GetImage(GET_FRAME_TIMEOUT);

		LoggerSave(log_name, "[INF] get image from stream!\n");
		if (objImageDataPtr->GetStatus() == GX_FRAME_STATUS_SUCCESS) {
			//采图成功而且是完整帧，可以进行图像处理...
			LoggerSave(log_name, "[INF] get image success, then transfer!\n");
			GX_VALID_BIT_LIST emValidBits = GetBestValudBit(objImageDataPtr->GetPixelFormat());

			int g_nPayloadSize = objImageDataPtr->GetPayloadSize();

			if (bColorCameraFlag)
			{
				pBuffer = (BYTE*)objImageDataPtr->ConvertToRGB24(emValidBits, GX_RAW2RGB_NEIGHBOUR, false);

				LoggerSave(log_name, "[INF] set image to cvmat, m_nPayLoadSize = "+QString::number(g_nPayloadSize));

				mat = cv::Mat(objImageDataPtr->GetHeight(), objImageDataPtr->GetWidth(), CV_8UC3);
				memcpy(mat.data, pBuffer, g_nPayloadSize * 3);
				//cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
			}
			else
			{
				if (__IsPixelFormat8(objImageDataPtr->GetPixelFormat()))
				{
					pBuffer = (BYTE*)objImageDataPtr->GetBuffer();
				}
				else
				{
					pBuffer = (BYTE*)objImageDataPtr->ConvertToRaw8(emValidBits);
				}

				mat = cv::Mat(objImageDataPtr->GetHeight(), objImageDataPtr->GetWidth(), CV_8UC1);
				memcpy(mat.data, pBuffer, g_nPayloadSize);

				/*
				// 黑白相机需要翻转数据后显示
				#pragma omp parallel for
				for (int i = 0; i < PICTURE_HEIGHT; i++)
				{
					memcpy(data.data + i * PICTURE_WIDTH, pBuffer + (PICTURE_HEIGHT - i - 1) * PICTURE_WIDTH, (size_t)PICTURE_WIDTH);
				}
				*/
			}
		}
		else {
			LoggerSave(log_name, "[ERR] get no image!");
			return false;
		}

	}
	catch (CGalaxyException& e)
	{
		//Clog->log("[ERR]capture image failed, error code = %s\n", e.what());
		return false;
	}
	catch (std::exception& e)
	{
		//Clog->log("[ERR]capture image failed error info = %s\n", e.what());
		return false;
	}

	return true;
}

int DaHengCamera::setCamParam(const char* name, const char* value, const char* type)
{
	if (!bOpenFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not open!");
		return false;
	}

	int ret;

	std::string s_name, s_value, s_type;
	bool bIsImplemented, bIsWritable;

	m_objFeatureControlPtr = m_objDevicePtr->GetRemoteFeatureControl();

	s_name = name;
	s_value = value;
	s_type = type;

	bIsImplemented = m_objFeatureControlPtr->IsImplemented(s_name.c_str());

	if (bIsImplemented)
	{
		bIsWritable = m_objFeatureControlPtr->IsWritable(s_name.c_str());

		if (bIsWritable)
		{
			try {
				if (0 == s_type.compare("integer"))
				{
					int data = atoi(s_value.c_str());
					CIntFeaturePointer objIntPtr = m_objFeatureControlPtr->GetIntFeature(s_name.c_str());
					objIntPtr->SetValue(data);
					ret = true;
				}
				else if (0 == s_type.compare("float") || 0 == s_type.compare("double"))
				{
					float data = atof(s_value.c_str());
					/*CFloatFeaturePointer objFloatPtr = m_objFeatureControlPtr->GetFloatFeature(s_name.c_str());
					objFloatPtr->SetValue(data);*/
					m_objFeatureControlPtr->GetFloatFeature(s_name.c_str())->SetValue(data);
					ret = true;
				}
				else if (0 == s_type.compare("bool"))
				{
					int data = atoi(s_value.c_str());
					CBoolFeaturePointer objBoolPtr = m_objFeatureControlPtr->GetBoolFeature(s_name.c_str());
					objBoolPtr->SetValue(data);
					ret = true;
				}
				else if (0 == s_type.compare("enum"))
				{
					const char* data = s_value.c_str();
					CEnumFeaturePointer objEnumPtr = m_objFeatureControlPtr->GetEnumFeature(s_name.c_str());
					objEnumPtr->SetValue(data);
					ret = true;
				}
				else if (0 == s_type.compare("string"))
				{
					const char* data = s_value.c_str();
					CStringFeaturePointer objStringPtr = m_objFeatureControlPtr->GetStringFeature(s_name.c_str());
					objStringPtr->SetValue(data);
					ret = true;
				}
				else
				{
					//Clog->log("[ERR] Param name<%s> with type <%s> is not support\n", name, type);
					ret = false;
				}
			}
			catch (CGalaxyException& e)
			{
				//Clog->log("[ERR] Param name<%s> write failed, error code = %d\n", name, e.what());
				ret = false;
			}
			catch (std::exception& e)
			{
				//Clog->log("[ERR] Param name<%s> write failed, error code = %d\n", name, e.what());
				ret = false;
			}
		}
		else
		{
			LoggerSave(log_name, "[ERR] Param name "+QString(name));
			ret = false;
		}
	}
	else
	{
		LoggerSave(log_name, QString(name));
		ret = false;
	}

	return ret;
}

int DaHengCamera::isOffline()
{
	//readOffline();
	return bOfflineFlag;
}

int DaHengCamera::readOffline()
{
	if (!bOpenFlag)
	{
		LoggerSave(log_name, "[ERR] Camera is not open!");
		return false;
	}

	try
	{
		double d = m_objFeatureControlPtr->GetFloatFeature("ExposureTime")->GetValue();
		bOfflineFlag = false;
	}
	catch (CGalaxyException& e)
	{
		bOfflineFlag = true;
	}
	catch (std::exception& e)
	{
		bOfflineFlag = true;
	}

	return true;
}

void DaHengCamera::setCallBackOffline()
{
	bOfflineFlag = true;
}

GX_VALID_BIT_LIST DaHengCamera::GetBestValudBit(GX_PIXEL_FORMAT_ENTRY emPixelFormatEntry)
{
	GX_VALID_BIT_LIST emValidBits = GX_BIT_0_7;
	switch (emPixelFormatEntry)
	{
	case GX_PIXEL_FORMAT_MONO8:
	case GX_PIXEL_FORMAT_BAYER_GR8:
	case GX_PIXEL_FORMAT_BAYER_RG8:
	case GX_PIXEL_FORMAT_BAYER_GB8:
	case GX_PIXEL_FORMAT_BAYER_BG8:
	{
		emValidBits = GX_BIT_0_7;
		break;
	}
	case GX_PIXEL_FORMAT_MONO10:
	case GX_PIXEL_FORMAT_BAYER_GR10:
	case GX_PIXEL_FORMAT_BAYER_RG10:
	case GX_PIXEL_FORMAT_BAYER_GB10:
	case GX_PIXEL_FORMAT_BAYER_BG10:
	{
		emValidBits = GX_BIT_2_9;
		break;
	}
	case GX_PIXEL_FORMAT_MONO12:
	case GX_PIXEL_FORMAT_BAYER_GR12:
	case GX_PIXEL_FORMAT_BAYER_RG12:
	case GX_PIXEL_FORMAT_BAYER_GB12:
	case GX_PIXEL_FORMAT_BAYER_BG12:
	{
		emValidBits = GX_BIT_4_11;
		break;
	}
	case GX_PIXEL_FORMAT_MONO14:
	{
		//暂时没有这样的数据格式待升级
		break;
	}
	case GX_PIXEL_FORMAT_MONO16:
	case GX_PIXEL_FORMAT_BAYER_GR16:
	case GX_PIXEL_FORMAT_BAYER_RG16:
	case GX_PIXEL_FORMAT_BAYER_GB16:
	case GX_PIXEL_FORMAT_BAYER_BG16:
	{
		//暂时没有这样的数据格式待升级
		break;
	}
	default:
		break;
	}
	return emValidBits;
}

bool DaHengCamera::__IsPixelFormat8(GX_PIXEL_FORMAT_ENTRY emPixelFormatEntry)
{
	bool bIsPixelFormat8 = false;
	const unsigned  PIXEL_FORMATE_BIT = 0x00FF0000;  ///<用于与当前的数据格式进行与运算得到当前的数据位数
	unsigned uiPixelFormatEntry = (unsigned)emPixelFormatEntry;
	if ((uiPixelFormatEntry & PIXEL_FORMATE_BIT) == GX_PIXEL_8BIT)
	{
		bIsPixelFormat8 = true;
	}
	return bIsPixelFormat8;
}

CSampleDeviceOfflineEventHandler::CSampleDeviceOfflineEventHandler()
{
	;
}


CSampleDeviceOfflineEventHandler::~CSampleDeviceOfflineEventHandler()
{
	;
}

void CSampleDeviceOfflineEventHandler::DoOnDeviceOfflineEvent(void* pUserParam)
{
	DaHengCamera* pCamera = (DaHengCamera*)pUserParam;

	std::cout << " 掉线!" << std::endl;

	if (pCamera != NULL)
	{
		LoggerSave("Camera.log", "[INF] On Device Offline Event");
		pCamera->setCallBackOffline();
	}
}
