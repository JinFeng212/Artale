#pragma once
#include "../../common/define.h"
#include "dungeon.h"

enum E_CoreType
{
	e_CoreType_Exp,
	e_CoreType_Coin,
	e_CoreType_Monster,
	e_CoreType_Boss,
	e_CoreType_Num,
};

class CEvolvingSystem : public CDungeon
{
public:
	CEvolvingSystem();
	~CEvolvingSystem();

public:
	BOOL IsOpenEnterWindow();
	UINT_PTR GetEvolvingSystemEnterPopup();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();

	void OpenDungeon();
	void OpenEnterPopup();
	void CloseDungeon();
	void AutoSelectCore();
	void SelectCoreType(E_CoreType nCoreType);
	void EnterDungeon(BOOL bExp, BOOL bCoin, BOOL bMonster, BOOL bBoss);
	void ExitDungeon();

private:
	UINT_PTR GetEvolvingSystemField();
	UINT_PTR GetEvolvingSystemControl();
	UINT_PTR GetEvolvingSystemSlotTree();
	UINT_PTR GetCoreInfo();
};

extern CEvolvingSystem g_EvolvingSystem;