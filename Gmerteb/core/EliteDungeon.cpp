#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "dungeon.h"
#include "EliteDungeon.h"
#include "GameMap.h"
#include "core.h"
#include "../proc/SettingInfo.h"


CEliteDungeon g_EliteDungeon;

CEliteDungeon::CEliteDungeon()
{
	m_nTicketType = e_Ticket_EliteDungeon;
}

CEliteDungeon::~CEliteDungeon()
{
}

BOOL CEliteDungeon::IsOpenEnterWindow()
{
	XMsg(L"IsOpenEnterWindow entered");
	BOOL bOpen = IsNowTopWidget(L"ThemaEliteSinglePopup(Clone)", L"BackButton");
	XMsg(L"IsOpenEnterWindow leave<%d>", bOpen);

	return bOpen;
}

void CEliteDungeon::CloseDungeonEnter()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_THEMAELITE_CLOSE));
}

BOOL CEliteDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;

	if (CDungeon::GetDungeonType() == 0x9E)	// DungeonOpenType.DungeonType ThemaEliteSingle =
		bInDungeon = TRUE;

	return bInDungeon;
}

BOOL CEliteDungeon::IsHuntFinish()
{
	BOOL bFinish = FALSE;
	/*UINT_PTR dwField = GetEliteDungeonRewardField();
	if (dwField != 0)
		bFinish = TRUE;*/
	if (IsNowTopWidget(L"ThemaEliteSingleClearPopup(Clone)", L"BtnExit"))
		bFinish = TRUE;

	return bFinish;
}

BOOL CEliteDungeon::IsEnterConfirm()
{
	static UINT_PTR dwWarnningPopupVisibleTime = 0;

	BOOL bVisible = FALSE;

	XMsg(L"IsEnterConfirm Entered");
	UINT_PTR dwCtrl = GetEliteDungeonControl();
	if (dwCtrl)
	{
		XMsg(L"GetEliteDungeonControl value (%X)", dwCtrl);
		UINT_PTR dwWarnningPopup = __QWORD(dwCtrl + OFFSET_ELITE_ENTER_CONFIRM_WND);
		XMsg(L"WarningPopup value (%X)", dwWarnningPopup);
		if (dwWarnningPopup)
		{
			if(dwWarnningPopupVisibleTime == 0)
				dwWarnningPopupVisibleTime = GetTickCount64();
			if (GetTickCount64() - dwWarnningPopupVisibleTime > 10 * 1000)
			{
				XMsg(L"WarningPopup visible a long time, return false");
				return FALSE;
			}

			bVisible = GetGameCtrlActiveHierarchy(dwWarnningPopup);
		}
		else
			dwWarnningPopupVisibleTime = 0;

		XMsg(L"WarningPopup visible (%d)", bVisible);
	}
	XMsg(L"IsEnterConfirm Leave<%d>", bVisible);
	return bVisible;
}

BOOL CEliteDungeon::IsBossWarning()
{
	return __IsValidField(ADDR_FUNC_ELITE_FIELD_GET_ELITE_BOSS_WARNING);
}

void CEliteDungeon::OpenDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_THEMAELITESINGLE_OPEN));
}

BOOL CEliteDungeon::SelectDifficulty(E_EliteDifficulty nDifficulty)
{
	BOOL bSelect = FALSE;
	UINT_PTR dwCtrl = GetEliteDungeonControl();
	DEBUG_PRINT(dwCtrl);
	if (dwCtrl)
	{
		int nCurMode = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_GET_MODE_TYPE), dwCtrl);
		DEBUG_PRINT(nCurMode);
		DEBUG_PRINT(nDifficulty);
		if (nCurMode != nDifficulty)
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_SET_MODE_TYPE), dwCtrl, nDifficulty);
		bSelect = TRUE;
	}
	return bSelect;
}

BOOL CEliteDungeon::SelectLevel(DWORD dwLevel, BOOL bFirstTime)
{
	if (dwLevel == 0)
		dwLevel = g_Character.GetCurLevel();
	if (dwLevel != 666 && (dwLevel > 300 || dwLevel < 15))
		return FALSE;
	int nIndex = 0;

	if (dwLevel == 666)
		nIndex = 8;
	else if (dwLevel >= 190)
	{
		if(g_SettingInfo.GetAdditional()->bEliteEnterChaos && g_Character.GetCharacStarForce() >= 175)
			nIndex = 7;
		else
			nIndex = 6;
	}
	else if (dwLevel >= 175)
		nIndex = 5;
	else if (dwLevel >= 165)
		nIndex = 4;
	else if (dwLevel >= 150)
		nIndex = 3;
	else if (dwLevel >= 135)
		nIndex = 2;
	else if (dwLevel >= 120)
		nIndex = 1;
	else if (dwLevel >= 100)
		nIndex = 0;
	
	BOOL bSelect = FALSE;
	UINT_PTR dwCtrl = GetEliteDungeonControl();
	DEBUG_PRINT(dwCtrl);
	if (dwCtrl)
	{
		bSelect = TRUE;
		int nCurIndex = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_GET_CUR_DUNGEON_INDEX), dwCtrl);
		DEBUG_PRINT(nCurIndex);
		DEBUG_PRINT(nIndex);
		if (bFirstTime == FALSE || nCurIndex != nIndex)
		{
			//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_SET_CUR_DUNGEON_INDEX), dwCtrl, nIndex);
			UINT_PTR dwDungeonInfo = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_DUNGEON_GET_LISTITEM), dwCtrl, nIndex);
			DEBUG_PRINT(dwDungeonInfo);
			if (dwDungeonInfo)
			{
				UINT_PTR dwBtnDungeonInfo = __QWORD(dwDungeonInfo + OFFSET_ELITE_DUNGEON_INFO);
				DEBUG_PRINT(dwBtnDungeonInfo);
				if (dwBtnDungeonInfo)
				{
					CUIButtonTouch(dwBtnDungeonInfo);
				}
			}
		}
	}
	return bSelect;
}

void CEliteDungeon::CreateWaitRoom()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ELITEDUNGEON_BTN_CREATE));
}

void CEliteDungeon::EnterWaitRoom()
{
	// BtnEnter_OnUp_m354849828
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ELITESINGLEDG_ENTER_WAITROOM));
}

void CEliteDungeon::EnterConfirm()
{
	// BtnConfirm_OnUp_m338108140
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_ENTER_CONFIRM));
}

// 엘리트던전 대기방 파티장일때 인원이 모이면 시작하는 함수이다
void CEliteDungeon::StartDungeonInWaitRoom()
{
	// CQ_Start_Send_m1023197001
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_START_SEND));
}

void CEliteDungeon::Retry()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_DUNGEON_RETRY), 1);
}

// 엘리트던전에서 사망시 부활하는 함수(부활하면 입장전 지역으로 이동한다)
void CEliteDungeon::Revive()
{
	// BtnGiveup_OnUp_m1621094771
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_REVIVE_GIVE_UP_ON_UP));
}

// 성공했을시 엘리트던전에서 나가는 함수 
void CEliteDungeon::Finish()
{
	// DungeonExit_EliteToWorld_m382831101
	OnWorld();
}

// 엘리트던전 결과창에서 나가는 함수
void CEliteDungeon::Return()
{
	// EliteDungeon_OnRetrun_m432406416
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_DUNGEON_ON_RETURN), 0);
}

UINT_PTR CEliteDungeon::GetEliteDungeonField()
{
	// Field_get_EliteDungeon_m481404567
	return __Field(ADDR_FUNC_ELITE_FIELD_GET_ELITE_DUNGEON);
}

UINT_PTR CEliteDungeon::GetEliteDungeonRewardField()
{
	// Field_get_EliteDungeonReward_m1439402008
	UINT_PTR dwReward = 0;
	/*if (__BYTE(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHECK_ELITE_FINISH)) == 0)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_THEMAELITE_REWARDPOPUP_OBJECT));
		__BYTE(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHECK_ELITE_FINISH)) = 1;
	}*/
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_THEMAELITE_REWARDPOPUP_OBJECT));
	UINT_PTR dwObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_THEMAELITE_REWARDPOPUP_OBJECT));
	if(dwObject)
		dwReward = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwObject);
	return dwReward;
}

UINT_PTR CEliteDungeon::GetEliteDungeonControl()
{
	// EliteDungeon_get_Control_m2314205622
	UINT_PTR dwEliteDungeon = GetEliteDungeonField();
	XMsg(L"GetEliteDungeonControl (%X)", dwEliteDungeon);
	UINT_PTR dwCtrl = 0;
	if (dwEliteDungeon)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ELITE_DUNGEON_GET_CONTROL), dwEliteDungeon);
	XMsg(L"GetEliteDungeonControl leave(%X)", dwCtrl);
	return dwCtrl;
}