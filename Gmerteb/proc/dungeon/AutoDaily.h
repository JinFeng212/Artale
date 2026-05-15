#pragma once

#include "../../../common/define.h"

enum E_Daily_Dungeon_Status
{
	EDDS_Decide,
	EDDS_Open,
	EDDS_SetBoss,
	EDDS_Enter,
	EDDS_Retry,
	EDDS_Finish,
};

class CAutoDaily
{
public:
	CAutoDaily();
	~CAutoDaily();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwDailyCount);
	BOOL OnProc();

private:
	E_Daily_Dungeon_Status	m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
};

extern CAutoDaily g_AutoDaily;