#include "stdafx.h"
#include "AutoParty.h"
#include "SettingInfo.h"
#include "../core/Party.h"
#include "../core/GameMap.h"
#include "../core/GameActor.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/Storage.h"
#include "../core/chat.h"
#include "../AutoEngine.h"
#include "../core/StarForce.h"
#include "AutoStarForce.h"
#include "AutoChannel.h"
#include "../core/core.h"
#include "../ComUIManager.h"

#define LD_PARTY_JOINED_WAIT_TIME		10 * 1000

CAutoParty g_AutoParty;

CAutoParty::CAutoParty()
{
	m_bStart = FALSE;
	m_bHeader = FALSE;
	m_bRecruit = FALSE;
	m_bAutoParty = FALSE;

	m_dwPartyLeaderChannel = 0;

	m_eStatus = e_Party_Wait;
	m_eEmulBtnPartyStatus = EEBP_Wait;
	m_eRandomPartyStatus = e_Random_Party_Wait;
	m_dwMemberIndex = 0;

	m_dwHeaderCount = 0;
	memset(m_aryHeaderName, 0, sizeof(m_aryHeaderName));
	memset(&m_stEmulPartyInfo, 0, sizeof(m_stEmulPartyInfo));
	/*m_dwMemberCount = 0;
	memset(m_aryMemberName, 0, sizeof(m_aryMemberName));
	memset(m_aryMemberLeaderInfo, 0, sizeof(m_aryMemberLeaderInfo));*/

	memset(m_wszLeaderToJoin, 0, sizeof(m_wszLeaderToJoin));
	m_qwLeaderCharacNo = 0;
	m_dwRquestSendTime = 0;
	m_dwLastCheckPartyTime = 0;
	m_bMovedToFirstChannel = FALSE;
	m_bCreatedRandomParty = FALSE;
	m_bLeaderCheckedList = FALSE;
	m_nStarPartyStatus = e_SPS_Decide;
	m_dwSendUserSearchTime = 0;
	m_nEmulBtnEnterTryCount = 0;
}

CAutoParty::~CAutoParty()
{
}

BOOL CAutoParty::IsStart()
{
	return m_bStart;
}

BOOL CAutoParty::Start(BOOL bHeader, BOOL bAutoRecruit, BOOL bAutoParty/*=FALSE*/)
{
	BOOL bStart = FALSE;
	if (m_bStart == FALSE)
	{
		m_bStart = TRUE;
		if (m_stEmulPartyInfo.dwMemberCount > 0)
		{
			if (wcscmp(m_stEmulPartyInfo.aryPartyMemInfo[0].szName, g_Character.GetCurName()) == 0)
				m_bHeader = TRUE;
			else
				m_bHeader = FALSE;
		}
		m_dwPartyLeaderChannel = 0;
		XMsg(L"[Auto Party] Start, Is header[%d], AutoParty[%d]", (int)m_bHeader, bAutoParty);

		m_bRecruit = bAutoRecruit;
		m_bAutoParty = bAutoParty;

		m_eStatus = e_Party_Wait;
		m_eRandomPartyStatus = e_Random_Party_Wait;
		m_dwMemberIndex = 0;
		m_bMovedToFirstChannel = FALSE;

		bStart = TRUE;

		m_dwHeaderCount = 0;
		memset(m_aryHeaderName, 0, sizeof(m_aryHeaderName));
		m_nEmulBtnEnterTryCount = 0;
	}

	return bStart;
}

void CAutoParty::SetFixedPartyMemberInfo(PFixedPartyInfoPacket pFixedPartyInfo)
{
	XMsg(L"[Fixed Party] >>>>>>>>>>>>>>>>>>>>>>>>>>>>>> Emul Party <<<<<<<<<<<<<<<<<<<<<<<<<<<<<");
	/*memset(m_aryMemberName, 0, sizeof(m_aryMemberName));
	m_dwMemberCount = 0;*/
	if(pFixedPartyInfo->dwPartyLeaderChannel != 0)
		m_dwPartyLeaderChannel = pFixedPartyInfo->dwPartyLeaderChannel;
	g_nPartyAutoplayGameCount = pFixedPartyInfo->nPartyAutoKeepCount;
	memcpy(g_aryPartyAutoKeepGames, pFixedPartyInfo->aryAutoPlayGameIndex, sizeof(g_aryPartyAutoKeepGames));

	int nMemberCount = pFixedPartyInfo->dwMemberCount;
	XMsg(L"[Fixed Party] Party member count <%d> LeaderChannel<%d> PartyAutoPlayKeepCount:%d", nMemberCount, m_dwPartyLeaderChannel, g_nPartyAutoplayGameCount);
	m_bHeader = FALSE;
	if (wcscmp(pFixedPartyInfo->aryPartyMemInfo[0].szName, g_Character.GetCurName()) == 0)
		m_bHeader = TRUE;
	XMsg(L"[Fixed Party] Check Party Header:%d", m_bHeader);
	memcpy(&m_stEmulPartyInfo, pFixedPartyInfo, sizeof(FixedPartyInfoPacket));

	/*static DWORD dwPrevPartyInfoTime = 0;
	if (GetTickCount64() - dwPrevPartyInfoTime < 10 * 1000)
		return;
	dwPrevPartyInfoTime = GetTickCount64();*/
	for (int i = 0; i < nMemberCount; i++)
	{
		if (pFixedPartyInfo->aryPartyMemInfo[i].szName[0] && pFixedPartyInfo->aryPartyMemInfo[i].qwCharacNo)
		{
			XMsg(L"[Fixed Party] Emul Party Member (%d) => Name:%s, CharacterNo:%llX PartyLeader:%d", i + 1, pFixedPartyInfo->aryPartyMemInfo[i].szName, pFixedPartyInfo->aryPartyMemInfo[i].qwCharacNo, pFixedPartyInfo->aryPartyMemInfo[i].bIsLeader);
			//AddPartyMember(pFixedPartyInfo->aryPartyMemInfo[i].szName, pFixedPartyInfo->aryPartyMemInfo[i].bIsLeader);
		}
	}
}

BOOL CAutoParty::Stop()
{
	XMsg(L"[Auto Party] Stop function entered");
	BOOL bStop = FALSE;

	/*if (g_Party.IsInParty() == TRUE)
	{
		XMsg(L"[Auto Party] Leave party try");
		g_Party.LeaveParty();
		g_Party.AutomaticJoin(FALSE);
		XMsg(L"[Auto Party] Leave party success");
		CAutoEngine::SleepEngine(2000);
		bStop = TRUE;
	}
	XMsg(L"[Auto Party] Stop Leave");*/

	m_bStart = FALSE;
	m_bAutoParty = FALSE;

	return bStop;
}

void CAutoParty::AddPartyHeader(WCHAR* szName)
{
	if (m_dwHeaderCount < MAX_PARTY_USER_COUNT)
	{
		wcscpy(m_aryHeaderName[m_dwHeaderCount], szName);
		m_dwHeaderCount++;
	}
}

/*
void CAutoParty::AddPartyMember(WCHAR_16* szName, BOOL bLeader)
{
	if (m_dwMemberCount < MAX_PARTY_USER_COUNT)
	{
		wcscpy_16(m_aryMemberName[m_dwMemberCount], szName);
		m_aryMemberLeaderInfo[m_dwMemberCount] = bLeader;
		m_dwMemberCount++;
	}
}*/

BOOL CAutoParty::OnProc()
{
	BOOL bRet = Proc_Continue;

	if (m_bStart == TRUE)
	{
		if (g_bRestartByPartyWait)
		{
			if (g_Party.IsInParty())
				g_dwPartyCheckTime = 0;
			else
			{
				if (g_dwPartyCheckTime == 0)
					g_dwPartyCheckTime = GetTickCount64();
				if (GetTickCount64() - g_dwPartyCheckTime > g_dwPartyWaitLimit * 60 * 1000)
				{
					XMsg(L"Exit by party wait limit");
					KillMe();
				}
			}
		}

		if (m_bAutoParty == TRUE)
			bRet = OnRandomPartyProc();
		else if((g_nHuntStatus == e_HuntStatus_World && g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce) ||
			g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Fixed)
			bRet = OnSpecfiedPartyProc();
		else if(g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_EmulBtn)
			bRet = OnEmulBtnPartyProc();
		/*else if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce)
			bRet = OnStarForcePartyProc();*/
	}

	return bRet;
}

BOOL CAutoParty::OnRandomPartyProc()
{
	static QWORD s_dwJoinStartTime = 0;
	static QWORD s_dwAonePartyTick = 0;
	switch (m_eRandomPartyStatus)
	{
	case e_Random_Party_Wait:
	{
		if (!g_Party.IsInParty())
		{
			m_bCreatedRandomParty = FALSE;
			if (!m_bMovedToFirstChannel)
			{
				XMsg(L"[RandomParty] Move to first unbusy channel");
				g_bForceChangeChannel = TRUE;
				g_GameMap.SetCurAutoChannelIndex(-1);
				m_bMovedToFirstChannel = TRUE;
				break;
			}

			if (!g_Party.IsAutoJoining())
			{
				XMsg(L"[RandomParty] Set to auto join to party in map");
				g_Party.AutomaticJoin(TRUE);
				s_dwJoinStartTime = GetTickCount64();
			}
			else
			{
				XMsg(L"[RandomParty] Finding random party in map");
				m_eRandomPartyStatus = e_Random_Party_Joining;
			}
		}
		else
		{
			if (g_SettingInfo.GetShared()->bCheckAloneParty)
			{
				if (g_Party.GetPartyMemberCount() == 1)
				{
					if (s_dwAonePartyTick == 0)
						s_dwAonePartyTick = GetTickCount64();
					if (GetTickCount64() - s_dwAonePartyTick > g_SettingInfo.GetShared()->dwAlonePartyMin * 1000)
					{
						_SendLog(L"單人重新組隊");
						g_Party.LeaveParty();
						s_dwAonePartyTick = 0;
					}
				}
				else
					s_dwAonePartyTick = 0;
			}

			if (m_bCreatedRandomParty && g_Party.IsExistAutoJoinMsg())
			{
				XMsg(L"[RandomParty] Accept random user invite request");
				g_Party.AcceptSlave();
			}
		}
	}
		break;
	case e_Random_Party_Joining:
	{
		if (g_Party.IsInParty())
		{
			XMsg(L"[RandomParty] Joined to party");
			m_eRandomPartyStatus = e_Random_Party_Wait;
			break;
		}

		if (!g_Party.IsAutoJoining())
		{
			m_eRandomPartyStatus = e_Random_Party_Wait;
			break;
		}

		if (s_dwJoinStartTime > 0 && GetTickCount64() - s_dwJoinStartTime > 10 * 1000)
		{
			XMsg(L"[RandomParty] Party not found for 10 second");
			m_eRandomPartyStatus = e_Random_Party_NotFound;
			s_dwJoinStartTime = 0;
			break;
		}

		if (g_Party.IsExistAutoJoinMsg())
		{
			XMsg(L"[RandomParty] Auto Join party in map");
			g_Party.AcceptMaster();
			break;
		}
	}
		break;
	case e_Random_Party_NotFound:
	{
		if (g_Party.IsInParty())
		{
			XMsg(L"[RandomParty] Created a party");
			m_bCreatedRandomParty = TRUE;
			m_eRandomPartyStatus = e_Random_Party_Wait;
			break;
		}

		int nAroundActorCount = g_GameActor.GetUserCount();
		XMsg(L"[RandomParty] Around user count<%d>", nAroundActorCount);
		if (nAroundActorCount > 3)
		{
			g_bForceChangeChannel = TRUE;
			DWORD dwCurChannel = g_GameMap.GetCurChannel();
			XMsg(L"[RandomParty] Move to next channel %d -> next", dwCurChannel);
			g_GameMap.SetCurAutoChannelIndex(dwCurChannel);
			m_eRandomPartyStatus = e_Random_Party_Wait;
		}
		else
		{
			m_eRandomPartyStatus = e_Random_Party_Create;
			/*XMsg(L"[RandomParty] Create random party");
			g_Party.CreateParty(TRUE, TRUE, TRUE);
			CAutoEngine::SleepEngine(1000);*/
		}
		s_dwJoinStartTime = 0;
	}
		break;
	case e_Random_Party_Create:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose"))
			{
				XMsg(L"[RandomParty] Create random party");
				g_Party.CreateParty(TRUE, TRUE, TRUE);
				CAutoEngine::SleepEngine(1000);
				break;
			}

			XMsg(L"[RandomParty] Open Create party");
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CREATE_POPUP_OPEN), 0);
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_eRandomPartyStatus = e_Random_Party_Close;
	}
	break;
	case e_Random_Party_Close:
	{
		UINT_PTR qwCloseBtn = 0;
		if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose", FALSE, &qwCloseBtn))
		{
			XMsg(L"[RandomParty] Close Party popup");
			CUIButtonTouch(qwCloseBtn);
		}
		else
			m_eRandomPartyStatus = e_Random_Party_NotFound;
	}
	break;
	default:
		break;
	}

	return Proc_Continue;
}

BOOL CAutoParty::IsExistHeader(WCHAR* szInvitor)
{
	BOOL bInvitable = FALSE;
	for (int dwIndex = 0; dwIndex < m_dwHeaderCount; dwIndex++)
	{
		if (wcscmp(szInvitor, m_aryHeaderName[dwIndex]) == 0)
		{
			bInvitable = TRUE;
			break;
		}
	}
	return bInvitable;
}

BOOL CAutoParty::IsExistInLeaderList(WCHAR* wszName, PPartyMemInfoEx& pMember)
{
	BOOL bExist = FALSE;
	XMsg(L"[AutoParty] Party member count <%d>", m_stEmulPartyInfo.dwMemberCount);
	for (int i = 0; i < (int)m_stEmulPartyInfo.dwMemberCount; i++)
	{
		//if (g_Party.GetHisLeadingPartyExist(m_aryMemberName[i], qwCharacNo))
		PPartyMemInfoEx pMemberInfo = &m_stEmulPartyInfo.aryPartyMemInfo[i];
		if(pMemberInfo->qwCharacNo == g_Character.GetMyCharacterNo()) continue;
		if(pMemberInfo->bIsLeader == TRUE)
		{
			bExist = TRUE;
			wcscpy(wszName, pMemberInfo->szName);
			pMember = pMemberInfo;
			break;
		}
	}
	return bExist;
}

int CAutoParty::GetPartyShareStarforceLevel()
{
	int nStarLevel = 0;
	if (g_bUsePartyStarforce == TRUE)
	{
		//XMsg(L"[AutoParty] [Starforce] Party member count <%d/%d>", m_stEmulPartyInfo.dwMemberCount, g_nFixedPartySize);
		//if (m_stEmulPartyInfo.dwMemberCount == g_nFixedPartySize)
		{
			for (int i = GD_STARFORCE_LEVEL_COUNT - 1; i >= 0; i--)
			{
				if (g_aryStarforceLevelSetting[i] == 0) continue;


				BOOL bAble = TRUE;

				if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode != e_PartyHunt_Random)
				{
					for (int j = 0; j < (int)m_stEmulPartyInfo.dwMemberCount; j++)
					{
						PPartyMemInfoEx pMemberInfo = &m_stEmulPartyInfo.aryPartyMemInfo[j];
						if ((int)pMemberInfo->dwStarforceLevel < g_aryStarforceField[i])
						{
							bAble = FALSE;
							break;
						}
					}
				}
				else
				{
					if (g_aryStarforceField[i] > g_Character.GetCharacStarForce())
						bAble = FALSE;
				}

				if (bAble == TRUE)
				{
					nStarLevel = g_aryStarforceField[i];
					break;
				}
			}
		}
	}
	return nStarLevel;
}

BOOL CAutoParty::IsStrangerExistAround()
{
	BOOL bExist = FALSE;

	for (int i = 0; i < g_GameActor.GetActorCount(); i++)
	{
		PGameActorInfo pGameActor = g_GameActor.GetGameActorInfo(i);
		if (pGameActor->dwCharNo == g_Character.GetMyCharacterNo()) continue;
		if (pGameActor->IsUser())
		{
			if (g_Character.GetPlayerParty() == 0)
			{
				bExist = TRUE;
				break;
			}
			else
			{
				if (g_AutoParty.IsValidPartyMember(pGameActor->szName) == FALSE)
				{
					bExist = TRUE;
					break;
				}
			}
		}
	}

	return bExist;
}

BOOL CAutoParty::IsValidPartyMember(WCHAR* wszName)
{
	BOOL bValid = FALSE;
	
	for (int i = 0; i < (int)m_stEmulPartyInfo.dwMemberCount; i++)
	{
		if (wcscmp(wszName, m_stEmulPartyInfo.aryPartyMemInfo[i].szName) == 0)
		{
			bValid = TRUE;
			break;
		}
	}

	return bValid;
}

BOOL CAutoParty::IsPartyLeaderExist()
{
	BOOL bLeaderExist = FALSE;

	for (int i = 0; i < (int)m_stEmulPartyInfo.dwMemberCount; i++)
	{
		if (m_stEmulPartyInfo.aryPartyMemInfo[i].bIsLeader == TRUE)
		{
			bLeaderExist = TRUE;
			break;
		}
	}

	return bLeaderExist;
}

BOOL CAutoParty::IsFixedPartyLeader(WCHAR* wszName, BOOL bOnlyCheckLeader/*=FALSE*/)
{
	BOOL bIsMeLeader = FALSE;

	for (int i = 0; i < (int)m_stEmulPartyInfo.dwMemberCount; i++)
	{
		if (m_stEmulPartyInfo.aryPartyMemInfo[i].bIsLeader == TRUE)
		{
			if(wcscmp(m_stEmulPartyInfo.aryPartyMemInfo[i].szName, wszName) == 0)
				bIsMeLeader = TRUE;
			if(bOnlyCheckLeader == FALSE)
				break;
		}
	}

	return bIsMeLeader;
}

BOOL CAutoParty::IsValidPartyLeader(WCHAR* wszName)
{
	BOOL bValid = FALSE;
	BOOL bLeaderExist = FALSE;

	for (int i = 0; i < (int)m_stEmulPartyInfo.dwMemberCount; i++)
	{
		if (m_stEmulPartyInfo.aryPartyMemInfo[i].bIsLeader == TRUE)
		{
			bLeaderExist = TRUE;
			if (wcscmp(wszName, m_stEmulPartyInfo.aryPartyMemInfo[i].szName) == 0)
			{
				bValid = TRUE;
			}
			break;
		}
	}

	if (bLeaderExist == FALSE && IsValidPartyMember(wszName))
		bValid = TRUE;

	return bValid;
}

UINT_PTR CAutoParty::GetKickUserListItemCheckBtn()
{
	UINT_PTR dwBtn = 0;
	UINT_PTR dwUserListSet = g_Party.GetUserListSet();
	if (dwUserListSet)
	{
		UINT_PTR dwCUIUserListNew = __QWORD(dwUserListSet + OFFSET_USERLIST_GROUP);
		if (dwCUIUserListNew)
		{
			int nCount = _CUIListNew_get_Count(dwCUIUserListNew);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwUserListItemSet = _CUIListNew_get_ListItem(dwCUIUserListNew, i);
				UINT_PTR dwTextName = __QWORD(dwUserListItemSet + OFFSET_USERLISTITEMSET_NAME);

				WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
				_CUIText_GetText(dwTextName, wszName);

				if (IsValidPartyMember(wszName) == FALSE)
				{
					XMsg(L"[EmulBtnParty] Invalid Party member found:%s", wszName);

					dwBtn = __QWORD(dwUserListItemSet + OFFSET_USERLISTITEMSET_CHECKBTN);
					break;
				}
			}
		}
	}

	return dwBtn;
}

DWORD CAutoParty::GetPartyLeaderChannel()
{
	return m_dwPartyLeaderChannel;
}

BOOL CAutoParty::IsAbnormalPartyPlayerExist()
{
	BOOL bRet = FALSE;

	g_Party.RefreshPartnerInfo(TRUE);
	for (int i = 0; i < g_Party.GetPartyMemberCount(); i++)
	{
		PPartyPartnerInfo pPartnerInfo = g_Party.GetPartnerInfo(i);
		if (IsValidPartyMember(pPartnerInfo->szName) == FALSE)
		{
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

QWORD g_dwSleepPartyTick = 0;
void SleepEmulParty(DWORD dwMilliSec)
{
	if (GetTickCount64() + dwMilliSec > g_dwSleepPartyTick)
		g_dwSleepPartyTick = GetTickCount64() + dwMilliSec;
}



UINT_PTR GetPartyNavigationListItem()
{
	UINT_PTR dwLeaderItem = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	do
	{
		if (dwMapCtrl == 0)
			break;
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		UINT_PTR dwNavigationList = __QWORD(dwFieldMap + OFFSET_NAVIGAION_LIST);	//  public CUIListNew NavigationList;
		if (dwNavigationList == 0)
			break;
		int nCount = _CUIListNew_get_Count(dwNavigationList);

		WCHAR wszLeader[MEDIUM_STRING_LEN];
		for (int i = 0; i < nCount; i++)
		{
			memset(wszLeader, 0, sizeof(wszLeader));
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwNavigationList, i);
			XMsg(L"List Item (%d) => (%X)", i + 1, dwListItem);
			if (dwListItem == 0) continue;
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
			if (dwItem == 0) continue;
			UINT_PTR dwLeader = __QWORD(dwItem + OFFSET_PARTYSET_NAME);
			if (dwLeader == 0) continue;
			UINT_PTR dwButton = __QWORD(dwItem + OFFSET_NAVI_SELECTITEM - 8); // NeedMakeOffset

			_CUIText_GetText(dwLeader, wszLeader);
			XMsg(L"Party String:%s", wszLeader);
			WCHAR* szLeaderName = NULL;
			if (wszLeader[0])
			{
				szLeaderName = wcschr(wszLeader, L']');
				if (szLeaderName)
				{
					szLeaderName++;
					WCHAR* szTail = wcsstr(szLeaderName, L"的隊伍");
					if (szTail != NULL)
						*szTail = L'\0';
				}
			}
			if (szLeaderName != NULL)
				XMsg(L"Party Leader:%s", szLeaderName);

			if (g_AutoParty.IsValidPartyMember(szLeaderName))
			{
				dwLeaderItem = dwItem;
				break;
			}
		}
	} while (FALSE);

	return dwLeaderItem;
}

BOOL g_bEnteredToCorrectParty = FALSE;

BOOL CAutoParty::OnEmulBtnPartyProc()
{
	BOOL bRet = Proc_Continue;
	static QWORD s_dwPartyEnterTime = 0;
	static QWORD s_dwInvalidLeaderStartTick = 0;
	static QWORD dwCheckAutoMatchTime = 0;
	static int m_nPartyEnterTryTime = 0;

	if (GetTickCount64() < g_dwSleepPartyTick)
		return bRet;

	if (g_AutoChannel.IsChangingChannel())
		return bRet;

	switch (m_eEmulBtnPartyStatus)
	{
	case EEBP_Wait:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			g_bEnteredToCorrectParty = FALSE;
			s_dwPartyEnterTime = 0;

			if (IsFixedPartyLeader(g_Character.GetCurName()))
			{
				XMsg(L"[EmulBtnParty] Not in party, but I am a Fixed Party leader now, send to update info");
				g_dwSendCharacInfoTime = 0;
				SleepEmulParty(10000);
				break;
			}

			if (g_AutoChannel.IsInValidChannel(g_GameMap.GetCurChannel()) == FALSE)
				break;

			XMsg(L"ParthCheck, Is Header:%d LeaderExist:%d", m_bHeader, IsPartyLeaderExist());
			if (m_bHeader && IsPartyLeaderExist() == FALSE)
			{
				XMsg(L"[EmulBtnParty] I am a Party leader, create one!");
				if (g_Party.IsAutoJoining())
				{
					XMsg(L"[EmulBtnParty] Header, UnSet to auto search party in map");
					g_Party.AutomaticJoin(FALSE);
					break;
				}

				m_eEmulBtnPartyStatus = EEBP_Create;
			}
			else
			{
				if (g_Party.IsAutoJoining() == FALSE)
				{
					XMsg(L"[EmulBtnParty] I am a Party member, start join, Fail Check:%d(%d/%d)", g_bEmulPlusFailDirectJoin, m_nEmulBtnEnterTryCount, g_dwEmulPlusFailCountBeforeJoin);
					if (g_bEmulPlusFailDirectJoin && m_nEmulBtnEnterTryCount >= (int)g_dwEmulPlusFailCountBeforeJoin)
					{
						XMsg(L"[EmulBtnParty] Start Direct join...");
						m_eEmulBtnPartyStatus = EEBP_DirectJoinStart;
					}
					else
					{
						XMsg(L"[EmulBtnParty] Start Auto join...");
						m_eEmulBtnPartyStatus = EEBP_AutoJoinStart;
					}
				}
				else
				{
					if (g_Party.GetCurChatType() == e_AutomaticJoinPossbleParty)
					{
						XMsg(L"[EmulBtnParty] Join possible party...");
						g_Party.AcceptSlave(TRUE);
						CAutoEngine::SleepEngine(500);
					}
					else
						XMsg(L"[EmulBtnParty] I am a Party member, Searching party...");
				}
			}
		}
		else
		{
			if (g_Party.GetUserListSet())
			{
				XMsg(L"[EmulBtnParty] Close Party UserListSet<2>..");
				g_Party.CloseUserListOnUI();
				CAutoEngine::SleepEngine(500);
				break;
			}

			if (g_Party.GetPartyPopupCtrl() != 0)
			{
				g_Party.ClosePartyPopup();
				break;
			}

			if (s_dwPartyEnterTime == 0)
				s_dwPartyEnterTime = GetTickCount64();

			if (GetTickCount64() - s_dwPartyEnterTime > 3000)
			{
				s_dwPartyEnterTime = GetTickCount64();
				PartyMemberInfo stLeaderInfo;
				memset(&stLeaderInfo, 0, sizeof(PartyMemberInfo));
				g_Party.GetCurrentPatyLeader(&stLeaderInfo);

				XMsg(L"=====================Current Leader Name:%s", stLeaderInfo.szName);

				BOOL bValidLeader = IsValidPartyLeader(stLeaderInfo.szName) || (IsPartyLeaderExist() == FALSE && IsValidPartyMember(stLeaderInfo.szName));
				if (g_bEnteredToCorrectParty == FALSE && bValidLeader == FALSE)
				{
					/*BOOL bIsValidMember = IsValidPartyMember(stLeaderInfo.szName);
					BOOL bIsPreCorrectLeader = wcscmp(stLeaderInfo.szName, s_wszPrevCorrectLeaderName) == 0;
					XMsg(L"Invalid Party, Is Valid Member:%d, Is Previous Correct Leader:%d", bIsValidMember, bIsPreCorrectLeader);
					if (bIsValidMember || bIsPreCorrectLeader)
					{
						if (s_dwInvalidLeaderStartTick == 0)
							s_dwInvalidLeaderStartTick = GetTickCount64();
						if (GetTickCount64() - s_dwInvalidLeaderStartTick < 10 * 1000)
							break;
						memset(s_wszPrevCorrectLeaderName, 0, sizeof(s_wszPrevCorrectLeaderName));
					}*/
					XMsg(L"[EmulBtnParty] Not in valid party(%s), party leave", stLeaderInfo.szName);
					m_nEmulBtnEnterTryCount++;
					m_eEmulBtnPartyStatus = EEBP_LeaveParty;
					CAutoEngine::SleepEngine(1000);
					break;
				}

				if (IsFixedPartyLeader(stLeaderInfo.szName, TRUE) == FALSE)
				{
					XMsg(L"[EmulBtnParty] Correct leader,but not set as a leader");
					g_dwSendCharacInfoTime = 0;
				}

				s_dwInvalidLeaderStartTick = 0;
				g_bEnteredToCorrectParty = TRUE;
				m_nEmulBtnEnterTryCount = 0;
			}

			if (g_Party.IsPartyLeader())
			{
				if (IsFixedPartyLeader(g_Character.GetCurName(), TRUE) == FALSE)
				{
					XMsg(L"[EmulBtnParty] I am a Party leader now, but not set fixed party leader, send to update info");
					g_dwSendCharacInfoTime = 0;
					break;
				}

				static QWORD dwLastCheckTime = 0;
				if (GetTickCount64() - dwLastCheckTime > 2000)
				{
					XMsg(L"=====================Check abnormal party member exist");
					dwLastCheckTime = GetTickCount64();
					if (IsAbnormalPartyPlayerExist())
					{
						XMsg(L"[EmulBtnParty] Abnormal party member found");
						m_eEmulBtnPartyStatus = EEBP_StartKick;
					}
				}

				if (GetTickCount64() - dwCheckAutoMatchTime > 8000)
				{
					g_Party.RefreshPartnerInfo(TRUE);
					if (g_Party.GetPartyMemberCount() < 5)
					{
						XMsg(L"[EmulBtnParty] Check Auto Matching");
						m_eEmulBtnPartyStatus = EEBP_CheckAutoMatch;
					}
					else
						dwCheckAutoMatchTime = GetTickCount64();
				}
			}

			if (g_bExitNoRestExpParty)
			{
				static QWORD dwLastRestExpCheckTick = GetTickCount64();
				if (GetTickCount64() - dwLastRestExpCheckTick > 5000)
				{
					if (g_Party.IsSidePanelPartyActivated() == FALSE)
					{
						XMsg(L"[EmulBtnParty] Activate Party Panel to Check Rest Exp");
						g_Party.ActivateSidePanelParty();
					}
					else
					{
						dwLastRestExpCheckTick = GetTickCount64();
						if (g_Party.IsPartyUseRestExp() == FALSE)
						{
							_SendLog(L"退出組隊(休息中隊伍經驗值)");
							m_eEmulBtnPartyStatus = EEBP_LeaveParty;
						}
					}
				}
			}
		}
		break;
	}
	case EEBP_CheckAutoMatch:
	{
		if (g_Party.IsSidePanelPartyActivated() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Activate Party Panel");
			g_Party.ActivateSidePanelParty();
		}
		else
		{
			if (g_Party.IsAutoMatching() == TRUE)
			{
				dwCheckAutoMatchTime = GetTickCount64();
				m_eEmulBtnPartyStatus = EEBP_Wait;
			}
			else
				m_eEmulBtnPartyStatus = EEBP_TurnOnAutoMatch;
		}
	}
	break;
	case EEBP_TurnOnAutoMatch:
	{
		XMsg(L"[TEST]=============1=========");
		if (g_Party.IsPartyLeader() == FALSE)
		{
			dwCheckAutoMatchTime = GetTickCount64();
			m_eEmulBtnPartyStatus = EEBP_Wait;
			break;
		}

		XMsg(L"[TEST]=============2=========");
		if (g_Party.GetPartyPopupCtrl() == 0)
		{
			XMsg(L"[EmulBtnParty] Open party panel to auto match");
			g_Party.OpenPartyPopup();
			CAutoEngine::SleepEngine(500);
			break;
		}

		XMsg(L"[TEST]=============3=========");
		g_Party.RefreshPartnerInfo(TRUE);
		if (g_Party.IsAutoMatching() == TRUE || g_Party.GetPartyMemberCount() >= 5)
		{
			XMsg(L"[EmulBtnParty] Turned on auto match");
			dwCheckAutoMatchTime = GetTickCount64();
			m_eEmulBtnPartyStatus = EEBP_Wait;
		}
		else
		{
			g_Party.TurnOnAutoInvite();
			XMsg(L"[EmulBtnParty] Turn on auto match");
			CAutoEngine::SleepEngine(1500);
			m_eEmulBtnPartyStatus = EEBP_ClosePopup;
		}
		XMsg(L"[TEST]=============4=========");
	}
	break;
	case EEBP_ClosePopup:
	{
		if (g_Party.GetPartyPopupCtrl())
		{
			XMsg(L"[EmulBtnParty] Close party panel");
			g_Party.ClosePartyPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		m_eEmulBtnPartyStatus = EEBP_Wait;
	}
	break;
	case EEBP_Create:
	{
		if (g_Party.IsInParty())
		{
			XMsg(L"[EmulBtnParty] Party Create Success...");
			m_eEmulBtnPartyStatus = EEBP_Wait;
			g_dwSendCharacInfoTime = 0;
			CAutoEngine::SleepEngine(500);
			break;
		}

		if (g_Party.Get_CreatePartyPopupCtrl())
		{
			if (g_Party.IsRestActivated() == FALSE)
			{
				XMsg(L"[EmulBtnParty] Turn on autokick on...");
				g_Party.PartyCreatePopup_OnRest();
				CAutoEngine::SleepEngine(500);
			}
			else
			{
				XMsg(L"[EmulBtnParty] Create party on UI...");
				g_Party.CreatePartyOnUI();
				CAutoEngine::SleepEngine(2000);
			}
			break;
		}

		if (g_Party.IsSidePanelPartyActivated() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Activate side panel party...");
			g_Party.ActivateSidePanelParty();
			CAutoEngine::SleepEngine(500);
			break;
		}

		XMsg(L"[EmulBtnParty] Open create party popup...");
		g_Party.OpenCreatePartyPopup();
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case EEBP_LeaveParty:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Party leave success");
			m_eEmulBtnPartyStatus = EEBP_Wait;
			break;
		}

		if (Get_ConfirmPopupCtrl())
		{
			XMsg(L"[EmulBtnParty] Confirm leave party");
			ConfirmConfirmPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Party.IsSidePanelPartyActivated() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Activate party panel before leave");
			g_Party.ActivateSidePanelParty();
			CAutoEngine::SleepEngine(500);
		}
		else
		{
			XMsg(L"[EmulBtnParty] Leave party");
			g_Party.LeavePartyOnUI();
			CAutoEngine::SleepEngine(1000);
		}
	}
	break;
	case EEBP_DirectJoinStart:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Auto Joining started...");
			g_GameMap.OpenWorldMap(TRUE);
			CAutoEngine::SleepEngine(2500);
		}
		else
		{
			UINT_PTR dwNavigateItem = GetPartyNavigationListItem();
			DEBUG_PRINT(dwNavigateItem);
			if (dwNavigateItem)
			{
				if (g_GameMap.IsSelectetNavigationListItem(dwNavigateItem))
				{
					XMsg(L"[EmulBtnParty] Request to join selected party(FieldMap)");
					g_GameMap.FieldMapPartyJoinRequest();
					m_eEmulBtnPartyStatus = EEBP_CloseFieldMap;
				}
				else
				{
					XMsg(L"[EmulBtnParty] Select fixed party item(FieldMap)");
					g_GameMap.SelectetNavigationListItem(dwNavigateItem);
				}
				CAutoEngine::SleepEngine(500);
			}
			else
			{
				XMsg(L"[EmulBtnParty] No party found(FieldMap)");
				m_eEmulBtnPartyStatus = EEBP_CloseFieldMap;
			}
		}
	}
	break;
	case EEBP_CloseFieldMap:
	{
		if (g_GameMap.IsOpenWorldMap() == TRUE)
		{
			XMsg(L"[EmulBtnParty] Close Field Map...");
			g_GameMap.CloseGameMap();
			CAutoEngine::SleepEngine(500);
		}
		else
		{
			m_eEmulBtnPartyStatus = EEBP_Wait;
		}
	}
	break;
	case EEBP_AutoJoinStart:
	{
		if (g_Party.IsAutoJoining())
		{
			XMsg(L"[EmulBtnParty] Auto Joining started...");
			m_eEmulBtnPartyStatus = EEBP_Wait;
			break;
		}

		if (g_Party.IsSidePanelPartyActivated() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Activate side panel party...");
			g_Party.ActivateSidePanelParty();
			CAutoEngine::SleepEngine(500);
			break;
		}

		g_Party.StartAutoJoining();
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case EEBP_StartKick:
	{
		if (IsAbnormalPartyPlayerExist() == FALSE)
		{
			if (g_Party.GetUserListSet())
			{
				XMsg(L"[EmulBtnParty] Close Party UserListSet..");
				g_Party.CloseUserListOnUI();
				CAutoEngine::SleepEngine(500);
			}
			else
			{
				XMsg(L"[EmulBtnParty] No member found to kick..");
				m_eEmulBtnPartyStatus = EEBP_Wait;
			}
			break;
		}

		if (g_Party.IsPartyKickConfirmVisible())
		{
			XMsg(L"[EmulBtnParty] Confirm kick party...");
			g_Party.ConfirmKickParty();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Party.GetUserListSet())
		{
			UINT_PTR dwCheckBtn = GetKickUserListItemCheckBtn();
			if (dwCheckBtn == 0)
			{
				XMsg(L"[EmulBtnParty] No member to kick...");
				break;
			}
			else
			{
				if (CUIButton_Is_Active(dwCheckBtn))
				{
					XMsg(L"[EmulBtnParty] Party member is checked...");
					if (g_Party.PartyKickOnUI() == FALSE)
					{
						XMsg(L"[EmulBtnParty] Kick button not show");
						g_Party.CloseUserListOnUI();
						m_eEmulBtnPartyStatus = EEBP_Wait;
						CAutoEngine::SleepEngine(1000);
						break;
					}
				}
				else
				{
					XMsg(L"[EmulBtnParty] Check party member to kick...");
					CUIButtonTouch(dwCheckBtn);
				}
				CAutoEngine::SleepEngine(500);
			}
			break;
		}

		if (g_Party.GetPartyPopupCtrl())
		{
			XMsg(L"[EmulBtnParty] Show party UserListSet...");
			g_Party.ShowPartyInfoPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Party.IsSidePanelPartyActivated() == FALSE)
		{
			XMsg(L"[EmulBtnParty] Activate side panel party...");
			g_Party.ActivateSidePanelParty();
			CAutoEngine::SleepEngine(500);
			break;
		}

		g_Party.OpenPartyPopup();
		XMsg(L"[EmulBtnParty] Open Party Popup...");
		CAutoEngine::SleepEngine(1500);
	}
	break;
	default:
		break;
	}

	return bRet;
}

BOOL CAutoParty::OnSpecfiedPartyProc()
{
	BOOL bRet = Proc_Continue;
	static BOOL bRefreshed = FALSE;
	static QWORD s_dwPartyEnterTime = 0;
	static DWORD s_dwHeaderJoinRequestCount = 0;

	XMsg(L"=====Specified Party Status:%d", m_eStatus);

	if (g_AutoChannel.IsChangingChannel())
		return bRet;

	switch (m_eStatus)
	{
	case e_Party_Wait:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			s_dwPartyEnterTime = 0;

			XMsg(L"OnSpecfiedPartyProc ================1==============");
			if (g_Party.IsAutoJoining())
			{
				XMsg(L"[Fixed Party] UnSet to auto search party in map");
				g_Party.AutomaticJoin(FALSE);
			}
			XMsg(L"OnSpecfiedPartyProc ================2==============");

#if 0
			if (m_dwPartyLeaderChannel != 0 && g_GameMap.GetCurChannel() != m_dwPartyLeaderChannel)
				break;
#else
			if (g_AutoChannel.IsInValidChannel(g_GameMap.GetCurChannel()) == FALSE)
				break;
#endif
			XMsg(L"OnSpecfiedPartyProc ================3==============");

			if (m_bHeader)
			{
				if (m_bLeaderCheckedList == FALSE)
				{
					XMsg(L"[Fixed Party] Leader check group list first");
					bRefreshed = FALSE;
					m_eStatus = e_Party_Check_Exist; // e_Party_Check_Exist;
					break;
				}

				XMsg(L"[Fixed Party] I am a Party leader, create one!");
				m_eStatus = e_Party_Create;
			}
			else
			{
				if (m_dwLastCheckPartyTime == 0 || (m_dwLastCheckPartyTime > 0 && GetTickCount64() - m_dwLastCheckPartyTime > 60 * 1000))
				{
					bRefreshed = FALSE;
					m_eStatus = e_Party_Check_Exist;
				}
			}
			XMsg(L"OnSpecfiedPartyProc ================4==============");
		}
		else
		{
			s_dwHeaderJoinRequestCount = 0;

			XMsg(L"OnSpecfiedPartyProc ================5==============");
			/*PartyMemberInfo stLeaderInfo;
			memset(&stLeaderInfo, 0, sizeof(PartyMemberInfo));
			BOOL bGetLeader = g_Party.GetCurrentPatyLeader(&stLeaderInfo);
			if (bGetLeader && !IsValidPartyMember(stLeaderInfo.szName))
			{
				XMsg(L"[AutoParty] Not in valid party(%s), party leave", stLeaderInfo.szName);
				g_Party.LeaveParty();
				CAutoEngine::SleepEngine(1000);
				break;
			}*/
			XMsg(L"OnSpecfiedPartyProc ================6==============");

			static QWORD dwFriendInviteTime = 0;
			static int nWaitTime = 3 * 1000;
			DWORD dwChatType = g_Party.GetCurChatType();
			XMsg(L"OnSpecfiedPartyProc ================7==============(%d)", dwChatType);
			if (dwChatType == e_FriendInvite)
			{
				XMsg(L"[AutoParty] <<<<<< Friend Invite detected >>>>>>");
				srand(GetTickCount());
				if (dwFriendInviteTime == 0)
				{
					dwFriendInviteTime = GetTickCount64();
					nWaitTime = ((rand() % 4) + 3) * 1000;
					XMsg(L"[AutoParty] <<<<<< Friend Invite refuse wait time(%d) >>>>>>", nWaitTime);
				}

				if (GetTickCount64() - dwFriendInviteTime > nWaitTime)
				{
					XMsg(L"[AutoParty] <<<<<< Refuse Friend Request >>>>>>");
					g_Party.RefuseSlave();
					CAutoEngine::SleepEngine(1000);
				}
				break;
			}
			dwFriendInviteTime = 0;
			XMsg(L"OnSpecfiedPartyProc ================8==============");

			WCHAR* wszInviter = g_Party.GetCurrentInviter();
			XMsg(L"OnSpecfiedPartyProc ================9==============");
			if (wszInviter)
			{
				XMsg(L"[PartyJoin] Requester name: [%s]", wszInviter);

				if (IsValidPartyMember(wszInviter))
				{
					XMsg(L"[AutoParty] Accept party join request");
					g_Party.AcceptSlave();
				}
				else
				{
					XMsg(L"[AutoParty] Refuse party join request");
					g_Party.RefuseSlave();
				}
			}
			XMsg(L"OnSpecfiedPartyProc ================10==============");

			if (g_bExitNoRestExpParty)
			{
				static QWORD dwLastRestExpCheckTick = GetTickCount64();
				if (GetTickCount64() - dwLastRestExpCheckTick > 5000)
				{
					if (g_Party.IsSidePanelPartyActivated() == FALSE)
					{
						XMsg(L"[EmulBtnParty] Activate Party Panel to Check Rest Exp");
						g_Party.ActivateSidePanelParty();
					}
					else
					{
						dwLastRestExpCheckTick = GetTickCount64();
						_SendLog(L"退出組隊(休息中隊伍經驗值)");
						g_Party.LeaveParty();
					}
				}
			}
			XMsg(L"OnSpecfiedPartyProc ================11==============");

			m_bLeaderCheckedList = FALSE;
		}
		break;
	}
	case e_Party_Check_Exist:
	{
		if (m_dwPartyLeaderChannel != 0 && m_dwPartyLeaderChannel != g_GameMap.GetCurChannel())
		{
			XMsg(L"[AutoParty] Party leader Channel:%d, My Channel:%d", m_dwPartyLeaderChannel, g_GameMap.GetCurChannel());
			if (g_GameMap.IsOpenWorldMap())
				g_GameMap.CloseGameMap();
			CAutoEngine::SleepEngine(6000);
			break;
		}

		if (g_bPartyOpenMapMode == FALSE || g_GameMap.IsOpenWorldMap())
		{
			m_eStatus = e_Party_Check_PartyList;
		}
		else
		{
			g_GameMap.OpenWorldMap(TRUE);
			CAutoEngine::SleepEngine(4000);
			XMsg(L"[AutoParty] Open world map to check map party");
		}
		bRet = Proc_Return;

		break;
	}
	case e_Party_Check_PartyList:
	{
		if (!bRefreshed)
		{
			g_Party.RefreshMapPartyList(TRUE);
			bRefreshed = TRUE;
		}
		else
		{
			memset(m_wszLeaderToJoin, 0, sizeof(m_wszLeaderToJoin));
			m_qwLeaderCharacNo = 0;
			PPartyMemInfoEx pLeaderInfo = NULL;
			if (IsExistInLeaderList(m_wszLeaderToJoin, pLeaderInfo))
			{
				m_qwLeaderCharacNo = pLeaderInfo->qwCharacNo;

				XMsg(L"[AutoParty] Exist orginal party (%s, %llX)", m_wszLeaderToJoin, m_qwLeaderCharacNo);

				m_eStatus = e_Party_Join_Party;
				m_dwRquestSendTime = 0;
			}
			else
			{
				m_bLeaderCheckedList = TRUE;
				XMsg(L"[AutoParty] Wait to header create party!");
				m_dwLastCheckPartyTime = GetTickCount64();
				m_eStatus = e_Party_CloseMap;
			}
			bRefreshed = FALSE;
		}
		bRet = Proc_Return;
		break;
	}
	case e_Party_Join_Party:
	{
		if (g_Party.IsInParty())
		{
			XMsg(L"[AutoParty] Joined to party");
			m_eStatus = e_Party_CloseMap;
		}
		else
		{
			if (m_dwRquestSendTime == 0)
			{
				XMsg(L"[AutoParty] Send join request...");
				g_Party.InviteSend(m_qwLeaderCharacNo, m_wszLeaderToJoin);
				XMsg(L"[AutoParty] Party join request sent");
				m_dwRquestSendTime = GetTickCount64();
			}
			else
			{
				if (GetTickCount64() - m_dwRquestSendTime > 7 * 1000)
				{
					XMsg(L"[AutoParty] No reaction from leader with join request");
					if (m_bHeader && s_dwHeaderJoinRequestCount >= 3)
					{
						XMsg(L"[Auto Party] Create Party");
						m_eStatus = e_Party_Create;
						/*PPartySetting pPartySetting = g_SettingInfo.GetParty();
						g_Party.CreateParty(pPartySetting->bBanishIdlePlayer, FALSE, FALSE);
						CAutoEngine::SleepEngine(1000);*/
					}
					else
					{
						XMsg(L"[AutoParty] Move to wait party to be created");
						m_eStatus = e_Party_CloseMap;
					}
					s_dwHeaderJoinRequestCount++;
					m_dwLastCheckPartyTime = GetTickCount64();
					m_dwRquestSendTime = 0;
				}
			}
		}
		bRet = Proc_Return;
		break;
	}

	case e_Party_Create:
	{
		bRet = Proc_Return;
		if (g_Party.IsInParty() == FALSE)
		{
			if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose"))
			{
				XMsg(L"[Auto Party] Create Party");
				PPartySetting pPartySetting = g_SettingInfo.GetParty();
				g_Party.CreateParty(pPartySetting->bBanishIdlePlayer, FALSE, FALSE);
				CAutoEngine::SleepEngine(1000);
				break;
			}

			XMsg(L"[RandomParty] Open Create party");
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CREATE_POPUP_OPEN), 0);
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_eStatus = e_Party_CClose;
	}
	break;
	case e_Party_CClose:
	{
		bRet = Proc_Return;
		UINT_PTR qwCloseBtn = 0;
		if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose", FALSE, &qwCloseBtn))
		{
			XMsg(L"[RandomParty] Close Party popup");
			CUIButtonTouch(qwCloseBtn);
		}
		else
			m_eStatus = e_Party_CloseMap;
	}
	break;
	case e_Party_CloseMap:
	{
		if (g_GameMap.IsOpenWorldMap() && g_Storage.IsMovingNPC() == FALSE)
		{
			XMsg(L"[Auto Party] Close Game Map");
			g_GameMap.CloseGameMap();
			CAutoEngine::SleepEngine(2000);
			bRet = Proc_Return;
		}
		else
			m_eStatus = e_Party_Wait;
	}
	default:
		break;
	}

	return bRet;
}

/*
BOOL CAutoParty::OnStarForcePartyProc()
{
	BOOL bRet = Proc_Return;
	static BOOL bRefreshed = FALSE;
	static DWORD s_dwPartyEnterTime = 0;
	static DWORD s_dwHeaderJoinRequestCount = 0;

	XMsg(L"[StarParty] Starforce party status:%d", m_eStatus);
	if (g_AutoChannel.IsChangingChannel())
	{
		bRet = Proc_Continue;
		return bRet;
	}

	switch (m_eStatus)
	{
	case e_Party_Wait:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			s_dwPartyEnterTime = 0;

			if (g_Party.IsAutoJoining())
			{
				XMsg(L"[StarParty] UnSet to auto search party in map");
				g_Party.AutomaticJoin(FALSE);
			}

#if 0
			if (m_dwPartyLeaderChannel != 0 && g_GameMap.GetCurChannel() != m_dwPartyLeaderChannel)
				break;
#else
			if (g_AutoChannel.IsInValidChannel(g_GameMap.GetCurChannel()) == FALSE)
			{
				XMsg(L"[StarParty] Not in valid channel(%d/%d)", g_AutoParty.GetPartyLeaderChannel(), g_GameMap.GetCurChannel());
				bRet = Proc_Continue;
				break;
			}
#endif

			if (m_bHeader)
			{
				if (m_bLeaderCheckedList == FALSE)
				{
					XMsg(L"[StarParty] Leader check group list first");
					bRefreshed = FALSE;
					m_eStatus = e_Party_Check_Exist; // e_Party_Check_Exist;
					break;
				}

				XMsg(L"[StarParty] I am a Party leader, create one!");
				m_eStatus = e_Party_Create;
			}
			else
			{
				if (m_dwLastCheckPartyTime == 0 || (m_dwLastCheckPartyTime > 0 && GetTickCount64() - m_dwLastCheckPartyTime > 60 * 1000))
				{
					bRefreshed = FALSE;
					m_eStatus = e_Party_Check_Exist;
					break;
				}
				bRet = Proc_Continue;
			}
		}
		else
		{
			s_dwHeaderJoinRequestCount = 0;

			PartyMemberInfo stLeaderInfo;
			memset(&stLeaderInfo, 0, sizeof(PartyMemberInfo));
			BOOL bGetLeader = g_Party.GetCurrentPatyLeader(&stLeaderInfo);
			if (bGetLeader && !IsValidPartyMember(stLeaderInfo.szName))
			{
				char szLeaderName[MEDIUM_STRING_LEN] = { 0, };
				SC_Unicode16ToUtf8(stLeaderInfo.szName, szLeaderName);

				XMsg(L"[StarParty] Not in valid party(%s), party leave", szLeaderName);
				g_Party.LeaveParty();
				CAutoEngine::SleepEngine(1000);
				break;
			}

			static DWORD dwFriendInviteTime = 0;
			static int nWaitTime = 3 * 1000;
			DWORD dwChatType = g_Party.GetCurChatType();
			if (dwChatType == e_FriendInvite)
			{
				XMsg(L"[StarParty] <<<<<< Friend Invite detected >>>>>>");
				srand(GetTickCount());
				if (dwFriendInviteTime == 0)
				{
					dwFriendInviteTime = GetTickCount64();
					nWaitTime = ((rand() % 4) + 3) * 1000;
					XMsg(L"[StarParty] <<<<<< Friend Invite refuse wait time(%d) >>>>>>", nWaitTime);
				}

				if (GetTickCount64() - dwFriendInviteTime > nWaitTime)
				{
					XMsg(L"[StarParty] <<<<<< Refuse Friend Request >>>>>>");
					g_Party.RefuseSlave();
					CAutoEngine::SleepEngine(1000);
				}
				break;
			}
			dwFriendInviteTime = 0;

			WCHAR_16* wszInviter = g_Party.GetCurrentInviter();
			if (wszInviter)
			{
				char szInviterName[128] = { 0, };
				SC_Unicode16ToUtf8(wszInviter, szInviterName);
				XMsg(L"[StarParty] Requester name: [%s]", szInviterName);

				if (IsValidPartyMember(wszInviter))
				{
					XMsg(L"[StarParty] Accept party join request");
					g_Party.AcceptSlave();
				}
				else
				{
					XMsg(L"[StarParty] Refuse party join request");
					g_Party.RefuseSlave();
				}
				break;
			}

			m_bLeaderCheckedList = FALSE;
			bRet = Proc_Continue;
		}
		break;
	}
	case e_Party_Check_Exist:
	{
		if (m_dwPartyLeaderChannel != 0 && m_dwPartyLeaderChannel != g_GameMap.GetCurChannel())
		{
			XMsg(L"[StarParty] Party leader Channel:%d, My Channel:%d", m_dwPartyLeaderChannel, g_GameMap.GetCurChannel());
			if (g_GameMap.IsOpenWorldMap())
				g_GameMap.CloseGameMap();
			if (g_StarForce.IsOpenedDlg())
				g_StarForce.CloseStarForceDlg();
			bRet = Proc_Continue;
			break;
		}

		if (g_StarForce.IsOpenedDlg())
		{
			m_eStatus = e_Party_OpenStarList;
		}
		else
		{
			g_StarForce.OpenStarForceDlg();
			CAutoEngine::SleepEngine(4000);
			XMsg(L"[StarParty] Open starforce to check map party");
		}

		break;
	}
	case e_Party_OpenStarList:
	{
		XMsg(L"[StarParty] e_SFS_FindParty, Open World Party List -> e_Party_Check_PartyList");

		if (g_StarForce.IsShowOnlyPublicMode() == TRUE)
		{
			XMsg(L"[StarParty] Toggle Only Public Show State");
			g_StarForce.ToggleOnlyPublicState();
			CAutoEngine::SleepEngine(4000);
			break;
		}

		DWORD dwWorldIDToEnter = g_AutoStarForce.GetWorldIdBySetting();
		if (dwWorldIDToEnter)
		{
			g_StarForce.SelectStarforceWithWorldID(dwWorldIDToEnter);
			CAutoEngine::SleepEngine(2000);
		}
		m_eStatus = e_Party_Check_PartyList;
		break;
	}
	case e_Party_Check_PartyList:
	{
		if (!bRefreshed)
		{
			g_Party.RefreshStarforceParty(TRUE);
			bRefreshed = TRUE;
		}
		else
		{
			if (g_Party.GetStarforcePartyCount() == 0)
			{
				XMsg(L"[StarParty] No Party To Join");
				m_bLeaderCheckedList = TRUE;
				m_dwLastCheckPartyTime = GetTickCount64();
				m_eStatus = e_Party_CloseMap;
				break;
			}

			memset(m_wszLeaderToJoin, 0, sizeof(m_wszLeaderToJoin));
			m_qwLeaderCharacNo = 0;
			PPartyMemInfoEx pLeaderInfo = NULL;
			if (IsExistInLeaderList(m_wszLeaderToJoin, pLeaderInfo))
			{
				char szLeaderName[MEDIUM_STRING_LEN] = { 0, };
				SC_Unicode16ToUtf8(m_wszLeaderToJoin, szLeaderName);
				if (g_Party.IsExistStarforcePartyLeader(szLeaderName))
				{
					XMsg(L"[StarParty] Exist orginal party (%s, %llX)", szLeaderName, m_qwLeaderCharacNo);
					m_qwLeaderCharacNo = pLeaderInfo->qwCharacNo;

					m_eStatus = e_Party_Join_Party;
					m_dwRquestSendTime = 0;
					break;
				}
			}


			XMsg(L"[StarParty] Our Party no exist, Wait to header create party!");
			m_bLeaderCheckedList = TRUE;
			m_dwLastCheckPartyTime = GetTickCount64();
			m_eStatus = e_Party_CloseMap;
			bRefreshed = FALSE;
		}
		break;
	}
	case e_Party_Join_Party:
	{
		if (g_Party.IsInParty())
		{
			XMsg(L"[StarParty] Joined to party");
			m_eStatus = e_Party_CloseMap;
		}
		else
		{
			if (m_dwRquestSendTime == 0)
			{
				XMsg(L"[StarParty] Send join request...");
				g_Party.InviteSend(m_qwLeaderCharacNo, m_wszLeaderToJoin);
				XMsg(L"[StarParty] Party join request sent");
				m_dwRquestSendTime = GetTickCount64();
			}
			else
			{
				if (GetTickCount64() - m_dwRquestSendTime > 7 * 1000)
				{
					XMsg(L"[StarParty] No reaction from leader with join request");
					if (m_bHeader && s_dwHeaderJoinRequestCount >= 3)
					{
						XMsg(L"[StarParty] Move to create party");
						m_eStatus = e_Party_Create;
					}
					else
					{
						XMsg(L"[StarParty] Move to wait party to be created");
						m_eStatus = e_Party_CloseMap;
					}
					s_dwHeaderJoinRequestCount++;
					m_dwLastCheckPartyTime = GetTickCount64();
					m_dwRquestSendTime = 0;
				}
			}
		}
		break;
	}
	case e_Party_Create:
	{
		XMsg(L"[StarParty] Create Party");
		PPartySetting pPartySetting = g_SettingInfo.GetParty();
		g_Party.CreateParty(pPartySetting->bBanishIdlePlayer, FALSE, FALSE);
		//g_Party.CreateParty(pPartySetting->bBanishIdlePlayer, FALSE, g_bExitNoRestExpParty);
		CAutoEngine::SleepEngine(3000);
		m_eStatus = e_Party_CloseMap;
		break;
	}
	case e_Party_CloseMap:
	{
		if (g_StarForce.IsOpenedDlg())
		{
			XMsg(L"[StarParty] Close Starforcedlg");
			g_StarForce.CloseStarForceDlg();
			CAutoEngine::SleepEngine(1000);
		}
		if (g_GameMap.IsOpenWorldMap() && g_Storage.IsMovingNPC() == FALSE)
		{
			XMsg(L"[StarParty] Close Game Map");
			g_GameMap.CloseGameMap();
			CAutoEngine::SleepEngine(2000);
		}
		else
			m_eStatus = e_Party_Wait;
		break;
	}
	default:
		break;
	}

	return bRet;
}
*/


BOOL CAutoParty::OnStarForcePartyProcPrev()
{
	switch (m_nStarPartyStatus)
	{
	case e_SPS_Decide:
	{
		static QWORD dwPrevCheckTime = 0;
		if (GetTickCount64() - dwPrevCheckTime > 1000)
		{
			dwPrevCheckTime = GetTickCount64();
			WCHAR* wszInviter = g_Party.GetCurrentInviter();
			if (wszInviter != NULL)
			{
				XMsg(L"[Starforce Party] Found party join requester");
				m_nStarPartyStatus = e_SPS_SendCheck;
				break;
			}
			else
			{
				XMsg(L"[Starforce Party] No Current Inviter");
			}
		}

		return Proc_Continue;
	}
	case e_SPS_SendCheck:
	{
		XMsg(L"[Starforce Party] e_SPS_SendCheck");
		QWORD qwCharacNo = g_Party.GetCurrentInviterCharacNo();
		WCHAR* wszInviter = g_Party.GetCurrentInviter();
		UINT_PTR dwInviterName = GString::CreateStringFromCharArray(wszInviter);
		if (qwCharacNo && dwInviterName)
		{
			XMsg(L"[Starforce Party] Send character search (%llX)", qwCharacNo);
			g_Party.SendUserMiniView(dwInviterName, qwCharacNo);
			g_Party.ResetSearchCharacterMemo();
			g_Party.SetSearchingPlayer(TRUE);
			m_dwSendUserSearchTime = 0;
			m_nStarPartyStatus = e_SPS_WaitSearch;
		}

		break;
	}
	case e_SPS_WaitSearch:
	{
		XMsg(L"[Starforce Party] e_SPS_WaitSearch, Waiting user search result");
		if (GetTickCount64() - m_dwSendUserSearchTime > 4 * 1000)
		{
			XMsg(L"[Starforce Party] Failed to search user");
			m_nStarPartyStatus = e_SPS_Refuse_JoinRequest;
			break;
		}
		CAutoEngine::SleepEngine(1000);

		break;
	}
	case e_SPS_CheckResult:
	{
		XMsg(L"[Starforce Party] e_SPS_CheckResult");
		g_Party.SetSearchingPlayer(FALSE);
		if (g_Party.IsSearchCharacterMemoValid())
		{
			XMsg(L"[Starforce Party] Valid user, Accept party join request");
			m_nStarPartyStatus = e_SPS_AcceptJoin;
		}
		else
		{
			XMsg(L"[Starforce Party] InValid user, Accept party join request");
			m_nStarPartyStatus = e_SPS_Refuse_JoinRequest;
		}

		break;
	}
	case e_SPS_AcceptJoin:
	{
		XMsg(L"[Starforce Party] e_SPS_AcceptJoin");
		if (g_Chat.GetChatData() != 0)
		{
			XMsg(L"[Starforce Party] Accept join request");
			CAutoEngine::SleepEngine(3000);
			g_Party.AcceptSlave();
		}
		else
		{
			XMsg(L"[Starforce Party] Accepted, goto decide");
			m_nStarPartyStatus = e_SPS_Decide;
		}

		break;
	}
	case e_SPS_Refuse_JoinRequest:
	{
		XMsg(L"[Starforce Party] e_SPS_Refuse_JoinRequest");
		g_Party.SetSearchingPlayer(FALSE);
		if (g_Chat.GetChatData() != 0)
		{
			XMsg(L"[Starforce Party] Refuse join request");
			CAutoEngine::SleepEngine(2000);
			g_Party.RefuseSlave();
		}
		else
		{
			XMsg(L"[Starforce Party] Refused, goto decide");
			m_nStarPartyStatus = e_SPS_Decide;
		}

		break;
	}
	}
	return Proc_Return;
}