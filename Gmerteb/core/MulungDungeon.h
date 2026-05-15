#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CMulungDungeon : public CDungeon
{
public:
	CMulungDungeon();
	~CMulungDungeon();

public:
	BOOL IsOpenEnterWindow();
	void CloseMulungDungeon();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();
	void ExitMulungDungeon();

	void OpenDungeon();
	void OpenMulungDojoEnterPopupNew();
	UINT_PTR GetMulungDojoEnterPopupNew();
	void EnterDungeon();
	void CloseResult();
	void OnMaxTicket();

private:
	UINT_PTR GetMulungDojoField();
	UINT_PTR GetMulungDojoFieldNew();
};

extern CMulungDungeon g_MulungDungeon;