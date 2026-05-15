#include "stdafx.h"
#include "AutoWorldHunt.h"
#include "AutoHunt.h"
#include "AutoParty.h"
#include "Schedule.h"
#include "SettingInfo.h"
#include "../core/GameMap.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/GameActor.h"
#include "../core/Party.h"
#include "../core/dungeon.h"
#include "../core/Quest.h"
#include "../core/StarForce.h"
#include "../AutoEngine.h"
#include "../core/core.h"
#include "../data/data.h"
#include "../ComUIManager.h"

#define LD_EQUAL_LEVEL_MAP_COUNT		30

CAutoWorldHunt g_AutoWorldHunt;

CAutoWorldHunt::CAutoWorldHunt()
{
	InitStatus();
}

CAutoWorldHunt::~CAutoWorldHunt()
{
}

void CAutoWorldHunt::InitStatus()
{
	m_nStatus = e_WorldHuntStatus_Decide;
	memset(m_szWorldGroupSet, 0, sizeof(m_szWorldGroupSet));
	memset(m_szWorldGroup, 0, sizeof(m_szWorldGroup));
	memset(m_szWorld, 0, sizeof(m_szWorld));
	m_bNewChannel = FALSE;
	m_dwCurMapIndex = 0;
	g_GameMap.SetCurAutoChannelIndex(-1);
	m_bMoveStorageTime = FALSE;

	InitQuestEnterTriedData();
}

void CAutoWorldHunt::SetMoveStorageTime(BOOL bMoveStorage)
{
	m_bMoveStorageTime = bMoveStorage;
}

void CAutoWorldHunt::SetNewChannel(BOOL bNew)
{
	m_bNewChannel = bNew;
}

BOOL CAutoWorldHunt::IsNewChannel()
{
	return m_bNewChannel;
}

BOOL CAutoWorldHunt::PrepareHuntingParty()
{
	BOOL bMove = FALSE;
// 	if (g_SettingInfo.GetWorldHunt()->bPartyMoveChannel == 1)
// 	{
// 		if (g_GameMap.GetCurAutoChannelIndex() == -1)
// 		{
// 			g_bForceChangeChannel = TRUE;
// 			g_AutoParty.Stop();
// 			CAutoEngine::SleepEngine(1000);
// 			bMove = TRUE;
// 			XMsg(L"[AutoWorldHunt] Move First Channel.");
// 		}
// 		else
// 		{
	if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode != e_PartyHunt_NoHunt)
	{
		if (g_AutoParty.IsStart() == FALSE)
		{
			XMsg(L"[AutoWorldHunt] Start party hunting");
			g_AutoParty.Start(FALSE, FALSE, g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Random);
		}
	}
//		}
//	}
	return bMove;
}

void CAutoWorldHunt::InitQuestEnterTriedData()
{
	m_nEnterTriedCount = 0;
	memset(m_aryEnterTriedQuestID, 0, sizeof(m_aryEnterTriedQuestID));
}

BOOL CAutoWorldHunt::OnProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nStatus)
	{
	case e_WorldHuntStatus_Decide:
	{
		DecideMapName();
		if (IsInWorld() == TRUE)
		{
			g_bAutoMovingMap = FALSE;

			if(m_nEnterTriedCount > 0)
				InitQuestEnterTriedData();

			if (g_Schedule.IsFinishHuntArea(e_HuntArea_World) == FALSE || g_Schedule.IsFinishHuntArea(e_HuntArea_World_NoHunt) == FALSE || g_Schedule.IsFinishHuntArea(e_HuntArea_World_OnlyAuto) == FALSE)
			{
				if (g_SettingInfo.IsExistSchedule(e_HuntArea_World_NoHunt))
					g_bWorldHuntNoSkill = TRUE;
				else if (g_SettingInfo.IsExistSchedule(e_HuntArea_World) || g_SettingInfo.IsExistSchedule(e_HuntArea_World_OnlyAuto))
					g_bWorldHuntNoSkill = FALSE;

				if (PrepareHuntingParty() == FALSE)
				{
					if (g_AutoHunt.IsStart() == FALSE)
					{
						XMsg(L"[World Hunt] Start auto hunt");
						CAutoEngine::SleepEngine(1000);
						g_AutoHunt.Start(e_HuntType_Paid);
					}
					bRet = Proc_Continue;
				}
				else
				{
					if (g_AutoHunt.IsStart() == TRUE)
					{
						g_AutoHunt.Stop();
					}
					bRet = Proc_Return;
				}
			}
			else
			{
				g_AutoHunt.Stop();
				//g_AutoParty.Stop();
				g_nHuntStatus = e_HuntStatus_Decide;
			}
		}
		else
		{
			if (IsDirectMoving() == FALSE)
			{
				XMsg(L"[World Hunt] Move e_WorldHuntStatus_OpenMap Status");
				g_AutoHunt.Stop();
				CAutoEngine::SleepEngine(1000);
				m_nStatus = e_WorldHuntStatus_OpenMap;
				//m_nStatus = e_WorldHuntStatus_SFS_OpenDlg;
			}
		}
		XMsg(L"[ERROR]=======6==============");
		break;
	}
	case e_WorldHuntStatus_OpenMap:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_OpenMap");
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[World Hunt] Open Map Window");
			if (IsInAnyDungeon())
			{
				_SendLog(L"確認角色位置(1)");
				g_Dungeon.ExitDungeonEx();
				break;
			}
			g_GameMap.OpenWorldMap();
			CAutoEngine::SleepEngine(3000);
		}
		else
			m_nStatus = e_WorldHuntStatus_ChangeTab;
		break;
	}
	case e_WorldHuntStatus_ChangeTab:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_ChangeTab");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			/*if (g_GameMap.GetCurMapTabIndex() != 0)
			{
				XMsg(L"[World Hunt] Change Map Tab");
				g_GameMap.ChangeMapTab(0);
				CAutoEngine::SleepEngine(500);
			}
			else*/
			{
				XMsg(L"[World Hunt] Move to set region");
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[World Hunt] World Map is not opened");
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_SetRegion:
	{
		XMsg(L"[World Hunt] Open WorldRegion Map(%d)", m_nRegionIndex);
		g_GameMap.SelectWorldRegion(m_nRegionIndex);
		m_nStatus = e_WorldHuntStatus_SelectRegion;
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case e_WorldHuntStatus_SelectRegion:
	{
		g_GameMap.SelectRegionPoint(0);
		m_nStatus = e_WorldHuntStatus_WorldGroupSet;
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case e_WorldHuntStatus_WorldGroupSet:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_SetRegion");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			//if (g_GameMap.GetCurMapTabIndex() == 0)
			{
				/*DWORD dwWorldGroupSet = g_GameMap.GetWorldGroupSet(m_szWorldGroupSet);
				DEBUG_PRINT(dwWorldGroupSet);*/
				if (g_GameMap.SelectWorldGroupSet(m_szWorldGroupSet))
				{
					//g_GameMap.SelectWorldGroupSet(dwWorldGroupSet);
					m_nStatus = e_WorldHuntStatus_WorldGroup;
					CAutoEngine::SleepEngine(500);
				}
				else
				{
					XMsg(L"Try to Select GroupSet:%s", m_szWorldGroupSet);
					CAutoEngine::SleepEngine(2000);
				}
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_ChangeTab;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_WorldGroup:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_WorldGroup");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			//if (g_GameMap.GetCurMapTabIndex() == 0)
			{
				UINT_PTR dwWorldPoint = g_GameMap.GetWorldGroupButton(m_szWorldGroup);
				XMsg(L"[World Hunt] WorldPoint to Move [%llX]", dwWorldPoint);

				if (dwWorldPoint != 0)
				{
					//g_GameMap.SelectWorldGroup(dwWorldPoint);
					CUIButtonTouch(dwWorldPoint);
#if 0
					if (g_GameMap.IsTeleportable() == TRUE && g_SettingInfo.GetMajor()->bUseTeleport == 1)
						m_nStatus = e_WorldHuntStatus_Road;
					else
						m_nStatus = e_WorldHuntStatus_AutoMove;
#else
					m_nStatus = e_WorldHuntStatus_GotoWorld;
#endif
					CAutoEngine::SleepEngine(500);
				}
				else
				{
					m_nStatus = e_WorldHuntStatus_GotoWorld;
				}
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_ChangeTab;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_GotoWorld:
	{
		static BOOL bTryTeleport = FALSE;

		XMsg(L"[World Hunt] e_WorldHuntStatus_GotoWorld");

		if (IsInWorld() == TRUE)
		{
			XMsg(L"[World Hunt] ====================== Map Move successed ======================");
			m_nStatus = e_WorldHuntStatus_Decide;
			break;
		}

		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			int nIdx = g_GameMap.GetCurMapTabIndex();
			XMsg(L"[World Hunt] Cur Map Tab Index (%d)", nIdx);
			//if (nIdx == 1)
			{
				UINT_PTR dwFlyweight = 0, dwDummy = 0;
				g_GameMap.GetRoadFlyweight(m_szWorld, dwFlyweight, dwDummy);

				XMsg(L"[World Hunt] RoadFlyWeight (%X) Dummy:%X", dwFlyweight, dwDummy);
				if (dwFlyweight != 0/* && dwDummy != 0*/)
				{
					DWORD dwQuestIdx = 0, dwSubQuestIdx = 0;

					QuestInfo* pQuestInfo = g_Quest.GetFirstValidQuest(m_aryEnterTriedQuestID, m_nEnterTriedCount);
					if (pQuestInfo)
					{
						dwQuestIdx = pQuestInfo->dwId;
						dwSubQuestIdx = pQuestInfo->dwQuestSubIdx;
					}
					XMsg(L"[ForceGotoMap] Get quest from current list, Map quest index:%d, subindex:%d", dwQuestIdx, dwSubQuestIdx);

					if (dwQuestIdx && dwSubQuestIdx)
					{
						g_GameMap.ForceGotoMap(dwFlyweight, dwDummy, dwQuestIdx, dwSubQuestIdx);

						if (m_nEnterTriedCount >= 100)
							InitQuestEnterTriedData();
						m_aryEnterTriedQuestID[m_nEnterTriedCount] = pQuestInfo->dwId;
						m_nEnterTriedCount++;

						SetNewChannel(TRUE);
						//m_nStatus = e_WorldHuntStatus_Decide;
						CAutoEngine::SleepEngine(1000);
					}
					else
					{
						InitQuestEnterTriedData();
						XMsg(L"[ForceGotoMap] Direct warp disabled by game, auto move");
						if (bTryTeleport == FALSE)
						{
							XMsg(L"[ForceGotoMap] Try teleport before auto moving...");
							g_GameMap.ForceGotoMap(dwFlyweight, dwDummy, 1, 1);
							bTryTeleport = TRUE;
							break;
						}

						bTryTeleport = FALSE;
						if (g_GameMap.IsTeleportable() == TRUE && g_SettingInfo.GetMajor()->bUseTeleport == 1)
							m_nStatus = e_WorldHuntStatus_Road;
						else
							m_nStatus = e_WorldHuntStatus_AutoMove;
					}
				}
				else
				{
					m_nStatus = e_WorldHuntStatus_SetRegion;
				}
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_Road:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_Road");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			//if (g_GameMap.GetCurMapTabIndex() == 1)
			{
				UINT_PTR dwRoadPoint = 0, dwFlyweight = 0, dwDummy = 0;
				g_GameMap.GetRoadPoint(m_szWorld, dwRoadPoint, dwFlyweight, dwDummy);
				if (dwRoadPoint != 0)
				{
					g_GameMap.SelectRoad(dwRoadPoint);
					if (g_GameMap.IsTeleportable() == TRUE && g_SettingInfo.GetMajor()->bUseTeleport == 1)
					{
						m_nStatus = e_WorldHuntStatus_Teleport;
					}
					else
					{
						m_nStatus = e_WorldHuntStatus_AutoMove;
					}
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					m_nStatus = e_WorldHuntStatus_SetRegion;
				}
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_Teleport:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_Teleport");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			//if (g_GameMap.GetCurMapTabIndex() == 1)
			{
				g_GameMap.ClickTeleportButton();
				m_nStatus = e_WorldHuntStatus_TeleportConfirm;
				CAutoEngine::SleepEngine(1000);
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_TeleportConfirm:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_TeleportConfirm");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			if (g_GameMap.IsOpenItemTeleportPopup() == TRUE)
			{
				g_GameMap.ClickTeleportConfirm();
				m_nStatus = e_WorldHuntStatus_CloseMoveComplete;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	case e_WorldHuntStatus_CloseMoveComplete:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_CloseMoveComplete");
		if (g_GameMap.IsOpenTeleportComplete() == TRUE)
		{
			g_GameMap.CloseTeleportComplete();
			SetNewChannel(TRUE);
			CAutoEngine::SleepEngine(500);
		}
		m_nStatus = e_WorldHuntStatus_Decide;
		break;
	}
	case e_WorldHuntStatus_SFS_OpenDlg:
	{
		XMsg(L"[World Hunt] StarForce, Open Enter Dialog");
		if (g_StarForce.IsOpenedDlg())
		{
			m_nStatus = e_WorldHuntStatus_SFS_WaitList;
			XMsg(L"[World Hunt] e_WorldHuntStatus_SFS_OpenDlg => e_WorldHuntStatus_SFS_WaitList");
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			g_StarForce.OpenStarForceDlg();
			CAutoEngine::SleepEngine(3000);
		}
		break;
	}
	case e_WorldHuntStatus_SFS_WaitList:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_SFS_WaitList");
		if (g_StarForce.RefreshStarForceList())
		{
			m_nStatus = e_WorldHuntStatus_SFS_Enter;
			XMsg(L"[World Hunt] e_WorldHuntStatus_SFS_WaitList => e_WorldHuntStatus_SFS_Enter");
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[World Hunt] Wait StarForce Field list...");
		}
		break;
	}
	case e_WorldHuntStatus_SFS_Enter:
	{
		DWORD dwLevel = g_StarForce.GetRecommendedStarforceLevel();
		XMsg(L"[World Hunt] Starforce recommend Level (%d)", dwLevel);
		_stStarForceInfo* pWorld = g_StarForce.GetStarForceField(dwLevel);
		DWORD dwWorld = 0;
		if (pWorld)
			dwWorld = pWorld->nRecommendLevel;
		XMsg(L"[World Hunt] Starforce world ID (%d)", dwWorld);

		if (!dwWorld)
		{
			CAutoEngine::SleepEngine(1000);
			XMsg(L"[World Hunt] No exist starforce field ...");
		}
		else
		{
			if (g_StarForce.IsInStarForce(dwLevel))
			{
				if (g_StarForce.IsOpenedDlg())
				{
					XMsg(L"[World Hunt] Close starforce dlg");
					g_StarForce.CloseStarForceDlg();
				}
				else
				{
					XMsg(L"[World Hunt] e_WorldHuntStatus_SFS_Enter => e_WorldHuntStatus_OpenMap");
					m_nStatus = e_WorldHuntStatus_OpenMap;
				}
			}
			else
			{
				XMsg(L"[World Hunt] e_WorldHuntStatus_SFS_Enter.. Try to enter starforce");
				g_StarForce.EnterStarForceField(dwWorld);
				CAutoEngine::SleepEngine(3000);
			}
		}
		break;
	}
	case e_WorldHuntStatus_AutoMove:
	{
		XMsg(L"[World Hunt] e_WorldHuntStatus_AutoMove");
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			//if (g_GameMap.GetCurMapTabIndex() == 1)
			{
				UINT_PTR dwFlyweight = 0, dwDummy = 0;
				g_GameMap.GetRoadFlyweight(m_szWorld, dwFlyweight, dwDummy);
				if (dwFlyweight != 0 && dwDummy != 0)
				{
					g_bAutoMovingMap = TRUE;
					g_GameMap.AutoGotoMap(dwFlyweight);
					m_nStatus = e_WorldHuntStatus_Decide;
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					m_nStatus = e_WorldHuntStatus_SetRegion;
				}
			}
			/*else
			{
				m_nStatus = e_WorldHuntStatus_SetRegion;
			}*/
		}
		else
		{
			m_nStatus = e_WorldHuntStatus_OpenMap;
		}
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoWorldHunt::IsInWorld()
{
	BOOL bRet = FALSE;
	WCHAR wszCurMapName[MEDIUM_STRING_LEN] = { 0, };
	g_GameMap.GetCurMapName(wszCurMapName);

	WCHAR* szRealName = wcsstr(wszCurMapName, L"<");
	//XMsg(L"Compare Map Name(Dest:%s, Current:%s)", szDestName, szCurName);
	if (wcsstr(wszCurMapName, L"30>") != NULL && wcsstr(wszCurMapName, L"30>") != (WCHAR*)wszCurMapName + 3 && szRealName == wszCurMapName)
	{
		szRealName = wcsstr(szRealName, L">");
		//XMsg(L"(1)Current Map Filtered Name:%s", szRealName);
		szRealName += 2;
		//XMsg(L"(2)Current Map Filtered Name:%s", szRealName);
		while (*szRealName == ' ')
			szRealName++;
		//XMsg(L"(3)Current Map Filtered Name:%s", szRealName);
	}
	else
		szRealName = wszCurMapName;

	if (wcscmp(m_szWorld, szRealName) == 0)
		bRet = TRUE;
	else
		XMsg(L"Map Name Differ(Dest:%s, Current:%s)", m_szWorld, szRealName);

	return bRet;
}

BOOL CAutoWorldHunt::DecideMapName()
{
	BOOL bRet = FALSE;

	if (m_bMoveStorageTime)
	{
		wcscpy(m_szWorldGroupSet, L"路德斯湖");
		wcscpy(m_szWorldGroup, L"玩具城");
		wcscpy(m_szWorld, L"玩具城");
		return bRet;
	}

	DWORD dwMaxLevel = 0;
	DWORD aryMapIndex[LD_EQUAL_LEVEL_MAP_COUNT];
	DWORD dwMapCount = 0;
	DWORD dwCurLevel = g_Character.GetCurLevel();
	if(dwCurLevel == 0)
		dwCurLevel = g_Character.GetPlayerLevel();
	
	memset(aryMapIndex, 0, sizeof(aryMapIndex));

	for (DWORD dwIndex = 0; dwIndex < g_SettingInfo.GetWorldHunt()->dwHuntMapCount; dwIndex++)
	{
		PHuntMapInfo pHuntMapInfo = NULL;
		if(dwIndex < MAX_WORLD_MAP_COUNT)
			pHuntMapInfo = &g_SettingInfo.GetWorldHunt()->aryHuntMapInfo[dwIndex];
		else
			pHuntMapInfo = &g_SettingInfo.GetAdditional()->aryHuntMapExInfo[dwIndex - MAX_WORLD_MAP_COUNT];

		if (pHuntMapInfo->dwHuntLevel <= dwCurLevel)
		{
			if (pHuntMapInfo->dwHuntLevel > dwMaxLevel)
			{
				dwMaxLevel = pHuntMapInfo->dwHuntLevel;

				memset(aryMapIndex, 0, sizeof(aryMapIndex));
				dwMapCount = 0;
				aryMapIndex[dwMapCount] = pHuntMapInfo->dwMapIndex;
				dwMapCount++;
			}
			else if (pHuntMapInfo->dwHuntLevel == dwMaxLevel && dwMapCount < LD_EQUAL_LEVEL_MAP_COUNT)
			{
				aryMapIndex[dwMapCount] = pHuntMapInfo->dwMapIndex;
				dwMapCount++;
			}
		}
	}

	if (dwMaxLevel != 0 && dwMapCount > 0)
	{
		BOOL bExist = FALSE;
		for (DWORD dwIndex = 0; dwIndex < dwMapCount; dwIndex++)
		{
			if (aryMapIndex[dwIndex] == m_dwCurMapIndex)
			{
				bExist = TRUE;
				break;
			}
		}
		
		if (bExist == FALSE || wcslen(m_szWorldGroupSet) == 0 || wcslen(m_szWorldGroup) == 0 || wcslen(m_szWorld) == 0)
		{
			DWORD dwRandIndex = rand() % dwMapCount;
			m_dwCurMapIndex = aryMapIndex[dwRandIndex];

			memset(m_szWorldGroupSet, 0, sizeof(m_szWorldGroupSet));
			memset(m_szWorldGroup, 0, sizeof(m_szWorldGroup));
			memset(m_szWorld, 0, sizeof(m_szWorld));

			wcscpy(m_szWorldGroupSet, g_aryWorldMapName[m_dwCurMapIndex].szWorldGroupSet);
			wcscpy(m_szWorldGroup, g_aryWorldMapName[m_dwCurMapIndex].szWorldGroup);
			wcscpy(m_szWorld, g_aryWorldMapName[m_dwCurMapIndex].szWorld);

			WCHAR* wszGroupSet = g_aryWorldMapName[m_dwCurMapIndex].szWorldGroupSet;
			m_nRegionIndex = 0;
			if (wcscmp(wszGroupSet, L"萬神殿") == 0 || 
				wcscmp(wszGroupSet, L"赫力席母") == 0 ||
				wcscmp(wszGroupSet, L"蠻荒終結站") == 0 ||
				wcscmp(wszGroupSet, L"里斯托尼亞") == 0 ||
				wcscmp(wszGroupSet, L"里斯托尼亞") == 0 ||
				wcscmp(wszGroupSet, L"青雲谷") == 0 ||
				wcscmp(wszGroupSet, L"貝勒帝") == 0)
				m_nRegionIndex = 1;
			else if(wcscmp(wszGroupSet, L"消逝的旅途") == 0 || wcscmp(wszGroupSet, L"啾啾艾爾蘭") == 0 || wcscmp(wszGroupSet, L"拉契爾恩") == 0)
				m_nRegionIndex = 2;
		}
	}
	
	return bRet;
}

