#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CAdventureYard : public CDungeon
{
public:
	CAdventureYard();
	~CAdventureYard();

public:
	UINT_PTR GetAdventureYardField();
	UINT_PTR GetAdventureYardCtrl();
	BOOL IsOpenEnterWindow();
	void CloseEnterWindow();
	void OpenDungeon();

	BOOL IsInDungeon();

	void EnterDungeon();
	void Finish();
};

extern CAdventureYard g_AdventureYard;