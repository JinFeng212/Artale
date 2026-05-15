#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CDimensionInvade : public CDungeon
{
public:
	CDimensionInvade();
	~CDimensionInvade();

public:
	BOOL IsOpenEnterWindow();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();

	void OpenDungeon();
	void CloseDungeon();
	void CloseResult();
	void ExitDungeon(BOOL bOnResult = FALSE);
	void OnQuickEnter();
	UINT_PTR GetInterfaceField();
	UINT_PTR GetInterfaceControl();
private:
	UINT_PTR GetDimensionInvadeEnterField();
};

extern CDimensionInvade g_DimensionInvade;