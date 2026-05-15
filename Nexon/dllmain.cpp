// dllmain.cpp : Defines the entry point for the DLL application.
#include "stdafx.h"
#include <tchar.h>
#include "..\common\dbg.h"
#include "..\common\define.h"
#include "..\common\StringDefine.h"
#include "..\common\globalvariable.h"
#include <TlHelp32.h>
#include <process.h>
#include "../hook/MinHook.h"
#include <ShlDisp.h>
#include <shellapi.h>
#include <Psapi.h>
#include <namedpipeapi.h>
#include <ShlObj_core.h>

extern "C"
DWORD WINAPI eoskckxazd(DWORD dwProtect)
{
	DWORD dwTick = GetTickCount();
	if (dwTick % 2)
		return 1;
	return 0;
}

typedef int (*FUNCPARAM1TYPE)(DWORD dwParam);
FUNCPARAM1TYPE fpParam1Func = NULL;
int DetourParam1Func(DWORD dwParam1)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param1 Function called, %X, %X, %X", dwParam1, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam1Func(dwParam1);
}

typedef int (*FUNCPARAM2TYPE)(DWORD dwParam1, DWORD dwParam2);
FUNCPARAM2TYPE fpParam2Func = NULL;
int DetourParam2Func(DWORD dwParam1, DWORD dwParam2)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param2 Function called, %X, %X, %X, %X", dwParam1, dwParam2, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam2Func(dwParam1, dwParam2);
}

typedef int (*FUNCPARAM3TYPE)(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3);
FUNCPARAM3TYPE fpParam3Func = NULL;
int DetourParam3Func(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param3 Function called, %X, %X, %X", dwParam1, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam3Func(dwParam1, dwParam2, dwParam3);
}

typedef int (*FUNCPARAM4TYPE)(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4);
FUNCPARAM4TYPE fpParam4Func = NULL;
int DetourParam4Func(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param4 Function called, %X, %X, %X", dwParam1, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam4Func(dwParam1, dwParam2, dwParam3, dwParam4);
}

typedef int (*FUNCPARAM6TYPE)(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4, DWORD dwParam5, DWORD dwParam6);
FUNCPARAM6TYPE fpParam6Func = NULL;
int DetourParam6Func(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4, DWORD dwParam5, DWORD dwParam6)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param6 Function called, %X,%X,%X,%s,%X,%X, %X, %X", dwParam1, dwParam2, dwParam3, (char*)dwParam4, dwParam5, dwParam6, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam6Func(dwParam1, dwParam2, dwParam3, dwParam4, dwParam5, dwParam6);
}

typedef int (*FUNCPARAM7TYPE)(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4, DWORD dwParam5, DWORD dwParam6, DWORD dwParam7);
FUNCPARAM7TYPE fpParam7Func = NULL;
int DetourParam7Func(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4, DWORD dwParam5, DWORD dwParam6, DWORD dwParam7)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Param7 Function called, %s, %X, %X", dwParam3, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpParam7Func(dwParam1, dwParam2, dwParam3, dwParam4, dwParam5, dwParam6, dwParam7);
}


typedef int (*PRINTFFUNC)(DWORD dwParam1, char* szParam2, char* szParam3, DWORD dwLen);
PRINTFFUNC fpPrintFunc = NULL;
int DetourPrintFunc(DWORD dwParam1, char* szParam2, char* szParam3, DWORD dwLen)
{
	void* callerAddress = _ReturnAddress();
	XMsg("Printf Function called, %s, %X, %X", szParam2, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpPrintFunc(dwParam1, szParam2, szParam3, dwLen);
}

typedef int (WINAPI* SHELLEXECUTEW)(HWND hwnd, LPCWSTR lpOperation, LPCWSTR lpFile, LPCWSTR lpParameters, LPCWSTR lpDirectory, INT nShowCmd);
SHELLEXECUTEW fpShellExecuteW = NULL;

int WINAPI DetourShellExecuteW(HWND hwnd, LPCWSTR lpOperation, LPCWSTR lpFile, LPCWSTR lpParameters, LPCWSTR lpDirectory, INT nShowCmd)
{
	void* callerAddress = _ReturnAddress();
	XMsg(L"ShellExecuteW called, ApplicationName:%s,%s, %s, %X, %X", lpOperation, lpFile, lpParameters, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	WCHAR* wszExt = wcsstr((WCHAR*)lpFile, L".exe");
	if (wszExt != NULL)
	{
		TCHAR szDirPath[MAX_PATH] = { 0, };
		SHGetSpecialFolderPath(NULL, szDirPath, CSIDL_LOCAL_APPDATA, 0);
		_tcscat_s(szDirPath, L"\\Temp\\mpccfg");
		FILE* pFile = NULL;
		_wfopen_s(&pFile, szDirPath, L"rt");
		char szTemp[MAX_PATH] = { 0, };
		if (pFile != NULL)
		{
			int nReadSize = fread(szTemp, 1, MAX_PATH, pFile);
			if (nReadSize > 0)
			{
				int nValue = strtoul(szTemp, NULL, 10);
#if 0
				if (nValue > 9)
				{
					*(wszExt - 2) = L'0' + nValue / 10;
				}
				*(wszExt - 1) = L'0' + nValue % 10;
#else
				/*WCHAR* wszFile = (WCHAR*)lpFile;
				WCHAR* wszSlash = wcsrchr(wszFile, L'\\');
				*wszSlash = L'\0';
				WCHAR wszTail[MAX_PATH] = { 0, };
				wsprintf(wszTail, L"\\MapleSt%02d-1.exe", nValue);
				wcscat_s(wszFile, MAX_PATH, wszTail);*/
				*(wszExt - 4) = L'0' + nValue / 10;
				*(wszExt - 3) = L'0' + nValue % 10;
				*(wszExt - 2) = L'-';
				*(wszExt - 1) = L'1';
#endif
			}
			fclose(pFile);
		}
	}

	XMsg(L"Modified ApplicationName:%s", lpFile);
	return fpShellExecuteW(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}

typedef int (WINAPI* CREATEPROCESSW)(
	LPCWSTR lpApplicationName,
	LPWSTR lpCommandLine,
	LPSECURITY_ATTRIBUTES lpProcessAttributes,
	LPSECURITY_ATTRIBUTES lpThreadAttributes,
	BOOL bInheritHandles,
	DWORD dwCreationFlags,
	LPVOID lpEnvironment,
	LPCWSTR lpCurrentDirectory,
	LPSTARTUPINFOW lpStartupInfo,
	LPPROCESS_INFORMATION lpProcessInformation
	);

CREATEPROCESSW fpOrgCreateProcessW = NULL;

int WINAPI DetourCreateProcessW(
	LPCWSTR lpApplicationName,
	LPWSTR lpCommandLine,
	LPSECURITY_ATTRIBUTES lpProcessAttributes,
	LPSECURITY_ATTRIBUTES lpThreadAttributes,
	BOOL bInheritHandles,
	DWORD dwCreationFlags,
	LPVOID lpEnvironment,
	LPCWSTR lpCurrentDirectory,
	LPSTARTUPINFOW lpStartupInfo,
	LPPROCESS_INFORMATION lpProcessInformation
)
{
	XMsg(L"CreateProcessW called, ApplicationName:%s,%s", lpApplicationName, lpCommandLine);
	return fpOrgCreateProcessW(lpApplicationName,
		lpCommandLine,
		lpProcessAttributes,
		lpThreadAttributes,
		bInheritHandles,
		dwCreationFlags,
		lpEnvironment,
		lpCurrentDirectory,
		lpStartupInfo,
		lpProcessInformation);

}

typedef int (WINAPI* CREATEPROCESSASUSERW)(HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
CREATEPROCESSASUSERW fpCreateProcessAsUserW;
int WINAPI DetourCreateProcessAsUserW(HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
	XMsg(L"CreateProcessAsUserW called, ApplicationName:%s,%s", lpApplicationName, lpCommandLine);
	return fpCreateProcessAsUserW(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);

}


typedef int (WINAPI* WAITFORSINGLEOBJECT)(DWORD dwHandle, DWORD dwSec);
WAITFORSINGLEOBJECT fpWaitForSingleObject = NULL;
int WINAPI DetourWaitForSingleObject(DWORD dwHandle, DWORD dwSec)
{
	void* callerAddress = _ReturnAddress();
	XMsg(L"WaitForSingleObject called, Delay:%d,%X,%X", dwSec, callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpWaitForSingleObject(dwHandle, dwSec);

}

typedef int (WINAPI* PEEKNAMEDPIPE)(HANDLE hNamedPipe, LPVOID lpBuffer, DWORD nBufferSize, LPDWORD lpBytesRead, LPDWORD lpTotalBytesAvail, LPDWORD lpBytesLeftThisMessage);
PEEKNAMEDPIPE fpPeekNamedPipe = NULL;
int WINAPI DetourPeekNamedPipe(HANDLE hNamedPipe, LPVOID lpBuffer, DWORD nBufferSize, LPDWORD lpBytesRead, LPDWORD lpTotalBytesAvail, LPDWORD lpBytesLeftThisMessage)
{
	void* callerAddress = _ReturnAddress();
	XMsg(L"PeekNamedPipe called, Delay:%X,%X", callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpPeekNamedPipe(hNamedPipe, lpBuffer, nBufferSize, lpBytesRead, lpTotalBytesAvail, lpBytesLeftThisMessage);
}

typedef int (WINAPI* MESSAGEBOXA)(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
MESSAGEBOXA fpMessageBoxA = NULL;
int WINAPI DetourMessageBoxA(HWND hWnd,	LPCSTR lpText,	LPCSTR lpCaption, UINT uType)
{
	void* callerAddress = _ReturnAddress();
	XMsg("WaitForSingleObject called, Delay:%s,%s,%X,%X", lpText, lpCaption, (DWORD)callerAddress, (DWORD)callerAddress - g_qwModuleBaseAddr);
	return fpMessageBoxA(hWnd, lpText, lpCaption, uType);
}



typedef DWORD(CALLBACK* NTTERMINATEPROCESS)(HANDLE, UINT);
NTTERMINATEPROCESS NtTerminateProcess;

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
					 )
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
	{
		XMsg(L"[LEGEND<B>] Agent DLL is loaded~~~");
		/*
		TCHAR tszTempPath[MAX_PATH] = { 0, };
		GetTempPath(MAX_PATH, tszTempPath);
		_tcscat_s(tszTempPath, GD_OUR_ENGINE_CONCEAL_DLL_NAME);
		HMODULE hModule = LoadLibrary(tszTempPath);
		if (!hModule)
		{
			HMODULE hNtdll = NULL;
			hNtdll = LoadLibrary(L"ntdll.dll");
			NtTerminateProcess = (NTTERMINATEPROCESS)GetProcAddress(hNtdll, "NtTerminateProcess");
			HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, GetCurrentProcessId());
			if (hProcess)
				NtTerminateProcess(hProcess, 1);
			CloseHandle(hProcess);
		}*/

		HANDLE hProcess = GetCurrentProcess();
		HMODULE hMods[1024]; // Array to store module handles
		DWORD cbNeeded;      // Bytes returned by EnumProcessModules

		DWORD dwModAddress[1024] = { 0 };
		TCHAR szModNames[200][MAX_PATH] = { 0, };
		int nCount = 0;

		if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
			for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++) {
				TCHAR szModName[MAX_PATH];
				if (GetModuleFileNameEx(hProcess, hMods[i], szModName, sizeof(szModName) / sizeof(TCHAR))) {
					dwModAddress[i] = (DWORD)hMods[i];
					wcscpy_s(szModNames[i], szModName);
					nCount++;
				}
			}
		}

		TCHAR tszTemp[MAX_PATH] = {0,};
		for (int i = 0;i < nCount - 1; i++)
		{
			for (int j = i + 1; j < nCount; j++)
			{
				if (dwModAddress[i] > dwModAddress[j])
				{
					DWORD dwTemp = dwModAddress[i];
					dwModAddress[i] = dwModAddress[j];
					dwModAddress[j] = dwTemp;

					memset(tszTemp, 0, sizeof(tszTemp));
					wcscpy_s(tszTemp, szModNames[i]);
					memset(szModNames[i], 0, sizeof(szModNames[i]));
					wcscpy_s(szModNames[i], szModNames[j]);
					memset(szModNames[j], 0, sizeof(szModNames[j]));
					wcscpy_s(szModNames[j], tszTemp);
				}
			}
		}

		for (int i = 0;i < nCount; i++)
		{
			XMsg(L"%s -> %X", szModNames[i], dwModAddress[i]);
		}

		CloseHandle(hProcess); // Close the process handle

		g_qwModuleBaseAddr = (DWORD)GetModuleHandle(NULL);
		g_hMyProc = GetCurrentProcess();
		XMsg(L"BaseAddr:%X", g_qwModuleBaseAddr);

		if (MH_Initialize() != MH_OK)
		{
			// Handle initialization error
			return 1;
		}

		// Create the hook for MessageBoxW
		// MH_CreateHook takes:
		// 1. A pointer to the target function (MessageBoxW)
		// 2. A pointer to the detour function (DetourMessageBoxW)
		// 3. A pointer to store the original function's address (reinterpret_cast<LPVOID*>(&fpMessageBoxW))
		if (MH_CreateHook(&CreateProcessW, &DetourCreateProcessW,
			reinterpret_cast<LPVOID*>(&fpOrgCreateProcessW)) != MH_OK)
		{
			XMsg(L"CreateHook Failed1");
			// Handle hook creation error
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook(&CreateProcessW) != MH_OK)
		{
			// Handle hook enabling error
			XMsg(L"EnableHook Failed1");
			MH_Uninitialize();
			return 1;
		}

		// Call MessageBoxW - this will now execute DetourMessageBoxW

		// Disable the hook (optional)
		//MH_DisableHook(&CreateProcessW);

		if (MH_CreateHook(&ShellExecuteW, &DetourShellExecuteW,
			reinterpret_cast<LPVOID*>(&fpShellExecuteW)) != MH_OK)
		{
			XMsg(L"CreateHook Failed2");
			// Handle hook creation error
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook(&ShellExecuteW) != MH_OK)
		{
			// Handle hook enabling error
			XMsg(L"EnableHook Failed2");
			MH_Uninitialize();
			return 1;
		}

		/*if (MH_CreateHook(&WaitForSingleObject, &DetourWaitForSingleObject,
			reinterpret_cast<LPVOID*>(&fpWaitForSingleObject)) != MH_OK)
		{
			// Handle hook creation error
			XMsg(L"CreateHook Failed3");
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook(&WaitForSingleObject) != MH_OK)
		{
			// Handle hook enabling error
			XMsg(L"EnableHook Failed3");
			MH_Uninitialize();
			return 1;
		}*/
		// Call MessageBoxW - this will now execute DetourMessageBoxW

		// Disable the hook (optional)
		//MH_DisableHook(&ShellExecuteW);


		/*if (MH_CreateHook(&CreateProcessAsUserW, &DetourCreateProcessAsUserW,
			reinterpret_cast<LPVOID*>(&fpCreateProcessAsUserW)) != MH_OK)
		{
			// Handle hook creation error
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook(&CreateProcessAsUserW) != MH_OK)
		{
			// Handle hook enabling error
			MH_Uninitialize();
			return 1;
		}

		// Call MessageBoxW - this will now execute DetourMessageBoxW

		// Disable the hook (optional)
		MH_DisableHook(&CreateProcessAsUserW);*/

		/*if (MH_CreateHook((LPVOID)(g_qwModuleBaseAddr + 0x3538330), &DetourParam1Func,
			reinterpret_cast<LPVOID*>(&fpParam1Func)) != MH_OK)
		{
			// Handle hook creation error
			XMsg(L"Hook Failed4");
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook((LPVOID)(g_qwModuleBaseAddr + 0x3538330)) != MH_OK)
		{
			// Handle hook enabling error
			XMsg(L"EnableHook Failed4");
			MH_Uninitialize();
			return 1;
		}*/

		/*DWORD dwBinding = (DWORD)GetModuleHandle(L"ffi_bindings.node");
		XMsg(L"Binding:%X", dwBinding);*/

		/*DWORD dwOldProtect;
		DWORD dwRealWriteAddress = g_qwModuleBaseAddr + 0x9A08C0;
		ViewHexData((void*)dwRealWriteAddress, 100);
		XMsg(L"[LEGEND<E>] Real Write memory Address %X", dwRealWriteAddress);

		if (VirtualProtect((LPVOID)dwRealWriteAddress, 1, PAGE_EXECUTE_READWRITE, &dwOldProtect) == NULL)
			break;

		if (!IsBadWritePtr((void*)dwRealWriteAddress, 1))
		{
			__BYTE(dwRealWriteAddress) = 0xC2;
			//__BYTE(dwRealWriteAddress + 1) = 0x8;
			//__BYTE(dwRealWriteAddress + 2) = 0;
		}

		VirtualProtect((LPVOID)dwRealWriteAddress, 1, dwOldProtect, NULL);
		ViewHexData((void*)dwRealWriteAddress, 100);*/

		/*if (MH_CreateHook((LPVOID)(g_qwModuleBaseAddr + 0x1B05C90), &DetourParam3Func,
		//if (MH_CreateHook((LPVOID)(dwBinding + 0x6F10), &DetourParam2Func,
		//if (MH_CreateHook(&PeekNamedPipe, &DetourPeekNamedPipe,
			//reinterpret_cast<LPVOID*>(&fpPeekNamedPipe)) != MH_OK)
			reinterpret_cast<LPVOID*>(&fpParam3Func)) != MH_OK)
		{
			// Handle hook creation error
			XMsg(L"Hook Failed4");
			MH_Uninitialize();
			return 1;
		}

		// Enable the hook
		if (MH_EnableHook((LPVOID)(g_qwModuleBaseAddr + 0x1B05C90)) != MH_OK)
		{
			// Handle hook enabling error
			XMsg(L"EnableHook Failed4");
			MH_Uninitialize();
			return 1;
		}*/

		// Call MessageBoxW - this will now execute DetourMessageBoxW

		// Disable the hook (optional)
		//MH_DisableHook((LPVOID)(g_qwModuleBaseAddr + 0x38F28B0));



		// Uninitialize MinHook
		//MH_Uninitialize();
	}
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
	{
		//OutputDebugString(L"[LIN] WinlicenseSKD32 unloaded");
	}
		break;
	}
	return TRUE;
}