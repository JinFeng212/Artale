#pragma once

#include "../../../common/define.h"

enum E_MTower_Dungeon_Status
{
	EMTDS_Decide,
	EMTDS_Open,
	EMTDS_Enter,
	EMTDS_Finish
};

class CAutoMTower
{
public:
	CAutoMTower();
	~CAutoMTower();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwMTowerCount);
	BOOL OnProc();

private:
	E_MTower_Dungeon_Status	m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
};

extern CAutoMTower g_AutoMTower;