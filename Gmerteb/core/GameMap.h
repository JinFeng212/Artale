#pragma once
#include "../../common/define.h"
#include <vector>
#include "GameActor.h"

#define LD_MAX_POTAL_COUNT	2000

typedef struct _stChannelInfo
{
	DWORD dwIndex;
	DWORD dwInfraIndex;
	DWORD dwChannel;
	DWORD dwMaxConnection;
	DWORD dwConnection;
	BOOL bShowChannel;
	BOOL bInspect;
	BOOL bNewMark;
	BOOL bAlive;
} ChannelInfo, *PChannelInfo;


typedef struct _stPotalInfo
{
	UINT_PTR dwFlyweight;
	DWORD dwCode;
	WCHAR szCode[LONG_STRING_LEN];
	DWORD dwIndex;
	DWORD dwFromPlaceIndex;
	DWORD dwToPlaceIndex;
	DWORD dwOnOffConditionHideDefault;
	DWORD dwReturnToLastPlace;
	DWORD dwPair;
	DWORD dwEType;
	DWORD dwLogic;
	DWORD dwCanUse1;
	DWORD dwCanUse2;
} PotalInfo, *PPotalInfo;

enum E_WorldID
{
	e_WorldID_None = 0,
	e_WorldID_Field = 1,
	e_WorldID_EliteWaitRoom = 2,
	e_WorldID_EliteDungeon = 3,
	e_WorldID_MiniDungeon = 11,
	e_WorldID_NetPyramid_WaitRoom = 11,
	e_WorldID_MonsterDungeon_WaitRoom = 11,
	e_WorldID_PirateDungeon_WaitRoom = 11,
	e_WorldID_DailyDungeon = 12,
	e_WorldID_MulungDungeon = 12,
	e_WorldID_MonsterDungeon = 12,
	e_WorldID_PirateDungeon = 12,
	e_WorldID_FoodDungeon = 12,
	e_WorldID_Evolving = 12,
	e_WorldID_ThemaElite = 12,
};

class CGameMap
{
public:
	CGameMap();
	~CGameMap();

public:
	DWORD GetCurChannel();
	UINT_PTR OpenSelectChannel();
	UINT_PTR CloseSelectChannel();
	BOOL IsOpenSelectChannel();
	int GetChannelCount();
	UINT_PTR GetChannelList(BOOL bPrint);
	UINT_PTR MoveChannel(int nIndex);
	UINT_PTR MoveNextChannel();
	BOOL IsBusyChannel(int dwIndex);
	int FindChannelIndex(DWORD dwChannel);

	UINT_PTR GetWalker();
	UINT_PTR GetWalkerTerrain();
	DWORD GetWalkerTerrainId();
	DWORD GetCurWorldID();
	BOOL IsNavigationBanArea();
	BOOL GetCurMapName(WCHAR* wszMapName);
	BOOL IsTrialCaveMap();
	WCHAR* GetCurMovingTarget();

	BOOL IsEqaulTargetMapName();

	void MoveMapStageOnPotal();
	void MoveMapStageForce(DWORD dwPos, DWORD dwPotal);

	UINT_PTR GetCurCell();

	BOOL IsOpenWorldMap();
	void OpenWorldMap(BOOL bPartyTab = FALSE);
	DWORD GetCurMapTabIndex();
	void ChangeMapTab(int nTabIndex);
	UINT_PTR GetFocusWorldGroupSet();
	BOOL SelectWorldGroupSet(WCHAR* wszGroupSetName);
	void SelectWorldGroupSet(UINT_PTR dwWorldGroupSet);
	BOOL SelectNextWorldGroupSet();

	UINT_PTR GetCurWorldGroupSet();
	BOOL GetCurWorldNames(WCHAR* szWorldName, WCHAR* szWorldGroupName, WCHAR* szWorldGroupSetName);
	BOOL GetWorldGroupSetName(UINT_PTR dwWorldGroupSet, WCHAR* szEnName, WCHAR* szKrName);
	UINT_PTR GetWorldGroupSet(WCHAR* szWorldGroupSetName);

	UINT_PTR GetWorldGroupButton(WCHAR* szWorldGroupName);
	void GetWorldGroupName(UINT_PTR dwWorldInfo, WCHAR* szEnName, WCHAR* szKrName);
	void SelectWorldGroup(UINT_PTR dwWorldGroup);

	BOOL GetRoadFlyweight(WCHAR* szRoadName, UINT_PTR& dwFlyweight, UINT_PTR& dwDummy);
	BOOL GetRoadPoint(WCHAR* szRoadName, UINT_PTR& dwRoadPoint, UINT_PTR& dwFlyweight, UINT_PTR& dwDummy);
	UINT_PTR GetRoadPoint(WCHAR* szRoadName);
	UINT_PTR GetFlyweightDummy(UINT_PTR dwWorldFlyweight);
	void GetWorldFlyweightName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName);
	BOOL IsTownWorldFlyweight(UINT_PTR dwFlyweight);
	void PrintMapList();
	BOOL IsInTownMap();

	void SelectRoad(UINT_PTR dwRoadPoint);

	BOOL IsTeleportable();
	void ClickTeleportButton();
	void ClickTeleportConfirm();
	BOOL IsOpenItemTeleportPopup();

	void ClickAutoMoveButton();
	BOOL IsOpenAutoMovePopup();

	void ForceGotoMap(UINT_PTR dwFlyweight, UINT_PTR dwDummy, UINT_PTR dwQuestIdx, UINT_PTR dwSubQuestIdx);
	void AutoGotoMap(UINT_PTR dwFlyweight);

	BOOL IsOpenTeleportComplete();
	void CloseTeleportComplete();

	BOOL IsCurStarForce();

	BOOL IsNoTeleportArea();

	int GetCurAutoChannelIndex();
	void SetCurAutoChannelIndex(int nIndex);
	UINT_PTR GetCurFlyweight();
	void CloseGameMap();
	void MagicalTeleport(Vector2 monsterPos);
	void MagicalTeleportEx(_stGameActorInfo* pActor);
	UINT_PTR GetMapControl();

	void RefreshPotalInfo(BOOL bPrint);
	BOOL IsInMap(WCHAR* wszMapName);
	BOOL SelectRegionPoint(int nIndex);
	BOOL SelectWorldRegion(int nRegionIdx);
	UINT_PTR GetMapField();

	BOOL IsSelectetNavigationListItem(UINT_PTR dwNavigationItem);
	void SelectetNavigationListItem(UINT_PTR dwNavigationItem);
	void FieldMapPartyJoinRequest();
	UINT_PTR GetFieldMap();
	UINT_PTR GetPointList();

	void AddRoadPointToBlacklist(UINT_PTR qwRoadPoint);
	BOOL IsRoadPointBlacklisted(UINT_PTR qwRoadPoint) const;
	void ClearRoadPointBlacklist();
private:
	int			m_nCurAutoChannelIndex;
	int		m_dwChannelCount;
	ChannelInfo m_aryChannelInfo[MAX_CHANNEL_COUNT];

	PotalInfo	m_aryPotalInfo[LD_MAX_POTAL_COUNT];
	int			m_nPotalCount;
	std::vector<UINT_PTR> m_vecRoadPointBlacklist;
};

extern CGameMap g_GameMap;