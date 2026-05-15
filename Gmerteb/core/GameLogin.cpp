#include "stdafx.h"
#include "Character.h"
#include "GameLogin.h"
#include "general.h"
#include "core.h"
#include "../proc/SettingInfo.h"

CGameLogin g_GameLogin;

CGameLogin::CGameLogin()
{
	m_dwCreatedCharacSlotCnt = 0;
	memset(m_aryCharacterSlotInfo, 0, sizeof(m_aryCharacterSlotInfo));
}

CGameLogin::~CGameLogin()
{

}

BOOL CGameLogin::IsOpenTouchStart()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwTitle = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_TITLE), dwStatic);
		if (dwTitle != 0)
		{
			UINT_PTR dwTitleServerJoin = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_TITLE_GET_SERVER_JOIN), dwTitle);
			if (dwTitleServerJoin != 0)
			{
				bOpen = TRUE;
			}
		}
	}
	return bOpen;
}

UINT_PTR GetServerGroupList()
{
	UINT_PTR dwGroupList = 0;

	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwTitle = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_TITLE), dwStatic);
		if (dwTitle != 0)
		{
			UINT_PTR dwTitleServerJoin = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_TITLE_GET_SERVER_JOIN), dwTitle);
			if (dwTitleServerJoin != 0)
			{
				UINT_PTR dwServerJoinControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_SERVER_JOIN_GET_CONTROL), dwTitleServerJoin);
				if (dwServerJoinControl != 0)
					dwGroupList = __QWORD(dwServerJoinControl + OFFSET_SERVER_LIST_GROUP);
			}
		}
	}
	return dwGroupList;
}

BOOL CGameLogin::IsOpenServerList()
{
	BOOL bOpen = FALSE;
	
	UINT_PTR dwGroupList = GetServerGroupList();
	if (dwGroupList != 0)
	{
		DWORD dwListVisible = GetGameCtrlActiveHierarchy(dwGroupList);
		if (dwListVisible != 0)
		{
			bOpen = TRUE;
		}
	}
	return bOpen;
}

int CGameLogin::GetServerGroupCount()
{
	int nCount = 0;
	UINT_PTR dwGroupList = GetServerGroupList();
	if (dwGroupList != 0)
	{
		UINT_PTR dwNewList = __QWORD(dwGroupList + 0x28);
		if (dwNewList != 0)
		{
			nCount = _CUIListNew_get_Count(dwNewList);
		}
	}

	return nCount;
}

BOOL CGameLogin::IsOpenCharacterList()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby != 0)
		{
			UINT_PTR dwCharacterSelect = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_SELECT), dwLobby);
			if (dwCharacterSelect != 0)
			{
				UINT_PTR dwCharacterSelectControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_CONTROL), dwCharacterSelect);
				if (dwCharacterSelectControl != 0)
				{
					UINT_PTR dwCreateButton = __QWORD(dwCharacterSelectControl + OFFSET_CREATECHARACTER_BTN);
					if (dwCreateButton && GetGameCtrlActiveHierarchy(dwCreateButton))
						bOpen = TRUE;
				}
			}
		}
	}
	return bOpen;
}

UINT_PTR CGameLogin::GetServerJoinControl()
{
	UINT_PTR dwServerJoinControl = 0;

	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwTitle = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_TITLE), dwStatic);
		if (dwTitle != 0)
		{
			UINT_PTR dwTitleServerJoin = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_TITLE_GET_SERVER_JOIN), dwTitle);
			if (dwTitleServerJoin != 0)
				dwServerJoinControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_SERVER_JOIN_GET_CONTROL), dwTitleServerJoin);
		}
	}

	return dwServerJoinControl;
}

WCHAR g_aryServerString[e_ContinentType_Num][MAX_SERVER_COUNT][MEDIUM_STRING_LEN] =
{
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜"), _T("艾里西溫"), _T("依諾西斯") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜"), _T("艾里西溫"), _T("依諾西斯"), _T(""), _T("温迪亞"), _T("凯伊尼") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜") }
};

BOOL CGameLogin::LoginToGameByTouch()
{
	BOOL bEnter = FALSE;

	UINT_PTR dwJoinCtrl = GetServerJoinControl();
	if (dwJoinCtrl)
	{
		UINT_PTR dwChildItem = __QWORD(dwJoinCtrl + OFFSET_RECENT_ITEM);
		DEBUG_PRINT(dwChildItem);
		if (dwChildItem)
		{
			UINT_PTR dwGroup = __QWORD(dwChildItem + OFFSET_GAMESERVER_GROUP);
			DEBUG_PRINT(dwGroup);

			UINT_PTR dwText = __QWORD(dwChildItem + OFFSET_CHILDITEM_TEXT); 
			WCHAR wszItemName[MAX_STRING_LEN] = { 0, };
			_CUIText_GetText(dwText, wszItemName);

			DWORD dwServerNo = g_SettingInfo.GetServerNoToEnter();
			if (dwGroup)
			{
				XMsg(L"Original Recent Server No:%d -> %d, %s -> %s", __WORD(dwGroup + 0x10), dwServerNo, wszItemName, g_aryServerString[g_SettingInfo.GetMajor()->dwContinent][dwServerNo - 1]);
				if (dwServerNo == __WORD(dwGroup + 0x10) || wcscmp(wszItemName, g_aryServerString[g_SettingInfo.GetMajor()->dwContinent][dwServerNo - 1]) == 0)
				{
					XMsg(L"Screen touch to current server");
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_BY_TOUCH));
					bEnter = TRUE;
				}
			}
			else
			{
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_BY_TOUCH));
				bEnter = TRUE;
			}
		}
	}

	return bEnter;
}

void CGameLogin::SelectGameServer(int nServerNo)
{
	if (nServerNo >= 0 && nServerNo <= MAX_SERVER_COUNT)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_QA_AWAY_SEND), nServerNo);
	}
}

UINT_PTR CGameLogin::GetPlayerPropertyInfo(UINT_PTR dwCharacterData)
{
	UINT_PTR dwPlayer = 0;
	if (dwCharacterData)
	{
		UINT_PTR dwProperty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_PROPERTY), dwCharacterData);
		if (dwProperty)
		{
			dwPlayer = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_INFO), dwProperty);
		}
	}
	return dwPlayer;
}

BOOL CGameLogin::GetCharacNameFromData(UINT_PTR dwPlayerInfo, WCHAR* wszName)
{
	if (dwPlayerInfo)
	{
		UINT_PTR dwPlayer = GetPlayerPropertyInfo(dwPlayerInfo);
		if (dwPlayer)
		{
			UINT_PTR dwCharacNameAddr = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_NAME), dwPlayer);
			GString strName(dwCharacNameAddr);
			strName.GetString(wszName);
			return TRUE;
		}
	}

	return FALSE;
}

DWORD CGameLogin::GetCharacterLevelFromData(UINT_PTR dwPlayerInfo)
{
	DWORD dwLevel = 0;

	if (dwPlayerInfo)
	{
		UINT_PTR dwPlayer = GetPlayerPropertyInfo(dwPlayerInfo);
		if (dwPlayer)
			dwLevel = g_Character._GetPlayerLevel(dwPlayer);
	}
	return dwLevel;
}

DWORD CGameLogin::GetCharacterJobFromData(UINT_PTR dwPlayerInfo)
{
	DWORD dwJob = 0;

	if (dwPlayerInfo)
	{
		UINT_PTR dwPlayer = GetPlayerPropertyInfo(dwPlayerInfo);
		if (dwPlayer)
			dwJob = g_Character.GetPlayerJob(dwPlayer);
	}
	return dwJob;
}

UINT_PTR CGameLogin::GetSelectedCharacData()
{
	UINT_PTR dwSelectedCharacData = 0;
	UINT_PTR dwCharacControl = GetLobbyCharacControl();
	if (dwCharacControl)
	{
		dwSelectedCharacData = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_SELECTED_CHARAC), dwCharacControl);
	}

	return dwSelectedCharacData;
}

UINT_PTR CGameLogin::GetLobbyCharacControl()
{
	UINT_PTR dwLobbyControl = 0;

	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic)
	{
		UINT_PTR dwLobbyObject = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobbyObject)
		{
			UINT_PTR dwCharacterSelect = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_SELECT), dwLobbyObject);
			if (dwCharacterSelect)
			{
				dwLobbyControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_CONTROL), dwCharacterSelect);
			}
		}
	}

	return dwLobbyControl;
}

UINT_PTR CGameLogin::GetCharacter2Ctrl()
{
	UINT_PTR dwCharacter2Ctrl = 0;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby)
		{
			UINT_PTR dwLobbyCharacter2 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOBBY_GET_CHARACTERCREATE2), dwLobby);
			if (dwLobbyCharacter2)
				dwCharacter2Ctrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTERCREATE2_GET_CONTROL), dwLobbyCharacter2);
		}
	}
	return dwCharacter2Ctrl;
}

void CGameLogin::SetCharacterName(WCHAR* wszName)
{
	UINT_PTR dwCharName = GString::CreateStringFromCharArray(wszName);

	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_NICNAME_CALLBACK_INPUT), dwCharName, 1);
}


UINT_PTR CGameLogin::GetLobbyCharacterInfo(WCHAR* wszCharacName, UINT_PTR &dwCharacData)
{
	// CharacterSelect_RefreshAllSlot_m3171888531 참고
	XMsg(L"[Login] Find Character Name");

	UINT_PTR dwCharacPlayerInfo = 0;

	UINT_PTR dwLobbyControl = GetLobbyCharacControl();
	if (dwLobbyControl)
	{
		for (int nCharacNo = 0; nCharacNo < MAX_CHARACTER_SLOT_COUNT; nCharacNo++)
		{
			UINT_PTR dwCharacDataStart = __QWORD(dwLobbyControl + OFFSET_CHARACTER_DATA_START);
			UINT_PTR v12 = __QWORD(dwCharacDataStart + 8 * nCharacNo + OFFSET_CHARACTER_DATA_OFFSET);

			UINT_PTR v13 = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_LOBBY_DATA), v12, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHARACTER_SLOT_MANAGER)));
			if (!v13)
			{
				XMsg(L"[Login] Character Count <%d>", nCharacNo + 1);
				break;
			}
			UINT_PTR dwCharacterData = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_DATA), v13);
			if (!dwCharacterData)
			{
				XMsg(L"[Login] Character Count <%d>", nCharacNo);
				break;
			}
			UINT_PTR v15 = __QWORD(dwCharacterData + OFFSET_CHARACTER_REAL_DATA);
			WCHAR wsz16Name[MEDIUM_STRING_LEN] = { 0, };
			GetCharacNameFromData(v15, wsz16Name);
			DWORD dwLevel = GetCharacterLevelFromData(v15);
			XMsg(L"[Login] Character Info <%d> Name:(%s) Level:(%d) <llX> <llX>", nCharacNo, wsz16Name, dwLevel,v15, v13);
			if (!wcscmp(wszCharacName, wsz16Name))
			{
				XMsg(L"[Login] Find Character <%ls>", wszCharacName);
				dwCharacPlayerInfo = v15;
				dwCharacData = v13;
				break;
			}
		}
	}

	return dwCharacPlayerInfo;
}

int CGameLogin::GetCharacterSlotNo(WCHAR* wszName)
{
	int nNo = -1;
	for (int i = 0;i < m_dwCreatedCharacSlotCnt; i++)
	{
		PCharacterSlotInfo pInfo = &m_aryCharacterSlotInfo[i];
		if (wcscmp(pInfo->szCharacterName, wszName) == 0)
		{
			nNo = i;
			break;
		}
	}
	return nNo;
}

UINT_PTR CGameLogin::GetLobbyCharacterInfo(int nCharacter, UINT_PTR &dwCharacData)
{
	XMsg(L"[Login] Find Character");

	UINT_PTR dwCharacPlayerInfo = 0;

	UINT_PTR dwLobbyControl = GetLobbyCharacControl();
	if (dwLobbyControl)
	{
		UINT_PTR dwCharacDataStart = __QWORD(dwLobbyControl + OFFSET_CHARACTER_DATA_START);
		UINT_PTR v12 = __QWORD(dwCharacDataStart + 4 * nCharacter + OFFSET_CHARACTER_DATA_OFFSET);

		dwCharacData = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_LOBBY_DATA), v12, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHARACTER_SLOT_MANAGER)));
		XMsg(L"[Login] Character Data [%llX]", dwCharacData);
		if (dwCharacData != 0)
		{
			UINT_PTR dwCharacterData = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_DATA), dwCharacData);
			if (dwCharacterData != 0)
			{
				dwCharacPlayerInfo = __QWORD(dwCharacterData + OFFSET_CHARACTER_REAL_DATA);
			}
			else
			{
				XMsg(L"[Login] Character Index <%d>", nCharacter);
			}
		}
		else
		{
			XMsg(L"[Login] Character Index <%d>", nCharacter + 1);
		}
	}

	return dwCharacPlayerInfo;
}

void CGameLogin::SelectCharacterWithData(UINT_PTR dwPlayerInfo)
{
	if (dwPlayerInfo)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_SELECT_CHARACTER), dwPlayerInfo);
	}
}

int CGameLogin::GetCurSeletedCharIdx()
{
	int nCharIdx = -1;
	UINT_PTR dwSelectedData = GetSelectedCharacData();
	for (int i = 0; i < GetCreatedSlotCount(); i++)
	{
		PCharacterSlotInfo pDstCharacInfo = &m_aryCharacterSlotInfo[i];
		if (dwSelectedData != 0 && dwSelectedData == pDstCharacInfo->dwCharacterData)
		{
			nCharIdx = i;
			break;
		}
	}

	return nCharIdx;
}

BOOL CGameLogin::SelectLobbyCharacter(WCHAR* wszCharacName)
{
	BOOL bSelected = FALSE;

	UINT_PTR dwCharacData = 0;
	UINT_PTR dwPlayerInfo = GetLobbyCharacterInfo(wszCharacName, dwCharacData);
	if (dwPlayerInfo)
	{
		UINT_PTR dwSelectedData = GetSelectedCharacData();
		if (dwSelectedData && dwSelectedData == dwCharacData)
		{
			XMsg(L"[Login] Already selected character");
			bSelected = TRUE;
		}
		else
		{
			XMsg(L"[Login] Selecting character");
			SelectCharacterWithData(dwPlayerInfo);
		}
	}
	else
	{
		XMsg(L"[Login] No character. Enter by selected character.");
		bSelected = TRUE;
	}

	return bSelected;
}

BOOL CGameLogin::SelectLobbyCharacter(int nCharacter)
{
	BOOL bSelected = FALSE;

	UINT_PTR dwSelectedData = GetSelectedCharacData();
	DEBUG_PRINT(dwSelectedData);
	PCharacterSlotInfo pDstCharacInfo = &m_aryCharacterSlotInfo[nCharacter];
	if (dwSelectedData)
	{
		if (dwSelectedData == pDstCharacInfo->dwCharacterData)
		{
			XMsg(L"[Login] Character already selected");
			bSelected = TRUE;
		}
	}

	if(bSelected == FALSE)
	{
		XMsg(L"[Login] Select character (%d)th", nCharacter + 1);
		SelectCharacterWithData(pDstCharacInfo->dwCharacterPlayerInfo);
	}

	return bSelected;
}

void CGameLogin::StartMapleStoryGame()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_START_GAME));
}

int CGameLogin::GetCharacterSlotCount()
{
	int dwSlotCnt = 0;
	UINT_PTR dwEntityAccount = GetEntityAccount();
	if (dwEntityAccount)
		dwSlotCnt = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CHARACTER_SLOT_COUNT), dwEntityAccount) & 0xFF;
	return dwSlotCnt;
}

void CGameLogin::RefreshCharacterSlotCount(BOOL bPrint/*= FALSE*/)
{
	m_dwCreatedCharacSlotCnt = 0;
	memset(m_aryCharacterSlotInfo, 0, sizeof(m_aryCharacterSlotInfo));

	g_Character.m_nLobbyCharacCnt = 0;
	memset(g_Character.m_aryLobbyCharacData, 0, sizeof(g_Character.m_aryLobbyCharacData));

	UINT_PTR dwLobbyCtrl = GetLobbyCharacControl();
	if (bPrint)
		DEBUG_PRINT(dwLobbyCtrl);
	if (dwLobbyCtrl)
	{
		int dwCharacterSlotCnt = GetCharacterSlotCount();
		if (bPrint)
			DEBUG_PRINT(dwCharacterSlotCnt);
		do
		{
			PCharacterSlotInfo pSlotInfo = &m_aryCharacterSlotInfo[m_dwCreatedCharacSlotCnt];
			CharacLobbyData* pCharacInfo = &g_Character.m_aryLobbyCharacData[g_Character.m_nLobbyCharacCnt];
			UINT_PTR dwCharacDataStart = __QWORD(dwLobbyCtrl + OFFSET_CHARACTER_DATA_START);
			if (bPrint)
				DEBUG_PRINT(dwCharacDataStart);
			UINT_PTR v12 = __QWORD(dwCharacDataStart + 8 * m_dwCreatedCharacSlotCnt + OFFSET_CHARACTER_DATA_OFFSET);
			if (bPrint)
				DEBUG_PRINT(v12);
			if (v12 == 0)
				break;

			UINT_PTR dwAttachPointItem = __QWORD(v12 + 0x18);	// public class CharacterSelect.AttachPointItem, public GameObject attach;
			DEBUG_PRINT(dwAttachPointItem);
			if (dwAttachPointItem == 0)
				break;

			UINT_PTR dwSlotManager = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHARACTER_SLOT_MANAGER));
			DEBUG_PRINT(dwSlotManager);
			if (dwSlotManager == 0)
				break;
			UINT_PTR v13 = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_LOBBY_DATA), dwAttachPointItem, dwSlotManager);
			DEBUG_PRINT(v13);
			pSlotInfo->dwCharacterData = v13;
			if (bPrint)
				XMsg(L"Current CharacterData %d => [%llX]", m_dwCreatedCharacSlotCnt, v13);
			UINT_PTR dwCharacterData = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_DATA), v13);
			if (!dwCharacterData)
				break;
			UINT_PTR v15 = __QWORD(dwCharacterData + OFFSET_CHARACTER_REAL_DATA);
			pSlotInfo->dwCharacterPlayerInfo = v15;
			pSlotInfo->qwCharacterNo = __QWORD(dwCharacterData + OFFSET_CHARACTERDATA_CHARNO);

			pSlotInfo->bBurning = FALSE;//(BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IS_BURNING_ACTIVE), pSlotInfo->qwCharacterNo) & 0xFF);

			GetCharacNameFromData(v15, pSlotInfo->szCharacterName);
			pSlotInfo->dwLevel = GetCharacterLevelFromData(v15);
			pCharacInfo->nLevel = pSlotInfo->dwLevel;
			wcscpy(pCharacInfo->wszName, pSlotInfo->szCharacterName);
			pCharacInfo->dwJob = GetCharacterJobFromData(v15);
			if (bPrint)
				XMsg(L"[Login] Slot Character Info <%d> Name:(%s) Level:(%d) Data: (%X) CharacterNo:(%llX) Burning(%d)", m_dwCreatedCharacSlotCnt + 1, pSlotInfo->szCharacterName, pSlotInfo->dwLevel, pSlotInfo->dwCharacterData, pSlotInfo->qwCharacterNo, pSlotInfo->bBurning);
			m_dwCreatedCharacSlotCnt++;
			g_Character.m_nLobbyCharacCnt++;
		} while (m_dwCreatedCharacSlotCnt < dwCharacterSlotCnt);

		if (bPrint)
			XMsg(L"[Login] Character created slot count: %d/%d", m_dwCreatedCharacSlotCnt, dwCharacterSlotCnt);
		if (bPrint)
		{
			XMsg(L"LobbyUser Count:%d", g_Character.m_nLobbyCharacCnt);
			for (int i = 0; i < g_Character.m_nLobbyCharacCnt; i++)
			{
				CharacLobbyData* pData = &g_Character.m_aryLobbyCharacData[i];
				XMsg(L"==LobbyUser (%d)->%s, Level:%d,Job:%d", i, pData->wszName, pData->nLevel, pData->dwJob);
			}
		}
	}
}

int CGameLogin::GetCreatedSlotCount()
{
	return m_dwCreatedCharacSlotCnt;
}

int CGameLogin::GetFirstEnterableCharacter()
{
	int nIndex = -1;
	if (m_dwCreatedCharacSlotCnt > 0)
	{
		if (g_SettingInfo.GetSchedule()->bAutoChangeCharacter2)
		{
			for (int i = 0; i < m_dwCreatedCharacSlotCnt; i++)
			{
				PCharacterSlotInfo pSlotInfo = &m_aryCharacterSlotInfo[i];
				if (pSlotInfo->dwLevel < g_SettingInfo.GetSchedule()->dwThresholdLevel1)
				{
					nIndex = i;
					break;
				}
			}
		}
		else if (g_SettingInfo.GetSchedule()->bAutoChangeCharacter)
		{
			{
				for (int i = 0; i < m_dwCreatedCharacSlotCnt; i++)
				{
					PCharacterSlotInfo pSlotInfo = &m_aryCharacterSlotInfo[i];
					if (pSlotInfo->dwLevel < g_SettingInfo.GetSchedule()->dwThresholdLevel0)
					{
						nIndex = i;
						break;
					}
				}
			}
		}
		
		if (nIndex == -1 && m_dwCreatedCharacSlotCnt < GetCharacterSlotCount())
			nIndex = m_dwCreatedCharacSlotCnt;
	}
	else
		nIndex = 0;

	return nIndex;
}

BOOL CGameLogin::GetBurningCharacterExist()
{
	BOOL bExist = FALSE;
	for (int i = 0; i < GetCreatedSlotCount(); i++)
	{
		PCharacterSlotInfo pSlotInfo = &m_aryCharacterSlotInfo[i];
		if (pSlotInfo->bBurning == TRUE)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

E_JobType GetJobTypeFromJobSlotItem(UINT_PTR dwJobSlotItem)
{
	E_JobType nJobType = e_JobType_None;

	do 
	{
		if (dwJobSlotItem == 0) break;
		UINT_PTR dwJobFlyweight = __QWORD(dwJobSlotItem + OFFSET_JOBSLOTITEM_FLYWEIGHT);
		if (dwJobFlyweight == 0) break;
		nJobType = (E_JobType)__WORD(dwJobFlyweight + OFFSET_JOB_INDEX_VALUE);
	} while (FALSE);

	return nJobType;
}

BOOL CGameLogin::SelectCharacterJob(E_JobType nJobType)
{
	BOOL bSelect = FALSE;
	do
	{
		UINT_PTR dwCharacter2Ctrl = GetCharacter2Ctrl();
		if (dwCharacter2Ctrl == 0) break;

		UINT_PTR dwJobSlotItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SELECTED_JOB_ITEM), dwCharacter2Ctrl);
		if (dwJobSlotItem != 0)
		{
			E_JobType nSelJobType = GetJobTypeFromJobSlotItem(dwJobSlotItem);
			if (nSelJobType == nJobType)
			{
				bSelect = TRUE;
				break;
			}
		}

		UINT_PTR dwUIList = __QWORD(dwCharacter2Ctrl + OFFSET_JOB_SLOTLIST);
		if (dwUIList == 0) break;
		UINT_PTR dwList = __QWORD(dwUIList + OFFSET_UILISTNEW_LIST);
		if (dwList == 0) break;
		int nCount = List_Get_Count(dwList);
		DEBUG_PRINT(nCount);
		if (nCount == 0) break;
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwListItem = List_Get_Item(dwList, i);
			if (dwListItem == 0) continue;
			UINT_PTR dwJobItem = __QWORD(dwListItem + 0x18); // public static void SelectJob(JobSlotItem selectItem), Listitem원소로부터 편위
			if (dwJobItem == 0) continue;
			if (dwJobItem)
			{
				E_JobType nJobItem = (E_JobType)GetJobTypeFromJobSlotItem(dwJobItem);
				XMsg(L"[%d] => Job [%d]", i + 1, nJobItem);
				if (nJobItem == nJobType)
				{
					XMsg(L"Select Job Type[%d]", nJobItem);
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER2_SELECT_JOB), dwJobItem);
					break;
				}
			}
		}
	} while (FALSE);

	return bSelect;
}

int CGameLogin::GetCurPageIndex()
{
	return (int)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_SELECT_GETURPAGE));
}

int CGameLogin::GetPageCount()
{
	return (int)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_SELECT_GETPAGECOUNT));
}

void CGameLogin::MovePageRight()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_SELECT_MOVEPAGERIGHT));
}

void CGameLogin::MovePageLeft()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_SELECT_MOVEPAGELEFT));
}