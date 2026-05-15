#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CExpTimeDungeon : public CDungeon
{
public:
	CExpTimeDungeon();
	~CExpTimeDungeon();

public:
	BOOL IsRemainTimeExist();


	BOOL IsOpenEnterWindow();
	void OpenDungeon();

	BOOL IsInDungeon();
	BOOL IsEnterableState();
	void EnterDungeon();
	UINT_PTR GetExpTimeDGInterfaceCtrl();
	BOOL IsHuntFinish();
	void CloseDungeon();

	void Finish();
};

extern CExpTimeDungeon g_ExpTimeDungeon;