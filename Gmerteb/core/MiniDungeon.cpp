#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "MiniDungeon.h"
#include "core.h"

CMiniDungeon g_MiniDungeon;

CMiniDungeon::CMiniDungeon()
{
}

CMiniDungeon::~CMiniDungeon()
{
}

// 이 함수는 미니던전 무료입장권 개수를 얻는 함수이다
// 미니던전 무료입장권외에 미니던전입장권(인벤아이템)이 존재하는데 이 아이템으로서도 미니던전에 입장할수 있다.
// Item_get_Base_m2356623790 함수의 리턴값으로부터 타입을 검사하여 입장권이면 개수를 계수한다.
// 참고 MiniDungeon_SetNewPlayTime_m2941683727 v.1.30.567
DWORD CMiniDungeon::GetFreeTicketCount()
{
	DWORD dwRemainTicket = 0;
	// MiniDungeon_get_RemainTicket_m1547136640
	UINT_PTR dwMiniProperty = GetMiniDungeonProperty();
	if (dwMiniProperty)
	{
		dwRemainTicket = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_GET_REMAIN_TICKET), dwMiniProperty);
	}

	return dwRemainTicket;
}

DWORD CMiniDungeon::GetInitFreeTicketCount()
{
	DWORD dwTicketCount = 0;
	UINT_PTR dwNService = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_NSERVICE));
	if (dwNService != 0)
	{
		UINT_PTR dwInitTime = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_NSERVICE_GET_INIT_TIME), dwNService);
		if (dwInitTime != 0)
		{
			dwTicketCount = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TINIT_TIME_GET_MINI_DUNGEON_TICKET), dwInitTime);
		}
	}
	return dwTicketCount;
}

void CMiniDungeon::SetFreeTicketCount()
{
	DWORD dwInitCount = GetInitFreeTicketCount();
	UINT_PTR dwMiniProperty = GetMiniDungeonProperty();
	if (dwMiniProperty)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_SET_REMAIN_TICKET), dwMiniProperty, dwInitCount);
	}
}

DWORD CMiniDungeon::GetTicketCount()
{
	DWORD dwRemainTicket = GetFreeTicketCount();
	dwRemainTicket += g_InvenInfo.GetMiniTicketCount();

	return dwRemainTicket;
}

BOOL CMiniDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;
	if (GetMiniEnterField() != 0)
		bInDungeon = TRUE;
	return bInDungeon;
}

BOOL CMiniDungeon::IsEnoughTicket(DWORD dwTicketCount, E_Mini_DG_PlayTime nPlayTime)
{
	DWORD dwNeedCount = 0;

	if (nPlayTime == e_Mini_PlayTime_15M || nPlayTime == e_Mini_PlayTime_30M || nPlayTime == e_Mini_PlayTime_60M)
		dwNeedCount = 1;
	else if (nPlayTime == e_Mini_PlayTime_120M)
		dwNeedCount = 2;

	return (dwTicketCount >= dwNeedCount);
}

BOOL CMiniDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	if (GetNewMiniPopupControl() != 0)
		bOpen = TRUE;
	return bOpen;
}

void CMiniDungeon::OpenDungeon()
{
	//  MiniDungeon_OnUp_m4015356209
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_OPEN_ENTER_WINDOW));
}

BOOL CMiniDungeon::SetPlayTime(E_Mini_DG_PlayTime nPlayTime)
{
	BOOL bSelected = FALSE;

	UINT_PTR dwPopupCtrl = GetNewMiniPopupControl();
	DEBUG_PRINT(dwPopupCtrl);
	if (dwPopupCtrl)
	{
		UINT_PTR dwInfoPopup = __QWORD(dwPopupCtrl + OFFSET_MINI_NEW_INFO_POPUP);
		DEBUG_PRINT(dwInfoPopup);
		if (dwInfoPopup)
		{
			UINT_PTR dwList = __QWORD(dwInfoPopup + OFFSET_MINI_PLAYTIME);
			if (dwList)
			{
				DWORD dwListCount = List_Get_Count(dwList);
				DEBUG_PRINT(dwListCount);
				if ((int)nPlayTime >= 0 && (int)nPlayTime < (int)dwListCount)
				{
					UINT_PTR dwItem = List_Get_Item(dwList, nPlayTime);
					DEBUG_PRINT(dwItem);
					if (dwItem)
					{
						CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_DUNGEON_SELECT_TIME_ITEM), dwItem);
						bSelected = TRUE;
					}
				}
			}
		}
	}
	return bSelected;
}

BOOL CMiniDungeon::IsSelectedItemExist()
{
	BOOL bExist = FALSE;
	UINT_PTR dwPopupCtrl = GetNewMiniPopupControl();
	if (dwPopupCtrl)
	{
		UINT_PTR dwInfoPopup = __QWORD(dwPopupCtrl + OFFSET_MINIDUNGEON_INFO_POPUOP);
		if (dwInfoPopup)
		{
			UINT_PTR dwList = __QWORD(dwInfoPopup + OFFSET_MINI_MONSTER_LIST);
			if (dwList)
			{
				int dwListCount = _CUIListNew_get_Count(dwList);
				for (int i = 0; i < dwListCount; i++)
				{
					UINT_PTR dwItem = _CUIListNew_get_ListItem(dwList, i);
					if (dwItem == 0) continue;
					
					UINT_PTR qwObj1 = __QWORD(dwItem + OFFSET_MINI_MONSTER_IS_OBJECT1);
					if (qwObj1 == 0) continue;
					if (GetGameObjectActiveInHierarchy(qwObj1))
					{
						bExist = TRUE;
						break;
					}
				}
			}
		}
	}

	return bExist;
}

BOOL CMiniDungeon::SetMonsterStage(BOOL bManul/*=FALSE*/)
{
	BOOL bRet = FALSE;

	UINT_PTR dwPopupCtrl = GetNewMiniPopupControl();
	DEBUG_PRINT(dwPopupCtrl);
	if (dwPopupCtrl)
	{
		UINT_PTR dwInfoPopup = __QWORD(dwPopupCtrl + OFFSET_MINIDUNGEON_INFO_POPUOP);
		DEBUG_PRINT(dwInfoPopup);
		if (dwInfoPopup)
		{
			if (bManul)
			{
				UINT_PTR dwList = __QWORD(dwInfoPopup + OFFSET_MINI_MONSTER_LIST);
				DEBUG_PRINT(dwList);
				if (dwList)
				{
					int dwListCount = _CUIListNew_get_Count(dwList);
					DEBUG_PRINT(dwListCount);
					for (int i = dwListCount - 1; i >= 0; i--)
					{
						UINT_PTR dwItem = _CUIListNew_get_ListItem(dwList, i);
						//XMsg(L"(%d)->(%X)", i + 1, dwItem);
						if (dwItem == 0) continue;
						WCHAR wszTemp[MEDIUM_STRING_LEN] = { 0, };
						UINT_PTR dwText1 = __QWORD(dwItem + OFFSET_TEXT_MINIDUMMY);
						_CUIText_GetText(dwText1, wszTemp);
						int nLevel = wcstoul(wszTemp, NULL, 10);
						if (nLevel <= g_Character.GetCurLevel())
						{
							XMsg(L"Found My Stage:%d, Level:%d, MyLevel:%d", i, nLevel, g_Character.GetCurLevel());
							CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_MINSTER_SET_ITEM), dwItem);
							UINT_PTR dwPrevItem = 0;
							if (i == 0)
								dwPrevItem = _CUIListNew_get_ListItem(dwList, i + 1);
							else
								dwPrevItem = _CUIListNew_get_ListItem(dwList, i - 1);
							CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_MINSTER_SET_ITEM), dwPrevItem);
							bRet = TRUE;
							break;
						}
					}
				}
			}
			else
			{
				UINT_PTR qwAutoSelectButton = __QWORD(dwInfoPopup + OFFSET_MIN_ENTER_BTN + 0x10);
				if (qwAutoSelectButton)
					CUIButtonTouch(qwAutoSelectButton);
			}
		}
	}

	return bRet;
}

BOOL CMiniDungeon::SetBooster(E_Mini_DG_Booster nBooster)
{
	BOOL bSelected = FALSE;

	UINT_PTR dwPopupCtrl = GetNewMiniPopupControl();
	if (dwPopupCtrl)
	{
		UINT_PTR dwInfoPopup = __QWORD(dwPopupCtrl + OFFSET_MINI_NEW_INFO_POPUP);
		if (dwInfoPopup)
		{
			UINT_PTR dwBoosterCtrl = __QWORD(dwInfoPopup + OFFSET_MINI_BOOSTER);
			if (dwBoosterCtrl)
			{
				UINT_PTR dwBoosterItemList = __QWORD(dwBoosterCtrl + OFFSET_MINI_BOOSTER_UI_LIST);
				if (dwBoosterItemList)
				{
					int dwListCount = List_Get_Count(dwBoosterItemList);
					if (nBooster >= 0 && nBooster < dwListCount)
					{
						UINT_PTR dwItem = List_Get_Item(dwBoosterItemList, nBooster);
						if (GetGameCtrlActiveHierarchy(dwItem))
						{
							bSelected = TRUE;
							_Static_set_Temp(dwItem);
							CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_SELECT_BOOSTER));
						}
					}
				}
			}
		}
	}
	return bSelected;
}

void CMiniDungeon::ClickEnterButton()
{
	UINT_PTR dwEnterPopup = GetNewMiniPopupControl();
	DEBUG_PRINT(dwEnterPopup);
	if (dwEnterPopup)
	{
		UINT_PTR dwMiniInfo = __QWORD(dwEnterPopup + OFFSET_MINIDUNGEON_INFO_POPUOP);
		DEBUG_PRINT(dwMiniInfo);
		if (dwMiniInfo)
		{
			UINT_PTR dwEnterButton = __QWORD(dwMiniInfo + OFFSET_MIN_ENTER_BTN);
			DEBUG_PRINT(dwEnterButton);
			SetClickButtonWithHandle(dwEnterButton);
		}
	}
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_NEW_ENTER_ON_UP));
}

UINT_PTR CMiniDungeon::GetEnterPopupCtrl()
{
	UINT_PTR dwEnterPopupControl = 0;

	UINT_PTR dwEnterPopupField = __Field(ADDR_FUNC_MINI_FIELD_GET_DUNGEON_ENTER_POPUP);
	if (dwEnterPopupField != 0)
	{
		dwEnterPopupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_DUNGEON_ENTER_POPUP_GET_CONTROL), dwEnterPopupField);
	}

	return dwEnterPopupControl;
}

BOOL CMiniDungeon::IsOpenConfirmWindow()
{
	BOOL bOpen = FALSE;

	if (GetEnterPopupCtrl() != 0)
	{
		bOpen = TRUE;
	}

	return bOpen;
}

BOOL CMiniDungeon::CheckDutySkip()
{
	UINT_PTR qwCtrl = GetEnterPopupCtrl();
	if (qwCtrl)
	{
		UINT_PTR qwSkip = __QWORD(qwCtrl + OFFSET_DUTYSKIP_BTN);
		if (GetGameCtrlActiveHierarchy(qwSkip) == FALSE)
			return TRUE;
		if (qwSkip)
		{
			if (CUIButton_Is_Active(qwSkip))
				return TRUE;
			CUIButtonTouch(qwSkip);
		}
	}

	return FALSE;
}

void CMiniDungeon::ClickConfirmButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_BTN_ENTER_CONFIRM_ON_UP));
}

void CMiniDungeon::ClickRetryConfirmButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_BTN_ENTER_RETRY_CONFIRM_ON_UP));
}

void CMiniDungeon::ClickReviveButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_REVIVE_IN_DUNGEON));
}

UINT_PTR CMiniDungeon::GetMiniDungeonResultPopup()
{
	UINT_PTR dwResultDlg = 0;
	UINT_PTR dwControl = GetMiniEnterControl();
	if (dwControl != 0)
		dwResultDlg = __QWORD(dwControl + OFFSET_MINI_RESULT_DIALOG);
	if (dwResultDlg == 0)
	{
		UINT_PTR dwMiniPopup = GetNewMiniPopupControl();
		if (dwMiniPopup)
			dwResultDlg = __QWORD(dwMiniPopup + OFFSET_MINI_RESULT_DIALOG);
	}
	return dwResultDlg;
}

BOOL CMiniDungeon::IsOpenResultWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwResultPopup = GetMiniDungeonResultPopup();

	if (dwResultPopup != 0)
		bOpen = GetGameCtrlActiveHierarchy(dwResultPopup);
	return bOpen;
}

void CMiniDungeon::ClickExitButton()
{
	BYTE aryTemp[0x200] = { 0, };
	__BYTE(aryTemp + OFFSET_MINIRESULT_OPEN) = 1;

	UINT_PTR dwResultPopup = GetMiniDungeonResultPopup();
	if (dwResultPopup == 0)
		dwResultPopup = (UINT_PTR)aryTemp;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_EXIT_DUNGEON_ON_UP), dwResultPopup);
}

void CMiniDungeon::ClickRetryButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_RETRY_ENTER_ON_UP));
}

BOOL CMiniDungeon::IsOpenContinueWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwControl = GetNewMiniPopupControl();
	if (dwControl != 0)
	{
		UINT_PTR dwContinueDlg = __QWORD(dwControl + OFFSET_MINI_CONTINUE_DIALOG_CONTROL);
		bOpen = GetGameCtrlActiveHierarchy(dwContinueDlg);
	}
	return bOpen;
}

void CMiniDungeon::ClickContinueButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_CONTINUE_ENTER_ON_UP));
}

// 미니던전에서 나가는 함수
void CMiniDungeon::ClickGoOutButton()
{
	// BtnGoOut_OnUp_m3202008417
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_GO_OUT_DUNGEON));
}

UINT_PTR CMiniDungeon::GetMiniDungeonProperty()
{
	UINT_PTR dwMiniProperty = 0;
	UINT_PTR dwUserProperty = GetEntityUserProperty();
	if (dwUserProperty)
	{
		dwMiniProperty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_PROPERTY_GET_MINI), dwUserProperty);
	}
	return dwMiniProperty;
}


UINT_PTR CMiniDungeon::GetMiniEnterField()
{
	return __Field(ADDR_FUNC_MINI_FIELD_GET_NEW_MINI_DUNGEON);
}

// 미니던전에서 사망한 상태를 검사할때 사용할수 있다
UINT_PTR CMiniDungeon::GetMiniEnterControl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwMiniEnterField = GetMiniEnterField();
	if (dwMiniEnterField != 0)
	{
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_NEW_MINI_DUNGEON_GET_CONTROL), dwMiniEnterField);
	}
	return dwCtrl;
}

// 미니던전이 현시되였을때 초기화된다
UINT_PTR CMiniDungeon::GetNewMiniPopupControl()
{
	UINT_PTR dwMiniCtrl = 0;
	UINT_PTR dwNewMiniPopupField = __Field(ADDR_FUNC_MINI_FIELD_GET_NEW_MINI_POPUP);
	if (dwNewMiniPopupField != 0)
	{
		dwMiniCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MINI_NEW_MINI_POPUP_GET_CONTROL), dwNewMiniPopupField);
	}

	return dwMiniCtrl;
}

void CMiniDungeon::CloseMiniDungeonPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MINI_DUNGEON_POPUP));
}