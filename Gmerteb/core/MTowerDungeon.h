#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CMTowerDungeon : public CDungeon
{
public:
	CMTowerDungeon();
	~CMTowerDungeon();

public:
	BOOL IsOpenEnterWindow();
	void OpenDungeon();

	BOOL IsInDungeon();
	BOOL IsEnterableState();
	void EnterDungeon();
	BOOL IsHuntFinish();
	void CloseDungeon();

	void Finish();

private:
	UINT_PTR GetMTowerDungeonField();
};

extern CMTowerDungeon g_MTowerDungeon;