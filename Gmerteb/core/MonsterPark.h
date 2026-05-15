#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CMonsterPark : public CDungeon
{
public:
	CMonsterPark();
	~CMonsterPark();

public:
	BOOL IsOpenEnterWindow();
	void OpenDungeon();

	BOOL IsInDungeon();
	UINT_PTR GetEnterPopup();
	void ConfirmEnterDungeon();
	BOOL IsEnterableState();
	void EnterDungeon();
	void SelectDungeonLevel(int nIndex);

	BOOL IsHuntFinish();
	void CloseDungeon();

	void Finish();
};

extern CMonsterPark g_MonsterPark;