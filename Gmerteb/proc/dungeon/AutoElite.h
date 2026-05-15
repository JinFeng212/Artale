#pragma once

#include "../../../common/define.h"

enum E_Elite_Dungeon_Status
{
	EEDS_Decide,
	EEDS_OpenContents,
	EEDS_OpenDungeon,
	EEDS_EnterWaitRoom,
	EEDS_WaitRoom,
	EEDS_EnterConfirm,
	EEDS_EnterDungeon,
	EEDS_Hunt,
	EEDS_Revive,
	EEDS_Retry,
	EEDS_Finish,
};

class CAutoElite
{
public:
	CAutoElite();
	~CAutoElite();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwEliteCount);
	BOOL OnProc();

private:
	E_Elite_Dungeon_Status m_nStatus;
	DWORD	m_dwEnterCount;
	BOOL	m_bEnterDungeon;
	BOOL	m_bFirstEnterTime;
};

extern CAutoElite g_AutoElite;