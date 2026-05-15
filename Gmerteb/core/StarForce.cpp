#include "stdafx.h"
#include "StarForce.h"
#include "general.h"
#include <inttypes.h>
#include "Party.h"
#include "chat.h"
#include "Character.h"
#include "GameMap.h"
#include "core.h"
#include "../proc/SettingInfo.h"

_stStarForceInfo g_aryStarForceList[] =
{
	{ 1649, L"研究所102號房", 110, 40 },
	{ 1650, L"神木村西邊森林", 115, 45 },
	{ 1651, L"天空之巢", 120, 55 },
	{ 1652, L"冰冷死亡戰場", 125, 65 },
	{ 1653, L"神秘森林", 130, 75 },
	{ 1654, L"危險的龍之巢穴", 135, 80 },
	{ 1943, L"愛奧斯塔入口", 140, 90 },
	{ 1944, L"赫爾奧斯塔入口", 145, 105 },
	{ 1891, L"天空露臺<2>", 150, 110 },
	{ 1892, L"<機械室>", 153, 113 },
	{ 1893, L"時間漩渦", 156, 115 },
	{ 1887, L"回憶之路4", 160, 118 },
	{ 1888, L"忘卻之路4", 165, 120 },
	{ 1885, L"天空森林深處", 169, 123 },
	{ 1675, L"野熊的領土2", 172, 126 },
	{ 1676, L"妖怪之林", 176, 128 },
	{ 1677, L"偏僻泥沼", 179, 130 },
	{ 1886, L"豐饒的藥草田", 183, 133 },
	{ 1889, L"變形的修練森林", 187, 136 },
	{ 1773, L"校場", 191, 139 },
	{ 1774, L"武器庫", 194, 142 },
	{ 1979, L"灰燼之風高原", 203, 144 },
	{ 1890, L"崎嶇的峽谷", 206, 147 },
	{ 2263, L"苔蘚樹木西方林", 208, 150 },
	{ 2264, L"蝴蝶精之林1", 210, 153 },
	{ 2265, L"死亡森林2", 215, 158 },
	{ 2266, L"廢棄礦坑2", 219, 165 },
	{ 27067, L"試煉洞穴1", 221, 168 },
	{ 27068, L"試煉洞穴2", 223, 171 },
	{ 2552, L"漆黑之森3", 226, 174 },
	{ 2556, L"戴諾的交叉路", 229, 177 },
	{ 2561, L"幽靈出沒地帶", 233, 180 },
	{ 2564, L"夜深之處", 235, 184 },
	{ 26358, L"分裂的時間", 238, 194 },
};

CStarForce g_StarForce;

CStarForce::CStarForce()
{
}

CStarForce::~CStarForce()
{
}

int CStarForce::GetRecommendedStarforceLevel()
{
	DWORD dwLevel = 0;
	_stStarForceInfo* pResult = NULL;
	int nCount = sizeof(g_aryStarForceList) / sizeof(_stStarForceInfo);
	for (int i = 0; i < nCount - 1; i++)
	{
		_stStarForceInfo* pInfo = &g_aryStarForceList[i];
		_stStarForceInfo* pNextInfo = &g_aryStarForceList[i + 1];
		if (g_Character.GetCurLevel() >= pInfo->nRecommendLevel && g_Character.GetCurLevel() <= pNextInfo->nRecommendLevel)
		{
			dwLevel = pInfo->nRecommendLevel;
			break;
		}
	}
	return dwLevel;
}

_stStarForceInfo* CStarForce::GetEnterableBestStarForce()
{
	_stStarForceInfo* pResult = NULL;
	int nCount = sizeof(g_aryStarForceList) / sizeof(_stStarForceInfo);

	int nBaseStarLevel = g_Character.GetCharacStarForce();
	if (nBaseStarLevel > g_SettingInfo.GetStarForce()->dwMaxStarLevel)
		nBaseStarLevel = g_SettingInfo.GetStarForce()->dwMaxStarLevel;
	for (int i = nCount - 2; i >= 0 ; i--)
	{
		_stStarForceInfo* pInfo = &g_aryStarForceList[i];
		_stStarForceInfo* pNextInfo = &g_aryStarForceList[i + 1];
		//XMsg(L"MinStar:%d,MaxStarLevel:%d", pInfo->nStarForce, g_SettingInfo.GetStarForce()->dwMaxStarLevel);
		if (nBaseStarLevel >= pInfo->nStarForce && nBaseStarLevel <= pNextInfo->nStarForce)
		{
			pResult = pInfo;
			break;
		}
	}

	if (pResult == NULL && g_Character.GetCharacStarForce() >= g_aryStarForceList[nCount - 1].nStarForce)
		pResult = &g_aryStarForceList[nCount - 1];
	return pResult;
}

UINT_PTR GetStarforceSingletonInstance()
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_WORLD_FLYWEIGHT_INSTANCE)));
}

BOOL CStarForce::IsInStarForce(UINT_PTR dwCurStarForce)
{
	BOOL bIn = FALSE;

	//XMsg(L"[IsInStarforce][StarForce] starforce to in <%d>", dwCurStarForce);
	if (g_GameMap.IsCurStarForce() == TRUE)
	{
		//XMsg(L"[IsInStarforce]=========1========");
		WCHAR szCurName[MEDIUM_STRING_LEN] = { 0, };
		g_GameMap.GetCurMapName(szCurName);
		//XMsg(L"[IsInStarforce]Map Name:%s", szCurName);

		WCHAR szStarForceName[MEDIUM_STRING_LEN];

		//XMsg(L"[IsInStarforce][StarForce] Is in starforce");
		UINT_PTR dwStatic_instance = GetStarforceSingletonInstance();
		//DEBUG_PRINT(dwStatic_instance);
		UINT_PTR dwStatic_NameInstance = __QWORD(__QWORD(__QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_NAME_STATIC_GET_INSTANCE)) + 0xB8));
		//DEBUG_PRINT(dwStatic_NameInstance);
		if (dwStatic_instance != 0 && dwStatic_NameInstance != 0)
		{
			UINT_PTR dwBinaryContainer = __QWORD(dwStatic_instance + OFFSET_WORLD_STATIC_BINARYCONTAINER);
			UINT_PTR dwStringContainer = __QWORD(dwStatic_NameInstance + 0x20); // NGameProcess_NField_NFunction_NThemaDungeon_NQuestDungeon_Panel$$ShowDialogHelpMsg
			//DEBUG_PRINT(dwStringContainer);
			if (dwBinaryContainer != 0 && dwStringContainer != 0)
			{
				UINT_PTR dwStarForceList = __QWORD(dwStatic_instance + OFFSET_STARFORCE_LIST);
				//DEBUG_PRINT(dwStarForceList);
				if (dwStarForceList)
				{
					int nCount = List_Get_Count(dwStarForceList);
					XMsg(L"[IsInStarforce]Count:%d", nCount);
					for (int i = 0; i < nCount; i++)
					{
						UINT_PTR dwStarForceId = List_Get_Item_int(dwStarForceList, i);
						//DEBUG_PRINT(dwStarForceId);
						if (!dwStarForceId) continue;
						UINT_PTR dwBinaryFlyWeight = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CODE_INDEX_CONTAINER_SEARCH_INDEX), dwBinaryContainer, dwStarForceId);
						if (!dwBinaryFlyWeight) continue;
						UINT_PTR dwStringKey = __QWORD(dwBinaryFlyWeight + OFFSET_STARFORCE_WORLDNAME);
						//DEBUG_PRINT(dwStringKey);
						UINT_PTR dwStrName = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONTAINER_SEARCH_CODE), dwStringContainer, dwStringKey, 1);
						if(!dwStrName) continue;
						//DEBUG_PRINT(dwStrName);
						if (!dwStrName) continue;
						UINT_PTR dwData = __QWORD(dwBinaryFlyWeight + OFFSET_BINARY_STARFORCE);
						//DEBUG_PRINT(dwData);
						if (!dwData) continue;
						DWORD dwStarForce = __DWORD(dwData + OFFSET_STARFORCE_COUNT);
						DWORD dwRecommendLevel = __DWORD(dwData + OFFSET_STARFORCE_RECOMMEND_LEVEL);
						XMsg(L"[IsInStarforce][StarForce] Star force <%d/%d> Recommend Level <%d>", dwStarForce, dwCurStarForce, dwRecommendLevel);

						if (dwStarForce == dwCurStarForce)
						{

							GString strName(dwStrName);
							memset(szStarForceName, 0, sizeof(szStarForceName));
							strName.GetString(szStarForceName);

							XMsg(L"StarforceName:%s|%s", szStarForceName, szCurName);

							if (wcsstr(szStarForceName, szCurName) != NULL || wcsstr(szCurName, szStarForceName) != NULL)
							{
								//XMsg(L"In correct starforce");
								bIn = TRUE;
								break;
							}
							else
								XMsg(L"Not In correct starforce");
						}
					}
				}
			}
		}
	}

	return bIn;
}

BOOL CStarForce::IsOpenedDlg()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwStarForceWarpPoupField = GetStarForceWarpPopupField();
	if (dwStarForceWarpPoupField != 0)
	{
		bOpen = TRUE;
	}

	return bOpen;
}

BOOL CStarForce::OpenStarForceDlg()
{
	if (IsOpenedDlg()) return TRUE;
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_FIELD_WARP_POPUP_OPEN_POPUP));
	return TRUE;
}

BOOL CStarForce::CloseStarForceDlg()
{
	if (!IsOpenedDlg()) return TRUE;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_FIELD_WARP_POPUP_CLOSE_POPUP), 0);
	return TRUE;
}

BOOL CStarForce::RefreshStarForceList()
{
	int nStarForceCount = 0;

	UINT_PTR dwStarForceController = GetStarForceWarpPopupControl();
	if (dwStarForceController != 0)
	{
		UINT_PTR dwStarForceFieldList = __QWORD(dwStarForceController + OFFSET_STARFORCE_FIELD_LIST);
		if (dwStarForceFieldList != 0)
		{
			nStarForceCount = _CUIListNew_get_Count(dwStarForceFieldList);
		}
	}
	return nStarForceCount > 0;
}

BOOL CStarForce::EnterStarForceField(DWORD dwWorldId)
{
	if (!dwWorldId) return FALSE;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_FIELD_TELEPORT_SEND), dwWorldId);
	return TRUE;
}


_stStarForceInfo* CStarForce::GetStarForceField(int nStarForce)
{
	_stStarForceInfo* pResult = NULL;
	int nCount = sizeof(g_aryStarForceList) / sizeof(_stStarForceInfo);
	for (int i = 0; i < nCount; i++)
	{
		_stStarForceInfo* pInfo = &g_aryStarForceList[i];
		XMsg(L"[StarForce] Starforce <%d><%d>", nStarForce, pInfo->nStarForce);
		if (nStarForce == pInfo->nStarForce)
		{
			pResult = pInfo;
		}
	}
	return pResult;
}

void CStarForce::PrintStarForceList()
{
	//XMsg(L"PrintStarForceList------1");
	UINT_PTR dwStatic_instance = GetStarforceSingletonInstance();
	if (!dwStatic_instance) return;
	UINT_PTR dwBinaryContainer = __QWORD(dwStatic_instance + OFFSET_WORLD_STATIC_BINARYCONTAINER);
	if (!dwBinaryContainer) return;
	UINT_PTR dwStarForceList = __QWORD(dwStatic_instance + 0x30); // public List<ushort> StarForceList;
	if (!dwStarForceList) return;
	int nCount = List_Get_Count(dwStarForceList);
	//XMsg(L"PrintStarForceList------StarforceCount:%d", nCount);

	UINT_PTR dwStatic_NameInstance = __QWORD(__QWORD(__QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_NAME_STATIC_GET_INSTANCE)) + 0xB8));
	//XMsg(L"PrintStarForceList------2");
	if (!dwStatic_NameInstance) return;
	//DWORD dwContainer = __DWORD(dwStatic_NameInstance + 0x14);
	UINT_PTR dwContainer = __QWORD(dwStatic_NameInstance + 0x20); // CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_STATIC_GET_CONTAINER), dwStatic_NameInstance);
	//XMsg(L"PrintStarForceList------3");
	if (!dwContainer) return;
	
	for (int i = 0; i < nCount; i++)
	{
		DWORD dwStarForceId = (DWORD)List_Get_Item_Short(dwStarForceList, i);
		//XMsg(L"PrintStarForceList------4(%d)->%X", i, dwStarForceId);
		if (!dwStarForceId) continue;
		UINT_PTR dwBinaryFlyWeight = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CODE_INDEX_CONTAINER_SEARCH_INDEX), dwBinaryContainer, dwStarForceId);
		//XMsg(L"PrintStarForceList------5");
		if (!dwBinaryFlyWeight) continue;
		UINT_PTR dwStringKey = __QWORD(dwBinaryFlyWeight + 0x40);
		//XMsg(L"PrintStarForceList------6");
		/*UINT_PTR dwBinaryFlyWeight_2 = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONTAINER_SEARCH_CODE), dwContainer, dwStringKey, 1);
		XMsg(L"PrintStarForceList------7");
		if (!dwBinaryFlyWeight_2) continue;
		UINT_PTR dwStrName = __QWORD(__QWORD(dwBinaryFlyWeight_2));
		XMsg(L"PrintStarForceList------8:%llX", dwStrName);*/

		QWORD dwKrName = _ConvertEn2Kr(dwStringKey);
		GString strKrName(dwKrName);

		if (!dwStringKey) continue;
		UINT_PTR dwData = __QWORD(dwBinaryFlyWeight + 0x1B8);
		//XMsg(L"PrintStarForceList------9");
		if (!dwData) continue;
		DWORD dwNeedCount = __DWORD(dwData + 0x18);
		DWORD dwRecommendLevel = __DWORD(dwData + 0x20);
		//XMsg(L"PrintStarForceList------10");

		GString strName(dwStringKey);
		XMsg(L"{ %d, \"%s\", %d, %d },", dwStarForceId, strKrName.GetString(), dwRecommendLevel, dwNeedCount);
	}
}

UINT_PTR CStarForce::GetStarForceWarpPopupField()
{
	return __Field(ADDR_FUNC_STARFORCE_FEILD_GET_STARFORCE_FIELD_WARP_POPUP);
}

UINT_PTR CStarForce::GetStarForceWarpPopupControl()
{
	UINT_PTR dwControl = 0;
	UINT_PTR dwStarForceWarpPopupField = GetStarForceWarpPopupField();
	if (dwStarForceWarpPopupField != 0)
	{
		dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_FIELD_WARP_POPUP_GET_CONTROL), dwStarForceWarpPopupField);
	}
	return dwControl;
}

BOOL CStarForce::SelectCanPartyJoinMode()
{
	UINT_PTR qwCtrl = GetStarForceWarpPopupControl();
	if (qwCtrl)
	{
		if (__BYTE(qwCtrl + OFFSET_CANJION_PARTY) == 1)
			return TRUE;
		UINT_PTR qwBtn = __QWORD(qwCtrl + OFFSET_BTN_CANJION);
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}

	return FALSE;
}

void CStarForce::SelectStarforceWithWorldID(DWORD dwWorldID)
{
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_STARFORCE_WORLDID), dwWorldID, 0, 0);
}

void CStarForce::ShowMoreStarforceGroup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_REQUEST_PARTYLIST));
}

void CStarForce::PartyJoin()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_PARTY_JOIN));
}

void CStarForce::SendPartyJoinRequest()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_PARTY_JOINREQUEST));
}

UINT_PTR CStarForce::GetStarForceWarpPartyPopup()
{
	return __Field(ADDR_FUNC_STARFORCE_GET_WARP_PARTYPOPUP);
}

BOOL CStarForce::IsShowOnlyPublicMode()
{
	BOOL bRet = FALSE;
	UINT_PTR dwCtrl = GetStarForceWarpPopupControl();
	if (dwCtrl)
		bRet = __BYTE(dwCtrl + OFFSET_ISSHOWONLY_PUBLIC);

	return bRet;
}

void CStarForce::ToggleOnlyPublicState()
{
	UINT_PTR dwCtrl = GetStarForceWarpPopupControl();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_ONLY_PUBLIC);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}