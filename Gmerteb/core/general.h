#pragma once
#include <stdio.h>
#include "../shared.h"

void ClickScreenWithPos(HWND hGameWnd, int nPosX, int nPoxY);

HWND GetGameWnd(BOOL bFrameWnd = FALSE);
int GetGameString(DWORD64 qwStrObj, WCHAR* wszString, int nMaxLen);
void SendKeyEventToWnd(HWND hGameWnd, WORD wKeyEvent, BYTE byKeyCode);
//////////////[    JMI    ]///////////////

void MakeVirtualKeyParam(DWORD *a1, int nType, BYTE byKey);
int		GetCurDays();
BOOL	IsInvalidTM(tm* pTM);

void SetForegroundWindowForce(HWND hWnd);
HANDLE FindProcessHandle(LPCTSTR wszProcessName);
BOOL IsTimeBetweenTwoThreshole(int nTime1, int nTime2);
BOOL IsPassedCertifiedTime(int nHour, int nIdx);
BOOL IsTimePassedTK(QWORD dwReservationTk);
BOOL IsValidTK(QWORD dwReservationTk, QWORD dwMaxMin);
tm		GetCurrentTM();
BOOL GetFileCachePath(TCHAR* tszPath);
void SimulateLeftClick(int x, int y);

QWORD CallNoParamFunc(QWORD dwFuncAddr);
QWORD CallParam1Func(QWORD dwFuncAddr, QWORD dwParameter1);
QWORD CallParam1FuncCall(QWORD dwFuncAddr, QWORD dwParameter1);
QWORD CallParam2Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2);
QWORD CallParam3Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3);
QWORD CallParam4Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4);
QWORD CallParam5Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5);
QWORD CallParam6Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6);
QWORD CallParam7Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7);
QWORD CallParam8Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7, QWORD dwParameter8);
QWORD CallParam9Func(QWORD dwFuncAddr, QWORD dwParameter1, QWORD dwParameter2, QWORD dwParameter3, QWORD dwParameter4, QWORD dwParameter5, QWORD dwParameter6, QWORD dwParameter7, QWORD dwParameter8, QWORD dwParameter9);


void SetClickThread(DWORD dwX1, DWORD dwY1, DWORD dwX2, DWORD dwY2, BOOL bRight = FALSE);

void sendKeyToGame(DWORD KeyCode);
void sendKeyDownToGame(DWORD KeyCode);
void sendKeyupToGame(DWORD KeyCode);
void sendKeyCharToGame(DWORD KeyCode);

void SendMouseClick(int nX, int nY, int nDouble = 0);
void SendSetCursor(int nX, int nY, int nDouble = 0);

void SendCenterClick();

void sendCombineKeyToGame(DWORD KeyCode1, DWORD KeyCode2);


DWORD GetRGBColorValue(POINT curPoint);

BOOL IsSameColor(DWORD dwColor1, DWORD dwColor2, DWORD delta = 0x10);

BOOL IsColorConditionOK(POINT curPoint, DWORD dwConfColor, DWORD delta = 0x10);

DWORD Loa_GetRGBColorValue(int nX, int nY);
BOOL Loa_IsColorConditionOK(int nX, int nY, DWORD dwConfColor, DWORD delta = 0x10);

// void InputLoginInfo(CString inputloginInfo);

void SendGameCursor(int nX, int nY, int nDouble = 0);
