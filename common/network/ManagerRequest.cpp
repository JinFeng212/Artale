#include "stdafx.h"
#include "ManagerRequest.h" 
#include <DXGI.h>  
#include <vector>  
#include "../struct.h"

#pragma comment(lib, "pdh.lib")
#pragma comment( lib, "DXGI.lib" )

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// magic numbers, do not change them
#define NVAPI_MAX_PHYSICAL_GPUS			64
#define NVAPI_MAX_USAGES_PER_GPU		34
#define NVAPI_MAX_MEMORY_VALUES_PER_GPU	6

// function pointer types
typedef int *(*NvAPI_QueryInterface_t)(unsigned int offset);
typedef int(*NvAPI_Initialize_t)();
typedef int(*NvAPI_EnumPhysicalGPUs_t)(int **handles, int *count);
typedef int(*NvAPI_GPU_GetUsages_t)(int *handle, unsigned int *usages);
typedef int(*NvAPI_EnumNvidiaDisplayHandle_t)(int thisEnum, int* pNvDispHandle);
typedef int(*NvAPI_GPU_GetMemoryInfo_t)(int* displayHandle, unsigned int* memoryInfo);

CManagerRequest::CManagerRequest()
{
	m_pClientSocket = NULL;
	m_hQuery = NULL;
	m_hCounter = NULL;

	memset(m_szGpuName, 0, sizeof(m_szGpuName));

	Init();
}


CManagerRequest::~CManagerRequest()
{
	Stop();
	Destroy();
}

BOOL CManagerRequest::Start(CWnd* pParent, CString sIpAddress, int nPort)
{
	Stop();

	m_pClientSocket = new CMClientSocket(pParent);
	m_pClientSocket->Create();
	m_pClientSocket->Connect(sIpAddress, nPort);

	return TRUE;
}

BOOL CManagerRequest::Stop()
{
	if (m_pClientSocket != NULL)
	{
		delete m_pClientSocket;
		m_pClientSocket = NULL;
	}

	return TRUE;
}

BOOL CManagerRequest::IsValid()
{
	BOOL bValid = FALSE;
	
	if (m_pClientSocket != NULL && m_pClientSocket->IsConnected() == TRUE)
		bValid = TRUE;

	return bValid;
}

BOOL CManagerRequest::SendInfoData(EmulInfo* aryEmul, int nCount)
{
	BOOL bSend = FALSE;

	if (nCount == 0)
		bSend = TRUE;
	else
	{
		if (nCount <= MAX_DEVICE_NO && IsValid() == TRUE)
		{
			MInfoPacket stGameInfoPacket;
			memset(&stGameInfoPacket, 0, sizeof(stGameInfoPacket));
			stGameInfoPacket.nOpcode = e_MPacketOpcode_Info;
			stGameInfoPacket.dwLen = sizeof(stGameInfoPacket);
			stGameInfoPacket.nCount = nCount;
			memcpy(stGameInfoPacket.aryEmulInfo, aryEmul, sizeof(EmulInfo) * nCount);

			GetComputerInfo(
				stGameInfoPacket.szComName,
				stGameInfoPacket.szCpuName,
				stGameInfoPacket.cpuUsage,
				stGameInfoPacket.memoryFree,
				stGameInfoPacket.memoryTotal,
				stGameInfoPacket.gpuUsage,
				stGameInfoPacket.gpuMemoryUsage,
				stGameInfoPacket.gpuMemoryTotal
			);

			_tcscpy(stGameInfoPacket.szGpuName, m_szGpuName);

			bSend = m_pClientSocket->Write(&stGameInfoPacket, sizeof(stGameInfoPacket));
		}
	}

	return bSend;
}

BOOL CManagerRequest::Init()
{
	BOOL bInit = FALSE;
	PDH_STATUS nStatus = PdhOpenQuery(0, 0, &m_hQuery);
	if (nStatus == ERROR_SUCCESS)
	{
		nStatus = PdhAddCounter(m_hQuery, _T("\\Processor(_TOTAL)\\% Processor Time"), 0, &m_hCounter);
		if (nStatus == ERROR_SUCCESS)
		{
			nStatus = PdhCollectQueryData(m_hQuery);
			if (nStatus == ERROR_SUCCESS)
				bInit = TRUE;
		}
	}

	GetGpuName();

	return bInit;
}

void CManagerRequest::Destroy()
{
	if (m_hQuery != NULL)
	{
		PdhCloseQuery(m_hQuery);
		m_hQuery = 0;
	}
}

BOOL CManagerRequest::GetComputerInfo(TCHAR* szComName, TCHAR* szCpuName, double& cpuUsage, __int64& memoryUsage, __int64& memoryTotal, int& gpuUsage, int& gpuMemoryUsage, int& gpuMemoryTotal)
{
	// Computer Name
	DWORD nSize = GD_SHORT_STR_LEN;
	::GetComputerName(szComName, &nSize);

	// CPU Name
	HKEY hKey;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		DWORD dwType = REG_SZ;
		DWORD dwBufferSize = GD_LONG_STR_LEN;
		RegQueryValueEx(hKey, _T("ProcessorNameString"), NULL, &dwType, (LPBYTE)szCpuName, &dwBufferSize);
	}

	// CPU Usage
	cpuUsage = 0.0;
	PDH_STATUS nStatus = PdhCollectQueryData(m_hQuery);
	if (nStatus == ERROR_SUCCESS)
	{
		ULONG nCounterType;
		PDH_FMT_COUNTERVALUE cpuUsageInfo;
		memset(&cpuUsageInfo, 0, sizeof(cpuUsageInfo));
		nStatus = PdhGetFormattedCounterValue(m_hCounter, PDH_FMT_DOUBLE, &nCounterType, &cpuUsageInfo);
		if (nStatus == ERROR_SUCCESS)
		{
			cpuUsage = cpuUsageInfo.doubleValue;
		}
	}

	// Memory Usage
	memoryUsage = 0;
	MEMORYSTATUSEX memoryInfo;
	memset(&memoryInfo, 0, sizeof(memoryInfo));
	memoryInfo.dwLength = sizeof(memoryInfo);
	if (GlobalMemoryStatusEx(&memoryInfo) == TRUE)
	{
		memoryUsage = memoryInfo.ullAvailPhys;
		memoryTotal = memoryInfo.ullTotalPhys;
	}
	
	// GPU Usage

	gpuUsage = 0;
	gpuMemoryUsage = 0;
	gpuMemoryTotal = 0;

	HMODULE hNVApi = NULL;
	hNVApi = LoadLibrary(_T("nvapi.dll"));

	if (hNVApi != NULL)
	{
		int nNvRet = 0;

		NvAPI_QueryInterface_t				NvAPI_QueryInterface = NULL;
		NvAPI_Initialize_t					NvAPI_Initialize = NULL;
		NvAPI_EnumPhysicalGPUs_t			NvAPI_EnumPhysicalGPUs = NULL;
		NvAPI_GPU_GetUsages_t				NvAPI_GPU_GetUsages = NULL;
		NvAPI_EnumNvidiaDisplayHandle_t		NvAPI_EnumNvidiaDisplayHandle = NULL;
		NvAPI_GPU_GetMemoryInfo_t			NvAPI_GPU_GetMemoryInfo = NULL;

		// nvapi_QueryInterface is a function used to retrieve other internal functions in nvapi.dll
		NvAPI_QueryInterface = (NvAPI_QueryInterface_t)GetProcAddress(hNVApi, "nvapi_QueryInterface");

		// some useful internal functions that aren't exported by nvapi.dll
		NvAPI_Initialize = (NvAPI_Initialize_t)(*NvAPI_QueryInterface)(0x0150E828);
		NvAPI_EnumPhysicalGPUs = (NvAPI_EnumPhysicalGPUs_t)(*NvAPI_QueryInterface)(0xE5AC921F);
		NvAPI_GPU_GetUsages = (NvAPI_GPU_GetUsages_t)(*NvAPI_QueryInterface)(0x189A1FDF);
		NvAPI_EnumNvidiaDisplayHandle = (NvAPI_EnumNvidiaDisplayHandle_t)(*NvAPI_QueryInterface)(0x9ABDD40D);
		NvAPI_GPU_GetMemoryInfo = (NvAPI_GPU_GetMemoryInfo_t)(*NvAPI_QueryInterface)(0x774AA982);

		if (NvAPI_Initialize != NULL &&
			NvAPI_EnumPhysicalGPUs != NULL &&
			NvAPI_EnumPhysicalGPUs != NULL &&
			NvAPI_GPU_GetUsages != NULL &&
			NvAPI_GPU_GetMemoryInfo != NULL)
		{
			// initialize NvAPI library, call it once before calling any other NvAPI functions
			nNvRet = (*NvAPI_Initialize)();

			int          gpuCount = 0;
			int         *gpuHandles[NVAPI_MAX_PHYSICAL_GPUS] = { NULL };
			unsigned int gpuUsages[NVAPI_MAX_USAGES_PER_GPU] = { 0 };
			unsigned int gpuMemoryInfo[NVAPI_MAX_MEMORY_VALUES_PER_GPU] = { 0 };

			nNvRet = (*NvAPI_EnumPhysicalGPUs)(gpuHandles, &gpuCount);
			
			for (int i = 0; i < gpuCount; i++)
			{
				// gpuUsages[0] must be this value, otherwise NvAPI_GPU_GetUsages won't work
				gpuUsages[0] = (NVAPI_MAX_USAGES_PER_GPU * 4) | 0x10000;
				nNvRet = (*NvAPI_GPU_GetUsages)(gpuHandles[i], gpuUsages);
				gpuUsage += gpuUsages[3];

				int enumNvDispHandle;
				nNvRet = (*NvAPI_EnumNvidiaDisplayHandle)(i, &enumNvDispHandle);

				gpuMemoryInfo[0] = (NVAPI_MAX_MEMORY_VALUES_PER_GPU * 4) | 0x20000;
				nNvRet = (*NvAPI_GPU_GetMemoryInfo)((int*)enumNvDispHandle, gpuMemoryInfo);
				gpuMemoryUsage += gpuMemoryInfo[5];
				gpuMemoryTotal += gpuMemoryInfo[1];
			}

			gpuMemoryUsage = gpuMemoryTotal - gpuMemoryUsage;
		}

		FreeLibrary(hNVApi);
	}

	return TRUE;
}

void CManagerRequest::GetGpuName()
{
	IDXGIFactory * pFactory;
	IDXGIAdapter * pAdapter;
	std::vector <IDXGIAdapter*> vAdapters;

	int nAdapterNum = 0;

	HRESULT hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)(&pFactory));

	if (SUCCEEDED(hr))
	{
		while (pFactory->EnumAdapters(nAdapterNum, &pAdapter) != DXGI_ERROR_NOT_FOUND)
		{
			vAdapters.push_back(pAdapter);
			++nAdapterNum;
		}

		for (size_t i = 0; i < vAdapters.size(); i++)
		{
			DXGI_ADAPTER_DESC adapterDesc;
			vAdapters[i]->GetDesc(&adapterDesc);
			if (_tcsstr(adapterDesc.Description, _T("NVIDIA")) != NULL)
				_tcscpy(m_szGpuName, adapterDesc.Description);
		}

		vAdapters.clear();
	}
}
