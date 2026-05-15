#pragma once

#include "../../../common/define.h"

enum E_Monster_Hunt_Status
{
	EMHS_Decide,
	EMHS_OpenDungeon,
	EMHS_CloseDungeon,
	EMHS_EnterWaitRoom,
	EMHS_EnterDungeon,
	EMHS_Revive,
	EMHS_CloseReport,
	EMHS_Finish,
};

class CAutoMonster
{
public:
	CAutoMonster();
	~CAutoMonster();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwMonsterCount);
	BOOL OnProc();

private:
	E_Monster_Hunt_Status m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
};

extern CAutoMonster g_AutoMonster;