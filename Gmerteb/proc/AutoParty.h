#pragma once
#include "../../common/define.h"
#include "../../common/sockStruct.h"

enum E_PartyStatus
{
	e_Party_Wait,
	e_Party_Create,
	e_Party_CClose,
	e_Party_Join_Party,
	e_Party_Check_Exist,
	e_Party_Sel_Party_Tab,
	e_Party_Check_PartyList,

	e_Party_OpenStarList,

	e_Party_InviteStart,
	e_Party_OpenUserList,
	e_Party_SearchUser,
	e_Party_InviteUser,
	e_Party_CloseMap,
	e_Party_CloseUserList,
};

enum E_RandomPartyStatus
{
	e_Random_Party_Wait,
	e_Random_Party_Joining,
	e_Random_Party_NotFound,
	e_Random_Party_Create,
	e_Random_Party_Close,
};

enum E_StarPartyStatus
{
	e_SPS_Decide,
	e_SPS_SendCheck,
	e_SPS_WaitSearch,
	e_SPS_Refuse_JoinRequest,
	e_SPS_CheckResult,
	e_SPS_AcceptJoin,
};

enum E_EmulBtnPartyStatus
{
	EEBP_Wait,
	EEBP_Create,
	EEBP_AutoJoinStart,
	EEBP_ClosePopup,
	EEBP_LeaveParty,
	EEBP_StartKick,
	EEBP_CheckAutoMatch,
	EEBP_TurnOnAutoMatch,
	EEBP_DirectJoinStart,
	EEBP_CloseFieldMap,
};

class CAutoParty
{
public:
	CAutoParty();
	~CAutoParty();

public:
	BOOL IsStart();
	BOOL Start(BOOL bHeader, BOOL bAutoRecruit, BOOL bAutoParty = FALSE);
	BOOL Stop();
	void AddPartyHeader(WCHAR* szName);
	//void AddPartyMember(WCHAR* szName, BOOL bLeader);
	BOOL OnProc();
	BOOL OnStarForcePartyProcPrev();
	BOOL OnStarForcePartyProc();
	BOOL OnRandomPartyProc();
	BOOL OnSpecfiedPartyProc();
	BOOL IsExistInLeaderList(WCHAR* wszName, PPartyMemInfoEx& pMember);
	int GetPartyShareStarforceLevel();
	BOOL IsValidPartyMember(WCHAR* wszName);
	BOOL IsPartyLeaderExist();
	BOOL IsFixedPartyLeader(WCHAR* wszName, BOOL bOnlyCheckLeader = FALSE);
	BOOL IsValidPartyLeader(WCHAR* wszName);
	UINT_PTR GetKickUserListItemCheckBtn();
	DWORD GetPartyLeaderChannel();
	BOOL IsAbnormalPartyPlayerExist();
	BOOL OnEmulBtnPartyProc();
	void SetFixedPartyMemberInfo(PFixedPartyInfoPacket pFixedPartyInfo);
	void SetStarforcePartyCheckStatus() { m_nStarPartyStatus = e_SPS_CheckResult; }
	BOOL IsStrangerExistAround();
	void SetLeavePartyState() { m_eEmulBtnPartyStatus = EEBP_LeaveParty; }
private:
	BOOL IsExistHeader(WCHAR* szInvitor);
private:
	BOOL m_bStart;
	BOOL m_bHeader;
	BOOL m_bRecruit;
	BOOL m_bAutoParty;
	BOOL m_bLeaderCheckedList;
	DWORD m_dwPartyLeaderChannel;

	E_PartyStatus m_eStatus;
	E_EmulBtnPartyStatus m_eEmulBtnPartyStatus;
	E_RandomPartyStatus m_eRandomPartyStatus;
	DWORD m_dwMemberIndex;

	int m_dwHeaderCount;
	WCHAR m_aryHeaderName[MAX_PARTY_USER_COUNT][MEDIUM_STRING_LEN];
	/*DWORD m_dwMemberCount;
	WCHAR m_aryMemberName[MAX_PARTY_USER_COUNT][MEDIUM_STRING_LEN];*/
	FixedPartyInfoPacket m_stEmulPartyInfo;

	WCHAR m_wszLeaderToJoin[MEDIUM_STRING_LEN];
	QWORD m_qwLeaderCharacNo;

	UINT_PTR m_dwLastCheckPartyTime;
	UINT_PTR m_dwRquestSendTime;

	BOOL m_bMovedToFirstChannel;
	BOOL m_bCreatedRandomParty;

	E_StarPartyStatus m_nStarPartyStatus;

	UINT_PTR m_dwSendUserSearchTime;

	int m_nEmulBtnEnterTryCount;
};

extern CAutoParty g_AutoParty;

