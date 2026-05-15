#pragma once

#include "../../../common/define.h"

enum E_AdventureYard_Status
{
	EAYS_Decide,
	EAYS_Open,
	EAYS_Enter,
	EAYS_Finish,
};

class CAutoYard
{
public:
	CAutoYard();
	~CAutoYard();

public:
	void InitStatus(BOOL bInitCount);
	BOOL IsEnterable(DWORD dwDailyCount);
	BOOL OnProc();

private:
	E_AdventureYard_Status	m_nStatus;
	BOOL m_bEnterDungeon;
};

extern CAutoYard g_AutoYard;