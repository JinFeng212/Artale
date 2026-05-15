#pragma once
#include <windows.h>
#define MAX_EMULATER_NAME			64

enum Emulater_Type
{
	e_Emulater_Momo,
	e_Emulater_Nox,
	e_Emulater_Num
};
enum E_Device_Status
{
	e_device,
	e_offline,
	e_disconnect,
	e_other,
};
struct _stDeviceInfo
{
	int nNo;
	char	szDeviceName[MAX_EMULATER_NAME];
	DWORD	dwPort;
	DWORD	dwStatus;
};

#pragma pack(push, 1)
struct _stRawHeader
{
	int nWidth;
	int nHeight;
	DWORD dwFlag;
	BOOL IsInvalid()
	{
		if (!nHeight || !nWidth) return TRUE;
		return FALSE;
	}
};
#pragma pack(pop) 
class CEmulater
{
public:
	CEmulater(WCHAR* wszAdbPath, WCHAR* wszAdbName, WCHAR* wszShareFolder);
	~CEmulater();

	BOOL	Connect(DWORD dwPort);

	BOOL	CapturePNG(DWORD dwPort, WCHAR* wszOut);
	BOOL	CaptureRawData(DWORD dwPort, WCHAR* wszOut);
	BOOL	CaptureRawData(DWORD dwPort);
	WCHAR* GetSharedFolderInEmulater(DWORD dwPort);

	_stRawHeader GetScreenSize(DWORD dwPort);
	DWORD	GetPixelColor(DWORD dwPort, int x, int y, BOOL bNoCapture = FALSE);
	BYTE*	GetScreenLine(DWORD dwPort, int y);

	BOOL	CheckAppRunning(DWORD dwPort, WCHAR* wszApp);
	BOOL	CheckAppService(DWORD dwPort, WCHAR* wszApp, WCHAR* wszService, BOOL bIgnoreADB = FALSE);
	BOOL	RunCommand(DWORD dwPort, WCHAR* wszCommand);
	BOOL	RunApp(DWORD dwPort, WCHAR* wszActivity);
	BOOL	KillApp(DWORD dwPort, WCHAR* wszPackage);
	BOOL	InputTouch(DWORD dwPort, int x, int y, int nLongTime = 0);
	BOOL	InputTouch2(DWORD dwPort, int x, int y);
	BOOL	CloseAdvertiseNotice(DWORD dwPort, BOOL bFirst, int nCount, int nGameNo);
	BOOL	GetScreenResolution(DWORD dwPort, POINT& ptScreen);
	void	TranslatePostion(DWORD dwPort, int &x, int &y);
	BOOL	IsSSRVpnInstalled(int dwPort);
	BOOL	IsExistFileInEmulater(int dwPort, WCHAR* wszEmulPath, WCHAR* wszName);
private:
	void Init();

	WCHAR	m_wszAdbPath[MAX_PATH];
	WCHAR	m_wszAdbName[MAX_PATH];
	WCHAR	m_wszShareFolder[MAX_PATH];

};