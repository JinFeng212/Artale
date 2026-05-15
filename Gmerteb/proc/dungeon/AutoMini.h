#pragma once

#include "../../../common/define.h"

enum E_Mini_Dungeon_Status
{
	EMDS_Decide,
	EMDS_OpenMini,
	EMDS_ClickContinue,
	EMDS_SelectLevel,
	EMDS_CheckSelected,
	EMDS_SelectTime,
	EMDS_ClickEnter,
	EMDS_ClickConfirm,
	EMDS_ClickRetryConfirm,
	EMDS_Revive,
	EMDS_Retry,
	EMDS_Exit,
	EMDS_Num,
};

class CAutoMini
{
public:
	CAutoMini();
	~CAutoMini();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwMiniCount, DWORD dwMiniTime);
	BOOL OnProc();

private:
	E_Mini_Dungeon_Status	m_nStatus;
	DWORD	m_dwEnterCount;
};

extern CAutoMini g_AutoMini;