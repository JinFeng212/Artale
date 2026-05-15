#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "EpisodeDungeon.h"
#include "core.h"


CEpisodeDungeon g_EpisodeDungeon;

CEpisodeDungeon::CEpisodeDungeon()
{
	//m_nTicketType = e_Ticket_CookingDungeon;
}

CEpisodeDungeon::~CEpisodeDungeon()
{
}

UINT_PTR CEpisodeDungeon::GetEpisodeDungeonField()
{
	return __Field(ADDR_FUNC_FIELD_GET_EPISODE_DUNGEON);
}

UINT_PTR CEpisodeDungeon::GetEpisodeDungeonCtrl()
{
	UINT_PTR dwEpisodeCtrl = 0;
	UINT_PTR dwEpisodeDG = GetEpisodeDungeonField();
	if (dwEpisodeDG)
		dwEpisodeCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EPISODE_DUNGEON_CONTROL), dwEpisodeDG);

	return dwEpisodeCtrl;
}

BOOL CEpisodeDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwEpisodeDG = GetEpisodeDungeonField();
	if (dwEpisodeDG != 0)
		bOpen = TRUE;

	return bOpen;
}

void CEpisodeDungeon::OpenDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EPISODE_DUNGEON_OPEN_DUNGEON));
}

void CEpisodeDungeon::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_EPISODE_DUNGEON), 0);
}

void CEpisodeDungeon::EnterDungeon()
{
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if(dwCtrl)
		CallParam1Func(Ida2Real_MemoryAddr(ADDDR_FUNC_EPISODE_DUNGEON_ENTER), dwCtrl);
}

UINT_PTR CEpisodeDungeon::GetEpisodeDugeonInterface()
{
	UINT_PTR dwPanel = 0;
	UINT_PTR dwGV = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EPISODE_DUNGEON_INTERFACE_NEW));
	if (dwGV)
		dwPanel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwGV);

	return dwPanel;
}

UINT_PTR CEpisodeDungeon::GetEpisodeDGInterfaceCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwInst = GetEpisodeDugeonInterface();
	if (dwInst)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EPSIDENEW_CONTROL), dwInst);

	return dwCtrl;
}

BOOL CEpisodeDungeon::IsInDungeon()
{
	BOOL bRet = FALSE;
	
	if (GetDungeonType() == 46)
		bRet = TRUE;

	return bRet;
}

BOOL CEpisodeDungeon::ConfirmEpisodeContinue()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_EPISDE_CONTINUE_INST));
	UINT_PTR dwContinue = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EPISDE_CONTINUE_INST)));
	DEBUG_PRINT(dwContinue);
	if (dwContinue)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EPISODE_CONTINUE), dwContinue);
		DEBUG_PRINT(dwCtrl);
		if (dwCtrl)
		{
			UINT_PTR dwContinueBtn = __QWORD(dwCtrl + OFFSET_EPISODE_CONTINUE);
			DEBUG_PRINT(dwContinueBtn);
			if (dwContinueBtn && GetGameCtrlActiveHierarchy(dwContinueBtn))
			{
				XMsg(L"Continue Episode Dungeon");
				CUIButtonTouch(dwContinueBtn);
				return TRUE;
			}
		}
	}

	return FALSE;
}

UINT_PTR CEpisodeDungeon::GetEpisodeClearPopup()
{
	UINT_PTR dwInterfaceClearPopup = 0;
	UINT_PTR dwControl = GetEpisodeDGInterfaceCtrl();

	if (dwControl)
		dwInterfaceClearPopup = __QWORD(dwControl + OFFSET_EPISODE_CLEAR_POPUP);
	return dwInterfaceClearPopup;
}

BOOL CEpisodeDungeon::IsClearPopupVisible()
{
	BOOL bEnalbed = FALSE;
	UINT_PTR dwInterfaceClearPopup = GetEpisodeClearPopup();
	if (dwInterfaceClearPopup)
		bEnalbed = GetGameCtrlActiveHierarchy(dwInterfaceClearPopup);

	return bEnalbed;
}

BOOL CEpisodeDungeon::IsOpenFailPopupDisplayed()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_COMMONDUNGEON_EXIT_POPUP);
}

void CEpisodeDungeon::ExitInClearPopup()
{
	UINT_PTR qwClearPopup = GetEpisodeClearPopup();
	if (qwClearPopup)
	{
		UINT_PTR qwBtn = __QWORD(qwClearPopup + 0x20); // public class EpisodeDungeonClearPopup : MonoBehaviour -> public CUIButton btnExit;
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}
}

void CEpisodeDungeon::ExitDungeon()
{
	ExitDungeonEx();
}

void CEpisodeDungeon::SelectStory(int nSelectIdx)
{
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_EPISODE_SELECT_STORY), dwCtrl, nSelectIdx, 0);
}

UINT_PTR CEpisodeDungeon::GetFirstUnlockedDungeonEpisodeItem()
{
	UINT_PTR dwEpisodeItem = 0;
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwEpisodeList = __QWORD(dwCtrl + OFFSET_EPISODE_LIST);
		if (dwEpisodeList)
		{
			int nCount = _CUIListNew_get_Count(dwEpisodeList);
			XMsg(L"Episode Count:%d", nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwListItem = _CUIListNew_get_ListItem(dwEpisodeList, i);
				if(dwListItem == 0) continue;
				BOOL bLocked = __DWORD(dwListItem + OFFSET_EPISODE_LOCK);
				if(bLocked) continue;
				UINT_PTR dwObject = __QWORD(dwListItem + OFFSET_EPISODE_CLEAR);
				if (dwObject && GetGameObjectActiveSelf(dwObject) == FALSE)
				{
					dwEpisodeItem = dwListItem;
					break;
				}
			}
		}
	}

	return dwEpisodeItem;
}

int CEpisodeDungeon::GetEpisodeIndexFromEpisodeItem(UINT_PTR dwEpisodeItem)
{
	return (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EPISODE_INDEX_FROM_ITEM), dwEpisodeItem);
}

int CEpisodeDungeon::GetCurSelectStory()
{
	int nStory = -1;
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
		nStory = __DWORD(dwCtrl + OFFSET_EPISODE_STORY);

	return nStory;
}

int CEpisodeDungeon::GetCurSelectEpisode()
{
	int nEpisode = -1;
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
		nEpisode = __DWORD(dwCtrl + OFFSET_EPISODE_EPISODE);

	return nEpisode;
}

#if 0
void CEpisodeDungeon::SelectEpisode(int nIdx)
{
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_EPISODE_SELECT_EPISODE), dwCtrl, nIdx, 0);
}
#else
void CEpisodeDungeon::SelectEpisode(UINT_PTR qwEpisodeItem)
{
	UINT_PTR dwCtrl = GetEpisodeDungeonCtrl();
	if (dwCtrl)
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_EPISODE_SELECT_EPISODE), dwCtrl, qwEpisodeItem, 0);
}
#endif

BOOL CEpisodeDungeon::IsPlayDialogAnimation()
{
	BOOL bPlay = FALSE;
	XMsg(L"[EpisodeDG] EEPDS_Decide=============10");
	UINT_PTR dwInterfaceCtrl = GetEpisodeDGInterfaceCtrl();
	if (dwInterfaceCtrl)
	{
		bPlay = __BYTE(dwInterfaceCtrl + OFFSET_EPISODE_ISPLAYING_ANI);
		XMsg(L"[EpisodeDG] EEPDS_Decide=============11(%d)", bPlay);
		/*if (bPlay == FALSE)
		{
			DWORD dwCurDialog = __DWORD(dwInterfaceCtrl + 0xD4);
			XMsg(L"[EpisodeDG] EEPDS_Decide=============12(%X)", dwCurDialog);
			if (dwCurDialog)
			{
				XMsg(L"[EpisodeDG] EEPDS_Decide=============13");
				DWORD dwLetter = __DWORD(dwCurDialog + 0x14);
				if(dwLetter)
					bPlay = GetGameObjectActiveInHierarchy(dwLetter);
				XMsg(L"[EpisodeDG] EEPDS_Decide=============14");
			}
		}*/

		if (bPlay == FALSE)
		{
			UINT_PTR dwSkipBtn = __QWORD(dwInterfaceCtrl + OFFSET_EPISODE_SKIP);
			if (dwSkipBtn && GetGameCtrlActiveHierarchy(dwSkipBtn))
				bPlay = TRUE;
		}
	}
	XMsg(L"[EpisodeDG] EEPDS_Decide=============15(%d)", bPlay);

	return bPlay;
}

void CEpisodeDungeon::OnCompleteQuestDialog()
{
	UINT_PTR dwInterfaceCtrl = GetEpisodeDGInterfaceCtrl();
	if (dwInterfaceCtrl)
	{
		UINT_PTR dwSkipBtn = __QWORD(dwInterfaceCtrl + OFFSET_EPISODE_SKIP);	// NeedMakeOffset
		DEBUG_PRINT(dwSkipBtn);
		if (dwSkipBtn && GetGameCtrlActiveHierarchy(dwSkipBtn))
		{
			XMsg(L"Skip animation");
			CUIButtonTouch(dwSkipBtn);
			return;
		}

		UINT_PTR dwCurDialog = __QWORD(dwInterfaceCtrl + OFFSET_EPISODE_LETTER);	// NeedMakeOffset public EpisodeDungeonSpecialLetter letter;
		if (dwCurDialog)
		{
			UINT_PTR dwCloseBtn = __QWORD(dwCurDialog + OFFSET_EPISODE_CLOSE);		// NeedMakeOffset public class EpisodeDungeonSpecialLetter : MonoBehaviour -> public CUIButton btnPopupClose;
			if (dwCloseBtn && GetGameCtrlActiveHierarchy(dwCloseBtn))
			{
				XMsg(L"[EpisodeDG] EEPDS_Decide=============20");
				CUIButtonTouch(dwCloseBtn);
			}
		}
	}
}

BOOL CEpisodeDungeon::IsPlayingAnimation()
{
	BOOL bPlay = FALSE;
	UINT_PTR dwInterfaceCtrl = GetEpisodeDGInterfaceCtrl();
	if (dwInterfaceCtrl)
	{
		// public class EpisodeDungeonInterface : IControl
		// public Animation animOpening;
		UINT_PTR dwAnimOpening = __QWORD(dwInterfaceCtrl + OFFSET_EPISODE_ANIM_OPENING);
		if (dwAnimOpening)
			bPlay = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ANIMATION_IS_PLAYING), dwAnimOpening) & 0xFF;
		XMsg(L"AnimOpening:%d", bPlay);
		if (bPlay == FALSE)
		{
			// public Animation animStart;
			UINT_PTR dwAnimStart = __QWORD(dwInterfaceCtrl + OFFSET_EPISODE_ANIM_START);
			if (dwAnimStart)
				bPlay = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ANIMATION_IS_PLAYING), dwAnimStart) & 0xFF;
			XMsg(L"AnimStart:%d", bPlay);
		}
	}

	return bPlay;
}

UINT_PTR CEpisodeDungeon::GetFishDragField()
{
	return __Field(ADDR_FUNC_FIELD_GET_FISH_DRAG);
}

UINT_PTR CEpisodeDungeon::GetFishDragControl()
{
	UINT_PTR dwDragCtrl = 0;
	UINT_PTR dwDragField = GetFishDragField();
	if (dwDragField)
		dwDragCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_FISH_DRAG_CONTROL), dwDragField);

	return dwDragCtrl;
}

void CEpisodeDungeon::KillFish(UINT_PTR dwFishMove)
{
	UINT_PTR dwCtrl = g_EpisodeDungeon.GetFishDragControl();
	UINT_PTR dwCollider = __QWORD(dwCtrl + OFFSET_DRAG_COLLIDER);
	if (dwCollider)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_FISH_MOVE_TRIGGER_ENTER), dwFishMove, dwCollider);
	}

}

void CEpisodeDungeon::AddDragData(FishData* pFishData)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_DRAGCTRL_LIST_ADD_OBJECT));

	UINT_PTR dwDragField = g_EpisodeDungeon.GetFishDragField();
	if (dwDragField)
	{
		UINT_PTR dwDragDataList = __QWORD(dwDragField + OFFSET_DRAGDATA_LIST);
		if (dwDragDataList)
		{
			int nXPos = rand() % 600 - 300;
			int nYPos = rand() % 600 - 300;
			CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_DRAGCONTROL_DRAGEDATA_LIST_ADD), dwDragDataList, nXPos, nYPos, pFishData->nCurrentIndex, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DRAGCTRL_LIST_ADD_OBJECT)));
		}
	}
}