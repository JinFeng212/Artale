#include "stdafx.h"
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <iterator>
#include <io.h>
#include "Emulater.h"
#include "../AutoUI/AutoUI.h"
#include "../AutoUI/AutoUIDlg.h"
#include "../common/BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CEmulater::CEmulater(WCHAR* wszAdbPath, WCHAR* wszAdbName, WCHAR* wszShareFolder)
{
	Init();
	if (wszAdbPath) wcscpy(m_wszAdbPath, wszAdbPath);
	if (wszAdbName) wcscpy(m_wszAdbName, wszAdbName);
	if (wszShareFolder) wcscpy(m_wszShareFolder, wszShareFolder);
}

CEmulater::~CEmulater()
{

}

BOOL CEmulater::Connect(DWORD dwPort)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s connect %s%d",
		m_wszAdbName,
		wszDeviceName,
		dwPort);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);
	return TRUE;
}

WCHAR* CEmulater::GetSharedFolderInEmulater(DWORD dwPort)
{
	if (dwPort > 62001) return L"/mnt/shared/Other/lord";// Nox:62001
	else if (dwPort >= 7555) return L"/mnt/shared/MuMu shared folder/lord";	//MuMu:7555
	return L"/mnt/shared/Misc/";//MoMo:5557
}

BOOL CEmulater::CapturePNG(DWORD dwPort, WCHAR* wszOut)
{
	WCHAR wszCmd[MAX_PATH];
	memset(wszCmd, 0, sizeof(wszCmd));

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	WCHAR* wszShareEmulater = GetSharedFolderInEmulater(dwPort);
	wsprintf(wszCmd, L"/c %s -s %s%d shell screencap -p %s/%d.png", m_wszAdbName, wszDeviceName, dwPort, wszShareEmulater, dwPort);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	WCHAR wszPath[MAX_PATH];
	memset(wszPath, 0, sizeof(wszPath));
	wsprintf(wszPath, L"%s/tmp.png", m_wszShareFolder);
	CopyFile(wszPath, wszOut, FALSE);
	return TRUE;
}

BOOL CEmulater::CaptureRawData(DWORD dwPort)
{
	WCHAR wszCmd[MAX_PATH];
	memset(wszCmd, 0, sizeof(wszCmd));

	CString strDeviceName = GetCorrectDeviceName(dwPort);
	WCHAR* wszShareEmulater = GetSharedFolderInEmulater(dwPort);

	wsprintf(wszCmd, L"/c %s -s %s%d shell screencap %s%d.bin", m_wszAdbName, strDeviceName.GetBuffer(), dwPort, wszShareEmulater, dwPort);
	ShellExecute(NULL, L"open", L"cmd.exe", wszCmd, m_wszAdbPath, SW_HIDE);

	/*SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);*/
	return TRUE;
}

BOOL CEmulater::CaptureRawData(DWORD dwPort, WCHAR* wszOut)
{
	if (!CaptureRawData(dwPort)) return FALSE;

	WCHAR wszPath[MAX_PATH];
	memset(wszPath, 0, sizeof(wszPath));
	wsprintf(wszPath, L"%s\\%d.bin", m_wszShareFolder, dwPort);
	CopyFile(wszPath, wszOut, FALSE);
	return TRUE;
}

DWORD CEmulater::GetPixelColor(DWORD dwPort, int x, int y, BOOL bNoCapture/*=FALSE*/)
{
	if (bNoCapture == FALSE)
	{
		if (!CaptureRawData(dwPort)) return 0;
	}

	DWORD dwRet = 0;

	WCHAR wszPath[MAX_PATH];
	memset(wszPath, 0, sizeof(wszPath));
	wsprintf(wszPath, L"%s\\%d.bin", m_wszShareFolder, dwPort);

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszPath, L"rb");
	if (pFile)
	{
		_stRawHeader stHeader;
		memset(&stHeader, 0, sizeof(stHeader));
		int nRead = fread(&stHeader, 1, sizeof(stHeader), pFile);
		if (nRead < sizeof(stHeader)
			|| x >= stHeader.nWidth
			|| y >= stHeader.nHeight) goto L_Exit;
		int nPos = 4 * stHeader.nWidth * y + x * 4 + sizeof(stHeader);
		fseek(pFile, nPos, SEEK_SET);
		fread(&dwRet, 1, sizeof(DWORD), pFile);
	}
	L_Exit:
	if (pFile) fclose(pFile);
	return dwRet;
}

_stRawHeader CEmulater::GetScreenSize(DWORD dwPort)
{
	_stRawHeader stHeader;
	memset(&stHeader, 0, sizeof(stHeader));

	if (!CaptureRawData(dwPort)) return stHeader;

	WCHAR wszPath[MAX_PATH];
	memset(wszPath, 0, sizeof(wszPath));
	wsprintf(wszPath, L"%s\\%d.bin", m_wszShareFolder, dwPort);

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszPath, L"rb");
	if (pFile)
	{		
		int nRead = fread(&stHeader, 1, sizeof(stHeader), pFile);
		if (nRead < sizeof(stHeader))
		{
			memset(&stHeader, 0, sizeof(stHeader));
		}
	}
	if (pFile) fclose(pFile);
	return stHeader;
}

BYTE* CEmulater::GetScreenLine(DWORD dwPort, int y)
{
	if (!CaptureRawData(dwPort)) return 0;

	BYTE* pRet = NULL;

	WCHAR wszPath[MAX_PATH];
	memset(wszPath, 0, sizeof(wszPath));
	wsprintf(wszPath, L"%s/%d.bin", m_wszShareFolder, dwPort);

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszPath, L"rb");
	if (pFile)
	{
		_stRawHeader stHeader;
		memset(&stHeader, 0, sizeof(stHeader));
		int nRead = fread(&stHeader, 1, sizeof(stHeader), pFile);
		if (nRead < sizeof(stHeader)
			|| y >= stHeader.nHeight) goto L_Exit;
		int nPos = 4 * stHeader.nWidth * y + sizeof(stHeader);
		pRet = new BYTE[stHeader.nWidth * 4];
		fseek(pFile, nPos, SEEK_SET);
		fread(pRet, 1, stHeader.nWidth * 4, pFile);
	}
L_Exit:
	if (pFile) fclose(pFile);
	return pRet;
}

std::string execute(std::string cmd, std::string prefix)
{
	std::string file_name = prefix + "result.txt";
	std::system((cmd + " > " + file_name).c_str()); // redirect output to file

													// open file for input, return string containing characters in the file
	std::ifstream file(file_name);
	return{ std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
}


BOOL CEmulater::CheckAppRunning(DWORD dwPort, WCHAR* wszApp)
{
	//"adb shell ps | grep app_name | awk '{print $9}'"

	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	char file_name[MAX_PATH]; memset(file_name, 0, sizeof(file_name));
	sprintf(file_name, "%S\\%d_res.txt", m_wszAdbPath, dwPort);

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d shell \"ps | grep %s | awk '{print $9}'\" > \"%S\"", 
		m_wszAdbName, 
		wszDeviceName, 
		dwPort, 
		wszApp,
		file_name);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	
	std::ifstream file(file_name);
	std::string str_result = { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };

	char szApp[MAX_PATH]; memset(szApp, 0, sizeof(szApp));
	sprintf(szApp, "%S\r\n", wszApp);
	int n = str_result.find(szApp);
	return n != std::string::npos;
}

BOOL CEmulater::CheckAppService(DWORD dwPort, WCHAR* wszApp, WCHAR* wszService, BOOL bIgnoreADB/*=FALSE*/)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
#if 0
	wsprintf(wszCmd, L"/c %s -s %s%d shell \"ps | grep %s | awk '{print $9}'\" > \"%S\"",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		wszApp,
		file_name);

	char file_name[MAX_PATH]; memset(file_name, 0, sizeof(file_name));
	sprintf(file_name, "%S\\%d_res.txt", m_wszAdbPath, dwPort);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	std::ifstream file(file_name);
	std::string str_result = { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
	file.close();

	if (_access(file_name, 0) == 0)
		DeleteFileA(file_name);
	else
	{
		if (bIgnoreADB == TRUE)
			return TRUE;
	}
#else
	wsprintf(wszCmd, L"%s -s %s%d shell \"ps | grep %s | awk '{print $9}'\"",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		wszApp);
	CString strResult = GetAdbPipeResult(m_wszAdbPath, wszCmd);
	return strResult.Find(wszService) > -1;
#endif
}

BOOL CEmulater::RunCommand(DWORD dwPort, WCHAR* wszCommand)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	if (dwPort)
	{
		WCHAR* wszDeviceName = L"127.0.0.1:";
		if (dwPort < 62001 && dwPort % 2 == 0)
			wszDeviceName = L"emulator-";
		wsprintf(wszCmd, L"/c %s -s %s%d shell %s",
			m_wszAdbName,
			wszDeviceName,
			dwPort,
			wszCommand);
	}
	else
	{
		wsprintf(wszCmd, L"/c %s %s",
			m_wszAdbName,
			wszCommand);
	}

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);
	return TRUE;
}

BOOL CEmulater::RunApp(DWORD dwPort, WCHAR* wszActivity)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d shell am start -n %s",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		wszActivity);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);
	return TRUE;
}

BOOL CEmulater::KillApp(DWORD dwPort, WCHAR* wszPackage)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d shell pm clear %s",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		wszPackage);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);
	return TRUE;
}

BOOL CEmulater::InputTouch(DWORD dwPort, int x, int y, int nLongTime/*=0*/)
{
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	CString strDeviceName = GetCorrectDeviceName(dwPort);
	/*if (nLongTime > 0)
	{
		wsprintf(wszCmd, L"/c %s -s %s%d shell input swipe %d %d %d %d %d",
			m_wszAdbName,
			strDeviceName.GetBuffer(),
			dwPort,
			x - 20, y, x + 20, y, nLongTime);
	}
	else*/
	{
		wsprintf(wszCmd, L"/c %s -s %s%d shell input tap %d %d",
			m_wszAdbName,
			strDeviceName.GetBuffer(),
			dwPort,
			x, y);
	}

	ShellExecute(NULL, L"open", L"cmd.exe", wszCmd, m_wszAdbPath, SW_HIDE);
	/*SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);*/
	return TRUE;
}

BOOL CEmulater::InputTouch2(DWORD dwPort, int x, int y)
{
	POINT ptScreen;
	GetScreenResolution(dwPort, ptScreen);

	return InputTouch(dwPort, x, y);
}

BOOL CEmulater::CloseAdvertiseNotice(DWORD dwPort, BOOL bFirst, int nCount, int nGameNo)
{
/*
#if 0
	POINT ptScreen;
	GetScreenResolution(dwPort, ptScreen);
	int nAdvSizeY = 906 * ptScreen.y / 1000;
	int nAdvSizeX = nAdvSizeY * 1402 / 908;
	int nPosX = nAdvSizeX + (ptScreen.x - nAdvSizeX) / 2 - (54 * nAdvSizeX) / 1400;
	int nPosY = 47 * ptScreen.y / 1000 + (51 * nAdvSizeY) / 908;

	return InputTouch(dwPort, nPosX, nPosY);
#else
	POINT ptScreen;
	GetScreenResolution(dwPort, ptScreen);
	float fXClickPos = 0.0;
	float fYClickPos = 0.0;
	if (bFirst)
	{
		float fWidth = ptScreen.x;
		float fHeight = ptScreen.y;
		float fPopupWidth = fWidth * (0.78);
		float fPopupHeight = fPopupWidth * 0.65;
		float fXPos = fWidth * (0.89 - 0.028);
		float fYPos = (fHeight - fPopupHeight) / 2 + fHeight * 0.046;
		if (nCount != 0)
		{
			fXClickPos = fXPos + (rand() % 10 - 5);
			fYClickPos = fYPos + (rand() % 10 - 5);
		}
	}
	else
	{
		float fWidth = ptScreen.x;
		float fHeight = ptScreen.y;
		float fPopupWidth = fWidth * (0.78);
		float fPopupHeight = fPopupWidth * 0.65;
		float fXPos = fWidth * (0.11 + 0.046);
		float fYPos = fPopupHeight + (fHeight - fPopupHeight) / 2 - fHeight * 0.0417;
		if (nCount != 0)
		{
			fXClickPos = fXPos + (rand() % 10 - 5);
			fYClickPos = fYPos + (rand() % 10 - 5);
		}
	}

	return InputTouch(dwPort, (int)fXClickPos, (int)fYClickPos);
#endif*/
	POINT ptScreen;
	ptScreen.x = 0;
	ptScreen.y = 0;
	GetScreenResolution(dwPort, ptScreen);
	DWORD dwColor = GetPixelColor(dwPort, ptScreen.x / 2, ptScreen.y - 10);
	//theMainDlg->AddUILog(nGameNo, _T("谷歌檢查(%d)(%X)"), ptScreen.x, dwColor);
	if (ptScreen.x > 0 && dwColor == 0xFFFFFF)
	{
		theMainDlg->AddUILog(nGameNo, _T("關閉谷歌窗口(%d)"), dwPort);
		return RunCommand(dwPort, L"input keyevent 4");
	}
	
	return FALSE;
}

#define SCREEN_DEFAULT_WIDTH		(800.f)
#define SCREEN_DEFAULT_HEIGHT		(600.f)

BOOL CEmulater::GetScreenResolution(DWORD dwPort, POINT &ptScreen)
{
	BOOL bRet = FALSE;
	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	char file_name[MAX_PATH]; memset(file_name, 0, sizeof(file_name));
	sprintf(file_name, "%S\\%d_sc.txt", m_wszAdbPath, dwPort);

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d shell wm size > %S",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		file_name);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	char szScreenInfo[MAX_PATH] = { 0, };
	if (_access(file_name, 0) == 0)
	{
		FILE* pFile = NULL;
		fopen_s(&pFile, file_name, "r");
		if (pFile)
		{
			int nRead = fread(szScreenInfo, 1, MAX_PATH, pFile);
			if (nRead > 0)
			{
				char* szPos = strstr(szScreenInfo, ": ");
				if (szPos != NULL)
				{
					szPos += 2;
					ptScreen.x = strtoul(szPos, NULL, 10);
					szPos = strstr(szPos, "x");
					if (szPos)
					{
						szPos++;
						ptScreen.y = strtoul(szPos, NULL, 10);
						bRet = TRUE;
					}
				}
			}
		}
		if (pFile)
		{
			fclose(pFile);
			DeleteFileA(file_name);
		}
	}

	return bRet;
}

void CEmulater::TranslatePostion(DWORD dwPort, int &x, int &y)
{
	//_stRawHeader stHeader = GetScreenSize(dwPort);
	POINT ptScreen;
	if (GetScreenResolution(dwPort, ptScreen))
	{
		x = ptScreen.x / SCREEN_DEFAULT_WIDTH * x;
		y = ptScreen.y / SCREEN_DEFAULT_HEIGHT * y;
	}
	return;
}

void CEmulater::Init()
{
	memset(m_wszAdbPath, 0, sizeof(m_wszAdbPath));
	memset(m_wszAdbName, 0, sizeof(m_wszAdbName));
	memset(m_wszShareFolder, 0, sizeof(m_wszShareFolder));
}

BOOL CEmulater::IsSSRVpnInstalled(int dwPort)
{
	BOOL bInstalled = FALSE;

	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	char file_name[MAX_PATH]; memset(file_name, 0, sizeof(file_name));
	sprintf(file_name, "%S\\%d_sslocal", m_wszAdbPath, dwPort);
	if (_access(file_name, 0) == 0)
		DeleteFileA(file_name);

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d pull data/data/%s/ss-local %S",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		GD_STR_SSR_PACKAGE_NAME,
		file_name);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	if (_access(file_name, 0) == 0)
	{
		bInstalled = TRUE;
		DeleteFileA(file_name);
	}
	return bInstalled;
}

BOOL CEmulater::IsExistFileInEmulater(int dwPort, WCHAR* wszEmulPath, WCHAR* wszName)
{
	BOOL bFileExist = FALSE;

	WCHAR wszCmd[512];
	memset(wszCmd, 0, sizeof(wszCmd));

	TCHAR wszLocalPath[MAX_PATH]; memset(wszLocalPath, 0, sizeof(wszLocalPath));
	wsprintf(wszLocalPath, L"%s\\%s_%d", m_wszAdbPath, wszName, dwPort);
	if (_taccess(wszLocalPath, 0) == 0)
		DeleteFile(wszLocalPath);

	WCHAR* wszDeviceName = L"127.0.0.1:";
	if (dwPort < 62001 && dwPort % 2 == 0)
		wszDeviceName = L"emulator-";
	wsprintf(wszCmd, L"/c %s -s %s%d pull %s%s %s",
		m_wszAdbName,
		wszDeviceName,
		dwPort,
		wszEmulPath,
		wszName,
		wszLocalPath);

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = L"open";
	execinfo.lpFile = L"cmd.exe";
	execinfo.lpParameters = wszCmd;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = m_wszAdbPath;

	int r = (int)ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);

	if (_taccess(wszLocalPath, 0) == 0)
	{
		bFileExist = TRUE;
		DeleteFile(wszLocalPath);
	}
	return bFileExist;
}