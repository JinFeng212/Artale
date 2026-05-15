#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CDailyDungeon : public CDungeon
{
public:
	CDailyDungeon();
	~CDailyDungeon();

public:
	BOOL IsOpenEnterWindow();
	void OpenDungeon();

	E_Day_Of_Week GetDungeonType(DWORD dwWeekEndType);

	BOOL IsInDungeon();

	void SetBoss(E_Day_Of_Week nType);
	void SetDifficulty(DWORD dwDifficulty);
	void EnterDungeon();

	void EnterConfirm();
	BOOL IsHuntFinish();

	void Retry();
	void Finish();
	UINT_PTR GetDailyDungeonField();
	BOOL IsDailyDungeonEnterable();
	UINT_PTR GetEnterConfirmTicketMaxBtn();
	void SetTicketMax();
	void ConfirmTicketPopup();
private:
	UINT_PTR GetDailyDungeonFlyweight();
};

extern CDailyDungeon g_DailyDungeon;