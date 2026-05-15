#pragma once

#include "../../../common/define.h"

enum E_Cooking_Dungeon_Status
{
	ECDS_Decide,
	ECDS_OpenContents,
	ECDS_Open,
	ECDS_SelectCook,
	ECDS_AcceptReward,
	ECDS_SelIngredient,
	ECDS_OpenReselect,
	ECDS_ConfirmCook,
	ECDS_Enter,
	ECDS_Close,
	ECDS_Finish
};

class CAutoCooking
{
public:
	CAutoCooking();
	~CAutoCooking();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwCookingCount);
	BOOL IsCookingDungeonComplete() { return m_bCookingDungeonCompleted; }
	BOOL OnProc();

private:
	E_Cooking_Dungeon_Status	m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
	BOOL m_bEnterTried;
	int	m_nCookingIndex;
	int m_nCookSelCount;
	int m_nEnterTryCnt;

	BOOL m_bCookingDungeonCompleted;
};

extern CAutoCooking g_AutoCooking;