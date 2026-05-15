#pragma once

#include "../../../common/define.h"

enum E_MonsterPark_Dungeon_Status
{
	EMPDS_Decide,
	EMPDS_Open,
	EMPDS_Enter,
	EMPDS_Finish
};

class CAutoMPark
{
public:
	CAutoMPark();
	~CAutoMPark();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwMTowerCount);
	BOOL OnProc();

private:
	E_MonsterPark_Dungeon_Status	m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
};

extern CAutoMPark g_AutoMPark;