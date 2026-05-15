#include "stdafx.h"
#include "Quest.h"
#include "general.h"
#include <inttypes.h>
#include "Character.h"
#include "GameMap.h"
#include "gstring.h"
#include "core.h"

CQuest g_Quest;


CQuest::CQuest()
{
	m_dwNextButton = 0;
	m_dwAcceptButton = 0;
	m_dwCompleteButton = 0;
	m_dwRefuseButton = 0;
	m_dwConfirmButton = 0;
	m_dwLeftRefuseButton = 0;
	m_dwLeftAcceptButton = 0;
	m_dwSkipButton = 0;

	m_nQuestCount = 0;
	memset(m_aryQuestInfo, 0, sizeof(m_aryQuestInfo));

	m_nThemeCount = 0;
	memset(m_aryQuestTheme, 0, sizeof(m_aryQuestTheme));
}

CQuest::~CQuest()
{
}


int CQuest::GetQuestCount()
{
	return m_nQuestCount;
}

void CQuest::RefreshQuestInfo(BOOL bPrint)
{
	static BOOL bInit = FALSE;

	m_nQuestCount = 0;
	memset(m_aryQuestInfo, 0, sizeof(m_aryQuestInfo));
	//XMsg(L"RefreshQuestInfo=========1");
	UINT_PTR dwStoryTree = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STORY_GET_TREE));
	if (dwStoryTree != 0)
	{
		int nQuestCount = Dictionary_Get_Count(dwStoryTree);
		//XMsg(L"RefreshQuestInfo=========2:%d", nQuestCount);
		for (int i = 0; i < nQuestCount; i++)
		{
			if (m_nQuestCount >= MAX_QUEST_COUNT)
				break;
			UINT_PTR dwQuestPtr = Dictionary_Get_Item(dwStoryTree, i);
			DWORD dwLevel = 0;
			DWORD dwId = 0;
			UINT_PTR dwSort = 0;
			//XMsg(L"RefreshQuestInfo=========3");
			if (dwQuestPtr)
			{
				UINT_PTR dwRecommendLevel = __QWORD(dwQuestPtr + OFFSET_QUEST_LEVEL);
				//XMsg(L"RefreshQuestInfo=========4");
				if (dwRecommendLevel)
				{
					dwLevel = __WORD(dwRecommendLevel + OFFSET_LEVEL_INFO_OBJECT);
				}
				//XMsg(L"RefreshQuestInfo=========5");
				dwId = __DWORD(dwQuestPtr + OFFSET_QUSET_ID);	// public int QuestIndex; public class BinaryFlyweight
				dwSort = __QWORD(dwQuestPtr + OFFSET_QUSET_ESORT);	// public ESort Sort;
				UINT_PTR dwCode = __QWORD(dwQuestPtr + OFFSET_QUEST_NAME);	// public string QuestCode;
				//XMsg(L"RefreshQuestInfo=========6");

				if (dwCode != 0)
				{
					GString strCode(dwCode);
					strCode.GetString(m_aryQuestInfo[m_nQuestCount].szCode);
				}
				//XMsg(L"RefreshQuestInfo=========7");

				m_aryQuestInfo[m_nQuestCount].dwPtr = dwQuestPtr;
				m_aryQuestInfo[m_nQuestCount].dwId = dwId;
				m_aryQuestInfo[m_nQuestCount].nLevel = dwLevel;
				m_aryQuestInfo[m_nQuestCount].dwESort = (DWORD)dwSort;
				m_aryQuestInfo[m_nQuestCount].dwQuestSubIdx = __DWORD(dwQuestPtr + OFFSET_QUEST_SUB_INDEX); // public int SubIndex;
				m_nQuestCount++;
			}
			//XMsg(L"RefreshQuestInfo=========8");

			if (bPrint == TRUE)
			{
				XMsg(L"[Quest]  Quest information ptr [%llX], id [%X], level [%d], Code [%s], QuestIdx [%d], SubIdx [%d]", dwQuestPtr, dwId, dwLevel, m_aryQuestInfo[i].szCode, m_aryQuestInfo[i].dwId, m_aryQuestInfo[i].dwQuestSubIdx);
			}
		}
	}
}

UINT_PTR CQuest::_Navigation_OpenQuest(UINT_PTR dwQuestInfo)
{
	UINT_PTR dwVal1 = 0;
	UINT_PTR dwVal2 = 0;

	return CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_NAVIGATION_OPEN_QUEST), dwQuestInfo, (UINT_PTR)(&dwVal1), (UINT_PTR)(&dwVal2), 0, 0);
}

QuestInfo* CQuest::GetFirstQuest(UINT_PTR dwStartPtr)
{
	QuestInfo* pQuestInfo = NULL;
	
	int nMinLevel = 1000;
	DWORD dwMinId = 0xFFFF;

	// Epic Quest First
	for (int i = 0; i < m_nQuestCount; i++)
	{
		QuestInfo* pTempInfo = &m_aryQuestInfo[i];

		WCHAR szCurMapName[MEDIUM_STRING_LEN] = { 0, };
		g_GameMap.GetCurMapName(szCurMapName);

		if(pTempInfo->dwId == 0xB3F8 && wcscmp(szCurMapName, (WCHAR*)L"生命的大地頂端") == 0)
			continue;
		if (pTempInfo->dwId == 0x7EA && pTempInfo->dwQuestSubIdx == 1)
			continue;
		if(pTempInfo->dwESort != 0) continue;
		if (pTempInfo->dwPtr != 0 && pTempInfo->dwPtr != dwStartPtr)
		{
			if (pTempInfo->nLevel <= g_Character.GetCurLevel())
			{
				if ((pTempInfo->nLevel < nMinLevel) || (pTempInfo->nLevel == nMinLevel && pTempInfo->dwId < dwMinId))
				{
					nMinLevel = pTempInfo->nLevel;
					dwMinId = pTempInfo->dwId;
					pQuestInfo = pTempInfo;
				}
			}
		}
	}

	if (pQuestInfo == NULL)
	{
		WCHAR szCurMapName[MEDIUM_STRING_LEN] = { 0, };
		g_GameMap.GetCurMapName(szCurMapName);
		for (int i = 0; i < m_nQuestCount; i++)
		{
			QuestInfo* pTempInfo = &m_aryQuestInfo[i];
			if (pTempInfo->dwId == 0xB3F8 && wcscmp(szCurMapName, (WCHAR*)L"生命的大地頂端") == 0)
				continue;
			if (pTempInfo->dwId == 0x7EA && pTempInfo->dwQuestSubIdx == 1)
				continue;
			if (pTempInfo->dwESort == 0) continue;
			if (pTempInfo->dwPtr != 0 && pTempInfo->dwPtr != dwStartPtr)
			{
				if (pTempInfo->nLevel <= g_Character.GetCurLevel())
				{
					if ((pTempInfo->nLevel < nMinLevel) || (pTempInfo->nLevel == nMinLevel && pTempInfo->dwId < dwMinId))
					{
						nMinLevel = pTempInfo->nLevel;
						dwMinId = pTempInfo->dwId;
						pQuestInfo = pTempInfo;
					}
				}
			}
		}
	}


	return pQuestInfo;
}

QuestInfo* CQuest::GetFirstValidQuest(DWORD* aryQuestID, int nCount)
{
	QuestInfo* pQuestInfo = NULL;

	int nMaxLevel = 0;
	DWORD dwMinId = 0xFFFF;

	for (int i = 0; i < m_nQuestCount; i++)
	{
		QuestInfo* pTempInfo = &m_aryQuestInfo[i];
		if (pTempInfo->dwPtr != 0)
		{
			BOOL bTried = FALSE;
			for (int i = 0; i < nCount; i++)
			{
				if (aryQuestID[i] == pTempInfo->dwId)
				{
					bTried = TRUE;
					break;
				}
			}

			if(bTried)
				continue;

			if (pTempInfo->dwId != 0 && pTempInfo->dwQuestSubIdx != 0 && ((pTempInfo->nLevel > nMaxLevel) || (pTempInfo->nLevel == nMaxLevel && pTempInfo->dwId > dwMinId)))
			{
				nMaxLevel = pTempInfo->nLevel;
				dwMinId = pTempInfo->dwId;
				pQuestInfo = pTempInfo;
			}
		}
	}

	return pQuestInfo;
}

UINT_PTR CQuest::GetQuestPanel()
{
	UINT_PTR dwQuestPanel = 0;
	UINT_PTR dwMainHudUI = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAINHUDUI_GET_SIDEPANEL));
	if (dwMainHudUI)
		dwQuestPanel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SIDEPANEL_GET_QUEST_PANEL), dwMainHudUI);

	return dwQuestPanel;
}

BOOL CQuest::StartQuest(BOOL bOnlyCheck/*=FALSE*/)
{
	QuestInfo* pQuestInfo = NULL;

	UINT_PTR dwQuestPanel = GetQuestPanel();

	if (dwQuestPanel)
	{
		UINT_PTR dwList = __QWORD(dwQuestPanel + OFFSET_QUEST_CARDLIST);
		XMsg(L"[Quest] Quest List:%X", dwList);
		if (dwList)
		{
			int nCount = _CUIListNew_get_Count(dwList);
			XMsg(L"[Quest] Quest List Count:%d", nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwListItem = _CUIListNew_get_ListItem(dwList, i);
				XMsg(L"[Quest] Quest List Item:%d -> %X", i, dwListItem);
				if (dwListItem)
				{
					UINT_PTR dwTask = __QWORD(dwListItem + OFFSET_QUEST_TASKFLYWEIGHT);
					if (dwTask == 0) continue;

					int dwLevel = 0;
					UINT_PTR dwRecommendLevel = __QWORD(dwTask + OFFSET_QUEST_LEVEL);	// public Flyweight RecommendLevel;
					if (dwRecommendLevel)
						dwLevel = __WORD(dwRecommendLevel + OFFSET_LEVEL_INFO_OBJECT);
					if (dwLevel > g_Character.GetCurLevel()) continue;

					DWORD dwId = __DWORD(dwTask + OFFSET_QUSET_ID);	// public int QuestIndex; public class BinaryFlyweight
					UINT_PTR dwSort = __QWORD(dwTask + OFFSET_QUSET_ESORT);	// public ESort Sort;
					UINT_PTR dwCode = __QWORD(dwTask + OFFSET_QUEST_NAME);	// public string QuestCode;
					char szQuestName[MEDIUM_STRING_LEN] = { 0, };
					if (dwCode != 0)
					{
						GString strCode(dwCode);
						strCode.GetAnsiString(szQuestName);
					}

					XMsg(L"Task:%X,Level:%d,Sort:%d,Name:%s", dwTask, dwLevel, dwSort, szQuestName);
					//if(dwTask == pQuestInfo->dwPtr || dwTask2 == pQuestInfo->dwPtr)
					{
						UINT_PTR dwButton = __QWORD(dwListItem + OFFSET_QUESTBTN_START);
						DEBUG_PRINT(dwButton);
						if (dwButton)
						{
							if (bOnlyCheck == FALSE)
							{
								XMsg(L"Start Quest Button:%X", dwButton);
								CUIButtonTouch(dwButton);
							}

							return TRUE;
						}
					}
				}
			}
		}
	}

	return FALSE;
}

void CQuest::StopQuest()
{
	UINT_PTR dwQuestField = __Field(ADDR_FUNC_FIELD_GET_QUEST_NAVIGATION);

	if (dwQuestField != 0)
	{
		CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_NAVIGATION_STOP), dwQuestField, 0, 0, 1);
	}
}

BOOL CQuest::IsPlayingQuest()
{
	BOOL bIsFocusNavigation = _QuestPanel_IsFocusNavigation();
	BOOL bIsPlaying = QuestNavigation_get_IsPlaying();

	return (bIsFocusNavigation && bIsPlaying);
}

BOOL CQuest::_QuestPanel_IsFocusNavigation()
{
	// QuestPanel_IsFocusNavigation_m1142257190
	return (BOOL)(CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_IS_FOCUS_NAVIGATION)) & 0xFF);
}

BOOL CQuest::QuestNavigation_get_IsPlaying()
{
	BOOL bIsPlaying = FALSE;
	UINT_PTR dwQuestNavigationField = __Field(ADDR_FUNC_FIELD_GET_QUEST_NAVIGATION);
	if (dwQuestNavigationField != 0)
	{
		bIsPlaying = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_NAVIGATION_GET_IS_PLAYING), dwQuestNavigationField) & 0xFF);
	}

	return bIsPlaying;
}

void CQuest::GetQuestDialogButtons()
{
	m_dwNextButton = 0;
	m_dwAcceptButton = 0;
	m_dwCompleteButton = 0;
	m_dwRefuseButton = 0;
	m_dwConfirmButton = 0;
	m_dwLeftRefuseButton = 0;
	m_dwLeftAcceptButton = 0;
	m_dwSkipButton = 0;

	UINT_PTR dwwQuestDialog = GetQuestDialog();
	if (dwwQuestDialog)
	{
		UINT_PTR dwQuestControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_DLG_GET_CTRL), dwwQuestDialog);
		
		if (dwQuestControl != 0) // QuestDialog_Initialize_m3254355265
		{
			m_dwAcceptButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_ACCEPT);
			m_dwRefuseButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_REFUSE);
			m_dwNextButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_NEXT);
			m_dwCompleteButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_COMPLETE);
			m_dwConfirmButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_CONFIRM);
			m_dwLeftAcceptButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_LEFT_ACCEPT);
			m_dwLeftRefuseButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_LEFT_REFUSE);
			m_dwSkipButton = __QWORD(dwQuestControl + OFFSET_QUEST_TALK_BTN_SKIP);

			UINT_PTR dwActiveButton = 0;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwAcceptButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwRefuseButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwNextButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwCompleteButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwConfirmButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwLeftAcceptButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwLeftRefuseButton;
			if (dwActiveButton == 0)
				dwActiveButton = m_dwSkipButton;

			SetClickButtonWithHandle(dwActiveButton);
		}
	}
}

void CQuest::_SelectNext_OnUp()
{
	// SelectNext_OnUp_m1728868250
	if (m_dwNextButton)
	{
		_Static_set_Temp(m_dwNextButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_NEXT_ONUP));
	}
}

UINT_PTR CQuest::GetQuestDialog()
{
	return __Field(ADDR_FUNC_GET_QUEST_DLG);
}

int CQuest::GetQuestAutoState()
{
	int dwState = 0;
	// public static void RefreshTargetNamePlate(Agent agent)
	UINT_PTR dwVal1 = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_STRING_REF_INSTANCE));
	if (dwVal1)
	{
		UINT_PTR dwVal2 = __QWORD(dwVal1 + 0xB8);
		if (dwVal2)
		{
			UINT_PTR dwObject = __QWORD(dwVal2 + 0x1590);
			if (dwObject)
				dwState = (DWORD)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_OPTION_VALUE), dwObject, FALSE);
		}
	}

	return dwState;
}

BOOL CQuest::IsUseAutoAccept()
{
	// public class DialogAutoPlay : IHandler -> public void OnUp()
	return GetQuestAutoState() == 2;
}

void CQuest::PlayAutoQuest()
{
	UINT_PTR dwCtrl = GetQuestDialogCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwQuestBtn = __QWORD(dwCtrl + OFFSET_QUESTAUTO_PLAY);
		if (dwQuestBtn)
		{
			CUIButtonTouch(dwQuestBtn);
		}
	
	}
}

UINT_PTR CQuest::GetQuestDialogCtrl()
{
	UINT_PTR dwQuestDlgCtrl = 0;

	UINT_PTR dwQuestDlg = GetQuestDialog();
	if (dwQuestDlg != 0)
	{
		// QuestDialog_get_Control_m3604125925
		dwQuestDlgCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_QUEST_CTRL), dwQuestDlg);
	}

	return dwQuestDlgCtrl;
}

UINT_PTR CQuest::GetQuestDlgListCtrl()
{
	UINT_PTR dwListCtrl = 0;

	UINT_PTR dwQuestDlgCtrl = GetQuestDialogCtrl();
	if (dwQuestDlgCtrl && !IsBadReadPtr((void*)(dwQuestDlgCtrl + OFFSET_QUEST_DLG_LIST), 4))
	{
		dwListCtrl = __QWORD(dwQuestDlgCtrl + OFFSET_QUEST_DLG_LIST);
	}

	return dwListCtrl;
}

DWORD CQuest::GetStartableQuestCount()
{
	DWORD dwItemCnt = 0;
	UINT_PTR dwListCtrl = GetQuestDlgListCtrl();
	if (dwListCtrl)
		dwItemCnt = _CUIListNew_get_Count(dwListCtrl); // CUIListNew_get_Count_m1003683670
	return dwItemCnt;
}

UINT_PTR CQuest::GetStartableQuestCtrl(int nIdx)
{
	UINT_PTR dwQuestListItemCtrl = 0;
	UINT_PTR dwListCtrl = GetQuestDlgListCtrl();
	if (dwListCtrl)
	{
		if (GetStartableQuestCount() > 0)
		{
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwListCtrl, nIdx);
			DEBUG_PRINT(dwListItem);
			if (dwListItem != 0)
			{
				UINT_PTR dwListInfo = __QWORD(dwListItem + OFFSET_LISTNEW_CTRL);
				DEBUG_PRINT(dwListInfo);
				if (dwListInfo)
				{
					dwQuestListItemCtrl = __QWORD(dwListInfo + OFFSET_BTN_CTRL_LISTNEW);
					DEBUG_PRINT(dwQuestListItemCtrl);
				}
			}
		}
	}
	
	return dwQuestListItemCtrl;
}

void CQuest::_SelectAccept_OnUp()
{
	// SelectAccept_OnUp_m3673096823
	if (m_dwAcceptButton != 0)
	{
		_Static_set_Temp(m_dwAcceptButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_ACCEPT_ONUP));
	}
}

void CQuest::_SelectLeftAccept_OnUp()
{
	// SelectAccept_OnUp_m3673096823
	if (m_dwLeftAcceptButton != 0)
	{
		_Static_set_Temp(m_dwLeftAcceptButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_ACCEPT_ONUP));
	}
}

void CQuest::_SelectQuest_OnUp(UINT_PTR dwQuestBtn)
{
	// SelectQuest_OnUp_m2891998072
	if (dwQuestBtn != 0)
	{
		_Static_set_Temp(dwQuestBtn);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_QUEST_ONUP));
	}
}

void CQuest::_SelectComplete_OnUp()
{
	// SelectComplete_OnUp_m696048571
	if (m_dwCompleteButton != 0)
	{
		_Static_set_Temp(m_dwCompleteButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_COMPLETE_ONUP));
	}
}

void CQuest::_SelectConfirm_OnUp()
{
	// SelectComplete_OnUp_m696048571
	if (m_dwConfirmButton != 0)
	{
		_Static_set_Temp(m_dwConfirmButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_COMPLETE_ONUP));
	}
}

void CQuest::_SelectSkip_OnUp()
{
	// Skip_OnUp_m50931231
	if (m_dwSkipButton != 0)
	{
		_Static_set_Temp(m_dwSkipButton);
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SKIP_ONUP));

		XMsg(L"[Quest] Skip quest dialog");
	}
}

void CQuest::_QuestDialog_Close()
{
	//QuestDialog_Close_m2209387229
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_DLG_CLOSE));
}

BOOL CQuest::ClickQuestDialogButton()
{
	BOOL bClick = FALSE;

	XMsg(L"[Quest] ClickQuestDialogButton");
	if (GetQuestDialog() != 0)
	{
		XMsg(L"[Quest] Get Quest button handles");
		GetQuestDialogButtons();

		if (GetGameCtrlActiveHierarchy(m_dwSkipButton) != 0)
		{
			XMsg(L"[Quest] Skip in quest dialog");
			_SelectSkip_OnUp();
			bClick = TRUE;
		}
		else if (GetGameCtrlActiveHierarchy(m_dwCompleteButton))
		{
			XMsg(L"[Quest] Complete in quest dialog");
			_SelectComplete_OnUp();
			bClick = TRUE;
		}
		else if (GetGameCtrlActiveHierarchy(m_dwAcceptButton))
		{
			XMsg(L"[Quest] Accept in quest dialog");
			_SelectAccept_OnUp();
			bClick = TRUE;
		}
		else if (GetGameCtrlActiveHierarchy(m_dwConfirmButton))
		{
			XMsg(L"[Quest] Click ok button in quest dialog");
			_SelectConfirm_OnUp();
			bClick = TRUE;
		}
		else if (GetGameCtrlActiveHierarchy(m_dwLeftAcceptButton))
		{
			XMsg(L"[Quest] Click left accecpt button in quest dialog");
			_SelectLeftAccept_OnUp();
			bClick = TRUE;
		}
		else if (GetGameCtrlActiveHierarchy(m_dwNextButton))
		{
			XMsg(L"[Quest] Navigate next page in quest dialog");
			_SelectNext_OnUp();
			bClick = TRUE;
		}
		else
		{
			XMsg(L"[Quest] Quest button list showed");
			int nButtonCount = GetStartableQuestCount();
			XMsg(L"[Quest] Close Button Count = %d", nButtonCount);
			for (int i = 0; i < nButtonCount; i++)
			{
				UINT_PTR dwFirstQuestBtn = GetStartableQuestCtrl(i);
				if (dwFirstQuestBtn && GetGameCtrlActiveHierarchy(dwFirstQuestBtn))
				{
					XMsg(L"[Quest] Select a quest in quest dialog");
					_SelectQuest_OnUp(dwFirstQuestBtn);
					bClick = TRUE;
					break;
				}
			}
		}
	}

	return bClick;
}

void CQuest::RewardConfimOnUp()
{
	// Confirm_OnUp_m1445434706

	////////////////////////////////////// UI Interaction Record ///////////////////////////////
	UINT_PTR dwRewardPopup = GetQuestRewardPopupCtrl();
	if (dwRewardPopup)
	{
		UINT_PTR dwConfirmBtn = __QWORD(dwRewardPopup + OFFSET_QRP_CONFIRM_BUTTON);
		if (dwConfirmBtn)
			CUIButtonTouch(dwConfirmBtn);
			//SetClickButtonWithHandle(dwConfirmBtn);
	}
	////////////////////////////////////////////////////////////////////////////////////////////

	//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QRP_CONFIRM));
}

BOOL CQuest::IsQuestRewardPopupDisplayed()
{
	BOOL bDisplayed = FALSE;

	UINT_PTR dwRewardPopup = GetQuestRewardPopupCtrl();
	if (dwRewardPopup)
	{
		UINT_PTR dwConfirmBtn = __QWORD(dwRewardPopup + OFFSET_QRP_CONFIRM_BUTTON);
		if (dwConfirmBtn)
			bDisplayed = GetGameCtrlActiveHierarchy(dwConfirmBtn);
	}

	return bDisplayed;
}

UINT_PTR CQuest::GetQuestRewardPopupField()
{
	return __Field(ADDR_FUNC_FIELD_GET_QUEST_REWARD_POPUP);
}

UINT_PTR CQuest::GetQuestRewardPopupCtrl()
{
	// QuestRewardPopup_get_Control_m787686730
	UINT_PTR dwQuestRewardControl = 0;
	UINT_PTR dwQuestRewardField = GetQuestRewardPopupField();
	if (dwQuestRewardField != 0)
	{
		dwQuestRewardControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_REWARD_POPUP_GET_CONTROL), dwQuestRewardField);
	}

	return dwQuestRewardControl;
}

BOOL CQuest::IsOpenCrystalGarden()
{
	return __IsValidField(ADDR_FUNC_QUEST_FIELD_GET_CRYSTAL_GARDEN);
}

UINT_PTR CQuest::ConfirmCrystalGarden()
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_CRYSTAL_GARDEN_CONFIRM), 1);
}

UINT_PTR CQuest::GetCommonAlertPopup()
{
	UINT_PTR qwCommon = 0;
	UINT_PTR qwGlobal = _Static_Get_Global();
	if(qwGlobal)
		qwCommon = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_STATIC_GET_COMMON_ALERT_POPUP), qwGlobal);

	return qwCommon;
}

BOOL CQuest::IsOpenCommonAlertPopup()
{
	BOOL bOpen = FALSE;

	// public static void SetCostData(string costIcon, int costValue)
	UINT_PTR dwCommonAlertPopup = GetCommonAlertPopup();
	if (dwCommonAlertPopup != 0)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMMON_ALERT_GET_CONTROL), dwCommonAlertPopup);
		if(dwCtrl != 0)
			bOpen = TRUE;
	}

	return bOpen;
}

BOOL CQuest::IsQuestMoveCommonAlert()
{
	BOOL bRet = FALSE;

	UINT_PTR dwCommonAlertPopup = GetCommonAlertPopup();
	if (dwCommonAlertPopup)
	{
		UINT_PTR dwString = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMMON_ALERT_GET_TITLE), dwCommonAlertPopup);
		if (dwString)
		{
			GString strTitle(dwString);
			char szTitle[MEDIUM_STRING_LEN] = { 0, };
			strTitle.GetAnsiString(szTitle);
			XMsg(L"Common Alert Popup Title:%s", szTitle);
			if (strcmp(szTitle, "任務移動") == 0)
				bRet = TRUE;
		}
	}

	return bRet;
}

void CQuest::ClickCommonAlertConfirm(BOOL bCancel/*=FALSE*/)
{
	if(bCancel)
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_COMMON_ALERT_FUNC_ON_CONFIRM_EVENT));
	else
	{
		UINT_PTR dwAlertDlg = GetCommonAlertPopup();
		if (dwAlertDlg)
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMMON_ALERT_DO_CONFIRM), dwAlertDlg);
	}
}

BOOL CQuest::IsOpenForceTutorialDialog()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_FORCE_TUTORIAL_DIALOG);
}

void CQuest::CloseForceTutorialDialog()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FORCE_TUTORIAL_COMMANDER_END));
}

UINT_PTR CQuest::GetQuestInfo()
{
	UINT_PTR dwQuest = 0;
	UINT_PTR dwProperty = GetEntityUserProperty();

	if (dwProperty != 0)
	{
		dwQuest = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_PROPERTY_GET_QUEST), dwProperty);
	}

	return dwQuest;
}

BOOL CQuest::RefreshQuestTheme(BOOL bPrint)
{
	static BOOL bInit = FALSE;
	if (bInit == FALSE)
	{
		RewardQuestTheme(0);
		bInit = TRUE;
	}

	m_nThemeCount = 0;
	memset(m_aryQuestTheme, 0, sizeof(m_aryQuestTheme));

	UINT_PTR dwQuest = GetQuestInfo();
	if (dwQuest != 0)
	{
		UINT_PTR dwThemeTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_GET_THEME_TREE), dwQuest);
		if (bPrint)
			DEBUG_PRINT(dwThemeTree);
		if (dwThemeTree != 0)
		{
			int nThemeCount = Dictionary_Get_Count(dwThemeTree);
			if (bPrint)
				XMsg(L"QuestThemeCount:%d", nThemeCount);
			if (nThemeCount > MAX_THEME_COUNT)
				nThemeCount = MAX_THEME_COUNT;

			for (int i = 0; i < nThemeCount; i++)
			{
				UINT_PTR dwValue = QuestTheme_Dictionary_Get_Item(dwThemeTree, i);
				if (dwValue)
				{
					QuestTheme* pQuestTheme = &m_aryQuestTheme[m_nThemeCount];
					pQuestTheme->dwPtr = dwValue;
					pQuestTheme->dwThemeIndex = __DWORD(dwValue + 0x18);
					CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_THEME_CONTAINER_GET_STATUS), dwValue, (UINT_PTR)&pQuestTheme->dwRecvReward, (UINT_PTR)&pQuestTheme->dwAchieveCount, (UINT_PTR)&pQuestTheme->dwGoalCount);
					if (bPrint == TRUE)
					{
						XMsg(L"[Quest Theme] Ptr[%X], ThemeIndex[%X], RecvReward[%d], AchieveCount[%d], GoalCount[%d]",
							pQuestTheme->dwPtr, pQuestTheme->dwThemeIndex, pQuestTheme->dwRecvReward, pQuestTheme->dwAchieveCount, pQuestTheme->dwGoalCount);
					}
					m_nThemeCount++;
				}
			}
		}
	}

	return TRUE;
}

QuestTheme* CQuest::GetRewardQuestTheme()
{
	QuestTheme* pQuestTheme = NULL;

	for (int i = 0; i < m_nThemeCount; i++)
	{
		if (m_aryQuestTheme[i].dwPtr != 0 && m_aryQuestTheme[i].dwRecvReward == 0 && m_aryQuestTheme[i].dwGoalCount != 0 && m_aryQuestTheme[i].dwAchieveCount >= m_aryQuestTheme[i].dwGoalCount)
		{
			pQuestTheme = &m_aryQuestTheme[i];
			break;
		}
	}

	return pQuestTheme;
}

void CQuest::RewardQuestTheme(DWORD dwThemeIndex)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEST_REWARD_THEME_SEND), dwThemeIndex);
}

void CQuest::StopQuestNavigation()
{
	XMsg(L"[StopQuest] Stop Auto quest...");
	g_Quest.StopQuest();
}