#pragma once
#include "../../common/define.h"
#include "../core/StarForce.h"

enum E_StarForceStatus
{
	e_SFS_Init,
	e_SFS_OpenDlg,
	e_SFS_WaitList,
	e_SFS_Enter,
	e_SFS_PartyMake,
	e_SFS_PartyAutoJoin,
	e_SFS_Hunting,

	// StarForce Party Logic
	e_SFS_FindParty,
	e_SFS_GetGroupList,
	e_SFS_SurveyParty,
	e_SFS_NoPartyToJoin,
	e_SFS_CreateParty,
	e_SFS_ClosePartyPopup,
	e_SFS_WaitSearchUser,
	e_SFS_CheckResult,
	e_SFS_WaitPartyJoin,
	e_SFS_JoinParty,

	e_SFS_Finish,
};

class CAutoStarForce
{
public:
	CAutoStarForce();
	~CAutoStarForce();

	int	 GetWorldIdBySetting();

	int GetStarforceLevelToEnter();
	BOOL InitStatus();
	BOOL IsFindingStarforceParty();
	BOOL OnProc();
	void SetCheckSearchResultStatus() { m_eStatus = e_SFS_CheckResult; }
private:
	E_StarForceStatus	m_eStatus;

	DWORD				m_dwJoinTime;
	DWORD				m_dwWorldIDToEnter;

	int					m_nCurGroupPartyIdx;
	int					m_nGroupPartyCount;
	QWORD				m_dwUserSearchTime;
	QWORD				m_dwUserRequestSendTime;
};
extern CAutoStarForce g_AutoStarForce;