#include "stdafx.h"
#include "ExpeditionDungeon.h"
#include "GameMap.h"
#include "general.h"
#include "core.h"
#include "asmfunc.h"

CExpeditionDungeon g_ExpeditionDungeon;

CExpeditionDungeon::CExpeditionDungeon()
{
}

CExpeditionDungeon::~CExpeditionDungeon()
{
}

BOOL CExpeditionDungeon::GetBossResultPopup()
{
	return __IsValidField(ADDR_FUNC_EXPEDITION_GET_BOSSRESULT_POPUP);
}

void CExpeditionDungeon::QuickEnterWaitRoom(UINT_PTR dwBoss, E_ExpeditionDifficulty nDifficulty)
{
	// nDifficulty : 0 : Normal, 1 : Hard, 2 : Chaos
	FnCallwith12Param(dwBoss, nDifficulty, 1, 0, 0, 0, -1, 0, 0, 0, 0, 0, Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_QUICK_ENTER_SEND));
}

BOOL CExpeditionDungeon::IsOpenDungeon()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwInfoPopupField = GetExpeditionInfoPopupField();
	if (dwInfoPopupField != 0)
	{
		bOpen = TRUE;
	}

	return bOpen;
}

void CExpeditionDungeon::OpenDungeon()
{
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_OPEN_ENTER_WINDOW), 1, 1, 0, 0);
}

void CExpeditionDungeon::SelectBoss(int nIndex)
{
	UINT_PTR dwCtrl = GetExpeditionInfoCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwBossList = __QWORD(dwCtrl + OFFSET_EXPEDITION_BOSS_LIST);
		if (dwBossList)
		{
			int nCount = _CUIListNew_get_Count(dwBossList);
			XMsg(L"Boss List item count:%d", nCount);
			if (nIndex < nCount)
			{
				UINT_PTR dwBossItem = _CUIListNew_get_ListItem(dwBossList, nIndex);
				if (dwBossItem)
				{
					// public class ThemaExpeditionInfoBossItem : UIListItem 
					UINT_PTR dwBtn = __QWORD(dwBossItem + OFFSET_SELECT_BOSS); // NeedMakeOffset
					if (dwBtn)
						CUIButtonTouch(dwBtn);
				}
			}
		}
	}
}

void CExpeditionDungeon::SelectMode(int nIndex)
{
	UINT_PTR dwCtrl = GetExpeditionInfoCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwModeList = __QWORD(dwCtrl + OFFSET_MODEBTN_LIST);
		int nCount = List_Get_Count(dwModeList);
		XMsg(L"Mode Count:%d", nCount);
		if (nCount > nIndex)
		{
			UINT_PTR dwItem = List_Get_Item(dwModeList, nIndex);
			if (dwItem)
			{
				UINT_PTR dwBtn = __QWORD(dwItem + OFFSET_EXPMODE_BTN);
				if (dwBtn)
					CUIButtonTouch(dwBtn);
			}
		}
	}
}

void CExpeditionDungeon::CloseEnterPopup()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_CLOSE_ENTER_POPUP), 0);
}

UINT_PTR CExpeditionDungeon::GetExpeditionInfoPopupField()
{
	UINT_PTR dwThemaExpedition = 0;
	UINT_PTR dwObj = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EXPEDTION_INFO_POPUP_OBJ));
	if(dwObj)
		dwThemaExpedition = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwObj);

	return dwThemaExpedition;
}

UINT_PTR CExpeditionDungeon::GetExpeditionInfoCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwPopup = GetExpeditionInfoPopupField();
	if (dwPopup)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EXPEDITIONINFO_CTRL), dwPopup);

	return dwCtrl;
}

UINT_PTR CExpeditionDungeon::GetEnterButton()
{
	UINT_PTR dwBtn = 0;
	UINT_PTR dwCtrl = GetExpeditionInfoCtrl();
	if (dwCtrl)
	{
		dwBtn = __QWORD(dwCtrl + OFFSET_THEMAEXP_QUICKENTER);
	}

	return dwBtn;
}

BOOL CExpeditionDungeon::IsEnterAvailable()
{
	BOOL bRet = FALSE;
	
	UINT_PTR dwBtn = GetEnterButton();
	if (dwBtn && CUIButton_Is_Active(dwBtn))
		bRet = TRUE;

	return bRet;
}

void CExpeditionDungeon::EnterOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_ENTER_ONUP));
}

BOOL CExpeditionDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;
	bInDungeon = GetDungeonType() == 116;
	return bInDungeon;
}


void CExpeditionDungeon::EnterDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_ENTER_DUNGEON_START_SEND));
}

void CExpeditionDungeon::ExitDungeon()
{
	ExitDungeonEx();
}

void CExpeditionDungeon::Revive()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_REVIVE));
}

void CExpeditionDungeon::Leave()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXPEDITION_LEAVE_DUNGEON));
}