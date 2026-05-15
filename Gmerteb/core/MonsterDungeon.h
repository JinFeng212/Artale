#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CMonsterDungeon : public CDungeon
{
public:
	CMonsterDungeon();
	~CMonsterDungeon();

public:
	BOOL IsOpenEnterWindow();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();

	void OpenDungeon();
	void CloseDungeon();
	void EnterWaitRoom();
	void CloseResult();
	void ExitDungeon();

private:
	UINT_PTR GetMonHuntField();
	UINT_PTR GetMonHuntInterfaceField();
	UINT_PTR GetMonHuntInterfaceControl();
};

extern CMonsterDungeon g_MonsterDungeon;