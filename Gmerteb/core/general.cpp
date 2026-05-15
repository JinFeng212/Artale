#include "stdafx.h"
#include "../../common/globalvariable.h"
#include "../../common/define.h"
#include "../../common/SF_StrConv.h"
#include "general.h"
#include "asmfunc.h"
#include "../AutoManager.h"
#include <TlHelp32.h>

// cgm 1229
// 408AE0


HWND GetGameWnd(BOOL bFrameWnd/*=FALSE*/)
{
	DWORD dwProcessId;
	HWND hWnd;
	DWORD dwPID;
	char szClassName[] = "UnityWndClass";

	dwPID = GetCurrentProcessId();
	for (hWnd = FindWindowA(szClassName, NULL); hWnd; hWnd = FindWindowExA(0, hWnd, szClassName, NULL))
	{
		dwProcessId = 0;
		GetWindowThreadProcessId(hWnd, &dwProcessId);
		WCHAR wszName[MAX_PATH] = { 0, };
		::GetWindowText(hWnd, wszName, MAX_PATH);
		if (wcscmp(wszName, L"MapleStoryM") != 0) continue;
		if (dwProcessId == dwPID)
		{
			break;
		}
	}
	return hWnd;
}

void ClickScreenWithPos(HWND hGameWnd, int nPosX, int nPoxY)
{
	HWND hWndOrg = ::GetForegroundWindow();
	::SetForegroundWindow(hGameWnd);
	::SetFocus(hGameWnd);
	XMsg(L"[purpleloginInput] ClickScreenWithPos(HWND hGameWnd, int nPosX, int nPoxY===================");
	GetCursorPos(&g_ptMouseOriginalPos);
	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);
	/*POINT winL2M;
	winL2M = GetViewportSize();*/
	int nHeight = rtL2M.bottom - rtL2M.top;
	int nWidth = rtL2M.right - rtL2M.left;
	XMsg(L"mHeight : %d, wWidth : %d", nHeight, nWidth);
	if (nHeight <= 0 || nWidth <= 0)
		return;
	int x_pos = nPosX * nWidth / 1600 + rtL2M.left;
	int y_pos = nPoxY * nHeight / 900 + rtL2M.top;
	XMsg(L"x_pos : %d, y_pos : %d", x_pos, y_pos);
	SetCursorPos(x_pos, y_pos);
	mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
	mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

	/*if (hWndOrg)
	{
	::SetForegroundWindow(hWndOrg);
	::SetFocus(hWndOrg);
	}*/
	g_qwMouseClickedTime = GetTickCount64();
	//SetCursorPos(orgPos.x, orgPos.y);

}

int GetGameString(UINT_PTR qwStrObj, WCHAR* wszString, int nMaxLen)
{
	int nLen = 0;

	if (!IsBadReadPtr((void*)qwStrObj, 8))
	{
		UINT_PTR qwBuffTmp = __DWORD64(qwStrObj);
		if (qwBuffTmp && !IsBadReadPtr((void*)(qwBuffTmp + 0x28), 8))
		{
			UINT_PTR qwBuff = __DWORD64(qwBuffTmp + 0x28);
			if (qwBuff && !IsBadStringPtrW((LPCWSTR)qwBuff, nMaxLen))
			{
				wcscpy(wszString, (WCHAR*)qwBuff);
				nLen = (int)wcslen(wszString);
			}
		}
	}
	return nLen;
}

void SendKeyEventToWnd(HWND hGameWnd, WORD wKeyEvent, BYTE byKeyCode)
{
	HWND hOrgWnd = ::GetForegroundWindow();
	::SetForegroundWindow(hGameWnd);
	::SetFocus(hGameWnd);
	XMsg(L"[purpleloginInput]SendKeyEventToWnd(HWND hGameWnd, WORD wKeyEvent, BYTE byKeyCode)");
	::keybd_event(byKeyCode, 0, wKeyEvent, 0);
	/*if (hOrgWnd)
	{
		::SetForegroundWindow(hOrgWnd);
		::SetFocus(hOrgWnd);
	}*/
}

HANDLE FindProcessHandle(LPCTSTR wszProcessName)
{
	HANDLE hFind = 0;
	HANDLE hSnapShot = INVALID_HANDLE_VALUE;
	PROCESSENTRY32 pe;

	// Get the snapshot of the system
	pe.dwSize = sizeof(PROCESSENTRY32); // 296d (128h)
	hSnapShot = CreateToolhelp32Snapshot(TH32CS_SNAPALL, NULL); // ProcessID = 0
	if (hSnapShot == INVALID_HANDLE_VALUE)
	{
		XMsg(L"Can not get snapshot");
		return hFind;
	}
	if (!Process32First(hSnapShot, &pe))
	{
		XMsg(L"Error Process32First");
		CloseHandle(hSnapShot);
	}
	do
	{
		if (!_tcsicmp(wszProcessName, pe.szExeFile))
		{
			HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe.th32ProcessID);
			DWORD dwPriorityClass;
			if (hProcess)
			{
				dwPriorityClass = GetPriorityClass(hProcess);
				if (!dwPriorityClass)
				{
					continue;
				}
				hFind = hProcess;
				break;
			}
			CloseHandle(hProcess);
			continue;
		}
	} while (Process32Next(hSnapShot, &pe));

	CloseHandle(hSnapShot);

	return hFind;
}

void SetForegroundWindowForce(HWND hWnd)
{
#if 1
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
	::SetFocus(hWnd);
	::BringWindowToTop(hWnd);
	if (!::AttachThreadInput(Strange, My, FALSE))
	{
		//ASSERT(0);
		return;
	}
#else
	::SetForegroundWindow(hWnd);
	::SetFocus(hWnd);
#endif
}


/// JH //////////////////////////////////////////////////////////////////////////

void sendKeyToGame(DWORD KeyCode)
{
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYDOWN, KeyCode, 0x001C0001);
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYUP, KeyCode, 0x001C0001);
}

void sendKeyDownToGame(DWORD KeyCode)
{
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYDOWN, KeyCode, 0x001C0001);
}

void sendKeyupToGame(DWORD KeyCode)
{
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYUP, KeyCode, 0x001C0001);
}

void sendKeyCharToGame(DWORD KeyCode)
{
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_CHAR, KeyCode, 0x001C0001);
}



void SendGameCursor(int nX, int nY, int nDouble/*=0*/)
{
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	SetForegroundWindowForce(hGameWnd);

	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);

	int nWidth = rtL2M.right - rtL2M.left;
	int nHeight = rtL2M.bottom - rtL2M.top;

	if (nWidth > 0)
	{
		nX = nX * nWidth / DEFAULT_WND_WIDTH;
		//nY = (nY - 25) * nHeight / DEFAULT_WND_HEIGHT + 25;
		nY = nY * nHeight / 745;
	}

	nX = nX + rtL2M.left;
	nY = nY + rtL2M.top;

	::SetCursorPos(nX, nY);
}

void SetClickThread(DWORD dwX1, DWORD dwY1, DWORD dwX2, DWORD dwY2, BOOL bRight/* = FALSE*/)
{
	g_dwMouseX1 = dwX1;
	g_dwMouseX2 = dwX2;
	g_dwMouseY1 = dwY1;
	g_dwMouseY2 = dwY2;
	g_bRightClick = bRight;
}
void SendSetCursor(int nX, int nY, int nDouble)
{
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	SetForegroundWindowForce(hGameWnd);

	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);

	int nWidth = rtL2M.right - rtL2M.left;
	int nHeight = rtL2M.bottom - rtL2M.top;

	XMsg(L"Window Size:%d,%d, %d, %d, [%d, %d]", rtL2M.left, rtL2M.top, rtL2M.right, rtL2M.bottom, nWidth, nHeight);
	XMsg(L"Window ClickPos Before:%d,%d", nX, nY);

	if (nWidth > 0)
	{
		nX = nX * nWidth / DEFAULT_WND_WIDTH;
		//nY = (nY - 25) * nHeight / DEFAULT_WND_HEIGHT + 25;
		nY = nY * nHeight / 745;
	}
	XMsg(L"Window ClickPos After:%d,%d", nX, nY);

	nX = nX + rtL2M.left;
	nY = nY + rtL2M.top;

	::SetCursorPos(nX, nY);

/*
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_LBUTTONUP, MK_LBUTTON, MAKELPARAM(nX, nY));
	::SendMessage(g_AutoManager.m_hGameMainWnd, WM_CAPTURECHANGED, 0, 0);*/
}

void SendMouseClick(int nX, int nY, int nDouble/*=0*/)
{
#if 1
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	SetForegroundWindowForce(hGameWnd);

	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);

	int nWidth = rtL2M.right - rtL2M.left;
	int nHeight = rtL2M.bottom - rtL2M.top;

	XMsg(L"Window Size:%d,%d, %d, %d, [%d, %d]", rtL2M.left, rtL2M.top, rtL2M.right, rtL2M.bottom, nWidth, nHeight);
	XMsg(L"Window ClickPos Before:%d,%d", nX, nY);

	if (nWidth > 0)
	{
		nX = nX * nWidth / DEFAULT_WND_WIDTH;
		//nY = (nY - 25) * nHeight / DEFAULT_WND_HEIGHT + 25;
		nY = nY  * nHeight / 745;
	}
	XMsg(L"Window ClickPos After:%d,%d", nX, nY);

	nX = nX + rtL2M.left;
	nY = nY + rtL2M.top;

	::SetCursorPos(nX, nY);

	POINT screenPoint;
	screenPoint.x = nX;
	screenPoint.y = nY;

	HWND hwnd1 = ::WindowFromPoint(screenPoint);
	XMsg(L"Window:%lld", (DWORD64)hwnd1);

	if (hwnd1)
	{
		XMsg(L"Click %d %d", nX, nY);
		int lParam = MAKELPARAM(screenPoint.x, screenPoint.y);
		if (nDouble)
		{
			::PostMessage(hwnd1, WM_RBUTTONDOWN, 0, lParam);
			::PostMessage(hwnd1, WM_RBUTTONUP, 0, lParam);
		}
		else
		{
			::PostMessage(hwnd1, WM_LBUTTONDOWN, 0, lParam);
			::PostMessage(hwnd1, WM_LBUTTONUP, 0, lParam);
		}
	}
#endif

#if 0
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;

	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);
	XMsg(L"Window Size:%d,%d", rtL2M.left, rtL2M.top);
	nX = nX + rtL2M.left;
	nY = nY + rtL2M.top;

	POINT screenPoint;
	screenPoint.x = nX;
	screenPoint.y = nY;

	HWND hwnd1 = ::WindowFromPoint(screenPoint);
	XMsg(L"Window:%lld", (DWORD64)hwnd1);

	if (hwnd1)
	{
		XMsg(L"Click %d %d", nX, nY);
		int lParam = MAKELPARAM(screenPoint.x, screenPoint.y);

		::PostMessage(hwnd1, WM_LBUTTONDOWN, 0, lParam);
		::PostMessage(hwnd1, WM_LBUTTONUP, 0, lParam);
	}
#endif
}

void SendCenterClick()
{
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	RECT rtL2M;
	::GetWindowRect(hGameWnd, &rtL2M);
	XMsg(L"Window Size:%d,%d", rtL2M.left, rtL2M.top);
	int nX = rtL2M.left + (rtL2M.right - rtL2M.left) / 2;
	int nY = rtL2M.top + (rtL2M.bottom - rtL2M.top) / 2;

	POINT screenPoint;
	screenPoint.x = nX;
	screenPoint.y = nY;

	HWND hwnd1 = ::WindowFromPoint(screenPoint);
	XMsg(L"Window:%lld", (DWORD64)hwnd1);

	if (hwnd1)
	{
		XMsg(L"Click %d %d", nX, nY);
		int lParam = MAKELPARAM(screenPoint.x, screenPoint.y);

		::PostMessage(hwnd1, WM_LBUTTONDOWN, 0, lParam);
		::PostMessage(hwnd1, WM_LBUTTONUP, 0, lParam);
	}
}



void sendCombineKeyToGame(DWORD KeyCode1, DWORD KeyCode2)
{
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYDOWN, KeyCode1, 0x001C0001);
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYDOWN, KeyCode2, 0x001C0001);
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYUP, KeyCode2, 0x001C0001);
	::PostMessage(g_AutoManager.m_hGameMainWnd, WM_KEYUP, KeyCode1, 0x001C0001);
}


DWORD GetRGBColorValue(POINT curPoint)
{
	HDC hDC = ::GetDC(NULL); //获取屏幕DC 
	COLORREF clr = ::GetPixel(hDC, curPoint.x, curPoint.y);
	//XMsg(L"(%d %d)    BGR %X", curPoint.x, curPoint.y, clr);
	::ReleaseDC(NULL, hDC);
	return clr;
}

BOOL IsSameColor(DWORD dwColor1, DWORD dwColor2, DWORD delta)
{
	if (abs(LOBYTE(dwColor1) - LOBYTE(dwColor2)) > (int)delta) return FALSE;  //R
	if (abs(LOBYTE(((WORD)(dwColor1)) >> 8) - LOBYTE(((WORD)(dwColor2)) >> 8)) > (int)delta) return FALSE;  //G
	if (abs(LOBYTE(dwColor1 >> 16) - LOBYTE(dwColor2 >> 16)) > (int)delta) return FALSE;   //B
	return TRUE;
}


BOOL IsColorConditionOK(POINT curPoint, DWORD dwConfColor, DWORD delta)
{
	DWORD dwCurColor = GetRGBColorValue(curPoint);
	//XMsg(L"dwCurColor %X", dwCurColor);
	return IsSameColor(dwCurColor, dwConfColor, delta);
}

DWORD Loa_GetRGBColorValue(int nX, int nY)
{
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	//SetForegroundWindowForce(hGameWnd);

	RECT rtLA;
	::GetWindowRect(hGameWnd, &rtLA);

	POINT pTest;
	pTest.x = LONG(rtLA.left + nX); // OK
	pTest.y = LONG(rtLA.top + nY);

	DWORD dwColor1 = GetRGBColorValue(pTest);
	return dwColor1;
}

BOOL Loa_IsColorConditionOK(int nX, int nY, DWORD dwConfColor, DWORD delta)
{
	HWND hGameWnd = g_AutoManager.m_hGameMainWnd;
	//SetForegroundWindowForce(hGameWnd);

	RECT rtLA;
	::GetWindowRect(hGameWnd, &rtLA);

	POINT pTest;
	pTest.x = LONG(rtLA.left + nX); // OK
	pTest.y = LONG(rtLA.top + nY);

	return IsColorConditionOK(pTest, dwConfColor, delta);
}

WCHAR wszNPCList[MAX_PATH] = { 0, };
DWORD64 aryNPCHandle[MAX_PATH] = { 0, };
int		aryNPCIndex[MAX_PATH] = { 0, };

void MakeVirtualKeyParam(DWORD* a1, int nType, BYTE byKey)
{
	DWORD* v4; // [rsp+40h] [rbp+8h]

	v4 = a1;
	*a1 = *a1 & 0xFFFF0000 | 1;
	*v4 = ((MapVirtualKeyW(byKey, 0) & 0xFF) << 16) | *v4 & 0xFF00FFFF;
	*v4 = ((byKey == 13) << 24) | *v4 & 0xFEFFFFFF;
	v4[1] &= 0xFFFFFF00;
	if (nType == 0x101)
	{
		v4[1] &= 0xFFFFFEFF;
		v4[1] |= 0x200u;
		v4[1] |= 0x400u;
	}
	else
	{
		v4[1] &= 0xFFFFFEFF;
		v4[1] &= 0xFFFFFDFF;
		v4[1] &= 0xFFFFFBFF;
	}
}



tm GetTMStructFromSYSTEMTIME(_SYSTEMTIME stsysTime)
{
	tm stTm;
	stTm.tm_year = (int)stsysTime.wYear - 1900;
	stTm.tm_mon = (int)stsysTime.wMonth - 1;
	stTm.tm_mday = (int)stsysTime.wDay;
	stTm.tm_hour = (int)stsysTime.wHour;
	stTm.tm_min = (int)stsysTime.wMinute;
	stTm.tm_sec = (int)stsysTime.wSecond;
	stTm.tm_wday = (int)stsysTime.wDayOfWeek;

	return stTm;
}

BOOL IsInvalidTM(tm* pTM)
{
	if (!pTM) return TRUE;
	tm tt;
	memset(&tt, 0, sizeof(tt));
	if (!memcmp(&tt, pTM, sizeof(tt))) return TRUE;
	return FALSE;
}

int GetCurDays()
{
	tm nt = GetCurrentTM();
	if (IsInvalidTM(&nt))
	{
		return 7;
	}
	return nt.tm_wday;
}

BOOL IsTimeBetweenTwoThreshole(int nTime1, int nTime2)
{
	if (nTime1 < 0 || nTime1 > 24) return FALSE;
	if (nTime2 < 0 || nTime2 > 24) return FALSE;
	tm nt = GetCurrentTM();
	if (nTime1 < nTime2 && nt.tm_hour >= nTime1 && nt.tm_hour < nTime2)
	{
		return TRUE;
	}
	if (nTime1 > nTime2)
	{
		nTime2 += 24;
		if (nt.tm_hour < nTime1)
			nt.tm_hour += 24;
		if (nt.tm_hour >= nTime1 && nt.tm_hour < nTime2)
			return TRUE;
	}

	return FALSE;
}

BOOL IsTimePassedTK(QWORD dwReservationTk)
{
	QWORD dwNowTk = GetTickCount64();
	if (dwNowTk >= dwReservationTk)
		return TRUE;
	else if (dwReservationTk - dwNowTk > 0xF0000000)
		return TRUE;
	return FALSE;
}

BOOL IsValidTK(QWORD dwReservationTk, QWORD dwMaxMin)
{
	QWORD dwNowTk = GetTickCount64();

	/*if (dwReservationTk < dwNowTk - dwMaxMin * 60 * 1000)
		return FALSE;*/
	if (dwReservationTk > dwNowTk + dwMaxMin * 60 * 1000)
		return FALSE;

	return TRUE;
}


int nMonthDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
int nMonthDaysYun[12] = { 31,29,31,30,31,30,31,31,30,31,30,31 };

tm GetCurrentTM()
{
	_SYSTEMTIME stUTCTime;
	GetSystemTime(&stUTCTime); // UTC   Greenwich Time

	tm twTm = GetTMStructFromSYSTEMTIME(stUTCTime);

	if (twTm.tm_hour + GMT >= 24)
	{
		twTm.tm_wday = (twTm.tm_wday + 1) % 7;
		if ((nMonthDays[twTm.tm_mon] == twTm.tm_mday) && (twTm.tm_year % 4)
			|| (nMonthDaysYun[twTm.tm_mon] == twTm.tm_mday) && !(twTm.tm_year % 4))
		{
			//殖曖 葆雖虞 陳
			if (twTm.tm_mon == 11 && twTm.tm_mday == 31)
			{
				//12錯 31橾
				twTm.tm_mon = 0;
				twTm.tm_year++;
			}
			else
			{
				twTm.tm_mon++;
			}
			twTm.tm_mday = 1;
		}
		else
			twTm.tm_mday++;
	}
	twTm.tm_hour = (twTm.tm_hour + GMT) % 24;

	return twTm;
}

BOOL IsPassedCertifiedTime(int nHour, int nIdx)
{
	static tm s_LastTime[10];
	static BOOL s_bChecked[10] = { FALSE, };
	if (nHour < 0 || nHour > 24) return FALSE;
	tm nt = GetCurrentTM();
	BOOL bRet = FALSE;
	if (nt.tm_mday != s_LastTime[nIdx].tm_mday)
		s_bChecked[nIdx] = FALSE;
	if (!s_bChecked[nIdx] && nt.tm_hour == nHour)
	{
		s_bChecked[nIdx] = TRUE;
		bRet = TRUE;
	}

	s_LastTime[nIdx] = nt;
	return bRet;
}

BOOL GetFileCachePath(TCHAR* tszPath)
{
	TCHAR tszCurPath[MAX_PATH] = { 0, };
	GetModuleFileName(NULL, tszCurPath, MAX_PATH);
	TCHAR* tszEnd = wcsrchr(tszCurPath, L'\\');
	if (tszEnd != NULL)
		*(tszEnd + 1) = L'\0';
	wcscat(tszCurPath, L"FileCache\\");
	wcscpy(tszPath, tszCurPath);
	return TRUE;
}

void SimulateLeftClick(int x, int y)
{
	double fScreenWidth = ::GetSystemMetrics(SM_CXSCREEN) - 1;
	double fScreenHeight = ::GetSystemMetrics(SM_CYSCREEN) - 1;
	double fx = x * (65535.0f / fScreenWidth);
	double fy = y * (65535.0f / fScreenHeight);
	// Mouse down
	INPUT  Input = { 0 };
	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
	Input.mi.dx = fx;
	Input.mi.dy = fy;
	SendInput(1, &Input, sizeof(INPUT));
	::ZeroMemory(&Input, sizeof(INPUT));
	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	::SendInput(1, &Input, sizeof(INPUT));
	::ZeroMemory(&Input, sizeof(INPUT));
	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	::SendInput(1, &Input, sizeof(INPUT));
}

QWORD CallNoParamFunc(QWORD dwFuncAddr)
{
	return FnCallwithoutParam(dwFuncAddr);
}

QWORD CallParam1Func(QWORD dwFuncAddr, QWORD dwParameter1)
{
	return FnCallwith1Param(dwParameter1, dwFuncAddr);
}

QWORD CallParam1FuncCall(QWORD dwFuncAddr, QWORD dwParameter1)
{
	return FnCallwith1ParamCall(dwParameter1, dwFuncAddr);
}

QWORD CallParam2Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2)
{
	return FnCallwith2ParamJmp(dwParameter1, dwParameter2, dwFuncAddr);
}

QWORD CallParam3Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3)
{
	return FnCallwith3ParamJmp(dwParameter1, dwParameter2, dwParameter3, dwFuncAddr);
}

QWORD CallParam4Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4)
{
	return FnCallwith4Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwFuncAddr);
}

QWORD CallParam5Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5)
{
	return FnCallwith5Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwParameter5, dwFuncAddr);
}

QWORD CallParam6Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6)
{
	return FnCallwith6Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwParameter5, dwParameter6, dwFuncAddr);
}

QWORD CallParam7Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7)
{
	return FnCallwith7Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwParameter5, dwParameter6, dwParameter7, dwFuncAddr);
}

QWORD CallParam8Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7, QWORD dwParameter8)
{
	return FnCallwith8Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwParameter5, dwParameter6, dwParameter7, dwParameter8, dwFuncAddr);
}

QWORD CallParam9Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7, QWORD dwParameter8, QWORD dwParameter9)
{
	return FnCallwith9Param(dwParameter1, dwParameter2, dwParameter3, dwParameter4, dwParameter5, dwParameter6, dwParameter7, dwParameter8, dwParameter9, dwFuncAddr);
}