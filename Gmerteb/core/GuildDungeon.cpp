#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "dungeon.h"
#include "GuildDungeon.h"
#include "GameMap.h"
#include "core.h"


CGuildDungeon g_GuildDungeon;

CGuildDungeon::CGuildDungeon()
{
	m_nTicketType = e_Ticket_GuildLadder;
}

CGuildDungeon::~CGuildDungeon()
{
}

BOOL CGuildDungeon::IsOpenGuildUnenterPopup()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_UNENTERED_POPUP);
}

void CGuildDungeon::OpenGuild()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MENU_OPEN_GUILD));
}

void CGuildDungeon::JoinButtonHandler()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GUILD_JOIN_BUTTON_HANDLER));
}

void CGuildDungeon::ChangeGuildSubTab(int nIndex)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GUILD_CHANGE_SUB_TAB), nIndex, 0);
}

void CGuildDungeon::DirectJoinGuild()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DIRECT_JOIN_GUILD));
}

void CGuildDungeon::QuickJoinOnUp()
{
	UINT_PTR dwEventStr = GString::CreateStringFromCharArray(L"QuickJoinOk");
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_GUILD_QUICK_JOIN_ONUP), 0, 0, dwEventStr);
}

void CGuildDungeon::OpenGuildLadderPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_GUILD_LADDER_POPUP));
}

BOOL CGuildDungeon::GetGuildLadderPopupVisible()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_GUILD_LADDERPOPUP);
}

void CGuildDungeon::EnterGuildLadderOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GUILD_LADDER_DUNGEON_ENTER));
}

UINT_PTR CGuildDungeon::GetGuildLadderInterface()
{
	return __Field(ADDR_FUNC_FIELD_GET_LADDER_INTERFACE);
}

UINT_PTR CGuildDungeon::GetGuildPopup()
{
	return __Field(ADDR_FUNC_FIELD_GET_GUILD_POPUP);
}

void CGuildDungeon::CloseGuildPopup()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_GUILD_POPUP), 0);
}

BOOL CGuildDungeon::IsDungeonEnterActive()
{
	BOOL bActive = FALSE;
	UINT_PTR dwCtrlMain = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GULDLADDER_POPUP_MAIN));
	DEBUG_PRINT(dwCtrlMain);
	if (dwCtrlMain)
	{
		UINT_PTR dwMainLadderInfo = __QWORD(dwCtrlMain + OFFSET_MAIN_LADDERINFO);
		DEBUG_PRINT(dwMainLadderInfo);
		if (dwMainLadderInfo)
		{
			UINT_PTR dwEnterButton = __QWORD(dwMainLadderInfo + 0x18); // public class Main.LadderInfo -> public class Main.LadderInfo
			DEBUG_PRINT(dwEnterButton);
			if (dwEnterButton)
				bActive = __BYTE(dwEnterButton + OFFSET_BUTTON_ACTIVE);
		}
	}
	XMsg(L"[LadderPopup] Enter Button active:%d", bActive);

	return bActive;
}

UINT_PTR CGuildDungeon::GetGuildLadderPopupCtrl()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GULDLADDER_POPUP_CTRL));
}

UINT_PTR CGuildDungeon::CloseGuildLadderPopupCtrl()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_GUILD_LADDER_POPUP_CTRL));
}

UINT_PTR CGuildDungeon::GetMatchResultCtrl()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MATCHRESULT_CTRL));
}

void CGuildDungeon::MatchResultConfirmOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MATCHRESULT_CTRL_CLOSE));
}

UINT_PTR CGuildDungeon::GetGuildLadderPopupSeasonReward()
{
	return __Field(ADDR_FUNC_GET_GUILDLADDER_SEASON_REWARD);
}

void CGuildDungeon::CloseSeasonRewardPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GUILDLADDER_SEASON_REWARD_CONFIRM));
}