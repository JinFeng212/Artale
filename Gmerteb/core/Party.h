#pragma once
#include "../../common/define.h"

typedef struct _stPartyPartnerInfo
{
	WCHAR	szName[MEDIUM_STRING_LEN];
	QWORD		qwCharacNo;
}PartyPartnerInfo, *PPartyPartnerInfo;

typedef struct _stPartyMemberInfo
{
	WCHAR	szName[MEDIUM_STRING_LEN];
	DWORD	nLevel;
	DWORD	nJob;
	DWORD	dwChannel;
	BOOL	bIsLeader;
}PartyMemberInfo, *PPartyMemberInfo;

typedef struct _stPartyGroupInfo
{
	QWORD	qwCharacterNo;
	WCHAR szName[MEDIUM_STRING_LEN];
	DWORD dwMaxMemberCount;
	DWORD dwCurMemberCount;
}PartyGroupInfo, *PPartyGroupInfo;

typedef struct _stStarPartyInfo
{
	int nIndex;
	DWORD	dwInfraIdx;
	DWORD	dwChannelIdx;
	BOOL	bVerify;
	DWORD	dwWorldIdx;
	QWORD	qwCharacterNo;
	UINT_PTR	dwLeaderName;
	WCHAR	szLeaderName[MEDIUM_STRING_LEN];
	DWORD	dwLevel;
	DWORD	dwUserCount;
	DWORD	dwMaxUserCount;
	DWORD	bStarForceCheck;
	BOOL	bRestExp;
	BOOL	bAutoJoin;
	DWORD	dwLimitLevelMin;
	DWORD	bUsePassword;
	UINT_PTR dwWorldFlyweight;
	UINT_PTR dwSelectButton;
}StarPartyInfo, *PStarPartyInfo;

class CParty
{
public:
	CParty();
	~CParty();

	BOOL CreateParty(BOOL bRestExp, BOOL bAutoKick, BOOL bAutoInvite);
	BOOL LeaveParty();
	BOOL IsInParty();
	BOOL IsAutoInviting();
	BOOL IsAutoJoining();
	BOOL IsExistAutoJoinMsg();
	BOOL IsExistJoinMsg();

	void AutomaticJoin(BOOL bStatus);
	DWORD GetCurChatType();
	WCHAR* GetCurrentInviter();
	QWORD GetCurrentInviterCharacNo();
	int GetPartyMemberCount();
	BOOL AcceptMaster();
	BOOL AcceptSlave(BOOL bAutoJoin = FALSE);
	BOOL RefuseSlave(BOOL bAutoJoin = FALSE);
	void RefreshPartnerInfo(BOOL bPrint = FALSE);

	PPartyPartnerInfo GetPartnerInfo(int nIdx);
	void KickPartyMember(QWORD qwCharacNo);
	UINT_PTR GetDungeonPartyGroupInfo();
	int GetDungeonPartyMemberCount();
	BOOL IsDungeonPartyLeader();
	UINT_PTR GetPartyInvite(UINT_PTR dwChatData);
	DWORD GetInviteChannelIndex();

	BOOL IsOpenUserList();
	BOOL IsSuccessSearch();
	void SetSearchResult(BOOL bResult);
	void OpenUserList();
	void SearchUser(WCHAR* szInviteUser);
	void InviteUser();
	void CloseUserList();

	void RefreshMapPartyList(BOOL bPrint = FALSE);
	int GetMapPartyCount() { return m_nMapPartyGroupCount; }
	void SelectPartyGroupTab();
	BOOL IsPartyGroupTabSelected();
	UINT_PTR InviteSend(QWORD dwCharNo, WCHAR* szCharName);
	PPartyMemberInfo GetPartyLeaderInfo();
	BOOL GetHisLeadingPartyExist(WCHAR* wszName, QWORD &qwCharacNo);
	BOOL GetCurrentPatyLeader(PPartyMemberInfo pLeaderInfo);
	BOOL IsPartyLeader();

	//////////////////////// Starforce Party 
	void InitStarforcePartyInfo();
	int GetStarforcePartyCount();
	BOOL IsExistStarforcePartyLeader(WCHAR* szLeaderName);
	PStarPartyInfo GetBestStarforceParty(int nPartyMemCnt);
	PStarPartyInfo GetStarforcePartyInfo(int nIdx);
	void RefreshStarforceParty(BOOL bPrint = FALSE);
	void SendUserMiniView(UINT_PTR dwCharacteName, QWORD qwCharacterNo);
	void ResetSearchCharacterMemo();
	char* GetSearchCharacterMemo() { return m_szSearchCharacterMemo; }
	BOOL IsSearchCharacterMemoValid();
	void SetSearchCharacterMemo(char* szCharacterMemo);
	void SelectCurStarPartyGroup(int nIdx);
	BOOL IsSearchingPlayer() { return m_bSearchingPlayer; }
	void SetSearchingPlayer(BOOL bSearching) { m_bSearchingPlayer = bSearching; }

	// Button Emul Party
	BOOL IsSidePanelPartyActivated();
	void ActivateSidePanelParty();
	void OpenCreatePartyPopup();
	void StartAutoJoining();
	UINT_PTR Get_CreatePartyPopupCtrl();
	BOOL IsRestActivated();
	void PartyCreatePopup_OnRest();
	void CreatePartyOnUI();
	UINT_PTR GetPartyPanelParty();
	BOOL IsAutoMatching();
	BOOL IsPartyUseRestExp();
	UINT_PTR GetMyPartyMemberSlot();
	void LeavePartyOnUI();
	void OpenPartyPopup();
	UINT_PTR GetPartyPopupCtrl();
	BOOL TurnOnAutoInvite();
	void ClosePartyPopup();
	void ShowPartyInfoPopup();
	UINT_PTR GetUserListSet();
	BOOL PartyKickOnUI();
	BOOL IsPartyKickConfirmVisible();
	void ConfirmKickParty();
	void CloseUserListOnUI();

	void InitBannedStartParty();
	void AddBannedStarParty(QWORD qwCharcNo);
	BOOL IsBannedStarParty(QWORD qwCharcNo);
private:
	BOOL	m_bSearchSuccess;

	int		m_nPartyMemberCount;
	PartyMemberInfo m_aryPartyMemberInfo[MAX_PARTY_MEMBER_COUNT];

	int		m_nMapPartyGroupCount;
	PartyGroupInfo	m_aryPartyGroupInfo[MAX_PARTY_GROUP_COUNT];

	int		m_nStarForcePartyCount;
	StarPartyInfo m_aryStarForcePartyInfo[MAX_STARFORCE_PARTY_COUNT];

	BOOL	m_bSearchingPlayer;
	char	m_szSearchCharacterMemo[MEDIUM_STRING_LEN];

	int		m_nPartnerCount;
	PartyPartnerInfo m_aryPartnerInfo[MAX_PARTY_MEMBER_COUNT];

	int		m_nBanedStarPartyCnt;
	QWORD	m_aryBanedStarLeader[100];
};

extern CParty g_Party;

