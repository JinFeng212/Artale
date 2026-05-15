#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CPirateDungeon : public CDungeon
{
public:
	CPirateDungeon();
	~CPirateDungeon();

public:
	BOOL IsOpenEnterWindow();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();

	void OpenDungeon();
	void CloseDungeon();
	void EnterWaitRoom();
	void Reward();
	void CloseResultPopup();

private:
	UINT_PTR GetQuestDungeonField();
	UINT_PTR GetQuestDungeonPanelField();
	UINT_PTR GetQuestDungeonRewardPopupField();
};

extern CPirateDungeon g_PirateDugeon;
