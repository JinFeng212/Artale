#pragma once
#include "../../common/define.h"

enum E_InitStatus
{
	e_InitStatus_None,
	e_InitStatus_OpenMenu,
	e_InitStatus_OpenMenu1,
	e_InitStatus_OpenMenu2,
	e_InitStatus_CloseMenu,
	e_InitStatus_OpenQuickContents,
	e_InitStatus_CloseQuickContents,
	e_InitStatus_OpenAuction,
	e_InitStatus_CloseAuction,
	e_InitStatus_OpenFeverBuff,
	e_InitStatus_CloseFeverBuff,
};

class CAutoInit
{
public:
	CAutoInit();
	~CAutoInit();

	BOOL IsInitializeFinished();
public:
	void ResetInit(BOOL bDayPass = FALSE);
	void ResetOnlyAuction();
	BOOL OnProc();
	int GetCurStatus() { return (int)m_nStatus; }

private:
	BOOL			m_bInit;
	BOOL			m_bDayPass;
	E_InitStatus	m_nStatus;

	QWORD			m_dwCalcStartTime;
	QWORD			m_dwWaitTimeMiliSecond;
};

extern CAutoInit g_AutoInit;

