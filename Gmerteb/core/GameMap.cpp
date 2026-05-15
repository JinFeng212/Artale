#include "stdafx.h"
#include "GameMap.h"
#include "general.h"
#include "Cell.h"
#include "Character.h"
#include "Quest.h"
#include "core.h"
#include "asmfunc.h"
#include "GameActor.h"
#include "Storage.h"

CGameMap g_GameMap;

CGameMap::CGameMap()
{
	m_dwChannelCount = 0;
	memset(m_aryChannelInfo, 0, sizeof(m_aryChannelInfo));
	m_nCurAutoChannelIndex = -1;

	m_nPotalCount = 0;
	memset(m_aryPotalInfo, 0, sizeof(m_aryPotalInfo));
	m_vecRoadPointBlacklist.clear();
}

CGameMap::~CGameMap()
{
}

DWORD CGameMap::GetCurChannel()
{
	DWORD dwChannelIndex = 0;
	UINT_PTR dwEntity = GetEntityObject();
	if (dwEntity)
	{
		UINT_PTR dwGameServer = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENTITY_GET_GAMESERVER), dwEntity);
		if (dwGameServer)
		{
			UINT_PTR dwChannel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAMESERVER_GET_CONNECTED_CHANNEL), dwGameServer);
			if(dwChannel)
				dwChannelIndex = __WORD(dwChannel + OFFSET_CHANNEL_CHANNEL);	// public class GameServer.Channel, private ushort channelIndex;
		}
	}
	/*FuncParam1 fn_ChannelGetChannelIndex = (FuncParam1)Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_GET_CHANNELINDEX);
	DWORD dwChannelIndex = fn_ChannelGetChannelIndex(dwChannel);*/

	return dwChannelIndex;
}

UINT_PTR CGameMap::OpenSelectChannel()
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_REFRESH_CHANNEL_LIST_SEND), 1);
}

UINT_PTR CGameMap::CloseSelectChannel()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_CLOSE_SELECT_CHANNEL));
}

BOOL CGameMap::IsOpenSelectChannel()
{
	return __IsValidField(ADDR_FUNC_CHANNEL_FIELD_GET_SELECT_CHANNEL);
}

int CGameMap::GetChannelCount()
{
	return m_dwChannelCount;
}

UINT_PTR CGameMap::GetChannelList(BOOL bPrint)
{
	m_dwChannelCount = 0;
	memset(m_aryChannelInfo, 0, sizeof(m_aryChannelInfo));

	UINT_PTR dwSelectChannelField = __Field(ADDR_FUNC_CHANNEL_FIELD_GET_SELECT_CHANNEL);
	DEBUG_PRINT(dwSelectChannelField);
	if (dwSelectChannelField != 0)
	{
		UINT_PTR dwChannelTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_GRROUP_GET_CHANNEL_TREE), __QWORD(dwSelectChannelField + OFFSET_CHANNEL_TREE));
		DEBUG_PRINT(dwChannelTree);
		if (dwChannelTree != 0)
		{
			m_dwChannelCount = Dictionary_Get_Count(dwChannelTree);
			for (int i = 0; i < m_dwChannelCount; i++)
			{
				UINT_PTR dwChannelInfo = Dictionary_Get_Item(dwChannelTree, i);
				if(dwChannelInfo)
				{
					m_aryChannelInfo[i].dwIndex = i;
					m_aryChannelInfo[i].dwInfraIndex = __WORD(dwChannelInfo + OFFSET_CHANNEL_INFRA);
					m_aryChannelInfo[i].dwChannel = __WORD(dwChannelInfo + OFFSET_CHANNEL_CHANNEL);
					m_aryChannelInfo[i].dwMaxConnection = __DWORD(dwChannelInfo + OFFSET_CHANNEL_MAX_CON);
					m_aryChannelInfo[i].dwConnection = __DWORD(dwChannelInfo + OFFSET_CHANNEL_CONNECTION);
					m_aryChannelInfo[i].bShowChannel = __BYTE(dwChannelInfo + OFFSET_CHANNEL_SHOW_CHANNEL);
					m_aryChannelInfo[i].bInspect = __BYTE(dwChannelInfo + OFFSET_CHANNEL_INSPECT);
					m_aryChannelInfo[i].bNewMark = __BYTE(dwChannelInfo + OFFSET_CHANNEL_NEWMARK);
					m_aryChannelInfo[i].bAlive = __BYTE(dwChannelInfo + OFFSET_CHANNEL_ALIVE);
				}

				if (bPrint == TRUE)
				{
					XMsg(L"[Channel] Index [%d], InfraIndex [%d], Channel [%d] maxConnection [%d], connection [%d], showChannel [%d], inspect [%d] newMark [%d], alive [%d]",
						m_aryChannelInfo[i].dwIndex,
						m_aryChannelInfo[i].dwInfraIndex, m_aryChannelInfo[i].dwChannel,
						m_aryChannelInfo[i].dwMaxConnection, m_aryChannelInfo[i].dwConnection,
						m_aryChannelInfo[i].bShowChannel, m_aryChannelInfo[i].bInspect,
						m_aryChannelInfo[i].bNewMark, m_aryChannelInfo[i].bAlive);
				}
			}
		}
	}

	return m_dwChannelCount;
}

UINT_PTR CGameMap::MoveChannel(int nIndex)
{
	UINT_PTR dwRet = 0;
	if (nIndex >= 0 && nIndex < m_dwChannelCount)
	{
		XMsg(L"[Channel] Move Channel Index [%d][%d], InfraIndex [%X], Channel [%d], Connection [%d], MaxConnection [%d]",
			nIndex, m_aryChannelInfo[nIndex].dwIndex, m_aryChannelInfo[nIndex].dwInfraIndex,
			m_aryChannelInfo[nIndex].dwChannel, m_aryChannelInfo[nIndex].dwConnection, m_aryChannelInfo[nIndex].dwMaxConnection);
		dwRet = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_MOVE_CHANNEL), m_aryChannelInfo[nIndex].dwInfraIndex);
	}
	return dwRet;
}

UINT_PTR CGameMap::MoveNextChannel()
{
	int nIndex = -1;
	if (m_nCurAutoChannelIndex > -1)
	{
		DWORD dwCurChannel = GetCurChannel();
		nIndex = FindChannelIndex(dwCurChannel);
		XMsg(L"[MoveNextChannel] Cur channel index [%d]", nIndex);
	}
//	int nIndex = m_nCurAutoChannelIndex;

	//int nRand = rand() % m_dwChannelCount;
	nIndex++;
	while (TRUE)
	{
		if (nIndex >= m_dwChannelCount - 1)
			nIndex = 0;
		/*if (nIndex < nRand)
			continue;*/
		if (IsBusyChannel(nIndex) == FALSE)
			break;
		nIndex++;
	}
	
	m_nCurAutoChannelIndex = nIndex;

	return MoveChannel(nIndex);
}

BOOL CGameMap::IsBusyChannel(int dwIndex)
{
	BOOL bBusy = TRUE;
	if (dwIndex < m_dwChannelCount)
	{
		if (m_aryChannelInfo[dwIndex].dwMaxConnection > m_aryChannelInfo[dwIndex].dwConnection)
		{
			bBusy = FALSE;
		}
	}
	return bBusy;
}

int CGameMap::FindChannelIndex(DWORD dwChannel)
{
	int nChannelIndex = -1;
	for (int dwIndex = 0; dwIndex < m_dwChannelCount; dwIndex++)
	{
		if (m_aryChannelInfo[dwIndex].dwChannel == dwChannel)
		{
			nChannelIndex = dwIndex;
			break;
		}
	}
	return nChannelIndex;
}

UINT_PTR CGameMap::GetWalker()
{
	UINT_PTR dwWalker = 0;
	UINT_PTR dwField = _Static_get_Field();

	if (dwField != 0)
	{
		UINT_PTR dwPcField = GetPlayerAgent();
		if (dwPcField != 0)
		{
			UINT_PTR dwActionNew = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_GET_ACTION_NEW), dwPcField);
			if (dwActionNew != 0)
			{
				dwWalker = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_WALKER), dwActionNew);
			}
		}
	}
	return dwWalker;
}

UINT_PTR CGameMap::GetWalkerTerrain()
{
	UINT_PTR dwTerrain = 0;
	UINT_PTR dwWalker = GetWalker();
	if (dwWalker)
	{
		dwTerrain = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_GET_TERRAIN), dwWalker);
	}
	return dwTerrain;
}

DWORD CGameMap::GetWalkerTerrainId()
{
	DWORD dwTerrainId = 0;
	UINT_PTR dwTerrain = GetWalkerTerrain();
	if (dwTerrain)
		dwTerrainId = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TERRAIN_GET_INDEX), dwTerrain);
	return dwTerrainId;
}

DWORD CGameMap::GetCurWorldID()
{
	// GameThemaDungeon$$OnChangeAutoHunt
	DWORD dwID = 0;
	UINT_PTR dwFieldWorld = __Field(ADDR_FUNC_FIELD_GET_WORLD);
	if (dwFieldWorld)
	{
		UINT_PTR dwResult = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_GET_FLYWEIGHT_2), dwFieldWorld);
		if (dwResult)
		{
			UINT_PTR dwTemp2 = __QWORD(dwResult + OFFSET_WORLD_ID_INFO_2);
			if (dwTemp2)
				dwID = __DWORD(dwTemp2 + OFFSET_WORLD_ID_INFO_3);
		}
	}
	return dwID;
}

BOOL CGameMap::IsNavigationBanArea()
{
	BOOL bNavigationBan = FALSE;
	UINT_PTR dwFieldWorld = __Field(ADDR_FUNC_FIELD_GET_WORLD);
	if (dwFieldWorld)
	{
		UINT_PTR dwResult = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_GET_FLYWEIGHT_2), dwFieldWorld);
		if (dwResult)
		{
			BYTE bFlag2 = __BYTE(dwResult + OFFSET_AUTO_PLAY_AVAILABLE_1 + 8);
			if (bFlag2 == 0)
				bNavigationBan = TRUE;
		}
	}

	return bNavigationBan;
}

BOOL CGameMap::GetCurMapName(WCHAR* wszMapName)
{
	UINT_PTR dwAddrBaseModule = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAIN_HUDUI_GET_STATUS_CONTAINER));
	if (dwAddrBaseModule)
	{
		UINT_PTR CUIText_MapName = __QWORD(dwAddrBaseModule + OFFSET_MAP_NAME_TEXT_CONTROL);
		if (CUIText_MapName != 0)
		{
			_CUIText_GetText(CUIText_MapName, wszMapName);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CGameMap::IsTrialCaveMap()
{
	BOOL bCave = FALSE;
	WCHAR wszMapName[MEDIUM_STRING_LEN] = { 0, };
	g_GameMap.GetCurMapName(wszMapName);
	if (wszMapName[0])
	{
		if (wcscmp(wszMapName, L"試煉洞穴1") == 0 || wcscmp(wszMapName, L"試煉洞穴2") == 0)
			bCave = TRUE;
	}

	return bCave;
}

WCHAR* CGameMap::GetCurMovingTarget()
{
	WCHAR* szDstMapName = NULL;
	//DirectMove$$SetDestName_Quest 참고
	UINT_PTR dwDirectMovePopup = __Field(ADDR_FUNC_FIELD_GET_DIRECT_MOVE_POPUP);
	if (dwDirectMovePopup != 0)
	{
		UINT_PTR dwToWorld = __QWORD(dwDirectMovePopup + OFFSET_TO_WORLD);
		if (dwToWorld != 0)
		{
			UINT_PTR dwStrObject = __QWORD(dwToWorld + 0x10);
			if (dwStrObject != 0)
			{
				//DWORD dwStrId = __DWORD(dwStrObject + 0x20);
				//if (dwStrId != 0)
				{
					UINT_PTR dwTargetStr = _ConvertEn2Kr(dwStrObject);
					if (dwTargetStr != 0)
					{
						static WCHAR s_wszMoveingTarget[128];
						memset(s_wszMoveingTarget, 0, sizeof(s_wszMoveingTarget));
						GString strTarget;
						strTarget.SetBuffer(dwTargetStr);
						strTarget.GetString(s_wszMoveingTarget);
						szDstMapName = s_wszMoveingTarget;
					}
				}
			}
		}
	}

	return szDstMapName;
}

BOOL CGameMap::IsEqaulTargetMapName()
{
	BOOL bEqual = FALSE;
	WCHAR wszMapName[MEDIUM_STRING_LEN] = { 0, };
	g_GameMap.GetCurMapName(wszMapName);
	WCHAR* szDstMapName = g_GameMap.GetCurMovingTarget();
	if (wcscmp(wszMapName, szDstMapName) == 0)
	{
		bEqual = TRUE;
	}
	return bEqual;
}

void CGameMap::MoveMapStageOnPotal()
{
	UINT_PTR dwPcField = GetPlayerAgent();
	if (dwPcField != 0)
	{
		UINT_PTR dwTransform = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_AGENT_GET_TRANSFORM), dwPcField);
		if (dwTransform != 0)
		{
			float dwPositionInfo[10];
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_TRANSFORM_GET_POSITION), dwTransform, (UINT_PTR)dwPositionInfo);
			UINT_PTR dwPosition = (UINT_PTR)dwPositionInfo[0];
			UINT_PTR dwGateValue = 0;
			UINT_PTR dwMoveInstance = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_WARP_FACADE_INSTANCE)));
			if (dwMoveInstance != 0)
			{
				//DWORD dwContainer = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FACADE_GET_CONTAINER), dwMoveInstance);
				UINT_PTR dwContainer = __QWORD(dwMoveInstance + 0x20); // private Warp.BinaryFlyweight.Container <BinaryContainer>k__BackingField;
				UINT_PTR dwWrapGate = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_AGENT_GET_WARP_GATE), dwPcField);
				if (dwContainer != 0 && dwWrapGate != 0)
				{
					UINT_PTR dwGateInfo = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_CONTAINER_SEARCH), dwContainer, __QWORD(dwWrapGate + OFFSET_WARPGATE_NAME));
					if (dwGateInfo != 0)
					{
						dwGateValue = __QWORD(dwGateInfo + 0x58);
					}
				}
			}
			if (dwGateValue != 0)
			{
				CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)dwPosition, 1, dwGateValue, 0, 1);
			}
		}
	}
}

void CGameMap::MoveMapStageForce(DWORD dwPos, DWORD dwPotal)
{
	CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)dwPos, 1, dwPotal, 1, 1);
}

UINT_PTR CGameMap::GetCurCell()
{
	UINT_PTR dwCurCell = 0;
	
	UINT_PTR dwWalker = GetWalker();
	if (dwWalker != 0)
	{
		dwCurCell = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_GET_CELL), dwWalker);
	}

	return dwCurCell;
}

BOOL CGameMap::IsOpenWorldMap()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwMapField = GetMapField();
	if (dwMapField != 0)
		bOpen = TRUE;
	return bOpen;
}

void CGameMap::OpenWorldMap(BOOL bPartyTab/*=FALSE*/)
{
	if (bPartyTab)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_OPEN_PARTY_TAB), 0, 1);
	else
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_OPEN_PARTY_TAB), 0, 0);
}

DWORD CGameMap::GetCurMapTabIndex()
{
	DWORD dwIndex = 0;
	UINT_PTR dwMapControl = GetMapControl();
	if (dwMapControl != 0)
	{
		dwIndex = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_MAP_GET_TAB), dwMapControl);
	}
	return dwIndex;
}

void CGameMap::ChangeMapTab(int nTabIndex)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_CHANGE_MAP_TAB), nTabIndex, 0);
}

UINT_PTR CGameMap::GetFocusWorldGroupSet()
{
	UINT_PTR dwMapField = GetMapField();
	if(dwMapField)
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_MAP_GET_FOCUS_WORLD_GROUP_SET), dwMapField);
	return 0;
}

BOOL CGameMap::SelectWorldGroupSet(WCHAR* wszGroupSetName)
{
	UINT_PTR dwMapCtrl = GetMapControl();
	if (dwMapCtrl == 0)
		return FALSE;

	UINT_PTR dwText = __QWORD(dwMapCtrl + OFFSET_GROUPNAME_RENEAL);
	if (dwText)
	{
		WCHAR wszText[MEDIUM_STRING_LEN] = { 0, };
		_CUIText_GetText(dwText, wszText);
		XMsg(L"Cur WorldGroupSet Text:%s, Dest:%s", wszText, wszGroupSetName);
		if (wcscmp(wszGroupSetName, wszText) == 0)
		{
			return TRUE;
		}
	}

	if (wszGroupSetName != NULL)
	{
		UINT_PTR dwGroupSetList = __QWORD(dwMapCtrl + OFFSET_WORLD_MAP_GROUP_SET_LIST);
		if (dwGroupSetList)
		{
			int nCount = _CUIListNew_get_Count(dwGroupSetList);
			XMsg(L"ListNewCount:%d", nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwGroupSet = _CUIListNew_get_ListItem(dwGroupSetList, i);
				XMsg(L"GroupSet:(%d)->(%llX)", i + 1, dwGroupSet);
				if (dwGroupSet != 0)
				{
					UINT_PTR dwGroupSetName = __QWORD(dwGroupSet + OFFSET_WORLD_GROUP_SET_NAME);
					if (dwGroupSetName != 0)
					{
						WCHAR wszGroupSetTitle[MEDIUM_STRING_LEN] = { 0, };
						_CUIText_GetText(dwGroupSetName, wszGroupSetTitle);

						XMsg(L"GroupSetTitle:%s,%s", wszGroupSetTitle, wszGroupSetName);

						if (wcscmp(wszGroupSetName, wszGroupSetTitle) == 0)
						{
							UINT_PTR dwGroupSetBtn = __QWORD(dwGroupSet + OFFSET_GROUPSET_BTN);
							DEBUG_PRINT(dwGroupSetBtn);
							if (dwGroupSetBtn)
							{
								CUIButtonTouch(dwGroupSetBtn);
							}
							break;
						}
					}
				}
			}
		}
	}

	return FALSE;
}

BOOL CGameMap::SelectNextWorldGroupSet()
{
	UINT_PTR dwMapCtrl = GetMapControl();
	if (dwMapCtrl == 0)
		return FALSE;

	UINT_PTR dwGroupSetList = __QWORD(dwMapCtrl + OFFSET_WORLD_MAP_GROUP_SET_LIST);
	if (dwGroupSetList)
	{
		int nCurIdx = -1;
		int nCount = _CUIListNew_get_Count(dwGroupSetList);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwGroupSet = _CUIListNew_get_ListItem(dwGroupSetList, i);
			if (dwGroupSet != 0)
			{
				UINT_PTR dwGroupSetBtn = __QWORD(dwGroupSet + OFFSET_GROUPSET_BTN);
				DEBUG_PRINT(dwGroupSetBtn);
				if (CUIButton_Is_Active(dwGroupSetBtn) == TRUE)
				{
					nCurIdx = i;
					break;
				}
			}
		}

		nCurIdx++;
		if (nCurIdx >= nCount)
			nCurIdx = 0;
		UINT_PTR dwGroupSet = _CUIListNew_get_ListItem(dwGroupSetList, nCurIdx);
		if (dwGroupSet != 0)
		{
			UINT_PTR dwGroupSetBtn = __QWORD(dwGroupSet + OFFSET_GROUPSET_BTN);
			if (dwGroupSetBtn)
			{
				CUIButtonTouch(dwGroupSetBtn);
				return TRUE;
			}
		}
	}

	return FALSE;
}


void CGameMap::SelectWorldGroupSet(UINT_PTR dwWorldGroupSet)
{
	if (dwWorldGroupSet != 0)
	{
		UINT_PTR dwMapField = GetMapField();
		if (dwMapField != 0)
		{
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_MAP_SET_FOCUS_WORLD_GROUP_SET), dwMapField, dwWorldGroupSet);

			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_WORLD_OPEN), 0);
		}
	}
}

UINT_PTR CGameMap::GetCurWorldGroupSet()
{
	UINT_PTR dwCurWorldGroupSet = 0;
	UINT_PTR dwCurWorldFlyweight = GetCurFlyweight();
	DEBUG_PRINT(dwCurWorldFlyweight);
	if (dwCurWorldFlyweight != 0)
	{
		UINT_PTR dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwCurWorldFlyweight);
		DEBUG_PRINT(dwCurWorldGroup);
		if (dwCurWorldGroup != 0)
		{
			dwCurWorldGroupSet = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FLYWEIGHT_GET_WORLD_GROUP_SET), dwCurWorldGroup);
		}
		else
		{
			UINT_PTR dwStarForce = __QWORD(dwCurWorldFlyweight + OFFSET_STAR_FORCE);
			DEBUG_PRINT(dwStarForce);
			if (dwStarForce != 0)
			{
				UINT_PTR dwStarForceFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_GET_CONNECT_WORLD_CODE), dwStarForce);
				DEBUG_PRINT(dwStarForceFlyweight);
				if (dwStarForceFlyweight != 0)
				{
					UINT_PTR dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwStarForceFlyweight);
					DEBUG_PRINT(dwCurWorldGroup);
					if (dwCurWorldGroup != 0)
					{
						dwCurWorldGroupSet = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FLYWEIGHT_GET_WORLD_GROUP_SET), dwCurWorldGroup);
					}
				}
			}
		}
	}

	DEBUG_PRINT(dwCurWorldGroupSet);
	return dwCurWorldGroupSet;
}

BOOL CGameMap::GetCurWorldNames(WCHAR* szWorldName, WCHAR* szWorldGroupName, WCHAR* szWorldGroupSetName)
{
	BOOL bRet = FALSE;
	UINT_PTR dwCurWorldFlyweight = 0;
	UINT_PTR dwCurWorldGroup = 0;
	UINT_PTR dwCurWorldGroupSet = 0;

	dwCurWorldFlyweight = GetCurFlyweight();
	if (dwCurWorldFlyweight != 0)
	{
		dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwCurWorldFlyweight);
		if (dwCurWorldGroup != 0)
		{
			dwCurWorldGroupSet = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FLYWEIGHT_GET_WORLD_GROUP_SET), dwCurWorldGroup);
		}
		else
		{
			UINT_PTR dwStarForce = __QWORD(dwCurWorldFlyweight + OFFSET_STAR_FORCE);
			if (dwStarForce != 0)
			{
				UINT_PTR dwStarForceFlyweight = __QWORD(dwStarForce + OFFSET_CONNECT_WORLD_CODE);
				if (dwStarForceFlyweight != 0)
				{
					UINT_PTR dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwStarForceFlyweight);
					if (dwCurWorldGroup != 0)
					{
						dwCurWorldGroupSet = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FLYWEIGHT_GET_WORLD_GROUP_SET), dwCurWorldGroup);
					}
				}
			}
		}
	}

	WCHAR szEnWorldName[MEDIUM_STRING_LEN] = { 0, };
	WCHAR szEnWorldGroupName[MEDIUM_STRING_LEN] = { 0, };
	WCHAR szEnWorldGroupSetName[MEDIUM_STRING_LEN] = { 0, };
	if (dwCurWorldGroupSet != 0)
		GetWorldGroupSetName(dwCurWorldGroupSet, szEnWorldGroupSetName, szWorldGroupSetName);
	if (dwCurWorldGroup != 0)
		GetWorldGroupName(dwCurWorldGroup, szEnWorldGroupName, szWorldGroupName);
	if (dwCurWorldFlyweight != 0)
	{
		UINT_PTR dwEnName = __QWORD(dwCurWorldFlyweight + OFFSET_WORLD_NAME_CODE);
		if (dwEnName != 0)
		{
			QWORD dwKrName = _ConvertEn2Kr(dwEnName);
			GString strKrName;
			strKrName.SetBuffer(dwKrName);
			strKrName.GetString(szWorldName);
		}
	}

	return bRet;
}

BOOL CGameMap::GetWorldGroupSetName(UINT_PTR dwWorldGroupSet, WCHAR* szEnName, WCHAR* szKrName)
{
	BOOL bRet = FALSE;
	if (dwWorldGroupSet != 0)
	{
		UINT_PTR dwEnTitle = __QWORD(dwWorldGroupSet + OFFSET_GROUPSET_ACTIVE); // NeedMakeoffset public class GroupSetListItem : UIListItem,
		DEBUG_PRINT(dwEnTitle);
		GString strEnTitle;
		strEnTitle.SetBuffer(dwEnTitle);
		strEnTitle.GetString(szEnName);

		UINT_PTR dwKrTitle = _ConvertEn2Kr(dwEnTitle);
		GString strKrTitle;
		strKrTitle.SetBuffer(dwKrTitle);
		strKrTitle.GetString(szKrName);
		bRet = TRUE;
	}
	return bRet;
}

UINT_PTR CGameMap::GetWorldGroupSet(WCHAR* szWorldGroupSetName)
{
	UINT_PTR dwDstWorldGroupSet = 0;
	WCHAR szCurEnWorldGroupSetName[MEDIUM_STRING_LEN];
	WCHAR szCurKrWorldGroupSetName[MEDIUM_STRING_LEN];

	do 
	{
		UINT_PTR dwMap = GetMapField();
		if (dwMap == 0) break;
		UINT_PTR dwListGroupSet = __QWORD(dwMap + OFFSET_WORLDGROUP_LINKER);
		if (dwListGroupSet == 0) break;
		int nCount = List_Get_Count(dwListGroupSet);
		XMsg(L"Group Set Count(%d)", nCount);
		if (nCount == 0) break;
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwGroupSetValue = List_Get_Item(dwListGroupSet, i);
			XMsg(L"Group Set(%d) -> (%X)", i + 1, dwGroupSetValue);
			if(dwGroupSetValue == 0) continue;
			memset(szCurEnWorldGroupSetName, 0, sizeof(szCurEnWorldGroupSetName));
			memset(szCurKrWorldGroupSetName, 0, sizeof(szCurKrWorldGroupSetName));
			if (GetWorldGroupSetName(dwGroupSetValue, szCurEnWorldGroupSetName, szCurKrWorldGroupSetName) == FALSE)
				break;
			XMsg(L"WorldGroupSet Name (%d) -> [%s][%s] Dest:%s", i + 1, szCurEnWorldGroupSetName, szCurKrWorldGroupSetName, szWorldGroupSetName);

			if (wcscmp(szWorldGroupSetName, szCurKrWorldGroupSetName) == 0)
			{
				dwDstWorldGroupSet = dwGroupSetValue;
				break;
			}
		}
	} while (FALSE);

	return dwDstWorldGroupSet;
}

UINT_PTR CGameMap::GetWorldGroupButton(WCHAR* szWorldGroupName)
{
	UINT_PTR dwBtn = 0;
	UINT_PTR dwCtrl = GetMapControl();
	UINT_PTR dwFieldMap = __QWORD(dwCtrl + OFFSET_FIELD_MAP);
	do
	{
		if (dwFieldMap == 0) break;
		UINT_PTR dwPointContianer = __QWORD(dwFieldMap + OFFSET_FIELDMAP_POINT);
		if (dwPointContianer == 0) break;
		UINT_PTR dwList = __QWORD(dwPointContianer + OFFSET_CONTAINER_LIST);
		if (dwList == 0) break;
		int nCount = List_Get_Count(dwList);
		if (nCount == 0) break;
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwPoint = List_Get_Item(dwList, i);
			XMsg(L"WorldGroup(%d) -> (%X)", i + 1, dwPoint);
			if (dwPoint == 0) continue;
			UINT_PTR dwText = __QWORD(dwPoint + 0x28); // NeedMakeOffset public class Point : MonoBehaviour, // Namespace: NGameObject.NControl.NWorldMap
			if (dwText == 0) continue;
			WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwText, wszName);
			if (wcscmp(wszName, szWorldGroupName) == 0)
			{
				dwBtn = __QWORD(dwPoint + 0x20); // NeedMakeOffset
				break;
			}
		}
	} while (FALSE);

	return dwBtn;
}

void CGameMap::GetWorldGroupName(UINT_PTR dwWorldGroup, WCHAR* szEnName, WCHAR* szKrName)
{
	if (dwWorldGroup != 0)
	{
		UINT_PTR dwEnName = __QWORD(dwWorldGroup + OFFSET_GATE_ELEMENT);
		if (dwEnName != 0)
		{
			UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);
			if (dwKrName != 0)
			{
				GString strKrName;
				strKrName.SetBuffer(dwKrName);
				strKrName.GetString(szKrName);
			}
			GString strEnName;
			strEnName.SetBuffer(dwEnName);
			strEnName.GetString(szEnName);
		}
	}
}

void CGameMap::SelectWorldGroup(UINT_PTR dwWorldPoint)
{
	//ChangeMapTab(0);
	UINT_PTR dwCurWorldFlyweight = GetCurFlyweight();
	BYTE pTemp[64] = { 0, };
	__QWORD((UINT_PTR)pTemp + 0x10) = dwWorldPoint;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TOUCH_POINT_ONUP), (UINT_PTR)pTemp);
}

BOOL CGameMap::GetRoadFlyweight(WCHAR* szRoadName, UINT_PTR& dwFlyweight, UINT_PTR& dwDummy)
{
	BOOL bRet = FALSE;
	UINT_PTR dwMapField = GetMapField();
	if (dwMapField != 0)
	{
		UINT_PTR dwRoadMapPointTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_GET_ROAD_MAP_PONT_TREE), dwMapField);
		if (dwRoadMapPointTree != 0)
		{
			DWORD dwTreeCount = Dictionary_Get_Count(dwRoadMapPointTree);
			XMsg(L"TreeCount:%d", dwTreeCount);
			for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
			{
				UINT_PTR dwCurRoadFlyweight = Dictionary_Get_ItemKey(dwRoadMapPointTree, dwIndex);
				if (dwCurRoadFlyweight == 0)	continue;
				WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
				WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
				GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);
				XMsg(L"Cur Road Name (%s)(%s)", szCurEnRoadName, szCurKrRoadName);

				if (wcscmp(szRoadName, szCurKrRoadName) == 0)
				{
					dwFlyweight = dwCurRoadFlyweight;
					dwDummy = GetFlyweightDummy(dwCurRoadFlyweight);
					bRet = TRUE;
					break;
				}
			}
		}
	}

	return bRet;
}

UINT_PTR CGameMap::GetRoadPoint(WCHAR* szRoadName)
{
	UINT_PTR dwRoadPoint = 0;
	UINT_PTR dwFlyweight = 0, dwDummy = 0;
	GetRoadPoint(szRoadName, dwRoadPoint, dwFlyweight, dwDummy);
	return dwRoadPoint;
}

BOOL CGameMap::IsInTownMap()
{
	UINT_PTR dwFlyweight = g_GameMap.GetCurFlyweight();
	if (dwFlyweight != 0 && g_GameMap.IsTownWorldFlyweight(dwFlyweight))
	{
		return TRUE;
	}

	return FALSE;
}

void CGameMap::AddRoadPointToBlacklist(UINT_PTR qwRoadPoint)
{
	if (qwRoadPoint == 0) return;
	for (auto p : m_vecRoadPointBlacklist)
	{
		if (p == qwRoadPoint) return;
	}
	m_vecRoadPointBlacklist.push_back(qwRoadPoint);
}

BOOL CGameMap::IsRoadPointBlacklisted(UINT_PTR qwRoadPoint) const
{
	if (qwRoadPoint == 0) return FALSE;
	for (auto p : m_vecRoadPointBlacklist)
	{
		if (p == qwRoadPoint) return TRUE;
	}
	return FALSE;
}

void CGameMap::ClearRoadPointBlacklist()
{
	m_vecRoadPointBlacklist.clear();
}

BOOL CGameMap::GetRoadPoint(WCHAR* szRoadName, UINT_PTR& dwRoadPoint, UINT_PTR& dwFlyweight, UINT_PTR& dwDummy)
{
	BOOL bRet = FALSE;
	UINT_PTR dwMapField = GetMapField();
	DEBUG_PRINT(dwMapField);
	if (dwMapField != 0)
	{
		UINT_PTR dwRoadMapPointTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_GET_ROAD_MAP_PONT_TREE), dwMapField);
		DEBUG_PRINT(dwRoadMapPointTree);
		if (dwRoadMapPointTree != 0)
		{
			DWORD dwTreeCount = __DWORD(dwRoadMapPointTree + OFFSET_DICTIONARY_COUNT);
			XMsg(L"TreeCount:%d", dwTreeCount);
			for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
			{
				UINT_PTR dwCurRoadPoint = Dictionary_Get_Item(dwRoadMapPointTree, dwIndex);
				if (IsRoadPointBlacklisted(dwCurRoadPoint))
					continue;
				XMsg(L"RoadPoint(%d)->%llX", dwIndex, dwCurRoadPoint);
				if (dwCurRoadPoint == 0)	continue;
				UINT_PTR dwCurRoadFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_POINT_GET_WORLD_FLYWEIGHT), dwCurRoadPoint);
				DEBUG_PRINT(dwCurRoadFlyweight);
				if (dwCurRoadFlyweight == 0)	continue;
				if (!szRoadName[0])
				{
					if(IsTownWorldFlyweight(dwCurRoadFlyweight))
					{
						dwRoadPoint = dwCurRoadPoint;
						DEBUG_PRINT(dwRoadPoint);
						dwFlyweight = dwCurRoadFlyweight;
						DEBUG_PRINT(dwFlyweight);
						dwDummy = GetFlyweightDummy(dwCurRoadFlyweight);
						DEBUG_PRINT(dwDummy);
						bRet = TRUE;
						break;
					}
				}
				else
				{
					WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
					WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
					GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);
					if (wcscmp(szRoadName, szCurKrRoadName) == 0)
					{
						dwRoadPoint = dwCurRoadPoint;
						dwFlyweight = dwCurRoadFlyweight;
						dwDummy = GetFlyweightDummy(dwCurRoadFlyweight);
						bRet = TRUE;
						break;
					}
				}
			}
		}
	}

	return bRet;
}

void CGameMap::PrintMapList()
{
	UINT_PTR dwMapField = GetMapField();
	if (dwMapField != 0)
	{
		UINT_PTR dwRoadMapPointTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_GET_ROAD_MAP_PONT_TREE), dwMapField);
		if (dwRoadMapPointTree != 0)
		{
			DWORD dwTreeCount = __DWORD(dwRoadMapPointTree + OFFSET_DICTIONARY_COUNT);
			for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
			{
				UINT_PTR dwCurRoadPoint = Dictionary_Get_ItemKey(dwRoadMapPointTree, dwIndex);
				if (dwCurRoadPoint == 0)	continue;
				UINT_PTR dwCurRoadFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_POINT_GET_WORLD_FLYWEIGHT), dwCurRoadPoint);
				if (dwCurRoadFlyweight == 0)	continue;
				WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
				WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
				GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);
				XMsg(L"Road Name (%s)(%s) Town:%d", szCurKrRoadName, szCurEnRoadName, IsTownWorldFlyweight(dwCurRoadFlyweight));
			}
		}
	}
}

UINT_PTR CGameMap::GetFlyweightDummy(UINT_PTR dwWorldFlyweight)
{
	UINT_PTR dwDummy = 0;
	//UINT_PTR dwFlyweight = 0;

	UINT_PTR dwArrangeList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_BINARY_FLYWEIGHT_GET_ARRANGE_LIST), dwWorldFlyweight);
	if (dwArrangeList != 0)
	{
		int nCount = mmList_Get_Count(dwArrangeList);
		XMsg(L"ArrangCount:%d", nCount);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwValue = mmList_Get_Item(dwArrangeList, i);
			if (dwValue)
			{
				dwDummy = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_BINARY_FLYWEIGHT_GET_DUMMY), dwValue);
				//dwFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_BINARY_FLYWEIGHT_GET_WORLD), dwValue);
				if (dwDummy != 0)
					break;
			}
		}
	}

	return dwDummy;
}

BOOL CGameMap::IsTownWorldFlyweight(UINT_PTR dwFlyweight)
{
	BOOL bTown = FALSE;	
	if (dwFlyweight != 0)
	{
		if(__BYTE(dwFlyweight + 0x30)) // public class World.BinaryFlyweight -> public bool Town;
		{
			bTown = TRUE;
		}
	}

	return bTown;
}

void CGameMap::GetWorldFlyweightName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName)
{
	if (dwFlyweight != 0)
	{
		UINT_PTR dwEnName = __QWORD(dwFlyweight + 0x40); // public class World.BinaryFlyweight -> public string WorldName;

		if (dwEnName != 0)
		{
			UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);
			if (dwKrName != 0)
			{
				GString strEnName;
				strEnName.SetBuffer(dwEnName);
				strEnName.GetString(szEnName);
				GString strKrName;
				strKrName.SetBuffer(dwKrName);
				strKrName.GetString(szKrName);
			}
		}
	}
}

void CGameMap::SelectRoad(UINT_PTR dwRoadPoint)
{
	if (dwRoadPoint != 0)
	{
		UINT_PTR dwMapField = GetMapField();
		if (dwMapField != 0)
		{
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_SET_FOCUS_POINT), dwMapField, dwRoadPoint);
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_SET_ROAD_MAP_POINT_STATE), dwRoadPoint);
		}
	}
}

BOOL CGameMap::IsTeleportable()
{
	BOOL bTeleportable = FALSE;
	UINT_PTR dwCoolTime = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_TELEPORT_IS_TELEPORT_WORLD_MAP_COOL_TIME));
	UINT_PTR dwStone = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_TELEPORT_GET_STONE));
	UINT_PTR dwVIPStone = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_TELEPORT_GET_VIP_STONE));
	if (dwCoolTime == 0 && (dwStone != 0 || dwVIPStone != 0))
		bTeleportable = TRUE;
	return bTeleportable;
}

void CGameMap::ClickTeleportButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_TELEPORT_ON_UP));
}

void CGameMap::ClickTeleportConfirm()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_TELEPORT_CONFIRM_ON_UP));
}

BOOL CGameMap::IsOpenItemTeleportPopup()
{
	return __IsValidField(ADDR_FUNC_WORLD_MAP_FIELD_GET_ITEM_TELEPORT_POPUP);
}

void CGameMap::ClickAutoMoveButton()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_AUTO_MOVE_ON_UP), 0);
}

BOOL CGameMap::IsOpenAutoMovePopup()
{
	return __IsValidField(ADDR_FUNC_WORLD_MAP_FIELD_GET_MAP_SET_POPUP);
}

void CGameMap::ForceGotoMap(UINT_PTR dwFlyweight, UINT_PTR dwDummy, UINT_PTR dwQuestIdx, UINT_PTR dwSubQuestIdx)
{
	CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_DIRECT_WARP_SEND), 0, dwFlyweight, dwDummy, dwQuestIdx, dwSubQuestIdx, 0);
}

void CGameMap::AutoGotoMap(UINT_PTR dwFlyweight)
{
	UINT_PTR dwCurFlyweight = GetCurFlyweight();
	if (dwCurFlyweight != 0)
	{
		UINT_PTR dwObjectNewInstance = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_WORLD_MAP_PATH_LIST_OBJECT_NEW_INSTANCE));
		UINT_PTR dwPathList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), dwObjectNewInstance);
		UINT_PTR dwListConstructorInstance = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_WORLD_MAP_PATH_LIST_CONSTRUCTOR_INSTANCE));
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_PATH_LIST_CONSTRUCTOR), dwPathList, dwListConstructorInstance);
		if (CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_WORLD_GROUP_SEARCH_PATH), dwCurFlyweight, dwFlyweight, dwPathList, 100))
		{
			CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_DIRECT_MOVE_OPEN), dwFlyweight, dwPathList, 0, 0);
		}
	}
}

BOOL CGameMap::IsOpenTeleportComplete()
{
	return __IsValidField(ADDR_FUNC_WORLD_MAP_FIELD_GET_TRANSFER_MOVE_COMPLETE_POPUP);
}

void CGameMap::CloseTeleportComplete()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_TRANSFER_CLOSE_MOVE_COMPLETE_POPUP));
}

BOOL CGameMap::IsCurStarForce()
{
	BOOL bStarForce = FALSE;
	UINT_PTR dwCurWorldFlyweight = GetCurFlyweight();
	//DEBUG_PRINT(dwCurWorldFlyweight);
	if (dwCurWorldFlyweight != 0)
	{
		UINT_PTR dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwCurWorldFlyweight);
		//DEBUG_PRINT(dwCurWorldGroup);
		if (dwCurWorldGroup == 0)
		{
			UINT_PTR dwStarForce = __QWORD(dwCurWorldFlyweight + OFFSET_STAR_FORCE);
			//DEBUG_PRINT(dwStarForce);
			if (dwStarForce != 0)
			{
// 				DWORD dwStarForceFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TSTAR_FORCE_GET_CONNECT_WORLD_CODE), dwStarForce);
// 				DEBUG_PRINT(dwStarForceFlyweight);
// 				if (dwStarForceFlyweight != 0)
// 				{
					bStarForce = TRUE;
//				}
			}
		}
	}

	return bStarForce;
}

BOOL CGameMap::IsNoTeleportArea()
{
	BOOL bNoTeleport = FALSE;
	UINT_PTR dwCurWorldFlyweight = GetCurFlyweight();
	if (dwCurWorldFlyweight != 0)
	{
		UINT_PTR dwCurWorldGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BINARY_FLYWEIGHT_GET_WORLD_GROUP), dwCurWorldFlyweight);
		if (dwCurWorldGroup == 0)
		{
			UINT_PTR dwTStartForce = __QWORD(dwCurWorldFlyweight + OFFSET_STAR_FORCE);
			if (dwTStartForce != 0)
			{
				int nCount = __DWORD(dwTStartForce + 0x18);
				if (nCount <= 0)
				{
					bNoTeleport = TRUE;
				}
			}
		}
	}

	return bNoTeleport;
}

int CGameMap::GetCurAutoChannelIndex()
{
	return m_nCurAutoChannelIndex;
}

void CGameMap::SetCurAutoChannelIndex(int nIndex)
{
	m_nCurAutoChannelIndex = nIndex;
}

UINT_PTR CGameMap::GetMapField()
{
	return __Field(ADDR_FUNC_WORLD_MAP_FIELD_GET_MAP);
}

UINT_PTR CGameMap::GetMapControl()
{
	UINT_PTR dwMapControl = 0;
	UINT_PTR dwMapField = GetMapField();
	if (dwMapField != 0)
	{
		dwMapControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_MAP_GET_CONTROL), dwMapField);
	}
	return dwMapControl;
}

UINT_PTR CGameMap::GetCurFlyweight()
{
	UINT_PTR dwCurWorldFlyweight = 0;
	UINT_PTR dwCurWorld = GetUserPropertyWorld();
	if (dwCurWorld != 0)
	{
		dwCurWorldFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_GET_FLYWEIGHT), dwCurWorld);
	}
	return dwCurWorldFlyweight;
}

void CGameMap::CloseGameMap()
{
	if (GetMapControl())
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_CLOSE));
	}
}

void CGameMap::MagicalTeleport(Vector2 monsterPos)
{
	XMsg(L"Try to Use Magical Teleport");
	UINT_PTR dwActionNew = g_Character.GetActionNew();
	Action* actionNew = (Action*)dwActionNew;

	UINT_PTR lastTick = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_LAST_UPDATE_TICK), dwActionNew);
	QWORD nextTick = lastTick + 1;

	if (actionNew)
	{
		UINT_PTR dwWalker = actionNew->get_Walker();
		if (dwWalker)
		{
			Vector2 curPos = getWalkerAbsolute(dwWalker);

			FnCallwith13Param(dwActionNew, lastTick, (UINT_PTR)curPos.x, (UINT_PTR)curPos.y, nextTick, (UINT_PTR)monsterPos.x, (UINT_PTR)monsterPos.y, 0, 1000000000, 1000000000, 0, 1000000000, 0, Ida2Real_MemoryAddr(ADDR_FUNC_CHAIN_SET_TELEPORT));
			g_dwLastMagicalTeleportTime = GetTickCount64();

			XMsg(L"Magical Teleport Use Finished[%f, %f]=>[%f, %f]", curPos.x, curPos.y, monsterPos.x, monsterPos.y);
		}
	}
}

void CGameMap::MagicalTeleportEx(_stGameActorInfo* pActor)
{
	UINT_PTR dwAgent = g_Character.GetCharacterInfo()->qwAgent;
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_SET_STAND), dwAgent, 0, 0);

	UINT_PTR dwCommand = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MATRiX_GET_COMMAND));
	UINT_PTR dwWalker = pActor->dwWalker;
	XMsg(L"MagicalTeleportEx==============1");

	DWORD* dwTerrainIndex = new DWORD;
	FnMatrixCommandFly(dwCommand, dwWalker, __QWORD(&pActor->WalkerPos.x), __QWORD(&pActor->WalkerPos.y), (UINT_PTR)dwTerrainIndex, 1, Ida2Real_MemoryAddr(ADDR_FUNC_MATRIX_COMMAND_FLY));

	XMsg(L"TerrainIndex:%d", *dwTerrainIndex);
	BYTE aryTemp[128] = { 0, };
	__WORD(aryTemp) = (WORD)*dwTerrainIndex;
	__WORD(aryTemp + 2) = (WORD)pActor->WalkerPos.x;
	__BYTE(aryTemp + 4) = pActor->WalkerPos.x > g_Character.GetCharacterInfo()->WalkerPos.x;
	delete dwTerrainIndex;

	QWORD lastTick = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_LAST_UPDATE_TICK), g_Character.GetActionNew());
	__QWORD(aryTemp + 8) = lastTick;
	__BYTE(aryTemp + 0x10) = 1;
	__QWORD(aryTemp + 0x18) = lastTick + 1;
	__BYTE(aryTemp + 0x20) = 0;

	UINT_PTR dwEntity = GetEntityObject();
	UINT_PTR dwIChannel = 0;
	UINT_PTR dwTraceCount = -1;
	if (dwEntity)
	{
		dwIChannel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIC_ENTITY_GET_CHANNEL), dwEntity);
		if (dwIChannel)
			dwTraceCount = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_GET_TRACE_COUNT), dwIChannel);
	}

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_CN_LAND_EXECUTE), (UINT_PTR)aryTemp);

	if ((int)dwTraceCount >= 0)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANNEL_SET_TRACE_COUNT), dwIChannel, dwTraceCount);
}

void CGameMap::RefreshPotalInfo(BOOL bPrint)
{
// 	DWORD dwMoveInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_STATIC_INSTANCE));
// 	if (dwMoveInstance != 0)
// 	{
// 		DWORD dwBinaryContainer = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_STATIC_GET_BINARY_CONTAINER), dwMoveInstance);
// 		if (dwBinaryContainer != 0)
// 		{
// 			DWORD dwEnumerator = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_CONTAINER_GET_ENUMERATOR), dwBinaryContainer);
// 			if (dwEnumerator != 0)
// 			{
// 				DWORD dwVirtualFunc = __DWORD(dwEnumerator);
// 				if (dwVirtualFunc != 0)
// 				{
// 					DWORD dwMoveNextFunc = 0;
// 					DWORD dwMoveNextVar = 0;
// 					DWORD dwGetCurrentFunc = 0;
// 					DWORD dwGetCurrentVar = 0;
// 
// 					DWORD dwCount = __WORD(dwVirtualFunc + 0xAA);
// 					DWORD dwIndexAddress = __DWORD(dwVirtualFunc + 0x4C);
// 					DWORD dwIndex = 0;
// 
// 					DWORD dwMoveNextTypeInfo = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_POTAL_MOVE_NEXT_TYPE_INFO));
// 					DWORD dwGetCurrentTypeInfo = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_POTAL_GET_CURRENT_TYPE_INFO));
// 
// 					while (dwIndex <= dwCount)
// 					{
// 						if (__DWORD(dwIndexAddress + dwIndex * 8) == dwMoveNextTypeInfo)
// 						{
// 							dwMoveNextFunc = __DWORD(dwVirtualFunc + 8 * __DWORD(dwIndexAddress + 8 * dwIndex + 4) + 0xBC);	// 0x1DAAAA8 : 1.3900.496
// 							dwMoveNextVar = __DWORD(dwVirtualFunc + 8 * __DWORD(dwIndexAddress + 8 * dwIndex + 4) + 0xBC + 0x04);
// 							break;
// 						}
// 						dwIndex++;
// 					}
// 
// 					dwIndex = 0;
// 					while (dwIndex <= dwCount)
// 					{
// 						if (__DWORD(dwIndexAddress + dwIndex * 8) == dwGetCurrentTypeInfo)
// 						{
// 							dwGetCurrentFunc = __DWORD(dwVirtualFunc + 8 * __DWORD(dwIndexAddress + 8 * dwIndex + 4) + 0xB4);	// 0x1DAAAC4 : 1.3900.496
// 							dwGetCurrentVar = __DWORD(dwVirtualFunc + 8 * __DWORD(dwIndexAddress + 8 * dwIndex + 4) + 0xB4 + 0x04);
// 							break;
// 						}
// 						dwIndex++;
// 					}
// 
// 					if (dwMoveNextFunc != 0 && dwMoveNextVar != 0 && dwGetCurrentFunc != 0 && dwGetCurrentVar != 0)
// 					{
// 						memset(m_aryPotalInfo, 0, sizeof(m_aryPotalInfo));
// 						m_nPotalCount = 0;
// 
// 						while (CallParam2Func(dwMoveNextFunc, dwEnumerator, dwMoveNextVar))
// 						{
// 							QWORD dwCurrent;
// 							CallParam2Func(dwGetCurrentFunc, (DWORD)&dwCurrent, dwEnumerator);
// 							DWORD dwBinaryFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_KEY_VALUE_PAIR_GET_VALUE), (DWORD)&dwCurrent);
// 							if (dwBinaryFlyweight != 0)
// 							{
// 								PotalInfo* pPotalInfo = &m_aryPotalInfo[m_nPotalCount];
// 								pPotalInfo->dwFlyweight = dwBinaryFlyweight;
// 								pPotalInfo->dwCode = __DWORD(dwBinaryFlyweight + 0x08);
// 								GString gsCode;
// 								gsCode.SetBuffer(pPotalInfo->dwCode);
// 								gsCode.GetString(pPotalInfo->szCode);
// 
// 								pPotalInfo->dwIndex = __WORD(dwBinaryFlyweight + 0x0C);
// 								pPotalInfo->dwFromPlaceIndex = __WORD(dwBinaryFlyweight + 0x0E);	// private ushort fromPlaceIndex
// 								pPotalInfo->dwToPlaceIndex = __WORD(dwBinaryFlyweight + 0x10);
// 								pPotalInfo->dwOnOffConditionHideDefault = __WORD(dwBinaryFlyweight + 0x12);
// 								pPotalInfo->dwReturnToLastPlace = __DWORD(dwBinaryFlyweight + 0x1C);
// 								pPotalInfo->dwPair = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_BINARY_FLYWEIGHT_GET_PAIR), dwBinaryFlyweight);
// 								pPotalInfo->dwEType = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_BINARY_FLYWEIGHT_GET_TYPE), pPotalInfo->dwPair);
// 								pPotalInfo->dwLogic = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_BINARY_FLYWEIGHT_GET_LOGIC), pPotalInfo->dwPair);
// 								pPotalInfo->dwCanUse2 = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_POTAL_CAN_USE_PORTAL), 0, pPotalInfo->dwLogic, (DWORD)&pPotalInfo->dwCanUse1);
// 
// 								m_nPotalCount++;
// 							}
// 						}
// 					}
// 				}
// 			}
// 		}
// 	}
}

BOOL CGameMap::IsInMap(WCHAR* wszMapName)
{
	WCHAR szCurMapName[MEDIUM_STRING_LEN] = { 0, };
	g_GameMap.GetCurMapName(szCurMapName);

	if (wcscmp(wszMapName, szCurMapName) == 0)
		return TRUE;
	return FALSE;
}

BOOL CGameMap::SelectRegionPoint(int nIndex)
{
	BOOL bRet = FALSE;
	UINT_PTR dwMapCtrl = GetMapControl();
	if (dwMapCtrl)
	{
		UINT_PTR dwWorldRegionMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP - 0x10);
		if (dwWorldRegionMap)
		{
			UINT_PTR dwList = __QWORD(dwWorldRegionMap + OFFSET_WORLD_REGIONMAP);
			int nCount = List_Get_Count(dwList);
			if (nCount > 0)
			{
				UINT_PTR dwItem = List_Get_Item(dwList, 0);
				if (dwItem)
				{
					UINT_PTR dwBtn = __QWORD(dwItem + 0x20);
					if (dwBtn)
					{
						CUIButtonTouch(dwBtn);
						bRet = TRUE;
					}
				}
			}
		}
	}

	return bRet;
}

BOOL CGameMap::SelectWorldRegion(int nRegionIdx)
{
	BOOL bSel = FALSE;

	UINT_PTR dwRegionInstance = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_WORLD_REGION_INSTANCE)));
	DEBUG_PRINT(dwRegionInstance);
	if (dwRegionInstance)
	{
		UINT_PTR dwList = __QWORD(dwRegionInstance + 0x18);
		DEBUG_PRINT(dwList);
		if (dwList)
		{
			int nCount = __DWORD(__QWORD(dwList + 0x20) + 0x18);
			XMsg(L"[SetRegion] Count:%d", nCount);
			UINT_PTR dwRegionFlyweight = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CONTAINER_FLYWEIGHT), dwList, nRegionIdx);
			DEBUG_PRINT(dwRegionFlyweight);
			if (dwRegionFlyweight)
			{
				UINT_PTR dwMapCtrl = GetMapField();
				DEBUG_PRINT(dwMapCtrl);
				if (dwMapCtrl)
				{
					UINT_PTR dwFocusFlyweight = __QWORD(dwMapCtrl + OFFSET_WORLD_REGION_FLYWEIGHT);
					UINT_PTR dwRegion = __QWORD(dwRegionFlyweight + 0x18);
					XMsg(L"[SetRegion] Flyweight:%llX, Region:%llX", dwRegionFlyweight, dwRegion);
					ViewHexData((char*)dwRegionFlyweight, 0x50);

					XMsg(L"[SetRegion] %d, RegionFlyweight:%llX(%llX), Focus:%llX", nRegionIdx, dwRegion, dwRegionFlyweight, dwFocusFlyweight);
					if (dwFocusFlyweight == dwRegion)
						bSel = TRUE;
					else
						CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_SELECT_REGION), dwRegionFlyweight);
				}
			}
		}
	}

	return bSel;
}

BOOL CGameMap::IsSelectetNavigationListItem(UINT_PTR dwNavigationItem)
{
	BOOL bRet = FALSE;
	if (dwNavigationItem)
	{
		UINT_PTR dwSelectItem = __QWORD(dwNavigationItem + OFFSET_NAVI_SELECTITEM);
		if (dwSelectItem)
			bRet = GetGameObjectActiveInHierarchy(dwSelectItem);
	}

	return bRet;
}

void CGameMap::SelectetNavigationListItem(UINT_PTR dwNavigationItem)
{
	if (dwNavigationItem)
	{
		UINT_PTR dwBtn = __QWORD(dwNavigationItem + OFFSET_NAVI_SELECTITEM - 8);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}

void CGameMap::FieldMapPartyJoinRequest()
{
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	if (dwMapCtrl != 0)
	{
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		if (dwFieldMap)
		{
			UINT_PTR dwPartyRequestBtn = __QWORD(dwFieldMap + OFFSET_PARTY_REQUEST);
			if (dwPartyRequestBtn)
				CUIButtonTouch(dwPartyRequestBtn);
		}
	}
}

UINT_PTR CGameMap::GetFieldMap()
{
	UINT_PTR dwFieldMap = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	if (dwMapCtrl != 0)
		dwFieldMap = UINT_PTR(dwMapCtrl + OFFSET_FIELD_MAP);
	return dwFieldMap;
}

UINT_PTR CGameMap::GetPointList()
{
	UINT_PTR dwPointList = 0;
	char szCnNAme[MEDIUM_STRING_LEN] = { 0, };
	
	UINT_PTR dwMapField = GetMapField();
	if (dwMapField != 0)
	{
		UINT_PTR dwRoadMapPointTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_GET_ROAD_MAP_PONT_TREE), dwMapField);
		if (dwRoadMapPointTree != 0)
		{
			DWORD dwTreeCount = Dictionary_Get_Count(dwRoadMapPointTree);
			for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
			{
				UINT_PTR dwCurRoadFlyweight = Dictionary_Get_Item(dwRoadMapPointTree, dwIndex);
				if (dwCurRoadFlyweight == 0)	continue;
				WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
				WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
				GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);
				XMsg(L"{L\"DDDD\", L\"DDDD\", \"%s\"},", szCurKrRoadName);
			}

			for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
			{
				UINT_PTR dwCurRoadFlyweight = Dictionary_Get_Item(dwRoadMapPointTree, dwIndex);
				if (dwCurRoadFlyweight == 0)	continue;
				WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
				WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
				GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);
				XMsg(L"\"%s\",", szCurEnRoadName);
			}
		}
	}

	return 0;
}