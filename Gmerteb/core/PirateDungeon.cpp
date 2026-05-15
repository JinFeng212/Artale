#include "stdafx.h"
#include "general.h"
#include "PirateDungeon.h"
#include "core.h"

CPirateDungeon g_PirateDugeon;

CPirateDungeon::CPirateDungeon()
{
	m_nTicketType = e_Ticket_QuestDungeon;
}

CPirateDungeon::~CPirateDungeon()
{
}

BOOL CPirateDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwDungeonField = GetQuestDungeonField();
	if (dwDungeonField != 0)
		bOpen = TRUE;

	return bOpen;
}

BOOL CPirateDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;

	UINT_PTR dwPanel = GetQuestDungeonPanelField();
	if (dwPanel != 0)
		bInDungeon = TRUE;

	return bInDungeon;
}

BOOL CPirateDungeon::IsHuntFinish()
{
	BOOL bFinish = FALSE;
	UINT_PTR dwRewardField = GetQuestDungeonRewardPopupField();
	if (dwRewardField != 0)
		bFinish = TRUE;
	return bFinish;
}

void CPirateDungeon::OpenDungeon()
{
	// GameThemaDungeon_OnQuestDungeonOpen_m2303097840
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PIRATE_OPEN_QUEST_DUNGEON));
}

void CPirateDungeon::CloseDungeon()
{
	// QuestDungeon_Close_m346606721
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PIRATE_CLOSE_QUEST_DUNGEON), 0);
}

void CPirateDungeon::EnterWaitRoom()
{
	// QuickEnter_OnUp_m1613960581
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PIRATE_QUICK_ENTER_ON_UP));
}

// 퀘스트던전 보상팝업 닫는 함수
void CPirateDungeon::Reward()
{
	// BtnTouch_OnUp_m2488318215
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PIRATE_QUESTDUNGEON_REWARD_CLOSE));
}

// 퀘스트던전 실패시 나가는 함수
void CPirateDungeon::CloseResultPopup()
{
	// Panel_OnReturn_m3216194144
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PIRATE_PANEL_ON_RETURN), 0);
}

UINT_PTR CPirateDungeon::GetQuestDungeonField()
{
	// Field_get_QuestDungeon_m3038357496
	return __Field(ADDR_FUNC_PIRATE_FIELD_GET_QUEST_DUNGEON);
}

UINT_PTR CPirateDungeon::GetQuestDungeonPanelField()
{
	// Field_get_QuestDungeonPanel_m1316061467
	return __Field(ADDR_FUNC_PIRATE_FIELD_GET_QUESTDUNGEON_PANEL);
}

UINT_PTR CPirateDungeon::GetQuestDungeonRewardPopupField()
{
	// Field_get_QuestDungeonRewardPopup_m4270454465
	return __Field(ADDR_FUNC_PIRATE_FIELD_GET_QUESTDUNGEON_REWARD_POPUP);
}
