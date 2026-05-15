#pragma once
#include "MClientSocket.h"
#include <Pdh.h>


class CManagerRequest
{
public:
	CManagerRequest();
	~CManagerRequest();

public:
	BOOL Start(CWnd* pParent, CString sIpAddress, int nPort);
	BOOL Stop();
	BOOL IsValid();
	BOOL SendInfoData(EmulInfo* aryEmul, int nCount);

private:
	BOOL Init();
	void Destroy();
	BOOL GetComputerInfo(TCHAR* szComName, TCHAR* szCpuName, double& cpuUsage, __int64& memoryUsage, __int64& memoryTotal, int& gpuUsage, int& gpuMemoryUsage, int& gpuMemoryTotal);
	void GetGpuName();

private:
	CMClientSocket*	m_pClientSocket;
	PDH_HQUERY m_hQuery;
	PDH_HCOUNTER m_hCounter;
	TCHAR	m_szGpuName[GD_LONG_STR_LEN];
};

