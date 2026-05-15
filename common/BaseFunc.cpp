#include "stdafx.h"
#include "BaseFunc.h"
#include <Wininet.h>
#include "CryString.h"
#include "StringDefine.h"
#include <Psapi.h>
#include "SF_StrConv.h"
#include "tinyxml2.h"
#include "NTProcessInfo.h"
#include <tlhelp32.h>
#include <strsafe.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include "../AutoUI/resource.h"

#pragma comment(lib, "Wininet.lib")
#pragma comment( lib, "psapi.lib" )


BOOL ReadRegistryKey(HKEY hRegKey, TCHAR* szPath, TCHAR* szKey, TCHAR* szValue, int nLen)
{
	BOOL bRet = FALSE;

	HKEY hKey = NULL;
	DWORD dwSize = nLen * sizeof(TCHAR);

	memset(szValue, 0, dwSize);

	// 레지스트리 키 열기
	HRESULT hResult = RegOpenKeyEx(hRegKey, szPath, 0, KEY_READ, &hKey);

	if (hResult == ERROR_SUCCESS)
	{
		DWORD	dwType = REG_SZ;

		hResult = RegQueryValueEx(hKey, szKey, NULL, &dwType, (LPBYTE)szValue, &dwSize);
		if (hResult == ERROR_SUCCESS)
		{
			RegCloseKey(hKey);
		}

		if (szValue[0])
		{
			//if (_taccess(szValue, 6) != -1)
				bRet = TRUE;
		}
	}

	return bRet;
}

CString GetNexonLauncherPath()
{
	CString strPath = _T("");
	BOOL bRet = FALSE;
	WCHAR wszPath[MAX_PATH];
	HKEY hKey = NULL;
	memset(wszPath, 0, sizeof(wszPath));
	BOOL bReadSuccess = FALSE;

	bReadSuccess = ReadRegistryKey(HKEY_CLASSES_ROOT,
		L"nxl\\shell\\open\\command",
		_T(""),
		wszPath,
		MAX_PATH);

	if (bReadSuccess == TRUE)
	{
		strPath = wszPath;
		int nEnd = strPath.Find(L"\"", 2);
		strPath = strPath.Mid(1, nEnd - 1);
	}

	return strPath;
}

CString GetEmulaterPath(E_EmulatorType nEmulatorType)
{
	CString strPath = _T("");
	TCHAR szPath[MAX_PATH] = { 0, };

	if (nEmulatorType == e_EmulatorType_Momo)
	{
		GetMomoInstalledPath(szPath, MAX_PATH);
	}
	else if (nEmulatorType == e_EmulatorType_Nox)
	{
		GetNoxInstalledPath(szPath, MAX_PATH);
	}
	strPath = szPath;
	
	return strPath;
}

BOOL GetMomoInstalledPath(TCHAR* szPath, int nLen)
{
	BOOL bRet = TRUE;
	HKEY hKey = NULL;
	
	memset(szPath, 0, nLen * sizeof(TCHAR));

	gCryString(GD_STR_MOMO_PATH_REGISTRY);
	gCryString(GD_STR_CHANGZHI_PATH);
	gCryString(GD_STR_CHANGZHI_PATH2);
	CString strMomoPath = g_strGD_STR_MOMO_PATH_REGISTRY;
	CString strChangzhiPath = g_strGD_STR_CHANGZHI_PATH;
	CString strChangzhiPath2 = g_strGD_STR_CHANGZHI_PATH2;
	if (ReadRegistryKey(HKEY_CURRENT_USER, strMomoPath.GetBuffer(), _T("InstallDir"), szPath, nLen) == FALSE)
	{
		memset(szPath, 0, nLen * sizeof(TCHAR));

		if (ReadRegistryKey(HKEY_CURRENT_USER, strChangzhiPath.GetBuffer(), _T("InstallDir"), szPath, nLen) == FALSE)
		{
			if (ReadRegistryKey(HKEY_CURRENT_USER, strChangzhiPath2.GetBuffer(), _T("InstallDir"), szPath, nLen) == FALSE)
			{
				bRet = FALSE;
			}
		}
	}

	return bRet;
}

BOOL GetNoxInstalledPath(TCHAR* szPath, int nLen)
{
	BOOL bRet = FALSE;

	memset(szPath, 0, nLen * 2);
	
	gCryString(GD_STR_NOX_INSTALLED_PATH);
	CString strNoxInstalledPath = g_strGD_STR_NOX_INSTALLED_PATH;
	if (ReadRegistryKey(HKEY_LOCAL_MACHINE, strNoxInstalledPath.GetBuffer(), NULL, szPath, nLen) == TRUE)
	{
		TCHAR* szTemp = _tcsrchr(szPath, '\\');
		if (szTemp != NULL)
		{
			*szTemp = 0;
		}
	}

	return bRet;
}

BOOL IsEqualModule(CString strModule1, CString strModule2)
{
	_VM_BEGIN_("IsEqualModule");

	TCHAR* strMName1 = _tcsrchr(strModule1.GetBuffer(), '\\');
	TCHAR strPath1[MAX_PATH] = { 0, };
	TCHAR* strMName2 = _tcsrchr(strModule2.GetBuffer(), '\\');
	TCHAR strPath2[MAX_PATH] = { 0, };

	if (strMName1 == NULL)
		strMName1 = strModule1.GetBuffer();
	else
	{
		_tcsncpy(strPath1, strModule1.GetBuffer(), (strMName1 - strModule1.GetBuffer()) / sizeof(TCHAR));
		strMName1++;
	}

	if (strMName2 == NULL)
	{
		strMName2 = strModule2.GetBuffer();
	}
	else
	{
		_tcsncpy(strPath2, strModule2.GetBuffer(), (strMName2 - strModule2.GetBuffer()) / sizeof(TCHAR));
		strMName2++;
	}

	if (_tcscmp(strMName1, strMName2) == 0 && _tcscmp(strPath1, strPath2) != 0)
		return TRUE;
	return FALSE;

	_VM_END_;
}

CString GetAppPath()
{
	TCHAR szPath[MAX_PATH];
	::GetModuleFileName(NULL, szPath, MAX_PATH);

	TCHAR* pTemp = _tcsrchr(szPath, '\\');
	if (pTemp != NULL)
		*pTemp = 0;

	CString strPath = szPath;

	return strPath;
}

CString GetAppFolderPath()
{
	CString strAppPath = GetAppPath();
	strAppPath.Append(_T("\\"));

	return strAppPath;
}

CString GetExeName()
{
	TCHAR tszPath[MAX_PATH] = { 0, };
	::GetModuleFileName(NULL, tszPath, MAX_PATH);

	TCHAR* pTemp = _tcsrchr(tszPath, '\\');
	CString strExeName;
	gCryString(GD_STR_EXE_EXTENSION);
	CString strExeExtension = g_strGD_STR_EXE_EXTENSION;

	if (pTemp != NULL)
	{
		pTemp++;
		TCHAR* pExe = _tcsstr(pTemp, strExeExtension);
		if (pExe)
			*pExe = '\0';
		strExeName = pTemp;
	}
	return strExeName;
}

unsigned char* GetBinDataFromRes(IN DWORD dwResID, IN LPCSTR lpcsResName, IN OUT int* pnBuffSize)
{
	HMODULE			hModule;
	HRSRC			hRsc;
	HGLOBAL			hResBinary = NULL;
	unsigned int	nSize;
	unsigned char*  pData;
	unsigned char*	pBinaryBuffer = NULL;

	hModule = GetModuleHandle(NULL);
	hRsc = FindResourceA(hModule, (char*)(DWORD_PTR)dwResID, lpcsResName);

	if (hRsc != NULL)
	{
		nSize = SizeofResource(hModule, hRsc);
		hResBinary = LoadResource(hModule, hRsc);
		pData = (unsigned char*)LockResource(hResBinary);

		*pnBuffSize = nSize;

		pBinaryBuffer = new unsigned char[nSize];
		memset(pBinaryBuffer, 0, nSize);
		memcpy(pBinaryBuffer, pData, nSize);

		FreeResource(hResBinary);
		hResBinary = NULL;
	}

	return pBinaryBuffer;
}

CString GetSecretDirectoryPath()
{
	_VM_BEGIN_("GetSecretDirectoryPath");

	TCHAR szDirPath[MAX_PATH] = { 0, };
	SHGetSpecialFolderPath(NULL, szDirPath, CSIDL_LOCAL_APPDATA, 0);
	gCryString(GD_STR_SLASH_TEMP);
	CString strSlashTemp = g_strGD_STR_SLASH_TEMP;
	_tcscat_s(szDirPath, MAX_PATH, strSlashTemp);
	if (_taccess(szDirPath, 6) == -1)
		::CreateDirectory(szDirPath, NULL);
	_tcscat_s(szDirPath, MAX_PATH, _T("\\"));
	return szDirPath;

	_VM_END_;
}

BOOL WriteToFile(IN LPCTSTR strFileName, IN unsigned char* pBuffer, IN int nBufferSize)
{
	_VM_BEGIN_("WriteToFile");

	BOOL	bRet = FALSE;
	DWORD dwByteWrite = 0;
	HANDLE hFile = INVALID_HANDLE_VALUE;

	hFile = CreateFile(strFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFile != INVALID_HANDLE_VALUE)
	{
		WriteFile(hFile, (LPBYTE)pBuffer, nBufferSize, &dwByteWrite, NULL);
		CloseHandle(hFile);

		bRet = TRUE;
	}

	return bRet;

	_VM_END_;
}

CString GetCorrectDeviceName(int nPortNo)
{
	gCryString(GD_STR_LOCAL_IP_ADDR);
	gCryString(GD_STR_EMULATOR_MINUS);
	CString strDeviceName = g_strGD_STR_LOCAL_IP_ADDR;

	if (nPortNo < 62001 && nPortNo % 2 == 0)
	{
		CString strDevicesName2 = g_strGD_STR_EMULATOR_MINUS;
		strDeviceName = strDevicesName2;
	}

	return strDeviceName;
}

BOOL SaveDataToFile(LPCTSTR lpDirName, LPCTSTR lpFileName, void* pBuffer, UINT nSize, int nEmulNo)
{
	TCHAR szFilePath[MAX_PATH] = { 0, };
	TCHAR szAppPath[MAX_PATH] = { 0, };

	GetModuleFileName(NULL, szAppPath, MAX_PATH);

	TCHAR* tszTmp = _tcsrchr(szAppPath, '\\');
	if (tszTmp != NULL)
		tszTmp[0] = 0;

	_stprintf_s(szFilePath, MAX_PATH, _T("%s\\%s"), szAppPath, lpDirName);

	if (_taccess(szFilePath, 6) == -1)
		::CreateDirectory(szFilePath, NULL);

	if (nEmulNo != -1)
	{
		_stprintf_s(szFilePath, MAX_PATH, _T("%s\\%s\\%d"), szAppPath, lpDirName, nEmulNo);

		if (_taccess(szFilePath, 6) == -1)
			::CreateDirectory(szFilePath, NULL);
	}

	_tcscat_s(szFilePath, MAX_PATH, _T("\\"));
	_tcscat_s(szFilePath, MAX_PATH, lpFileName);

	CFile file;
	if (file.Open(szFilePath, CFile::modeWrite | CFile::modeCreate) == FALSE)
		return FALSE;

	file.Write(pBuffer, nSize);
	file.Close();

	return TRUE;
}

BOOL LoadDataFromFile(LPCTSTR lpDirName, LPCTSTR lpFileName, void* pBuffer, UINT nSize, int nEmulNo)
{
	TCHAR szAppPath[MAX_PATH] = { 0, };
	TCHAR szFilePath[MAX_PATH] = { 0, };

	GetModuleFileName(NULL, szAppPath, MAX_PATH);

	TCHAR* tszTmp = _tcsrchr(szAppPath, '\\');
	if (tszTmp != NULL)
		tszTmp[0] = 0;

	if (nEmulNo != -1)
	{
		_stprintf_s(szFilePath, MAX_PATH, _T("%s\\%s\\%d\\%s"), szAppPath, lpDirName, nEmulNo, lpFileName);
	}
	else
	{
		_stprintf_s(szFilePath, MAX_PATH, _T("%s\\%s\\%s"), szAppPath, lpDirName, lpFileName);
	}

	CFile file;
	if (file.Open(szFilePath, CFile::modeRead) == FALSE)
		return FALSE;

	file.Read(pBuffer, nSize);
	file.Close();

	return TRUE;
}

CString GetEmulSharedFolder(E_EmulatorType nEmulType, BOOL bOnlyMisc/*=FALSE*/)
{
	TCHAR szRootPath[MAX_PATH] = { 0, };
	TCHAR szSharedPath[MAX_PATH] = { 0, };
	CString strSharedPath = _T("");
	BOOL bFound = FALSE;

	if (nEmulType == e_EmulatorType_Momo)
	{
		memset(szRootPath, 0, sizeof(szRootPath));

		if (GetMyDocumentPath(szRootPath))
		{
			wsprintf(szSharedPath, _T("%s\\MOMO PLAYER\\Misc"), szRootPath);
			if (_taccess(szSharedPath, 6) != -1)
			{
				_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
				_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
				if (_taccess(szSharedPath, 6) == -1)
					::CreateDirectory(szSharedPath, NULL);
				bFound = TRUE;
			}

			if (!bFound)
			{
				memset(szSharedPath, 0, sizeof(szSharedPath));
				wsprintf(szSharedPath, _T("%s\\LDPlayer\\Misc"), szRootPath);
				if (_taccess(szSharedPath, 6) != -1)
				{
					_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
					_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
					if (_taccess(szSharedPath, 6) == -1)
						::CreateDirectory(szSharedPath, NULL);
					bFound = TRUE;
				}
			}

			if (!bFound)
			{
				memset(szSharedPath, 0, sizeof(szSharedPath));
				wsprintf(szSharedPath, _T("%s\\雷電模擬器\\Misc"), szRootPath);
				if (_taccess(szSharedPath, 6) != -1)
				{
					_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
					_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
					if (_taccess(szSharedPath, 6) == -1)
						::CreateDirectory(szSharedPath, NULL);
					bFound = TRUE;
				}
			}

			if (!bFound)
			{
				memset(szSharedPath, 0, sizeof(szSharedPath));
				wsprintf(szSharedPath, _T("%s\\雷电模拟器\\Misc"), szRootPath);
				if (_taccess(szSharedPath, 6) != -1)
				{
					_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
					_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
					if (_taccess(szSharedPath, 6) == -1)
						::CreateDirectory(szSharedPath, NULL);
					bFound = TRUE;
				}
			}
		}

		memset(szRootPath, 0, sizeof(szRootPath));

		if (!bFound && GetAppDataPath(szRootPath))
		{
			memset(szSharedPath, 0, sizeof(szSharedPath));
			wsprintf(szSharedPath, _T("%s\\ChangZhi2\\MOMO PLAYER\\Misc"), szRootPath);
			if (_taccess(szSharedPath, 6) != -1)
			{
				_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
				_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
				if (_taccess(szSharedPath, 6) == -1)
					::CreateDirectory(szSharedPath, NULL);
				bFound = TRUE;
			}
		}
	}

	if (nEmulType == e_EmulatorType_Nox)
	{
		memset(szRootPath, 0, sizeof(szRootPath));
		if (GetMyUserPath(szRootPath))
		{
			memset(szSharedPath, 0, sizeof(szSharedPath));
			wsprintf(szSharedPath, _T("%s\\Nox_share\\OtherShare"), szRootPath);
			if (_taccess(szSharedPath, 6) != -1)
			{
				_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
				_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
				if (_taccess(szSharedPath, 6) == -1)
					::CreateDirectory(szSharedPath, NULL);
				bFound = TRUE;
			}
		}

		memset(szRootPath, 0, sizeof(szRootPath));
		if (!bFound && GetMyUserPath(szRootPath))
		{
			memset(szSharedPath, 0, sizeof(szSharedPath));
			wsprintf(szSharedPath, _T("%s\\Nox_share\\Other"), szRootPath);
			if (_taccess(szSharedPath, 6) != -1)
			{
				_tcscat_s(szSharedPath, MAX_PATH, _T("\\"));
				_tcscat_s(szSharedPath, MAX_PATH, GD_STR_EMUL_SHARED_FOLDER);
				if (_taccess(szSharedPath, 6) == -1)
					::CreateDirectory(szSharedPath, NULL);
				bFound = TRUE;
			}
		}
	}

	if (bFound == TRUE)
	{
		if (bOnlyMisc)
		{
			TCHAR* tszBackslash = _tcsrchr(szSharedPath, '\\');
			if (tszBackslash)
				*tszBackslash = '\0';
		}
		strSharedPath = szSharedPath;
	}

	return strSharedPath;
}

BOOL GetMyDocumentPath(TCHAR* szDocPath)
{
	HRESULT result = SHGetFolderPath(NULL, CSIDL_PERSONAL, NULL, SHGFP_TYPE_CURRENT, szDocPath);

	if (result == S_OK)
		return TRUE;
	return FALSE;
}

BOOL GetAppDataPath(TCHAR* szAppDataPath)
{
	HRESULT result = SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_CURRENT, szAppDataPath);

	if (result == S_OK)
		return TRUE;
	return FALSE;
}

BOOL GetMyUserPath(TCHAR* szUserPath)
{
	HRESULT result = SHGetFolderPath(NULL, CSIDL_PERSONAL, NULL, SHGFP_TYPE_CURRENT, szUserPath);

	if (result == S_OK)
	{
		for (int i = wcslen(szUserPath) - 1; i > 0; i--)
		{
			if (szUserPath[i] == '\\')
			{
				szUserPath[i] = '\0';
				break;
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL DeleteDirectoryFile(LPCTSTR szRootDir)
{
	BOOL bRet = FALSE;
	if (szRootDir != NULL)
	{
		CString strWildcard = _T("");
		CFileFind finder;

		strWildcard.Format(_T("%s\\*.*"), szRootDir);

		BOOL bWork = finder.FindFile(strWildcard);

		while (bWork)
		{
			bWork = finder.FindNextFile();

			if (finder.IsDots() == FALSE)
			{
				if (finder.IsDirectory())
				{
					DeleteDirectoryFile(finder.GetFilePath());
				}
				else
				{
					DeleteFile(finder.GetFilePath());
				}
			}
		}
		finder.Close();
		
		bRet = RemoveDirectory(szRootDir);
	}
	return bRet;
}

/*
void DeleteSharedPath()
{
	TCHAR szRootPath[MAX_PATH] = { 0, };
	TCHAR szSharedPath[MAX_PATH] = { 0, };

	memset(szRootPath, 0, sizeof(szRootPath));
	if (GetMyDocumentPath(szRootPath))
	{
		_stprintf(szSharedPath, _T("%s\\LDPlayer"), szRootPath);
		DeleteDirectoryFile(szSharedPath);
		_stprintf(szSharedPath, _T("%s\\MOMO PLAYER"), szRootPath);
		DeleteDirectoryFile(szSharedPath);
		_stprintf(szSharedPath, _T("%s\\雷電模擬器"), szRootPath);
		DeleteDirectoryFile(szSharedPath);
		_stprintf(szSharedPath, _T("%s\\雷电模拟器"), szRootPath);
		DeleteDirectoryFile(szSharedPath);
	}

	memset(szRootPath, 0, sizeof(szRootPath));
	if (GetAppDataPath(szRootPath))
	{
		_stprintf(szSharedPath, _T("%s\\ChangZhi2\\MOMO PLAYER"), szRootPath);
		DeleteDirectoryFile(szSharedPath);
	}
}
*/

BOOL GetExternalIpAddress(char* szIpAddress)
{
	BOOL bRet = FALSE;
	HINTERNET hInternet, hFile;
	DWORD rSize;
	char buffer[MAX_PATH] = { 0 };
	hInternet = InternetOpen(NULL, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);

	if (NULL != hInternet)
	{
		gCryString(GD_STR_CHECK_IP_URL);
		hFile = InternetOpenUrlA(hInternet, g_strGD_STR_CHECK_IP_URL, NULL, 0, INTERNET_FLAG_RELOAD, 0);

		if (hFile != NULL)
		{
			InternetReadFile(hFile, &buffer, sizeof(buffer), &rSize);
			buffer[rSize] = '\0';

			gCryString(GD_EXTERNAL_IP_TITLE_PARSER);
			int nShift = strlen(g_strGD_EXTERNAL_IP_TITLE_PARSER);
			std::string strHTML = buffer;
			std::string::size_type nIdx = strHTML.find(g_strGD_EXTERNAL_IP_TITLE_PARSER);
			strHTML.erase(strHTML.begin(), strHTML.begin() + nIdx + nShift);
			nIdx = strHTML.find("</body>");
			strHTML.erase(strHTML.begin() + nIdx, strHTML.end());

			strcpy_s(szIpAddress, SHORT_STRING_LEN, strHTML.c_str());
			InternetCloseHandle(hFile);
			InternetCloseHandle(hInternet);
			
			bRet = TRUE;
		}
	}

	return bRet;
}

BOOL IsFileExist(TCHAR* tszFilePath)
{
	return _taccess(tszFilePath, 0) == 0;
}

void AdbShellExecute(int nEmulatorType, int nPortNo, TCHAR* tszCommand, TCHAR* tszEmulatorPath)
{
	CString strCmd;
	CString strDeviceName = GetCorrectDeviceName(nPortNo);
	
	CString strOpen = _T("open");
	CString strCmdExe = _T("cmd.exe");
	gCryString(GD_STR_SHELL_EXECUTE_FORMAT);
	CString strExecuteFormat = g_strGD_STR_SHELL_EXECUTE_FORMAT;
	strCmd.Format(strExecuteFormat.GetBuffer(),
		g_aryAdbPrefix[nEmulatorType], strDeviceName, nPortNo, tszCommand);
	ShellExecute(NULL, strOpen.GetBuffer(), strCmdExe.GetBuffer(), strCmd.GetBuffer(), tszEmulatorPath, SW_HIDE);
}

CString GetSettingPath(int nEmulNo, TCHAR* szFileName)
{
	CString sSettingPath = _T("");
	CString sAppPath = GetAppPath();
	CFileStatus rStatus;

	gCryString(GD_STR_DEFAULT_SETTING_NAME);
	gCryString(GD_STR_SETTING_DIRECTORY_NAME);
	CString strSettingName = g_strGD_STR_SETTING_DIRECTORY_NAME;
	CString strDefaultSettingName = g_strGD_STR_DEFAULT_SETTING_NAME;
	sSettingPath.Format(_T("%s\\%s\\%d\\%s"), sAppPath, strSettingName.GetBuffer(), nEmulNo, szFileName);
	if (CFile::GetStatus(sSettingPath, rStatus) == FALSE)
	{
		sSettingPath.Format(_T("%s\\%s\\%s"), sAppPath, strSettingName.GetBuffer(), strDefaultSettingName);
	}

	return sSettingPath;
}

int  CalcHashCode(char* szText) {
	int hash = 0, strLength = strlen(szText);
	if (strlen == 0)
		return hash;
	for (int i = 0; i < strLength; i++) {
		hash = (31 * hash) + szText[i];
	}
	return hash;
}

void WriteAdbConnectState(CString strEmulatorPath)
{
	CString strAppPath = _T(""), strCmd = _T("");
	strAppPath = GetSecretDirectoryPath();

	gCryString(GD_STR_ADB_DEVICES);
	CString strAdbDevices = g_strGD_STR_ADB_DEVICES;
	strCmd.Format(strAdbDevices.GetBuffer(), L"", _T("C://3253.txt"));

	SHELLEXECUTEINFO execinfo;
	ZeroMemory(&execinfo, sizeof(execinfo));
	execinfo.cbSize = sizeof(execinfo);

	CString strOpen = _T("open");
	CString strCmdExe = _T("cmd.exe");

	execinfo.lpVerb = strOpen.GetBuffer();
	execinfo.lpFile = strCmdExe.GetBuffer();
	execinfo.lpParameters = strCmd.GetBuffer(0);
	execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_HIDE;
	execinfo.lpDirectory = strEmulatorPath.GetBuffer();

	ShellExecuteEx(&execinfo);
	WaitForSingleObject(execinfo.hProcess, INFINITE);
}
#if 0
BOOL GetAdbConnecteState(int nGameNo, int &nEmulPortNo, CString strEmulatorPath, E_EmulatorType nEmulatorType/*=e_EmulatorType_Momo*/)
{
	BOOL bConnected = FALSE;
	int nDevPortNo1 = 0, nDevPortNo2 = 0;

	if (nEmulatorType == e_EmulatorType_Momo)
	{
		nDevPortNo1 = 5557 + nGameNo * 2;
		nDevPortNo2 = 5556 + nGameNo * 2;
	}
	else if (nEmulatorType == e_EmulatorType_Nox)
	{
		// Nox Customization
		/*if (nGameNo == 0)
			nDevPortNo1 = 62001;
		else
			nDevPortNo1 = 62025 + nGameNo - 1;*/
		nDevPortNo1 = 62025 + nGameNo;
	}

	CStdioFile stdFile;
	CString strAppPath = _T(""), strTextPath = _T(""), strCmd = _T("");
	gCryString(GD_STR_LOCAL_IP_ADDR);
	gCryString(GD_STR_EMULATOR_MINUS);
	CString strPrefix1 = g_strGD_STR_LOCAL_IP_ADDR, strPrefix2 = g_strGD_STR_EMULATOR_MINUS;
	static int nTextFileNo = 0;

	gCryString(GD_STR_CHAR_INT_FORMAT);
	CString strFormat = g_strGD_STR_CHAR_INT_FORMAT;
	if (strEmulatorPath.IsEmpty() == FALSE)
	{
		strAppPath = GetSecretDirectoryPath();
		strTextPath.Format(strFormat.GetBuffer(), strAppPath, nTextFileNo);

		gCryString(GD_STR_ADB_DEVICES);
		CString strAdbDevices = g_strGD_STR_ADB_DEVICES;
		strCmd.Format(strAdbDevices.GetBuffer(), g_aryAdbPrefix[nEmulatorType], strTextPath);

		SHELLEXECUTEINFO execinfo;
		ZeroMemory(&execinfo, sizeof(execinfo));
		execinfo.cbSize = sizeof(execinfo);

		CString strOpen = _T("open");
		CString strCmdExe = _T("cmd.exe");

		execinfo.lpVerb = strOpen.GetBuffer();
		execinfo.lpFile = strCmdExe.GetBuffer();
		execinfo.lpParameters = strCmd.GetBuffer(0);
		execinfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
		execinfo.nShow = SW_HIDE;
		execinfo.lpDirectory = strEmulatorPath.GetBuffer();

		ShellExecuteEx(&execinfo);
		WaitForSingleObject(execinfo.hProcess, INFINITE);

		if (stdFile.Open(strTextPath, CFile::modeRead | CFile::typeText) == TRUE)
		{
			CString strTemp;

			while (stdFile.ReadString(strTemp))
			{
				int nPosFrom = strTemp.Find(strPrefix1);
				if (nPosFrom > -1)
				{
					nPosFrom += strPrefix1.GetLength();
					int nPosTo = strTemp.Find(_T("device"), nPosFrom);
					CString strLocalPort = strTemp.Mid(nPosFrom, nPosTo - nPosFrom);
					strLocalPort.Remove(' ');
					int nPortNo = wcstoul(strLocalPort, NULL, 10);
					if (nDevPortNo1 > 0 && nDevPortNo1 == nPortNo)
					{
						nEmulPortNo = nDevPortNo1;
						bConnected = TRUE;
						break;
					}
				}
				else
				{
					nPosFrom = strTemp.Find(strPrefix2);
					if (nPosFrom > -1)
					{
						nPosFrom += strPrefix2.GetLength();
						int nPosTo = strTemp.Find(_T("device"), nPosFrom);
						CString strLocalPort = strTemp.Mid(nPosFrom, nPosTo - nPosFrom);
						strLocalPort.Remove(' ');
						int nPortNo = wcstoul(strLocalPort, NULL, 10);
						if (nDevPortNo2 > 0 && nDevPortNo2 == nPortNo)
						{
							nEmulPortNo = nPortNo;
							bConnected = TRUE;
							break;
						}
					}
				}
			}
			stdFile.Close();

			DeleteFile(strTextPath);
		}
		else
		{
			nTextFileNo++;
		}
	}

	for (int i = 0; i < nTextFileNo; i++)
	{
		strTextPath.Format(strFormat.GetBuffer(), strAppPath, i);
		DeleteFile(strTextPath);
	}

	return bConnected;
}
#else

LPWSTR CHARtoWCHAR(LPSTR str, UINT codePage) {
	size_t len = strlen(str) + 1;
	int size_needed = MultiByteToWideChar(codePage, 0, str, len, NULL, 0);
	LPWSTR wstr = (LPWSTR)LocalAlloc(LPTR, sizeof(WCHAR) * size_needed);
	MultiByteToWideChar(codePage, 0, str, len, wstr, size_needed);
	return wstr;
}

LPSTR UNICODEtoANSI(CString strData)
{
	LPWSTR  lpData = strData.GetBuffer(0);
	LPSTR  lpRtt = new char[(wcslen(lpData) + 1) * 2];

	WideCharToMultiByte(CP_ACP, 0, lpData, -1, lpRtt, (wcslen(lpData) + 1) * 2,

		NULL, NULL);

	return lpRtt;
}

LPWSTR OEMtoUNICODE(LPSTR lpStr)
{
	int len = (strlen(lpStr) + 1) * 2;
	LPWSTR lpwRtt = new TCHAR[len];
	memset(lpwRtt, 0x00, strlen(lpStr) / 2 + 1);

	MultiByteToWideChar(CP_ACP, 0, lpStr, -1, lpwRtt, (strlen(lpStr) + 1) * 2);

	return lpwRtt;
}

BOOL GetAdbConnectStateEx(int nGameNo, int& nEmulPortNo, CString strEmulPath)
{
	return FALSE;
}

CString GetAdbPipeResult(CString strEmulPath, CString strCmd) 
{
	HANDLE hReadPipe, hWritePipe;
	SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };

	CString result;
	// Create the pipe
	if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
		return _T("");
	}

	// Don't allow child processes to inherit the read handle
	SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);

	// Prepare the full command line, in this case "adb.exe command"
	CString fullCommand = strEmulPath + L"\\ld.exe " + strCmd;

	// Setup for the process
	PROCESS_INFORMATION pi;
	STARTUPINFO si = { sizeof(STARTUPINFO) };
	si.dwFlags = STARTF_USESTDHANDLES;
	si.hStdOutput = hWritePipe;
	si.hStdError = hWritePipe;
	si.hStdInput = NULL;

	// Create the process
	BOOL success = CreateProcess(
		NULL,
		fullCommand.GetBuffer(), // command to run
		NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi
	);

	if (!success) {
		CloseHandle(hWritePipe);
		CloseHandle(hReadPipe);
		return _T("");
	}

	// Close the write handle in the parent process
	CloseHandle(hWritePipe);

	// Read the output from the pipe
	char buffer[4096];
	DWORD bytesRead;

	while (ReadFile(hReadPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL)) {
		if (bytesRead == 0) break;
		buffer[bytesRead] = '\0';
		LPWSTR resultstr = OEMtoUNICODE(buffer);

		result.Append(resultstr);
		delete[] resultstr;
	}

	// Clean up handles
	CloseHandle(hReadPipe);

	// Wait for the process to finish
	WaitForSingleObject(pi.hProcess, INFINITE);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	return result;
}
/*
CString GetAdbPipeResult(CString strExeName, CString strCmd, CString strEmulPath)
{
	CString strAdbResult;

	CString strAdbPath = strEmulPath;

	char szCmd[MAX_PATH] = { 0, };
	SF_WCharToMultiByte(szCmd, strCmd.GetBuffer());

	const SIZE_T RESULT_SIZE = sizeof(char) * 1024 * 1024;
	char* output = (char*)LocalAlloc(LPTR, RESULT_SIZE);
	memset(output, 0, RESULT_SIZE);

	HANDLE readPipe, writePipe;
	SECURITY_ATTRIBUTES security;
	STARTUPINFOA start;
	PROCESS_INFORMATION processInfo;

	security.nLength = sizeof(SECURITY_ATTRIBUTES);
	security.bInheritHandle = true;
	security.lpSecurityDescriptor = NULL;

	if (CreatePipe(
		&readPipe, // address of variable for read handle
		&writePipe, // address of variable for write handle
		&security, // pointer to security attributes
		0 // number of bytes reserved for pipe
	)) {

		GetStartupInfoA(&start);
		start.hStdOutput = writePipe;
		start.hStdError = writePipe;
		start.hStdInput = readPipe;
		start.dwFlags = STARTF_USESTDHANDLES + STARTF_USESHOWWINDOW;
		start.wShowWindow = SW_HIDE;

		//strAdbPath.Append(_T("\\adb.exe"));
		strAdbPath.Append(_T("\\"));
		strAdbPath.Append(strExeName);
		char* szCurDir = UNICODEtoANSI(strAdbPath);
		if (CreateProcessA(szCurDir, // pointer to name of executable module
			szCmd, // pointer to command line string
			&security, // pointer to process security attributes
			&security, // pointer to thread security attributes
			TRUE, // handle inheritance flag
			NORMAL_PRIORITY_CLASS | CREATE_NO_WINDOW, // creation flags
			NULL, // pointer to new environment block
			NULL, // pointer to current directory name
			&start, // pointer to STARTUPINFO
			&processInfo // pointer to PROCESS_INFORMATION
		)) {
			for (UINT state = WAIT_TIMEOUT; state == WAIT_TIMEOUT; state = WaitForSingleObject(processInfo.hProcess, 100));

			DWORD bytesRead = 0, count = 0;
			const int BUFF_SIZE = 1024;
			char* buffer = (char*)malloc(sizeof(char) * BUFF_SIZE + 1);
			//strncpy(output, "", 1);
			StringCbCopyA(output, 1, "");
			do {
				DWORD dwAvail = 0;
				if (!PeekNamedPipe(readPipe, NULL, 0, NULL, &dwAvail, NULL)) {
					// error, the child process might have ended
					break;
				}
				if (!dwAvail) {
					// no data available in the pipe
					break;
				}
				ReadFile(readPipe, buffer, BUFF_SIZE, &bytesRead, NULL);
				buffer[bytesRead] = '\0';
				if ((count + bytesRead) > RESULT_SIZE) break;
				//strncat(output, buffer, bytesRead);
				OutputDebugStringA(buffer);
				StringCbCatA(output, bytesRead, buffer);
				count += bytesRead;
			} while (bytesRead >= BUFF_SIZE);
			free(buffer);
		}
	}

	CloseHandle(processInfo.hThread);
	CloseHandle(processInfo.hProcess);
	CloseHandle(writePipe);
	CloseHandle(readPipe);

	// convert result buffer to a wide-character string
	LPWSTR result = OEMtoUNICODE(output);
	strAdbResult = result;

	LocalFree(output);
	return strAdbResult;
}*/

BOOL GetAdbConnecteState(int nGameNo, int& nEmulPortNo, CString strEmulatorPath, E_EmulatorType nEmulatorType/*=e_EmulatorType_Momo*/)
{
	BOOL bConnected = FALSE;
	/*int nDevPortNo1 = 0, nDevPortNo2 = 0;

	if (nEmulatorType == e_EmulatorType_Momo)
	{
		nDevPortNo1 = 5557 + nGameNo * 2;
		nDevPortNo2 = 5556 + nGameNo * 2;
	}
	else if (nEmulatorType == e_EmulatorType_Nox)
	{
		// Nox Customization
		/ *if (nGameNo == 0)
			nDevPortNo1 = 62001;
		else
			nDevPortNo1 = 62025 + nGameNo - 1;* /
		nDevPortNo1 = 62025 + nGameNo;
	}

	SECURITY_ATTRIBUTES saAttr = { sizeof(SECURITY_ATTRIBUTES) };
	saAttr.bInheritHandle = TRUE; // Set the bInheritHandle flag so pipe handles are inherited by child process. Required.
	saAttr.lpSecurityDescriptor = NULL;

	// Create a pipe to get results from child's stdout.
	// I'll create only 1 because I don't need to pipe to the child's stdin.
	if (!CreatePipe(&hChildStdoutRd, &hChildStdoutWr, &saAttr, 0))
	{
		return strResult;
	}

	STARTUPINFO si = { sizeof(STARTUPINFO) }; // specifies startup parameters for child process.

	si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES; // STARTF_USESTDHANDLES is Required.
	si.hStdOutput = hChildStdoutWr; // Requires STARTF_USESTDHANDLES in dwFlags.
	si.hStdError = hChildStdoutWr; // Requires STARTF_USESTDHANDLES in dwFlags.
	// si.hStdInput remains null.
	si.wShowWindow = SW_HIDE; // Prevents cmd window from flashing. Requires STARTF_USESHOWWINDOW in dwFlags.

	PROCESS_INFORMATION pi = { 0 };

	// Create the child process.
	fSuccess = CreateProcess(
		NULL,
		(LPSTR)pCmdArg,     // command line
		NULL,               // process security attributes
		NULL,               // primary thread security attributes
		TRUE,               // TRUE=handles are inherited. Required.
		CREATE_NEW_CONSOLE, // creation flags
		NULL,               // use parent's environment
		NULL,               // use parent's current directory
		&si,                // __in, STARTUPINFO pointer
		&pi);               // __out, receives PROCESS_INFORMATION*/

	return bConnected;
}
#endif


DWORD GetMemoryUsage(int nEmulNo, CString strEmulPath, E_EmulatorType eEmulatorType)
{
	DWORD dwMemoryUsage = 0;
	int nPortNo = 0;

	do
	{
		if (!GetAdbConnectStateEx(nEmulNo, nPortNo, strEmulPath))
			break;

		FILE* pFile = NULL;
		gCryString(GD_STR_VM_LOG_PATH_FORMAT);
		CString strLogPath;
		CString strLogPathFormat = g_strGD_STR_VM_LOG_PATH_FORMAT;
		strLogPath.Format(strLogPathFormat, strEmulPath.GetBuffer(), nEmulNo);

		pFile = _tfopen(strLogPath, _T("r"));
		char szTemp[MEDIUM_STRING_LEN] = { 0, };
		char *pStr;
		DWORD dwProcessID = 0;
		if (!pFile)
			break;

		while (!feof(pFile))
		{
			pStr = fgets(szTemp, sizeof(szTemp), pFile);
			gCryString(GD_STR_PROCESS_ID);
			if (pStr == NULL)
				break;
			char* szBegin = strstr(pStr, g_strGD_STR_PROCESS_ID);
			if (szBegin != NULL)
			{
				szBegin += strlen(g_strGD_STR_PROCESS_ID);
				dwProcessID = strtoul(szBegin, NULL, 10);
				break;
			}
		}
		fclose(pFile);
		if (dwProcessID == 0)
			break;
		PROCESS_MEMORY_COUNTERS pmc;
		HANDLE hProcess;
		hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, dwProcessID);
		if (NULL == hProcess)
			break;
		if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
		{
			dwMemoryUsage = pmc.WorkingSetSize;
		}
		CloseHandle(hProcess);
	} while (false);
	return dwMemoryUsage;
}

BOOL ChangeXmlNation(CString strXmlPath, E_ContinentType nContinentType)
{
	BOOL bChanged = FALSE;
	int nChanged = 0;
	char szXmlPath[MAX_PATH] = { 0, };
	SF_UnicodeToUtf8(szXmlPath, strXmlPath.GetBuffer());
	tinyxml2::XMLDocument m_xmlDocument;
	tinyxml2::XMLElement *m_pNode;

	tinyxml2::XMLError m_error = m_xmlDocument.LoadFile(szXmlPath);
	if (tinyxml2::XML_SUCCESS == m_error)
	{
		m_pNode = m_xmlDocument.FirstChildElement("map");
		if (m_pNode)
		{
			for (tinyxml2::XMLElement* child = m_pNode->FirstChildElement(); child != NULL; child = child->NextSiblingElement())
			{
				char* szText = (char*)child->Attribute("name");
				if (strcmp(szText, "Nation") == 0)
				{
					char* szNation = (char*)child->GetText();
					if (szNation == NULL)
						break;
					if (strcmp(szNation, g_aryContinentPattern[nContinentType]) != 0)
					{
						child->SetText(g_aryContinentPattern[nContinentType]);
						nChanged++;
						if (nChanged == 2)
							break;
					}
				}

				if (strcmp(szText, "Language") == 0)
				{
					char* szNation = (char*)child->GetText();
					if (strcmp(szNation, GD_STR_LANGUAGE_TAIWAN) != 0)
					{
						child->SetText(GD_STR_LANGUAGE_TAIWAN);
						nChanged++;
						if (nChanged == 2)
							break;
					}
				}
			}
		}
	}
	if (nChanged > 0)
		bChanged = m_xmlDocument.SaveFile(szXmlPath) == tinyxml2::XML_SUCCESS;

	return bChanged;
}

BOOL IsEmulatorPathValid(E_EmulatorType nEmulatorType, CString strEmulPath)
{
	BOOL bValid = FALSE;
	if (nEmulatorType == e_EmulatorType_Momo)
	{
		CString strConsolePath = strEmulPath;
		strConsolePath.Append(_T("\\dnconsole.exe"));
		bValid = IsFileExist(strConsolePath.GetBuffer());
	}
	else
		bValid = TRUE;
	return bValid;
}

BOOL IsFrameNormal(CString strEmulPath, int nNormalFPS)
{
	BOOL bNormal = FALSE;
	CString strConfigPath = strEmulPath;
	strConfigPath.Append(_T("\\vms\\config\\leidians.config"));

	CString strName = _T("\"framesPerSecond\": ");
	CStdioFile pConfigFile;
	if (pConfigFile.Open(strConfigPath, CFile::modeRead | CFile::typeText) == TRUE)
	{
		CString strLine;
		while (pConfigFile.ReadString(strLine))
		{
			int nBeginPos = strLine.Find(strName);
			if (nBeginPos > -1)
			{
				CString strFPS = strLine.Mid(nBeginPos + strName.GetLength());
				int nFPS = _tcstoul(strFPS.GetBuffer(), NULL, 10);
				bNormal = nNormalFPS == nFPS;
			}
		}
		pConfigFile.Close();
	}
	return bNormal;
}

BOOL ModifyFrameValue(CString strEmulPath, int nNormalFPS)
{
	BOOL bChanged = FALSE;
	CString strConfigPath = strEmulPath;
	CString strNewPath = strEmulPath;
	strConfigPath.Append(_T("\\vms\\config\\leidians.config"));
	strNewPath.Append(_T("\\vms\\config\\leidians_.config"));

	CString strName = _T("\"framesPerSecond\": ");
	CStdioFile pConfigFile;
	CStdioFile pNewFile;
	if (pConfigFile.Open(strConfigPath, CFile::modeRead | CFile::typeText) == TRUE && pNewFile.Open(strNewPath, CFile::modeCreate | CFile::modeWrite) == TRUE)
	{
		CString strLine;
		while (pConfigFile.ReadString(strLine))
		{
			int nBeginPos = strLine.Find(strName);
			if (nBeginPos > -1)
			{
				CString strFPS = strLine.Mid(nBeginPos + strName.GetLength());
				CString strFrame;
				strFrame.Format(_T("%d"), nNormalFPS);
				strLine.Replace(strFPS, strFrame);
				bChanged = TRUE;
			}
			if (strLine.Find(_T("}")) > -1 && bChanged == FALSE)
			{
				char szComma[] = ", \r\n";
				pNewFile.Write((void*)szComma, strlen(szComma));
				pNewFile.WriteString(_T("\"framesPerSecond\": 40"));
			}
			char szReturn[] = "\r\n";
			pNewFile.Write((void*)szReturn, 2);
			pNewFile.WriteString(strLine);
		}
		pConfigFile.Close();
		pNewFile.Close();
		DeleteFile(strConfigPath);
		CFile::Rename(strNewPath, strConfigPath);
	}
	return bChanged;
}

void ChangeFPSSetting(E_EmulatorType nEmulatorType, CString strEmulPath)
{
	if (IsEmulatorPathValid(nEmulatorType, strEmulPath))
	{
		gCryString(GD_STR_CHANGE_FPS_CMD);
		CString strCmd = g_strGD_STR_CHANGE_FPS_CMD;

		CString strOpen = _T("open");
		CString strCmdExe = _T("cmd.exe");
		ShellExecute(NULL, strOpen.GetBuffer(), strCmdExe.GetBuffer(), strCmd, strEmulPath, SW_HIDE);
	}
}

BOOL ReadEmulAutoSetting(int nEmulIdx, TCHAR* tszSettingName, PAutoSetting pAutoSetting)
{
	BOOL bRead = FALSE;
	gCryString(GD_STR_SETTING_DIRECTORY_NAME);
	CString strSettingDirName = g_strGD_STR_SETTING_DIRECTORY_NAME;
	bRead = LoadDataFromFile(strSettingDirName.GetBuffer(), tszSettingName, pAutoSetting, sizeof(AutoSetting), nEmulIdx);
	if (bRead == FALSE)
	{
		gCryString(GD_STR_DEFAULT_SETTING_NAME);
		CString strDefaultSettingName = g_strGD_STR_DEFAULT_SETTING_NAME;
		bRead = LoadDataFromFile(strSettingDirName.GetBuffer(), strDefaultSettingName.GetBuffer(), pAutoSetting, sizeof(AutoSetting), -1);
		if(bRead == FALSE)
			bRead = LoadDataFromFile(strSettingDirName.GetBuffer(), strDefaultSettingName.GetBuffer(), pAutoSetting, sizeof(AutoSetting), nEmulIdx);
	}
	return bRead;
}

BOOL IsEmulatorCpuChanged(int nEmulNo, CString& strCpyType)
{
	BOOL bChanged = FALSE;

	CString strSecretPath = GetSecretDirectoryPath();
	strSecretPath.Append(_T("ctype"));
	gCryString(GD_STR_VBOXMANAGE_GET_CPU);
	CString strFormat = g_strGD_STR_VBOXMANAGE_GET_CPU;
	CString strCmd;
	strCmd.Format(strFormat, nEmulNo + 1, strSecretPath);

	CString strOpen = _T("open");
	CString strCmdExe = _T("cmd.exe");
	ShellExecute(NULL, strOpen, strCmdExe, strCmd, NULL, SW_HIDE);
	Sleep(2000);

	CStdioFile pFile;
	if (pFile.Open(strSecretPath, CFile::modeRead | CFile::typeText))
	{
		CString strLine;
		pFile.ReadString(strLine);
		if (strLine.IsEmpty() == FALSE)
		{
			gCryString(GD_STR_VALUE);
			CString strValue = g_strGD_STR_VALUE;
			int nPos = strLine.Find(strValue);
			if (nPos > -1)
			{
				strCpyType = strLine.Mid(nPos + strValue.GetLength() + 1);
				bChanged = TRUE;
			}
		}
		pFile.Close();
		DeleteFile(strSecretPath);
	}
	return bChanged;
}

CString GetProcessCommandLine(HANDLE hProcess)
{
	return NT_GetProcessCommandLine(hProcess);
}

BOOL ParseCommandLine(CString sCmdLine, int& nEmulNo)
{
	BOOL bParse = FALSE;
	if (sCmdLine.IsEmpty() == FALSE)
	{
		int nStartPos = sCmdLine.Find(_T("leidian"));
		if (nStartPos != -1)
		{
			nStartPos += 7;
			int nEndPos = sCmdLine.Find(_T(" "), nStartPos);
			if (nEndPos != -1)
			{
				CString sNo = sCmdLine.Mid(nStartPos, nEndPos - nStartPos);
				nEmulNo = _tcstol(sNo, NULL, 10);
				bParse = TRUE;
			}
		}
	}
	return bParse;
}

void GetEmulMemoryUsage(E_EmulatorType nEmulType, DWORD* aryMemorySize)
{
	CString sDstName = _T("");
	if (nEmulType == e_EmulatorType_Momo)
		sDstName = GD_STR_MOMO_VMS_PROCESS_NAME;
	else if (nEmulType == e_EmulatorType_Nox)
		sDstName = GD_STR_NOX_VMS_PROCESS_NAME;

	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (hSnapshot != NULL)
	{
		PROCESSENTRY32 pe32;
		BOOL bProcessFound;
		pe32.dwSize = sizeof(PROCESSENTRY32);
		bProcessFound = Process32First(hSnapshot, &pe32);
		while (bProcessFound == TRUE)
		{
			CString sCurExeFile = pe32.szExeFile;
			sCurExeFile.MakeLower();

			if (sCurExeFile == sDstName)
			{
				DWORD pid = pe32.th32ProcessID;
				HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS | PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
				if (hProcess != NULL)
				{
					CString sCmdLine = GetProcessCommandLine(hProcess);
					int nEmulNo = 0;
					if (ParseCommandLine(sCmdLine, nEmulNo) == TRUE)
					{
						nEmulNo--;
						PROCESS_MEMORY_COUNTERS pmc;
						if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
						{
							aryMemorySize[nEmulNo] = pmc.WorkingSetSize;
							if (aryMemorySize[nEmulNo] >= GD_VM_MEMORY_LIMIT)
							{
								EmptyWorkingSet(hProcess);
							}
						}
					}

					CloseHandle(hProcess);
				}
				
			}

			bProcessFound = Process32Next(hSnapshot, &pe32);
		}
		CloseHandle(hSnapshot);
	}
}

BOOL GetCurModuleNames(CStringArray& aryModules)
{
	_VM_BEGIN_("GetCurModuleNames");

	BOOL bRet = FALSE;
	HMODULE hMods[1024];
	DWORD cbNeeded;

	CString sList = _T("");

	if (EnumProcessModules(GetCurrentProcess(), hMods, sizeof(hMods), &cbNeeded) == TRUE)
	{
		aryModules.RemoveAll();
		for (int i = 0; i < (int)(cbNeeded / sizeof(HMODULE)); i++)
		{
			TCHAR szModulePath[MAX_PATH];
			TCHAR szModuleName[MAX_PATH];
			TCHAR szExtName[MAX_PATH];
			memset(szModulePath, 0, sizeof(szModulePath));
			memset(szModuleName, 0, sizeof(szModuleName));
			memset(szExtName, 0, sizeof(szExtName));

			GetModuleFileName(hMods[i], szModulePath, sizeof(szModulePath) / sizeof(TCHAR));

			_tsplitpath(szModulePath, NULL, NULL, szModuleName, szExtName);
/*
			CString sModuleName = szModuleName;
			CString sExtName = szExtName;

			sModuleName.MakeLower();
			sExtName.MakeLower();*/
			CString strModulePath = szModulePath;

			if (strModulePath.Find(_T(".exe")) == -1)
			{
				strModulePath.MakeLower();
				aryModules.Add(strModulePath);
				bRet = TRUE;
			}
		}
	}

	return bRet;
	_VM_END_;
}

void SpliteStringArray(CString sData, CString sSep, CStringArray& ary)
{
	CString sToken = _T("");
	int nPos = 0;

	do 
	{
		sToken = sData.Tokenize(sSep, nPos);
		if (sToken != _T(""))
		{
			ary.Add(sToken);
		}
	} while (sToken.IsEmpty() == FALSE);
}

char *stristr(char *  szStringToBeSearched,	const char * szSubstringToSearchFor)
{
	char   *  pPos = NULL;
	char   *  szCopy1 = NULL;
	char   *  szCopy2 = NULL;

	// verify parameters
	if (szStringToBeSearched == NULL ||
		szSubstringToSearchFor == NULL)
	{
		return szStringToBeSearched;
	}

	// empty substring - return input (consistent with strstr)
	if (strlen(szSubstringToSearchFor) == 0) {
		return szStringToBeSearched;
	}

	szCopy1 = _strlwr(_strdup(szStringToBeSearched));
	szCopy2 = _strlwr(_strdup(szSubstringToSearchFor));

	if (szCopy1 == NULL || szCopy2 == NULL) {
		// another option is to raise an exception here
		free((void*)szCopy1);
		free((void*)szCopy2);
		return NULL;
	}

	pPos = strstr(szCopy1, szCopy2);

	if (pPos != NULL) {
		// map to the original string
		pPos = szStringToBeSearched + (pPos - szCopy1);
	}

	free((void*)szCopy1);
	free((void*)szCopy2);

	return pPos;
}

CString GetParentProcessName()
{
	CString strProcessName;

	PROCESSENTRY32 procentry;
	procentry.dwSize = sizeof(PROCESSENTRY32);
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	BOOL bContinue = Process32First(hSnapshot, &procentry);
	DWORD pid = 0;
	// While there are processes, keep looping.
	DWORD  crtpid = GetCurrentProcessId();
	while (bContinue)
	{
		if (crtpid == procentry.th32ProcessID)
			pid = procentry.th32ParentProcessID;

		procentry.dwSize = sizeof(PROCESSENTRY32);
		bContinue = !pid && Process32Next(hSnapshot, &procentry);
	}//while ends

	HANDLE hProcess = ::OpenProcess(PROCESS_QUERY_INFORMATION |
		PROCESS_VM_READ,
		FALSE, pid);

	TCHAR tszProcessName[MAX_PATH] = { 0, };
	if (NULL != hProcess)
	{
		::GetProcessImageFileName(hProcess, tszProcessName, MAX_PATH);
		strProcessName = tszProcessName;
	}

	return strProcessName;
}

void *DetourFunc(BYTE *src, const BYTE *dst, const int len)
{
	BYTE *jmp = (BYTE*)malloc(len + 5);
	DWORD dwback;
	VirtualProtect(src, len, PAGE_READWRITE, &dwback);
	memcpy(jmp, src, len); jmp += len;
	jmp[0] = 0xE9;
	*(DWORD*)(jmp + 1) = (DWORD)(src + len - jmp) - 5;
	src[0] = 0xE9;
	*(DWORD*)(src + 1) = (DWORD)(dst - src) - 5;
	VirtualProtect(src, len, dwback, &dwback);
	return (jmp - len);
}

void ConvertDataToString(CString parm_data, CString &parm_string)
{
	if (parm_string.GetLength())
		parm_string.Format(_T(""));
	int count = parm_data.GetLength();

	for (int i = 0; i < count; i++) {
		if (i && !(i % 3)) 
			parm_string = _T(",") + parm_string;
		parm_string = CString(parm_data[count - 1 - i]) + parm_string;
	}
}

DWORD GetCodeSectionAddress(TCHAR* tszModuleName, DWORD& dwVirtualAddress, DWORD& dwVirtualSize, char* szSectionName)
{
	_VM_BEGIN_("GetCodeSectionAddress");
	DWORD dwBaseAddr = 0;

	HMODULE hModule = ::GetModuleHandle(tszModuleName);
	if (hModule)
	{
		MODULEINFO stModuleInfo;
		BOOL bSuccess = GetModuleInformation(GetCurrentProcess(), hModule, &stModuleInfo, sizeof(MODULEINFO));
		if (bSuccess)
		{
			PIMAGE_DOS_HEADER dosHeader = {};
			PIMAGE_NT_HEADERS imageNTHeaders = {};
			dosHeader = (PIMAGE_DOS_HEADER)stModuleInfo.lpBaseOfDll;
			imageNTHeaders = (PIMAGE_NT_HEADERS)((DWORD)stModuleInfo.lpBaseOfDll + dosHeader->e_lfanew);
			DWORD sectionLocation = (DWORD)imageNTHeaders + sizeof(DWORD) + (DWORD)(sizeof(IMAGE_FILE_HEADER)) + (DWORD)imageNTHeaders->FileHeader.SizeOfOptionalHeader;
			DWORD sectionSize = (DWORD)sizeof(IMAGE_SECTION_HEADER);

			PIMAGE_SECTION_HEADER sectionHeader = {};
			for (int i = 0; i < imageNTHeaders->FileHeader.NumberOfSections; i++) {
				sectionHeader = (PIMAGE_SECTION_HEADER)sectionLocation;
				if (strcmp((char*)sectionHeader->Name, szSectionName) == 0)
				{
					dwVirtualSize = sectionHeader->Misc.VirtualSize;
					dwVirtualAddress = (DWORD)stModuleInfo.lpBaseOfDll + sectionHeader->VirtualAddress;
					break;
				}
				sectionLocation += sectionSize;
			}
			dwBaseAddr = (DWORD)hModule;
		}
	}
	return dwBaseAddr;
	_VM_END_;
}

BYTE* GetRelocatedSection(TCHAR* tszModuleName, DWORD &dwSize, DWORD dwDefaultBaseAddress, char* szSectionName)
{
	_VM_BEGIN_("GetRelocatedSection");

	DWORD dwVirtualAddress = 0, dwVirtualSize = 0;
	GetCodeSectionAddress(tszModuleName, dwVirtualAddress, dwVirtualSize, szSectionName);
	BYTE* pbyCodeSection = NULL;
	if (dwVirtualSize)
	{
		pbyCodeSection = new BYTE[dwVirtualSize + 1];
		memset(pbyCodeSection, 0, dwVirtualSize + 1);
		memcpy(pbyCodeSection, (void*)dwVirtualAddress, dwVirtualSize);
	}

	HMODULE hModule = ::GetModuleHandle(tszModuleName);
	if (hModule && pbyCodeSection && (DWORD)hModule != dwDefaultBaseAddress)
	{
		DWORD dwImageBase = (DWORD)hModule;
		DWORD iRelocOffset = dwDefaultBaseAddress - dwImageBase;

		MODULEINFO stModuleInfo;
		BOOL bSuccess = GetModuleInformation(GetCurrentProcess(), hModule, &stModuleInfo, sizeof(MODULEINFO));
		if (bSuccess)
		{
			PIMAGE_DOS_HEADER			pDosHeader;
			PIMAGE_NT_HEADERS			pNtHeaders;
			DWORD						x;
			DWORD						dwTmp;
			PIMAGE_BASE_RELOCATION		pBaseReloc;
			PIMAGE_RELOC				pReloc;

			pDosHeader = (PIMAGE_DOS_HEADER)dwImageBase;
			pNtHeaders = (PIMAGE_NT_HEADERS)(dwImageBase + pDosHeader->e_lfanew);

			pBaseReloc = (PIMAGE_BASE_RELOCATION)
				(dwImageBase +
					pNtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress);

			while (pBaseReloc->SizeOfBlock) {
				DWORD dwOffset = pBaseReloc->VirtualAddress - (dwVirtualAddress - (DWORD)hModule);
				if ((int)dwOffset > 0 && dwOffset > dwVirtualSize)
					break;
				if ((int)dwOffset >= 0)
				{
					x = (DWORD)pbyCodeSection + dwOffset;
					dwTmp = (pBaseReloc->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(IMAGE_RELOC);
					pReloc = (PIMAGE_RELOC)(((DWORD)pBaseReloc) + sizeof(IMAGE_BASE_RELOCATION));

					while (dwTmp--) {
						switch (pReloc->type) {
						case IMAGE_REL_BASED_DIR64:
							*((UINT_PTR*)(x + pReloc->offset)) += iRelocOffset;
							break;
						case IMAGE_REL_BASED_HIGHLOW:
							*((DWORD*)(x + pReloc->offset)) += (DWORD)iRelocOffset;
							break;

						case IMAGE_REL_BASED_HIGH:
							*((WORD*)(x + pReloc->offset)) += HIWORD(iRelocOffset);
							break;

						case IMAGE_REL_BASED_LOW:
							*((WORD*)(x + pReloc->offset)) += LOWORD(iRelocOffset);
							break;

						case IMAGE_REL_BASED_ABSOLUTE:
							break;
						}

						pReloc += 1;
					}
				}

				pBaseReloc = (PIMAGE_BASE_RELOCATION)(((DWORD)pBaseReloc) + pBaseReloc->SizeOfBlock);
			}
		}
	}

	dwSize = dwVirtualSize;
	
	return pbyCodeSection;
	_VM_END_;
}


int generateHash(char* szOrg, char* szRes) {
	static char szTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
	char szKey[] = "9I3KWP333V03G1230201038POOU3R8GX";
	int  nSize = strlen(szOrg);
	int nKeyLen = strlen(szKey);
	int nTableSize = strlen(szTable);
	
	char *szMid;
	int nMidLen = 32;
	if (nSize < nMidLen)
		nMidLen = nSize;
	szMid = new char[nMidLen + 1];
	memset(szMid, 0, nMidLen);

	for (int i = 0; i < nSize; i++)
	{
		if (szMid[i % nMidLen] == 0)
			szMid[i % nMidLen] = szOrg[i];
		else
			szMid[i % nMidLen] ^= szOrg[i];
	}
	for (int i = 0; i < nMidLen; i++)
		szMid[i] ^= szKey[i];

	for (int i = 0; i < nMidLen; i++)
		szRes[i] = szTable[szMid[i] % nTableSize];

	if(szMid)
		delete[] szMid;
	szRes[nMidLen - 1] = '\0';

	return nMidLen;
}

CString GetMACAddressAndID(DWORD& dwIP)
{
	CString strGateWay = _T("");
	CString strMACAddress = _T("");
	IP_ADAPTER_INFO ipAdapterInfo[5];
	DWORD dwBuflen = sizeof(ipAdapterInfo);

	dwIP = 0;

	DWORD dwStatus = GetAdaptersInfo(ipAdapterInfo, &dwBuflen);
	if (dwStatus != ERROR_SUCCESS)
		return _T("");
	PIP_ADAPTER_INFO pIpAdapterInfo = ipAdapterInfo;
	do {
		strGateWay = (CString)pIpAdapterInfo->GatewayList.IpAddress.String;
		PIP_ADDR_STRING ipAddr = pIpAdapterInfo->CurrentIpAddress;
		if (strGateWay[0] == '0' || (pIpAdapterInfo->Address[0] == 0 && pIpAdapterInfo->Address[1] == 0))
		{
			pIpAdapterInfo = pIpAdapterInfo->Next;
		}
		else
		{
			gCryString(GD_STR_MAC_STR_FORMAT_W);
			strMACAddress.Format((LPCTSTR)g_strGD_STR_MAC_STR_FORMAT_W,
				pIpAdapterInfo->Address[0],
				pIpAdapterInfo->Address[1],
				pIpAdapterInfo->Address[2],
				pIpAdapterInfo->Address[3],
				pIpAdapterInfo->Address[4],
				pIpAdapterInfo->Address[5]
			);

			dwIP = pIpAdapterInfo->IpAddressList.Context;

			break;
		}
	} while (pIpAdapterInfo);

	return strMACAddress;
}

CString GetLocalIPAddress()
{
	struct in_addr addr;
	DWORD dwIp;
	GetMACAddressAndID(dwIp);
	addr.s_addr = (long)dwIp;
	CString strTmp;
	strTmp = inet_ntoa(addr);

	return strTmp;
}

void GetRealSkillName(CComboBox* pCombo, TCHAR* tszRealName)
{
	CString strSkillName;

	pCombo->GetLBText(pCombo->GetCurSel(), strSkillName);
	strSkillName.Replace(_T("(未學到)"), _T(""));

	_tcscpy(tszRealName, strSkillName.GetBuffer());
}

void SetSkillNameToCombo(CComboBox* pCombo, TCHAR* tszSkillName)
{
	int nSel = pCombo->SelectString(0, tszSkillName);
	if (nSel == CB_ERR)
	{
		CString strUnlearned = tszSkillName;
		strUnlearned.Append(_T("(未學到)"));
		pCombo->AddString(strUnlearned);
		pCombo->SelectString(0, strUnlearned.GetBuffer());
	}
}

void ComboSelectByItemData(CComboBox* pCtrl, DWORD dwData)
{
	int nSel = 0;
	for (int i = 0; i < pCtrl->GetCount(); i++)
	{
		if (pCtrl->GetItemData(i) == dwData)
		{
			nSel = i;
			break;
		}
	}
	pCtrl->SetCurSel(nSel);
}

BOOL IsFieldHuntStatus(DWORD dwHuntStatus)
{
	return dwHuntStatus == e_HuntStatus_StarForce || dwHuntStatus == e_HuntStatus_World;
}

BOOL IsVRAMValueChanged(CString strEmulPath)
{
	BOOL bChanged = FALSE;
	CString strConfigPath;

	for (int i = 1; i < MAX_DEVICE_NO; i++)
	{
		strConfigPath.Format(_T("%s\\vms\\leidian%d\\leidian.vbox"), strEmulPath.GetBuffer(), i);

		CStdioFile pConfigFile;
		if (pConfigFile.Open(strConfigPath, CFile::modeRead | CFile::typeText) == TRUE)
		{
			CString strLine;
			while (pConfigFile.ReadString(strLine))
			{
				if (strLine.Find(_T("VRAMSize=\"4\"")) > -1)
				{
					bChanged = TRUE;
					break;
				}
			}
			pConfigFile.Close();
		}
	}

	return bChanged;
}

size_t replace(FILE* fi, FILE* fo, uint8_t* what, uint8_t* repl, size_t size) {
	size_t i, index = 0, count = 0;
	int ch;
	while (EOF != (ch = fgetc(fi))) {
		if (ch == what[index]) {
			if (++index == size) {
				for (i = 0; i < size + 7; ++i) {
					fputc(repl[i], fo);
				}
				fseek(fi, 7, SEEK_CUR);
				index = 0;
				++count;
			}
		}
		else {
			for (i = 0; i < index; ++i) {
				fputc(what[i], fo);
			}
			index = 0;
			fputc(ch, fo);
		}
	}
	for (i = 0; i < index; ++i) {
		fputc(what[i], fo);
	}

	return count;
}

BOOL ModifyVRAMSize(CString strEmulPath, int nVRAMSize)
{
	CString strDLLPath = strEmulPath;
	CString strDLLPathNew = strEmulPath;
	strDLLPath.Append(_T("\\dnplycore.dll"));
	strDLLPathNew.Append(_T("\\dnplycore_.dll"));

	FILE* file, * fileout;
	uint8_t what[] = { 0x56, 0x52, 0x41, 0x4D, 0x53, 0x69, 0x7A, 0x65, 0x3D, 0x22 };
	uint8_t repl[] = { 0x56, 0x52, 0x41, 0x4D, 0x53, 0x69, 0x7A, 0x65, 0x3D, 0x22, 0x34, 0x22, 0x2F, 0x3E, 0x20, 0x20, 0x20 };
	size_t count;

	file = _wfopen(strDLLPath.GetBuffer(), L"rb");
	fileout = _wfopen(strDLLPathNew.GetBuffer(), L"wb");
	if (file == NULL || fileout == NULL)
		return FALSE;
	count = replace(file, fileout, what, repl, sizeof(what));
	fclose(fileout);
	fclose(file);
	DeleteFile(strDLLPath);
	MoveFile(strDLLPathNew, strDLLPath);

	return TRUE;
}

void SetForegroundWindowForce(HWND hWnd)
{
	HWND hWndForeground = ::GetForegroundWindow();
	if (hWndForeground == hWnd) return;

	DWORD Strange = ::GetWindowThreadProcessId(hWndForeground, NULL);
	DWORD My = ::GetWindowThreadProcessId(hWnd, NULL);
	if (!::AttachThreadInput(Strange, My, TRUE))
	{
		//ASSERT(0);
		return;
	}
	::SetForegroundWindow(hWnd);
	::BringWindowToTop(hWnd);
	if (!::AttachThreadInput(Strange, My, FALSE))
	{
		//ASSERT(0);
		return;
	}
}

void SetForegroundWindowInternal(HWND hWnd)
{
	if (!::IsWindow(hWnd)) return;

	BYTE keyState[256] = { 0 };
	//to unlock SetForegroundWindow we need to imitate Alt pressing
	if (::GetKeyboardState((LPBYTE)&keyState))
	{
		if (!(keyState[VK_MENU] & 0x80))
		{
			::keybd_event(VK_MENU, 0, KEYEVENTF_EXTENDEDKEY | 0, 0);
		}
	}

	::SetForegroundWindow(hWnd);

	if (::GetKeyboardState((LPBYTE)&keyState))
	{
		if (!(keyState[VK_MENU] & 0x80))
		{
			::keybd_event(VK_MENU, 0, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);
		}
	}
}

BOOL GetMapleInstalledPath(WCHAR* wszPath, int nLen)
{
	WCHAR wszConfPath[MAX_PATH] = { 0, };
	HRESULT result = SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_CURRENT, wszConfPath);
	wcscat(wszConfPath, _T("\\NexonLauncher\\sentry\\scope_v2.json"));
	CStdioFile strFile;
	if (strFile.Open(wszConfPath, CStdioFile::modeRead | CFile::typeText, NULL) == FALSE)
		return FALSE;
	char szJsonText[256 * 1024] = { 0, };
	int nReadSize = strFile.Read(szJsonText, 256 * 1024);
	if (nReadSize > 0)
	{
		char* szStart = strstr(szJsonText, "Launch command");
		if (szStart != NULL)
		{
			szStart = strstr(szStart, ",");
			if (szStart != NULL)
			{
				szStart += 2;
				char* szEnd = strstr(szStart, "\"");
				if (szEnd != NULL)
					*szEnd = '\0';
				SF_Utf8ToUnicode(wszPath, szStart);
				CString strPath = wszPath;
				strPath.Replace(L"\\\\", L"\\");
				memset(wszPath, 0, sizeof(wszPath));
				wcscpy(wszPath, strPath.GetBuffer());

				WCHAR* wszTail = wcsrchr(wszPath, L'\\');
				if (wszTail != NULL)
					*wszTail = L'\0';
				//wcscat(wszPath, L"\\MapleStoryM_Data\\Plugins\\x86_64");

				return TRUE;
			}
		}
	}

	return FALSE;
}


DWORD GetProcessByName(const char* lpProcessName)
{
	char lpCurrentProcessName[255];

	PROCESSENTRY32 ProcList{};
	ProcList.dwSize = sizeof(ProcList);

	const HANDLE hProcList = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcList == INVALID_HANDLE_VALUE)
		return -1;

	if (!Process32First(hProcList, &ProcList))
		return -1;

	wcstombs_s(nullptr, lpCurrentProcessName, ProcList.szExeFile, 255);

	if (lstrcmpA(lpCurrentProcessName, lpProcessName) == 0)
		return ProcList.th32ProcessID;

	while (Process32Next(hProcList, &ProcList))
	{
		wcstombs_s(nullptr, lpCurrentProcessName, ProcList.szExeFile, 255);

		if (lstrcmpA(lpCurrentProcessName, lpProcessName) == 0)
			return ProcList.th32ProcessID;
	}

	return -1;
}

BOOL InjectDllToExe(char* wszDllPath, DWORD dwProcessID)
{
	//DWORD dwProcessID = GetProcessByName(szProcessName);
	if (dwProcessID == -1)
	{
		return FALSE;
	}

	const HANDLE hTargetProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwProcessID);
	if (hTargetProcess == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	const LPVOID lpPathAddress = VirtualAllocEx(hTargetProcess, nullptr, lstrlenA(wszDllPath) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (lpPathAddress == nullptr)
	{
		return FALSE;
	}

	const DWORD dwWriteResult = WriteProcessMemory(hTargetProcess, lpPathAddress, wszDllPath, lstrlenA(wszDllPath) + 1, nullptr);
	if (dwWriteResult == 0)
	{
		return FALSE;
	}

	const HMODULE hModule = GetModuleHandleA("kernel32.dll");
	if (hModule == INVALID_HANDLE_VALUE || hModule == nullptr)
	{
		return FALSE;
	}

	const FARPROC lpFunctionAddress = GetProcAddress(hModule, "LoadLibraryA");
	if (lpFunctionAddress == nullptr)
	{
		return FALSE;
	}

	const HANDLE hThreadCreationResult = CreateRemoteThread(hTargetProcess, nullptr, 0, (LPTHREAD_START_ROUTINE)lpFunctionAddress, lpPathAddress, 0, nullptr);
	if (hThreadCreationResult == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	return TRUE;
}

void DeleteDirectory(LPCTSTR lpszPath)
{
	SHFILEOPSTRUCT shfo = { 0 };
	shfo.hwnd = NULL; // Handle to the owner window (can be NULL)
	shfo.wFunc = FO_DELETE; // Operation to perform: delete
	shfo.pFrom = lpszPath; // Path of the folder to delete
	shfo.fFlags = FOF_SILENT | FOF_NOCONFIRMATION | FOF_NOERRORUI; // Flags for silent operation

	// The path must be doubly null-terminated for SHFileOperation
	// A common way to achieve this is to ensure the string ends with two null characters.
	// If lpszPath is a CString, you can append an extra null character.
	// For example: CString strPath = "C:\\MyFolder"; strPath += _T('\0');

	SHFileOperation(&shfo);
}

void CopyDirectory(HWND hWnd, LPCTSTR pFrom, LPCTSTR pTo)
{
	SHFILEOPSTRUCT fileOp;
	ZeroMemory(&fileOp, sizeof(fileOp)); // Initialize the structure to all zeros

	WCHAR* pFromDir = (WCHAR*)pFrom;
	WCHAR* pToDir = (WCHAR*)pTo;
	pFromDir[wcslen(pFromDir)] = L'\0';
	pFromDir[wcslen(pFromDir) + 1] = L'\0';
	pToDir[wcslen(pToDir)] = L'\0';
	pToDir[wcslen(pToDir) + 1] = L'\0';

	// Source folder path (must be double-null terminated)
	// Example: C:\\SourceFolder\\0
	// The extra null terminator is crucial for SHFileOperation

	fileOp.hwnd = hWnd; // Handle to the parent window (e.g., your dialog or frame window)
	fileOp.wFunc = FO_COPY; // Specify the copy operation
	fileOp.pFrom = pFromDir;
	fileOp.pTo = pToDir;
	fileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR; // Flags to control behavior
		
	// Perform the file operation
	int nReturn = SHFileOperation(&fileOp);

	if (nReturn != 0)
	{
		// Handle the error, e.g., display an error message
		// You can get more details about the error using GetLastError() or SHGetLocalizedName()
		// if the error code is a system error code.
	}
	else
	{
	}
}

BOOL CheckScreenPixelColor(int x, int y, int nRed, int nGreen, int nBlue, int nOffset)
{
	HDC hdcScreen = GetDC(NULL);
	if (hdcScreen != NULL)
	{
		COLORREF color = GetPixel(hdcScreen, x, y);
		if (color != CLR_INVALID)
		{
			BYTE nR = GetRValue(color);
			BYTE nG = GetGValue(color);
			BYTE nB = GetBValue(color);
			if (abs(nRed - nR) <= nOffset && abs(nGreen - nG) <= nOffset && abs(nBlue - nB) <= nOffset)
				return TRUE;
		}

		ReleaseDC(NULL, hdcScreen);
	}

	return FALSE;
}

BOOL IsGameDataValid(WCHAR* wszNewGamePath, const WCHAR* wszGameVersion)
{
	WCHAR wszVerFile[MAX_PATH] = { 0, };
	wsprintf(wszVerFile, _T("%s\\extra.conf"), wszNewGamePath);
	FILE* pFile = _wfopen(wszVerFile, L"r");
	if (pFile != NULL)
	{
		char szVerInfo[MAX_PATH] = { 0, };
		int nRead = fread(szVerInfo, 1, MAX_PATH, pFile);
		if (nRead > 0)
		{
			char szGameVer[MAX_PATH] = { 0, };
			SF_WCharToMultiByte(szGameVer, (WCHAR*)wszGameVersion);
			if (strstr(szVerInfo, szGameVer) != NULL)
			{
				fclose(pFile);
				return TRUE;
			}
		}
		fclose(pFile);
	}

	return FALSE;
}

void SetGameDataVersion(WCHAR* wszNewGamePath)
{
	WCHAR wszVerFile[MAX_PATH] = { 0, };
	wsprintf(wszVerFile, _T("%s\\extra.conf"), wszNewGamePath);
	FILE* pFile = _wfopen(wszVerFile, L"w");
	if (pFile != NULL)
	{
		char szGameVer[MAX_PATH] = { 0, };
		SF_WCharToMultiByte(szGameVer, GD_GAME_VERSION);
		fwrite(szGameVer, strlen(szGameVer) + 1, 1, pFile);
		fclose(pFile);
	}
}

BOOL EnableDebugPrivilege()
{
	HANDLE hToken;
	LUID luid;
	TOKEN_PRIVILEGES tkp;

	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
	{
		return FALSE;
	}

	if (!LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &luid))
	{
		return FALSE;
	}

	tkp.PrivilegeCount = 1;
	tkp.Privileges[0].Luid = luid;
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	if (!AdjustTokenPrivileges(hToken, false, &tkp, sizeof(tkp), NULL, NULL))
	{
		return FALSE;
	}

	if (!CloseHandle(hToken))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL ExecutePseudoLauncher(DWORD dwAddress)
{
	char szIpAddr[SHORT_STRING_LEN] = { 0, };
	sprintf(szIpAddr, "%d.%d.%d.%d",
		(dwAddress >> 24) & 0xFF,
		(dwAddress >> 16) & 0xFF,
		(dwAddress >> 8) & 0xFF,
		dwAddress & 0xFF);

	unsigned char* pBuffer = NULL;
	int nSize = 0;
	CString strSecretDir = GetSecretDirectoryPath();

	pBuffer = GetBinDataFromRes(IDR_BOOST, "IDR_BINARY", &nSize);

	CString strFileName = strSecretDir + _T("nexon_client.exe");
	if (pBuffer != NULL)
	{
		WriteToFile(strFileName, pBuffer, nSize);
		delete[] pBuffer;
		pBuffer = NULL;

		if (PathFileExists(strFileName))
		{
			STARTUPINFO si = { 0 };
			si.cb = sizeof(STARTUPINFO);
			si.dwFlags = STARTF_USESHOWWINDOW;
			si.wShowWindow = SW_HIDE;

			PROCESS_INFORMATION pi;

			CreateProcess(strFileName, NULL, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);

			WaitForSingleObject(pi.hProcess, 25000);
			DeleteFile(strFileName);

			CString strFileName = strSecretDir + _T("wpitask");

			CFile file;
			if (file.Open(strFileName, CFile::modeRead))
			{
				char pIpAddr[32] = { 0, };
				file.Read(pIpAddr, 32);
				file.Close();
				OutputDebugStringA(pIpAddr);
				OutputDebugStringA(szIpAddr);
				if (strstr(pIpAddr, szIpAddr) != NULL)
					return TRUE;
			}
		}
	}

	return FALSE;
}

void SetClipboardText(char* szText) {
	// Open the clipboard
	if (!OpenClipboard(NULL)) {
		// Handle error
		return;
	}

	// Empty the clipboard
	EmptyClipboard();

	// Allocate global memory for the text
	HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, strlen(szText) + 1);
	if (hGlobal == NULL) {
		CloseClipboard();
		return;
	}

	// Lock the memory and copy the text
	char* pClipboardData = static_cast<char*>(GlobalLock(hGlobal));
	if (pClipboardData == NULL) {
		GlobalFree(hGlobal);
		CloseClipboard();
		return;
	}
	memcpy(pClipboardData, szText, strlen(szText) + 1);
	GlobalUnlock(hGlobal);

	// Set the clipboard data
	SetClipboardData(CF_TEXT, hGlobal);

	// Close the clipboard
	CloseClipboard();
}

void InputLoginInfo(HWND hGameWnd, CString strText)
{
#if 1
	INPUT ip;

	ip.type = INPUT_KEYBOARD;
	ip.ki.wScan = 0; // hardware scan code for key
	ip.ki.time = 0;
	ip.ki.dwExtraInfo = 0;

	HKL hcopyClip = LoadKeyboardLayout(_T("00000409"), 1);

	char szText[MAX_PATH] = { 0, };
	SF_WCharToMultiByte(szText, strText.GetBuffer());
	SetClipboardText(szText);
	ip.mi.dy = 0;
	ip.ki.wVk = 0x11;
	SendInput(1, &ip, sizeof(INPUT));
	ip.ki.wVk = VkKeyScanExA(0x76, hcopyClip);
	ip.mi.dy = 0;
	SendInput(1, &ip, sizeof(INPUT));
	ip.mi.dy = 0x2;
	ip.ki.wVk = 0x11;
	SendInput(1, &ip, sizeof(INPUT));
#else

	char szInfo[MAX_PATH] = { 0, };
	SF_WCharToMultiByte(szInfo, inputloginInfo.GetBuffer());
	for (int i = 0; i < strlen(szInfo); i++)
	{
		int nChar;
		nChar = szInfo[i];
		if (nChar == '_' || nChar == '@' || nChar == '!' || nChar == '#' || nChar == '$' || nChar == '%' || nChar == '^' || nChar == '&' || nChar == '*' || ((nChar >= 'A') && (nChar <= 'Z')))
		{
			HKL kbls = GetKeyboardLayout(0);
			INPUT input;
			input.type = INPUT_KEYBOARD;
			input.ki.wScan = 0; // hardware scan code for key
			input.ki.time = 0;
			input.ki.dwExtraInfo = 0;

			input.mi.dy = 0;
			input.ki.wVk = 0x10;
			SendInput(1, &input, sizeof(INPUT));
			input.ki.wVk = VkKeyScanExA(nChar, kbls);
			input.mi.dy = 0;
			SendInput(1, &input, sizeof(INPUT));
			input.mi.dy = 0x2;
			input.ki.wVk = 0x10;
			SendInput(1, &input, sizeof(INPUT));
		}
		else
		{
			HKL kbl = GetKeyboardLayout(0);
			INPUT ip;
			ip.type = INPUT_KEYBOARD;
			ip.ki.time = 0;
			ip.ki.dwFlags = KEYEVENTF_UNICODE;
			ip.ki.wScan = 0;
			ip.ki.wVk = VkKeyScanEx(nChar, kbl);

			ip.ki.dwExtraInfo = 0;
			SendInput(1, &ip, sizeof(INPUT));
		}
		Sleep(100);
	}
#endif
}

void MouseClickToWnd(HWND hWnd, int x, int y)
{
	::PostMessage(hWnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELONG(x, y));
	::PostMessage(hWnd, WM_LBUTTONUP, MK_LBUTTON, MAKELONG(x, y));
}

BOOL GetSavedDailyData(int nGameNo, GameSaveData* pSaveData)
{
	memset(pSaveData, 0, sizeof(pSaveData));

	WCHAR wszSaveFilePath[MAX_PATH] = { 0, };
	CString strAppPath = GetAppPath();
	wsprintf(wszSaveFilePath, L"%s\\setting\\%d\\_mpche_.sav", strAppPath, nGameNo);

	if (PathFileExists(wszSaveFilePath) == FALSE)
	{
		FILE* pFile = NULL;
		_wfopen_s(&pFile, wszSaveFilePath, L"wb");
		if (pFile != NULL)
		{
			fwrite(pSaveData, sizeof(GameSaveData), 1, pFile);
			fclose(pFile);
		}
		return FALSE;
	}

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszSaveFilePath, L"rb");
	if (pFile != NULL)
	{
		fread(pSaveData, sizeof(GameSaveData), 1, pFile);
		fclose(pFile);
	}

	return TRUE;
}

void SaveDailyData(int nGameNo, GameSaveData* pSaveData)
{
	WCHAR wszSaveFilePath[MAX_PATH] = { 0, };
	CString strAppPath = GetAppPath();
	wsprintf(wszSaveFilePath, L"%s\\setting\\%d\\_mpche_.sav", strAppPath, nGameNo);

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszSaveFilePath, L"wb");
	if (pFile != NULL)
	{
		fwrite(pSaveData, sizeof(GameSaveData), 1, pFile);
		fclose(pFile);
	}
}

void ResetSavedData(int nGameNo)
{
	GameSaveData stSaveData;

	WCHAR wszSaveFilePath[MAX_PATH] = { 0, };
	CString strAppPath = GetAppPath();
	wsprintf(wszSaveFilePath, L"%s\\setting\\%d\\_mpche_.sav", strAppPath, nGameNo);

	if (PathFileExists(wszSaveFilePath) == FALSE)
		return;

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszSaveFilePath, L"rb");
	if (pFile != NULL)
	{
		fread(&stSaveData, sizeof(stSaveData), 1, pFile);
		fclose(pFile);
	}

	memset(&stSaveData.stAutoHuntData, 0, sizeof(stSaveData.stAutoHuntData));
#if 0
	//m_stSaveData.nCurOnlineAccIdx = 0;
	stSaveData.nSavedRotateCount = 0;
	memset(stSaveData.aryRotateData, 0, sizeof(stSaveData.aryRotateData));
#else
	for (int i = 0; i < MAX_ROTATE_COUNT; i++)
	{
		stSaveData.aryRotateData[i].bEndAccount = FALSE;
		stSaveData.aryRotateData[i].nLastConCharacIdx = 0;
		memset(stSaveData.aryRotateData[i].aryEndAutoPlay, 0, sizeof(stSaveData.aryRotateData[i].aryEndAutoPlay));
	}
#endif

	FILE* pFileW = NULL;
	_wfopen_s(&pFileW, wszSaveFilePath, L"wb");
	if (pFileW != NULL)
	{
		fwrite(&stSaveData, sizeof(stSaveData), 1, pFileW);
		fclose(pFileW);
	}
}

RotAccData* GetRotAccData(GameSaveData* pSaveData, WCHAR* wszGameAccount)
{
	if (!wszGameAccount[0])
		return NULL;

	int nCount = pSaveData->nSavedRotateCount;
	if (nCount > MAX_ROTATE_COUNT)
		nCount = MAX_ROTATE_COUNT;
	for (int i = 0; i < nCount; i++)
	{
		if (wcscmp(pSaveData->aryRotateData[i].szGameAccount, wszGameAccount) == 0)
			return &pSaveData->aryRotateData[i];
	}

	return NULL;
}

BOOL GetValidNpsn(WCHAR* wszAccount, WCHAR* wszNpsn)
{
	BOOL bValid = FALSE;

	WCHAR wszPath[MAX_PATH] = { 0, };
	CString strAppPath = GetAppPath();
	wsprintf(wszPath, L"%s\\acclst.idx", strAppPath);

	CString strItem;
	CStdioFile stAccount;

	BOOL bFound = FALSE;
	if (stAccount.Open(wszPath, CFile::modeRead | CFile::typeText))
	{
		while (stAccount.ReadString(strItem) == TRUE)
		{
			if (strItem.Find(wszAccount) > -1)
			{
				bFound = TRUE;
				if (strItem.Find(wszNpsn) > -1)
					bValid = TRUE;
				else
					bValid = FALSE;
				break;
			}
		}
		stAccount.Close();
	}

	if (bFound == FALSE)
	{
		bValid = TRUE;
        TCHAR tszValue[MAX_PATH] = { 0, };
		wsprintf(tszValue, _T("%s_%s\r\n"), wszAccount, wszNpsn);

		// If file exists, open for write and seek to end to append. If not, create it.
		if (PathFileExists(wszPath))
		{
			if (stAccount.Open(wszPath, CFile::modeWrite | CFile::typeText))
			{
				stAccount.Seek(0, CFile::end);
				stAccount.WriteString(tszValue);
				stAccount.Close();
			}
		}
		else
		{
			if (stAccount.Open(wszPath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
			{
				stAccount.WriteString(tszValue);
				stAccount.Close();
			}
		}
	}

	return bValid;
}