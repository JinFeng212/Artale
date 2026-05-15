#pragma once
#include "../../common/define.h"

enum E_WorldHuntStatus
{
	e_WorldHuntStatus_Decide,
	e_WorldHuntStatus_OpenMap,
	e_WorldHuntStatus_ChangeTab,
	e_WorldHuntStatus_SetRegion,
	e_WorldHuntStatus_SelectRegion,
	e_WorldHuntStatus_WorldGroupSet,
	e_WorldHuntStatus_WorldGroup,
	e_WorldHuntStatus_GotoWorld,
	e_WorldHuntStatus_Road,
	e_WorldHuntStatus_Teleport,
	e_WorldHuntStatus_TeleportConfirm,
	e_WorldHuntStatus_CloseMoveComplete,

	e_WorldHuntStatus_SFS_OpenDlg,
	e_WorldHuntStatus_SFS_WaitList,
	e_WorldHuntStatus_SFS_Enter,
	e_WorldHuntStatus_AutoMove,
};

class CAutoWorldHunt
{
public:
	CAutoWorldHunt();
	~CAutoWorldHunt();

public:
	void InitStatus();
	void SetMoveStorageTime(BOOL bMoveStorage);
	void SetNewChannel(BOOL bNew);
	BOOL IsNewChannel();
	BOOL PrepareHuntingParty();
	void InitQuestEnterTriedData();
	BOOL OnProc();

private:
	BOOL IsInWorld();
	BOOL DecideMapName();

private:
	E_WorldHuntStatus	m_nStatus;
	WCHAR			m_szWorldGroupSet[MEDIUM_STRING_LEN];
	WCHAR			m_szWorldGroup[MEDIUM_STRING_LEN];
	WCHAR			m_szWorld[MEDIUM_STRING_LEN];
	int					m_nRegionIndex;
	BOOL				m_bNewChannel;
	DWORD				m_dwCurMapIndex;

	int					m_nEnterTriedCount;
	DWORD				m_aryEnterTriedQuestID[100];

	BOOL				m_bMoveStorageTime;
};

extern CAutoWorldHunt g_AutoWorldHunt;
