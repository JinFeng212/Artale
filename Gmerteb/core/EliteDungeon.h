#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CEliteDungeon : public CDungeon
{
public:
	CEliteDungeon();
	~CEliteDungeon();

public:
	BOOL IsOpenEnterWindow();
	void CloseDungeonEnter();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();
	BOOL IsEnterConfirm();
	BOOL IsBossWarning();

	void OpenDungeon();
	BOOL SelectDifficulty(E_EliteDifficulty nDifficulty);
	BOOL SelectLevel(DWORD dwLevel, BOOL bFirstTime);
	void CreateWaitRoom();
	void EnterWaitRoom();
	void EnterConfirm();
	void StartDungeonInWaitRoom();
	void Retry();
	void Revive();
	void Finish();
	void Return();

private:
	UINT_PTR GetEliteDungeonField();
	UINT_PTR GetEliteDungeonRewardField();
	UINT_PTR GetEliteDungeonControl();
};

extern CEliteDungeon g_EliteDungeon;