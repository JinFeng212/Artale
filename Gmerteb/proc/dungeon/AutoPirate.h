#pragma once

#include "../../../common/define.h"

enum E_Quest_Dungeon_Status
{
	EQDS_Decide,
	EQDS_OpenDungeon,
	EQDS_EnterWaitRoom,
	EQDS_EnterDungeon,
	EQDS_MovePotal,
	EQDS_MoveStage,
	EQDS_Reward,
	EQDS_CloseResult,
	EQDS_CloseDungeon,
	EQDS_Finish
};

class CAutoPirate
{
public:
	CAutoPirate();
	~CAutoPirate();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwPirateCount);
	BOOL OnProc();

private:
	E_Quest_Dungeon_Status m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
	DWORD m_dwRepeatCount;
};

extern CAutoPirate g_AutoPirate;