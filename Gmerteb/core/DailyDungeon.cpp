#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "DailyDungeon.h"
#include "../proc/SettingInfo.h"
#include "core.h"


CDailyDungeon g_DailyDungeon;

CDailyDungeon::CDailyDungeon()
{
	m_nTicketType = e_Ticket_DailyDungeon;
}

CDailyDungeon::~CDailyDungeon()
{
}

BOOL CDailyDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwDailyField = GetDailyDungeonField();
	if (dwDailyField != 0)
		bOpen = TRUE;

	return bOpen;
}

void CDailyDungeon::OpenDungeon()
{
	// DailyDungeon_Open_m1696196210
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_OPEN), 0);
}

E_Day_Of_Week CDailyDungeon::GetDungeonType(DWORD dwWeekEndType)
{
	DWORD dwDayOfWeek =  GetCurrentDayOfWeek(g_SettingInfo.GetMajor()->dwContinent);
	XMsg(L"Current Day of Week:%d", dwDayOfWeek);
	
	if (dwWeekEndType == e_Day_All)
		return e_Day_Week_Num;

	return (E_Day_Of_Week)dwDayOfWeek;
}

BOOL CDailyDungeon::IsInDungeon()
{
	return __IsValidField(ADDR_FUNC_DDG_FIELD_GET_DAILY_DUNGEON_PANEL);
}

void CDailyDungeon::SetBoss(E_Day_Of_Week nType)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_SET_FLYWEIGHT), nType);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_SET_BOSS_INFO), 0);
}

void CDailyDungeon::SetDifficulty(DWORD dwDifficulty)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_SELECT_DIFFICULTY_MODE), dwDifficulty);
}

void CDailyDungeon::EnterDungeon()
{
	SetClickButtonWithoutHandle();
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_ENTER_DUNGEON_START_ON_UP));
}

void CDailyDungeon::EnterConfirm()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_ENTER_CONFIRM));
}

BOOL CDailyDungeon::IsHuntFinish()
{
	BOOL bEnalbed = FALSE;
	UINT_PTR dwPanel = __Field(ADDR_FUNC_DDG_FIELD_GET_DAILY_DUNGEON_PANEL);

	if (dwPanel)
	{
		UINT_PTR dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_PANEL_GET_CONTROL), dwPanel);

		if (dwControl)
		{
			UINT_PTR dwMenuBtn = __QWORD(dwControl + OFFSET_DAILY_DUNGEON_MENU_BTN_CONTROL);
			if (dwMenuBtn)
				bEnalbed = GetGameCtrlActiveHierarchy(dwMenuBtn);
		}
	}
	
	return bEnalbed;
}

void CDailyDungeon::Retry()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_RETRY_ON_UP));
}

void CDailyDungeon::Finish()
{
	OnWorld();
}

UINT_PTR CDailyDungeon::GetDailyDungeonField()
{
	return __Field(ADDR_FUNC_DDG_FIELD_GET_DAILY_DUNGEON);
}

BOOL CDailyDungeon::IsDailyDungeonEnterable()
{
	BOOL bRet = FALSE;

	UINT_PTR dwDailyField = g_DailyDungeon.GetDailyDungeonField();
	if (dwDailyField)
	{
		UINT_PTR dwDailyCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_GET_CONTROL), dwDailyField);
		if (dwDailyCtrl)
		{
			UINT_PTR dwButton = __QWORD(dwDailyCtrl + OFFSET_DAILY_ENTERBTN);
			if (dwButton)
				bRet = __BYTE(dwButton + OFFSET_BUTTON_ACTIVE);
		}
	}

	return bRet;
}

UINT_PTR CDailyDungeon::GetDailyDungeonFlyweight()
{
	UINT_PTR dwFlyweight = 0;

	UINT_PTR dwDailyField = GetDailyDungeonField();
	if (dwDailyField != 0)
	{
		dwFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_GET_FLYWEIGHT), dwDailyField);
	}

	return dwFlyweight;
}

UINT_PTR CDailyDungeon::GetEnterConfirmTicketMaxBtn()
{
	UINT_PTR dwButton = 0;
	UINT_PTR dwDailyField = g_DailyDungeon.GetDailyDungeonField();
	if (dwDailyField)
	{
		UINT_PTR dwDailyCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_GET_CONTROL), dwDailyField);
		if (dwDailyCtrl)
		{
			UINT_PTR dwEnterConfirmPopup = __QWORD(dwDailyCtrl + OFFSET_DAILY_TICKETCONFIRM);
			if (dwEnterConfirmPopup)
			{
				UINT_PTR dwMaxButton = __QWORD(dwEnterConfirmPopup + OFFSET_DAILY_MAXBTN);
				if (dwMaxButton && GetGameCtrlActiveHierarchy(dwMaxButton))
					dwButton = dwMaxButton;
			}
		}
	}

	return dwButton;
}

void CDailyDungeon::SetTicketMax()
{
	UINT_PTR dwMaxBtn = GetEnterConfirmTicketMaxBtn();
	if (dwMaxBtn)
		CUIButtonTouch(dwMaxBtn);
}

void CDailyDungeon::ConfirmTicketPopup()
{
	UINT_PTR dwDailyField = g_DailyDungeon.GetDailyDungeonField();
	if (dwDailyField)
	{
		UINT_PTR dwDailyCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DDG_DAILY_DUNGEON_GET_CONTROL), dwDailyField);
		if (dwDailyCtrl)
		{
			UINT_PTR dwEnterConfirmPopup = __QWORD(dwDailyCtrl + OFFSET_DAILY_TICKETCONFIRM);
			if (dwEnterConfirmPopup)
			{
				UINT_PTR dwOKButton = __QWORD(dwEnterConfirmPopup + OFFSET_DAILY_TICKET_OK);
				if (dwOKButton)
					CUIButtonTouch(dwOKButton);
			}
		}
	}
}
