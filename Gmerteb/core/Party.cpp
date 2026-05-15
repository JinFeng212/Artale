#include "stdafx.h"
#include "Party.h"
#include "general.h"
#include "gstring.h"
#include "chat.h"
#include "core.h"
#include "Character.h"
#include "GameMap.h"
#include "StarForce.h"
#include "../ComUIManager.h"
#include "../proc/SettingInfo.h"

CParty g_Party;

CParty::CParty()
{
	m_bSearchSuccess = FALSE;
	InitStarforcePartyInfo();
	ResetSearchCharacterMemo();

	m_nPartnerCount = 0;
	memset(m_aryPartnerInfo, 0, sizeof(m_aryPartnerInfo));
}

CParty::~CParty()
{

}

BOOL CParty::CreateParty(BOOL bRestExp, BOOL bAutoKick, BOOL bAutoInvite)
{
	XMsg(L"Create Party Start");


	char wszPwd[MAX_BUFF_LEN] = { 0, };
	/*UINT_PTR dwPwdGString = 0;
	if (g_bUsePartyPassword && strlen(g_szPartyPassword) == 4)
		dwPwdGString = GString::CreateStringFromCharArray(g_szPartyPassword);
	else
		dwPwdGString = GString::CreateStringFromCharArray(wszPwd);*/
	UINT_PTR qwStringVal = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_STRING_CREATEPACKET));

	//XMsg(L"Create Party Start:%llX", dwPwdGString);

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_CREATEPACKET_TYPEINFO));
	UINT_PTR dwPacket = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CREATEPACKET_TYPEINFO)));
	
	//BYTE dwPacket[256] = { 0, };
	XMsg(L"Create Party Start3:%llX", dwPacket);

	__BYTE(dwPacket + 0x10) = bAutoInvite;
	__BYTE(dwPacket + 0x11) = bRestExp;
	__BYTE(dwPacket + 0x12) = bAutoKick;
	__BYTE(dwPacket + 0x13) = 0;
	__DWORD(dwPacket + 0x14) = 0;
	__QWORD(dwPacket + 0x18) = qwStringVal;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INIT_PACKET_INFO), dwPacket + 0x18);

	__DWORD(dwPacket + 0x20) = 0;
	__DWORD(dwPacket + 0x24) = 0x3E7;
	__DWORD(dwPacket + 0x2C) = 6;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CREATE_SEND), (UINT_PTR)dwPacket);
	XMsg(L"Create Party End");
	return TRUE;
}

BOOL CParty::LeaveParty()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_LEAVE_SEND));
	return TRUE;
}

void CParty::AutomaticJoin(BOOL bStatus)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_AUTOMATIC_JOIN_SEND), bStatus, 0);
}

DWORD CParty::GetCurChatType()
{
	DWORD dwChatType = e_ChatDataType_None;

	UINT_PTR dwChatData = g_Chat.GetChatData();
	//DEBUG_PRINT(dwChatData);

	if (dwChatData != 0)
	{
		dwChatType = g_Chat.GetChatType(dwChatData);
	}
	return dwChatType;
}

WCHAR* CParty::GetCurrentInviter()
{
	UINT_PTR dwChatData = g_Chat.GetChatData();
	DEBUG_PRINT(dwChatData);

	if (dwChatData != 0)
	{
		DWORD dwChatType = g_Chat.GetChatType(dwChatData);
		DEBUG_PRINT(dwChatType);
		if (dwChatType == e_ParyInvite)
		{
			static WCHAR s_wszInviter[128];
			memset(s_wszInviter, 0, sizeof(s_wszInviter));
			g_Chat.GetChatName(dwChatData, s_wszInviter);
			return s_wszInviter;
		}
	}

	return NULL;
}

QWORD CParty::GetCurrentInviterCharacNo()
{
	QWORD qwCharacNo = 0;
	UINT_PTR dwChatData = g_Chat.GetChatData();

	if (dwChatData != 0)
	{
		qwCharacNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_CHAR_NO), dwChatData);
	}
	return qwCharacNo;
}

BOOL CParty::AcceptMaster()
{
	AcceptSlave();
	return TRUE;
}

BOOL CParty::AcceptSlave(BOOL bAutoJoin/*=FALSE*/)
{
	_SendLog(L"接受加入組隊");
	BOOL bRet = FALSE;
	UINT_PTR dwChatData = g_Chat.GetChatData();
	if (dwChatData != 0)
	{
		if (1)
		{
			UINT_PTR dwQuickChat = g_Chat.GetQuickChat();
			bRet = g_Chat.ClickAccept(dwQuickChat);
		}
		else
			bRet = g_Chat.ClickAccept();
	}

	return bRet;
}

BOOL CParty::RefuseSlave(BOOL bAutoJoin/*=FALSE*/)
{
	_SendLog(L"取消加入組隊");
	BOOL bRet = FALSE;
	UINT_PTR dwChatData = g_Chat.GetChatData();
	if (dwChatData != 0)
	{
		if (1)
		{
			UINT_PTR dwQuickChat = g_Chat.GetQuickChat();
			bRet = g_Chat.ClickRefuse(dwQuickChat);
		}
		else
			bRet = g_Chat.ClickRefuse();
	}

	return bRet;
}

UINT_PTR CParty::GetPartyInvite(UINT_PTR dwChatData)
{
	UINT_PTR dwInvite = 0;
	if (dwChatData != 0)
		dwInvite = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_PARTY_INVITE), dwChatData);

	return dwInvite;
}

DWORD CParty::GetInviteChannelIndex()
{
	DWORD dwChannelIndex = 0;
	UINT_PTR dwChatData = g_Chat.GetChatData();
	if (dwChatData != 0)
	{
		UINT_PTR dwPartyInvite = GetPartyInvite(dwChatData);

		if (dwPartyInvite != 0)
		{
			dwChannelIndex = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_INVITE_GET_CHANNEL_INDEX), dwPartyInvite);
		}
	}

	return dwChannelIndex;
}

BOOL CParty::IsOpenUserList()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_USERLIST);
}

BOOL CParty::IsSuccessSearch()
{
	return m_bSearchSuccess;
}

void CParty::SetSearchResult(BOOL bResult)
{
	m_bSearchSuccess = bResult;
}

void CParty::OpenUserList()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_OPEN_USER_LIST));
}

void CParty::SearchUser(WCHAR* szInviteUser)
{
	m_bSearchSuccess = FALSE;
	UINT_PTR dwName = GString::CreateStringFromCharArray(szInviteUser);
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_NICKNAME_SEARCH_SEND), dwName, 0, 0);
}

void CParty::InviteUser()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_INVITE_USER), 0);
}

void CParty::CloseUserList()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CLOSE_USER_LIST));
}

BOOL CParty::IsInParty()
{
	BOOL bInParty = FALSE;
	if (g_Character.GetPlayerParty() != 0)
		bInParty = TRUE;

	return bInParty;
}

BOOL CParty::IsAutoInviting()
{
	UINT_PTR dwStatus = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STARFORCE_PARTY_PANEL_IS_JOINING));
	return dwStatus != 0;
}

BOOL CParty::IsAutoJoining()
{
	BOOL bAutoJoining = FALSE;
	UINT_PTR dwPlayerInfo = g_Character.GetPlayerInfo();
	if (dwPlayerInfo != 0)
	{
		bAutoJoining = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_PLAYER_GET_AUTO_JOIN), dwPlayerInfo) & 0xFF);
	}
	return bAutoJoining;
}

BOOL CParty::IsExistAutoJoinMsg()
{
	BOOL bExist = FALSE;
	UINT_PTR dwChatData = g_Chat.GetChatData();
	if (dwChatData != 0)
	{
		UINT_PTR dwPartyInvite = GetPartyInvite(dwChatData);
		if (dwPartyInvite != 0)
		{
			if (g_Chat.GetChatType(dwChatData) == e_AutoPartyJoin)
			{
				bExist = TRUE;
			}
		}
	}

	return bExist;
}

BOOL CParty::IsExistJoinMsg()
{
	BOOL bExist = FALSE;
	UINT_PTR dwChatData = g_Chat.GetChatData();
	if (dwChatData != 0)
	{
		UINT_PTR dwPartyInvite = GetPartyInvite(dwChatData);
		if (dwPartyInvite != 0)
		{
			if (g_Chat.GetChatType(dwChatData) == e_ParyInvite)
			{
				bExist = TRUE;
			}
		}
	}

	return bExist;
}

BOOL GetPartyMemberInfo(UINT_PTR dwMemberInfo, PPartyMemberInfo pInfo)
{
	BOOL bValid = FALSE;
	if (dwMemberInfo)
	{
		UINT_PTR dwMemberName = __QWORD(dwMemberInfo + OFFSET_PARTY_MEMBER_NAME);
		pInfo->nJob = __DWORD(dwMemberInfo + OFFSET_PARTY_MEMBER_JOB);
		pInfo->nLevel = __DWORD(dwMemberInfo + OFFSET_PARTY_MEMBER_LEVEL);

		GString strName;
		strName.SetBuffer(dwMemberName);
		wcscpy(pInfo->szName, strName.GetString());

		bValid = TRUE;
	}
	return bValid;
}

BOOL CParty::GetHisLeadingPartyExist(WCHAR* wszName, QWORD &qwCharacNo)
{
	XMsg(L"Setted Party LeaderName: [%s]", wszName);

	BOOL bExist = FALSE;
	for (int i = 0; i < m_nMapPartyGroupCount; i++)
	{
		PPartyGroupInfo pGroupInfo = &m_aryPartyGroupInfo[i];

		XMsg(L"GroupName: [%s]", pGroupInfo->szName);

		if (pGroupInfo->dwCurMemberCount < pGroupInfo->dwMaxMemberCount && wcsstr(pGroupInfo->szName, wszName) != NULL)
		{
			bExist = TRUE;
			qwCharacNo = pGroupInfo->qwCharacterNo;
			break;
		}
	}
	return bExist;
}

BOOL CParty::GetCurrentPatyLeader(PPartyMemberInfo pLeaderInfo)
{
	BOOL bValid = FALSE;
	UINT_PTR dwPlayerParty = g_Character.GetPlayerParty();
	if (dwPlayerParty)
	{
		UINT_PTR dwLeaderInfo = __QWORD(dwPlayerParty + OFFSET_PARTY_LEADER);
		if (dwLeaderInfo)
		{
			GetPartyMemberInfo(dwLeaderInfo, pLeaderInfo);
			bValid = TRUE;
		}
		else
		{
			memset(pLeaderInfo->szName, 0, sizeof(pLeaderInfo->szName));
			wcscpy(pLeaderInfo->szName, g_Character.GetCurName());
		}
	}
	return bValid;
}

BOOL CParty::IsPartyLeader()
{
	BOOL bLeader = FALSE;
	UINT_PTR dwPlayerParty = g_Character.GetPlayerParty();
	if (dwPlayerParty)
	{
		UINT_PTR dwLeaderInfo = __QWORD(dwPlayerParty + OFFSET_PARTY_LEADER);
		if (dwLeaderInfo == 0)
			bLeader = TRUE;
	}
	return bLeader;
}

void CParty::InitStarforcePartyInfo()
{
	m_nStarForcePartyCount = 0;
	memset(m_aryStarForcePartyInfo, 0, sizeof(m_aryStarForcePartyInfo));
}

void CParty::RefreshMapPartyList(BOOL bPrint/*=FALSE*/)
{
	m_nMapPartyGroupCount = 0;
	memset(m_aryPartyGroupInfo, 0, sizeof(m_aryPartyGroupInfo));

	UINT_PTR dwEntityObject = GetEntityObject();
	if (dwEntityObject)
	{
		UINT_PTR dwPartyGroup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_GET_PARTY_GROUP), dwEntityObject);
		DEBUG_PRINT(dwPartyGroup);
		if (dwPartyGroup)
		{
			UINT_PTR dwLoadSuccess = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_GROUP_LOAD_SUCCESS), dwPartyGroup);
			DEBUG_PRINT(dwLoadSuccess);
			if (dwLoadSuccess)
			{
				UINT_PTR dwPartyGroupTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_GET_GROUP_TREE), dwPartyGroup);
				DEBUG_PRINT(dwPartyGroupTree);
				if (dwPartyGroupTree)
				{
					int nCount = List_Get_Count(dwPartyGroupTree);
					DEBUG_PRINT(nCount);
					for (int i = 0; i < nCount; i++)
					{
						UINT_PTR dwPtr = List_Get_Item(dwPartyGroupTree, i);
						if (dwPtr)
						{
							UINT_PTR dwName = __QWORD(dwPtr + OFFSET_GROUPDATA_CHARAC_NAME);
							m_aryPartyGroupInfo[m_nMapPartyGroupCount].qwCharacterNo = __QWORD(dwPtr + OFFSET_GROUPDATA_CHARAC_NO);
							m_aryPartyGroupInfo[m_nMapPartyGroupCount].dwCurMemberCount = __DWORD(dwPtr + OFFSET_GROUPDATA_USER_COUNT);
							m_aryPartyGroupInfo[m_nMapPartyGroupCount].dwMaxMemberCount = __DWORD(dwPtr + OFFSET_GROUPDATA_MAX_COUNT);

							GString strName(dwName);
							wcscpy(m_aryPartyGroupInfo[m_nMapPartyGroupCount].szName, strName.GetString());

							char szName[MEDIUM_STRING_LEN] = { 0, };
							strName.GetAnsiString(szName);
							if (bPrint)
								XMsg(L"(%d) => LeaderName: %s, MemberCount: %d/%d", m_nMapPartyGroupCount, szName, m_aryPartyGroupInfo[m_nMapPartyGroupCount].dwCurMemberCount, m_aryPartyGroupInfo[m_nMapPartyGroupCount].dwMaxMemberCount);
							m_nMapPartyGroupCount++;
							if (m_nMapPartyGroupCount >= MAX_PARTY_GROUP_COUNT)
								break;
						}
					}
				}
			}
		}
	}
}

void CParty::SelectPartyGroupTab()
{
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	if (dwMapCtrl)
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_CHANGELIST_TAB), 1);
}

BOOL CParty::IsPartyGroupTabSelected()
{
	BOOL bSelected = FALSE;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	if (dwMapCtrl)
	{
		UINT_PTR dwTabCtrl = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		if (dwTabCtrl)
			bSelected = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_FIELDMAP_GET_TAB), dwTabCtrl) == 1;
	}

	return bSelected;
}

UINT_PTR CParty::InviteSend(QWORD dwCharNo, WCHAR* szCharName)
{
	UINT_PTR dwRet = 0;

	WCHAR wszPwd[MAX_BUFF_LEN] = { 0, };
	UINT_PTR dwPwdGString = 0;
	/*if (g_bUsePartyPassword && wcslen(wszPwd) == 4)
	{
		SF_MultiByteToWChar(wszPwd, g_szPartyPassword);
		dwPwdGString = GString::CreateStringFromCharArray(wszPwd);
	}
	else*/
		dwPwdGString = GString::CreateStringFromCharArray(wszPwd);

	UINT_PTR dwCharName = GString::CreateStringFromCharArray(szCharName);
	dwRet = CallParam8Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CQ_INVITE_SEND), dwCharNo, dwCharName, 0, 0, 0, dwPwdGString, 0, 0);
	return dwRet;
}

int CParty::GetStarforcePartyCount()
{
	return m_nStarForcePartyCount;
}

BOOL CParty::IsExistStarforcePartyLeader(WCHAR* szLeaderName)
{
	BOOL bRet = FALSE;

	for (int i = 0; i < m_nStarForcePartyCount; i++)
	{
		PStarPartyInfo pPartyInfo = &m_aryStarForcePartyInfo[i];

		if (wcscmp(pPartyInfo->szLeaderName, szLeaderName) == 0)
		{
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

void CParty::InitBannedStartParty()
{
	m_nBanedStarPartyCnt = 0;
	memset(m_aryBanedStarLeader, 0, sizeof(m_aryBanedStarLeader));
}

void CParty::AddBannedStarParty(QWORD qwCharcNo)
{
	if (m_nBanedStarPartyCnt >= 99)
		return;
	m_aryBanedStarLeader[m_nBanedStarPartyCnt] = qwCharcNo;
	m_nBanedStarPartyCnt++;
}

BOOL CParty::IsBannedStarParty(QWORD qwCharcNo)
{
	BOOL bBan = FALSE;
	for (int i = 0; i < m_nBanedStarPartyCnt; i++)
	{
		if (m_aryBanedStarLeader[i] == qwCharcNo)
		{
			bBan = TRUE;
			break;
		}
	}

	return bBan;
}

PStarPartyInfo CParty::GetBestStarforceParty(int nPartyMemCnt)
{
	int* aryPartyNo = new int[m_nStarForcePartyCount];
	memset(aryPartyNo, 0, sizeof(int) * m_nStarForcePartyCount);
	int nPartyCnt = 0;

	int nMemberCnt = 0;
	PStarPartyInfo pBestParty = NULL;
	for(int i = 0;i < m_nStarForcePartyCount; i++)
	{
		PStarPartyInfo pPartyInfo = &m_aryStarForcePartyInfo[i];
		if (pPartyInfo->dwLimitLevelMin != 0) continue;
		if (IsBannedStarParty(pPartyInfo->qwCharacterNo)) continue;
		if (nPartyMemCnt > 0)
		{
			if (pPartyInfo->dwUserCount >= nPartyMemCnt)
			{
				//XMsg(L"Available Party Add (%d)->(%d)", nPartyCnt, i);
				aryPartyNo[nPartyCnt] = i;
				nPartyCnt++;
			}
		}
		else
		{
			if ((int)pPartyInfo->dwUserCount > nMemberCnt)
			{
				nMemberCnt = pPartyInfo->dwUserCount;
				pBestParty = pPartyInfo;
			}
		}
	}

	srand(GetTickCount());
	//XMsg(L"PartyMemCnt:%d nPartyCnt:%d", nPartyMemCnt, nPartyCnt);
	if (nPartyMemCnt > 0 && nPartyCnt > 0)
	{
		int nRandNo = rand() % nPartyCnt;
		//XMsg(L"RandNo:%d", nRandNo);
		int nRandPartyNo = aryPartyNo[nRandNo];
		//XMsg(L"Random Party No:%d", nRandPartyNo);
		pBestParty = &m_aryStarForcePartyInfo[nRandPartyNo];
	}

	delete[]aryPartyNo;

	return pBestParty;
}

PStarPartyInfo CParty::GetStarforcePartyInfo(int nIdx)
{
	return &m_aryStarForcePartyInfo[nIdx];
}

void CParty::RefreshStarforceParty(BOOL bPrint/*=FALSE*/)
{
	InitStarforcePartyInfo();
	if (g_StarForce.IsOpenedDlg() == FALSE)
		return;
	int nIndex = 0;

	do
	{
		UINT_PTR dwPopup = g_StarForce.GetStarForceWarpPopupControl();
		UINT_PTR dwList = __QWORD(dwPopup + OFFSET_STARFORCE_FIELD_LIST);
		if (dwList)
		{
			int nCount = _CUIListNew_get_Count(dwList);
			for (int i = 0;i < nCount; i++)
			{
				UINT_PTR dwItem = _CUIListNew_get_ListItem(dwList, i);
				UINT_PTR qwPartyLeaderNo = __QWORD(dwItem + OFFSET_PARTY_LEADERNO);
				if (qwPartyLeaderNo)
				{
					StarPartyInfo* pPartyInfo = &m_aryStarForcePartyInfo[m_nStarForcePartyCount];
					pPartyInfo->nIndex = m_nStarForcePartyCount;
					pPartyInfo->qwCharacterNo = qwPartyLeaderNo;
					pPartyInfo->bUsePassword = __BYTE(dwItem + OFFSET_PARTY_USEPWD);
					pPartyInfo->dwChannelIdx = __DWORD(dwItem + OFFSET_PARTY_CHANNELIDX);
					pPartyInfo->dwLimitLevelMin = __DWORD(dwItem + OFFSET_PARTY_LIMIT_LEVEL);
					pPartyInfo->dwWorldFlyweight = __QWORD(dwItem + OFFSET_PARTY_WORLDFLY);

					WCHAR wszCount[MEDIUM_STRING_LEN] = { 0, };
					char szCount[MEDIUM_STRING_LEN] = { 0, };

					_CUIText_GetText(__QWORD(dwItem + OFFSET_PARTY_PARTYCNT), wszCount);

					XMsg(L"PartyCount:%s", wszCount);

					SF_UnicodeToUtf8(szCount, wszCount);
					sscanf(szCount, "%d / %d", &pPartyInfo->dwUserCount, &pPartyInfo->dwMaxUserCount);

					UINT_PTR dwText = __QWORD(dwItem + OFFSET_STAR_PARTYLEADER);
					if (dwText)
					{
						UINT_PTR dwUILabel = __QWORD(dwText + OFFSET_CUITEXT_UILABEL);		// public CUIText PartyLeader;
						if (dwUILabel != 0)
						{
							UINT_PTR dwText = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_UILABEL_GET_TEXT), dwUILabel);
							if (dwText)
							{
								//pPartyInfo->dwLeaderName = dwText;	// public int PartyChannelIndex;
								GString strName(dwText);
								wcscpy(pPartyInfo->szLeaderName, strName.GetString());

								WCHAR* szSuff = wcsstr(pPartyInfo->szLeaderName, L"的隊伍");
								if (szSuff != NULL)
									*szSuff = L'\0';
								pPartyInfo->dwLeaderName = GString::CreateStringFromCharArray(pPartyInfo->szLeaderName);
							}
						}
					}
					pPartyInfo->dwSelectButton = __QWORD(dwItem + OFFSET_STARPARTY_SLOTBTN);
					pPartyInfo->bAutoJoin = TRUE;
					/*pPartyInfo->dwInfraIdx = __WORD(dwPtr + OFFSET_GROUPDATA_INFRAINDEX);
					pPartyInfo->bAutoJoin = __BYTE(dwPtr + OFFSET_GROUPDATA_USE_AUTOJOIN);

					pPartyInfo->bVerify = __BYTE(dwPtr + OFFSET_GROUPDATA_VERIFY);
					pPartyInfo->dwWorldIdx = __BYTE(dwPtr + OFFSET_GROUPDATA_WORLDIDX);

					pPartyInfo->dwLevel = __DWORD(dwPtr + OFFSET_GROUPDATA_LEVEL);
					pPartyInfo->dwUserCount = __DWORD(dwPtr + OFFSET_GROUPDATA_USER_COUNT);
					pPartyInfo->dwMaxUserCount = __DWORD(dwPtr + OFFSET_GROUPDATA_MAX_COUNT);
					pPartyInfo->bStarForceCheck = __BYTE(dwPtr + OFFSET_GROUPDATA_STARFORCE_CHECK);
					pPartyInfo->bRestExp = __BYTE(dwPtr + OFFSET_GROUPDATA_USE_RESTEXP);
					pPartyInfo->dwLimitLevelMin = __DWORD(dwPtr + OFFSET_GROUPDATA_LIMIT_LEVEL);
					pPartyInfo->dwWorldFlyweight = __DWORD(dwPtr + OFFSET_GROUPDATA_WORLD_FLYWEIGHT);*/

					m_nStarForcePartyCount++;
				}
			}
		}

		/*int nCount = List_Get_Count(dwPartyGroupTree);
		XMsg(L"Count:%d", nCount);

		for(int i = 0;i < nCount; i++)
		{
			UINT_PTR dwPtr = List_Get_Item(dwPartyGroupTree, i);
			PStarPartyInfo pPartyInfo = &m_aryStarForcePartyInfo[m_nStarForcePartyCount];

			// public class GroupData 
			pPartyInfo->nIndex = nIndex;
			pPartyInfo->dwInfraIdx = __WORD(dwPtr + OFFSET_GROUPDATA_INFRAINDEX);
			pPartyInfo->dwChannelIdx = __WORD(dwPtr + OFFSET_GROUPDATA_CHANNELIDX);
			pPartyInfo->bVerify = __BYTE(dwPtr + OFFSET_GROUPDATA_VERIFY);
			pPartyInfo->dwWorldIdx = __WORD(dwPtr + OFFSET_GROUPDATA_WORLDIDX);
			pPartyInfo->qwCharacterNo = __QWORD(dwPtr + OFFSET_GROUPDATA_CHARAC_NO);

			pPartyInfo->dwLeaderName = __QWORD(dwPtr + OFFSET_GROUPDATA_CHARAC_NAME);
			GString strName(pPartyInfo->dwLeaderName);
			strName.GetAnsiString(pPartyInfo->szLeaderName);

			pPartyInfo->dwLevel = __DWORD(dwPtr + OFFSET_GROUPDATA_LEVEL);
			pPartyInfo->dwUserCount = __DWORD(dwPtr + OFFSET_GROUPDATA_USER_COUNT);
			pPartyInfo->dwMaxUserCount = __DWORD(dwPtr + OFFSET_GROUPDATA_MAX_COUNT);
			pPartyInfo->bStarForceCheck = __BYTE(dwPtr + OFFSET_GROUPDATA_STARFORCE_CHECK);
			pPartyInfo->bRestExp = __BYTE(dwPtr + OFFSET_GROUPDATA_USE_RESTEXP);
			pPartyInfo->bAutoJoin = __BYTE(dwPtr + OFFSET_GROUPDATA_USE_AUTOJOIN);
			pPartyInfo->dwLimitLevelMin = __DWORD(dwPtr + OFFSET_GROUPDATA_LIMIT_LEVEL);
			pPartyInfo->bUsePassword = __BYTE(dwPtr + OFFSET_GROUPDATA_USE_PASSWORD);
			pPartyInfo->dwWorldFlyweight = __QWORD(dwPtr + OFFSET_GROUPDATA_WORLD_FLYWEIGHT);

			m_nStarForcePartyCount++;
		}*/
	} while (FALSE);

	if (bPrint == TRUE)
	{
		for (int i = 0; i < m_nStarForcePartyCount; i++)
		{
			PStarPartyInfo pInfo = &m_aryStarForcePartyInfo[i];
			XMsg(L"<%dth> LeaderName:%s(%X), LeaderNo:%llX, InfraIdx:%X, ChannelIdx:%X, verify:%X, WorldIdx:%X, LeaderLevel:%X, UserCount:%d/%d, LevelLmiMin:%X \
AutoJoin:%X, RestExp:%X,", i + 1, pInfo->szLeaderName, pInfo->dwLeaderName, pInfo->qwCharacterNo, pInfo->dwInfraIdx, pInfo->dwChannelIdx, pInfo->bVerify, pInfo->dwWorldIdx, pInfo->dwLevel, pInfo->dwUserCount, pInfo->dwMaxUserCount, pInfo->dwLimitLevelMin, pInfo->bAutoJoin, pInfo->bRestExp);
		}
	}
}

void CParty::SendUserMiniView(UINT_PTR dwCharacteName, QWORD qwCharacterNo)
{
	CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_MINIVIEW_SEND), qwCharacterNo, 0, 0, 0, 0, 1);
}

void CParty::ResetSearchCharacterMemo()
{
	m_bSearchingPlayer = FALSE;
	memset(m_szSearchCharacterMemo, 0, sizeof(m_szSearchCharacterMemo));
}

BOOL CParty::IsSearchCharacterMemoValid()
{
	return strstr(m_szSearchCharacterMemo, "  ") != NULL;
}

void CParty::SetSearchCharacterMemo(char* szCharacterMemo)
{
	strcpy(m_szSearchCharacterMemo, szCharacterMemo);
}

void CParty::SelectCurStarPartyGroup(int nIdx)
{
	PStarPartyInfo pPartyInfo = &m_aryStarForcePartyInfo[nIdx];

#if 0
	BYTE pParameterInfo[256] = { 0, };
	UINT_PTR dwParameter = (UINT_PTR)pParameterInfo;

	// public class PartyInfo : IHandler
	__QWORD(dwParameter + OFFSET_STARPARTY_LEADERNO) = pPartyInfo->qwCharacterNo;
	__QWORD(dwParameter + OFFSET_STARPARTY_LEADERNAME) = pPartyInfo->dwLeaderName;
	__WORD(dwParameter + OFFSET_STARPARTY_INFRA) = (WORD)pPartyInfo->dwInfraIdx;
	__BYTE(dwParameter + OFFSET_STARPARTY_AUTOINVITE) = pPartyInfo->bAutoJoin;
	__BYTE(dwParameter + OFFSET_STARPARTY_USEPWD) = (BYTE)pPartyInfo->bUsePassword;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_STAR_PARTYGROUP), dwParameter);
#else
	CUIButtonTouch(pPartyInfo->dwSelectButton);
#endif
}

int CParty::GetPartyMemberCount()
{
	int nPartyMemberCnt = 0;
	UINT_PTR dwPlayerParty = g_Character.GetPlayerParty();
	if (dwPlayerParty)
	{
		UINT_PTR dwPartyTree = __QWORD(dwPlayerParty + OFFSET_PARTY_TREE);
		if (dwPartyTree)
			nPartyMemberCnt = Dictionary_Get_Count(dwPartyTree);
	}
	return nPartyMemberCnt;
}

void CParty::RefreshPartnerInfo(BOOL bPrint)
{
	m_nPartnerCount = 0;
	memset(m_aryPartnerInfo, 0, sizeof(m_aryPartnerInfo));

	do 
	{
		UINT_PTR dwPlayerParty = g_Character.GetPlayerParty();
		if (dwPlayerParty == 0) break;
		UINT_PTR dwPartyTree = __QWORD(dwPlayerParty + OFFSET_PARTY_TREE);
		if (dwPartyTree == 0) break;
		int nPartnerCount = 0;
		nPartnerCount = Dictionary_Get_Count(dwPartyTree);
		for (int i = 0; i < nPartnerCount; i++)
		{
			UINT_PTR dwPartnerInfo = Dictionary_Get_Item(dwPartyTree, i);
			if (dwPartnerInfo == 0) continue;
			m_aryPartnerInfo[m_nPartnerCount].qwCharacNo = __QWORD(dwPartnerInfo + 0x18);	// public class Party.Partner, public ulong CharNo;
			UINT_PTR dwName = __QWORD(dwPartnerInfo + 0x28);	// public string CharName;
			GString strString(dwName);
			WCHAR* wszName = strString.GetString();
			wcscpy(m_aryPartnerInfo[m_nPartnerCount].szName, wszName);
			if (bPrint)
			{
				XMsg(L"CurrentPartyInfo:[%d] => [%s][%llX]", m_nPartnerCount + 1, m_aryPartnerInfo[m_nPartnerCount].szName, m_aryPartnerInfo[m_nPartnerCount].qwCharacNo);
			}
			m_nPartnerCount++;
		}
	} while (FALSE);
}

PPartyPartnerInfo CParty::GetPartnerInfo(int nIdx)
{
	return &m_aryPartnerInfo[nIdx];
}

void CParty::KickPartyMember(QWORD qwCharacNo)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CQ_KICK_PARTY_SEND), qwCharacNo);
}

UINT_PTR CParty::GetDungeonPartyGroupInfo()
{
	UINT_PTR dwGroupInfo = 0;
	UINT_PTR dwPropertyPlayer = g_Character.GetPlayerInfo();
	if (dwPropertyPlayer)
	{
		UINT_PTR dwDungeonParty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DUNGEON_PARTY), dwPropertyPlayer);
		if (dwDungeonParty)
			dwGroupInfo = __QWORD(dwDungeonParty + 0x10);
	}

	return dwGroupInfo;
}
int CParty::GetDungeonPartyMemberCount()
{
	int nCount = 0;
	UINT_PTR dwGroupInfo = GetDungeonPartyGroupInfo();
	if (dwGroupInfo)
	{
		UINT_PTR dwUserTree = __QWORD(dwGroupInfo + OFFSET_DUNGEONPARTY_USERTREE);
		if (dwUserTree)
			nCount = Dictionary_Get_Count(dwUserTree);
	}

	return nCount;
}

BOOL CParty::IsDungeonPartyLeader()
{
	BOOL bLeader = FALSE;
	UINT_PTR dwGroupInfo = GetDungeonPartyGroupInfo();
	
	if (dwGroupInfo)
	{
		QWORD qwLeaderNo = __QWORD(dwGroupInfo + OFFSET_DUNGEONPARTY_LEADER);
		if (qwLeaderNo == g_Character.GetMyCharacterNo())
			bLeader = TRUE;
	}

	return bLeader;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL CParty::IsSidePanelPartyActivated()
{
	BOOL bActivated = FALSE;
	UINT_PTR dwSidePanel = Get_Module_SidePanel();
	if (dwSidePanel)
		bActivated = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SIDEPANEL_CRR_PANEL_KIND), dwSidePanel) == 1;

	return bActivated;
}

void CParty::ActivateSidePanelParty()
{
	UINT_PTR dwSidePanel = Get_Module_SidePanel();
	if (dwSidePanel)
	{
		UINT_PTR dwPartyPanelBtn = __QWORD(dwSidePanel + OFFSET_BTN_PARTYPANEL);
		if(dwPartyPanelBtn)
			CUIButtonTouch(dwPartyPanelBtn);
	}
}

UINT_PTR GetPartyPanel()
{
	UINT_PTR dwPartyPanel = 0;
	UINT_PTR dwSidePanel = Get_Module_SidePanel();
	if (dwSidePanel)
		dwPartyPanel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SIDEPANEL_PARTY_PANEL), dwSidePanel);

	return dwPartyPanel;
}

UINT_PTR GetPartyPanelSingle()
{
	UINT_PTR dwSingle = 0;
	UINT_PTR dwPartyPanel = GetPartyPanel();
	if (dwPartyPanel)
	{
		dwSingle = __QWORD(dwPartyPanel + OFFSET_PARTYPANEL_SINGLE);
	}

	return dwSingle;
}

void CParty::OpenCreatePartyPopup()
{
	UINT_PTR dwSingle = GetPartyPanelSingle();
	if(dwSingle)
	{
		UINT_PTR dwCreateBtn = __QWORD(dwSingle + OFFSET_SINGEL_CREATEBTN);
		if (dwCreateBtn)
			CUIButtonTouch(dwCreateBtn);
	}
}

void CParty::StartAutoJoining()
{
	UINT_PTR dwSingle = GetPartyPanelSingle();
	if (dwSingle)
	{
		UINT_PTR dwJoinBtn = __QWORD(dwSingle + OFFSET_SINGEL_JOINEBTN);
		if (dwJoinBtn)
			CUIButtonTouch(dwJoinBtn);
	}
}

UINT_PTR CParty::Get_CreatePartyPopupCtrl()
{
	UINT_PTR dwPartyCreatePopupCtrl = 0;
	UINT_PTR dwPartyCreatePopup = __Field(ADDR_FUNC_FIELD_GET_PARTYCREATEPOPUP);
	if (dwPartyCreatePopup)
		dwPartyCreatePopupCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PARTYCREATEPOPUP_CTRL), dwPartyCreatePopup);

	return dwPartyCreatePopupCtrl;
}

BOOL CParty::IsRestActivated()
{
	BOOL bRest = FALSE;
	UINT_PTR dwCreatePopup = Get_CreatePartyPopupCtrl();
	if (dwCreatePopup)
		bRest = __BYTE(dwCreatePopup + OFFSET_PARTY_REST);

	return bRest;
}

void CParty::PartyCreatePopup_OnRest()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTYCREATEPOPUP_ONREST));
}

UINT_PTR Get_PartyCreatePopupButton(const char* szName)
{
	UINT_PTR dwBtn = 0;
	UINT_PTR dwCtrl = g_Party.Get_CreatePartyPopupCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwBtnList = __QWORD(dwCtrl + OFFSET_PARTYCREATEPOPUP_BTN_LIST);
		if (dwBtnList)
		{
			int nBtnCount = List_Get_Count(dwBtnList);
			for (int i = 0; i < nBtnCount; i++)
			{
				UINT_PTR dwButton = List_Get_Item(dwBtnList, i);
				char szBtnName[MEDIUM_STRING_LEN] = { 0, };
				GetCtrlObjectName(dwButton, szBtnName);
				if (strcmp(szBtnName, szName) == 0)
				{
					dwBtn = dwButton;
					break;
				}
			}
		}
	}

	return dwBtn;
}

void CParty::CreatePartyOnUI()
{
	UINT_PTR dwCreateBtn = Get_PartyCreatePopupButton("Create");
	if (dwCreateBtn)
		CUIButtonTouch(dwCreateBtn);
}

UINT_PTR CParty::GetPartyPanelParty()
{
	UINT_PTR dwParty = 0;
	UINT_PTR dwPartyPanel = GetPartyPanel();
	DEBUG_PRINT(dwPartyPanel);
	if (dwPartyPanel)
	{
		dwParty = __QWORD(dwPartyPanel + OFFSET_PARTYPANEL_PARTY);
	}

	return dwParty;
}

BOOL CParty::IsAutoMatching()
{
	BOOL bIsAutoMatching = FALSE;
	UINT_PTR dwParty = GetPartyPanelParty();
	if (dwParty)
	{
		UINT_PTR dwCancelBtn = __QWORD(dwParty + OFFSET_AUTOMATCH_CANCELBTN);
		if (dwCancelBtn)
			bIsAutoMatching = GetGameCtrlActiveHierarchy(dwCancelBtn);
	}

	return bIsAutoMatching;
}

BOOL CParty::IsPartyUseRestExp()
{
	BOOL bRet = FALSE;

	UINT_PTR dwParty = GetPartyPanelParty();
	if (dwParty)
	{
		UINT_PTR dwRootExp = __QWORD(dwParty + OFFSET_ROOT_EXP);
		if (dwRootExp)
			bRet = GetGameObjectActiveInHierarchy(dwRootExp);
	}

	return bRet;
}

UINT_PTR CParty::GetMyPartyMemberSlot()
{
	UINT_PTR dwMyPartyMemberSlot = 0;
	UINT_PTR dwParty = GetPartyPanelParty();
	if (dwParty)
	{
		UINT_PTR dwPartyList = __QWORD(dwParty + OFFSET_PARTYMEMBER_SLOT);
		if(dwPartyList)
		{
			int nCount = List_Get_Count(dwPartyList);
			DEBUG_PRINT(nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwPartyMemberSlot = List_Get_Item(dwPartyList, i);
				XMsg(L"PartyMemberSlot (%d) -> (%X)", i + 1, dwPartyMemberSlot);
				if (dwPartyMemberSlot)
				{
					UINT_PTR dwCUITextName = __QWORD(dwPartyMemberSlot + OFFSET_PARTYSLOT_NAME);
					DEBUG_PRINT(dwCUITextName);
					WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
					_CUIText_GetText(dwCUITextName, wszName);
					if (wcscmp(wszName, g_Character.GetCurName()) == 0)
					{
						dwMyPartyMemberSlot = dwPartyMemberSlot;
						break;
					}
				}
			}
		}
	}

	return dwMyPartyMemberSlot;
}

void CParty::LeavePartyOnUI()
{
	UINT_PTR dwPartyMemberSlot = GetMyPartyMemberSlot();
	DEBUG_PRINT(dwPartyMemberSlot);
	if (dwPartyMemberSlot)
	{
		UINT_PTR dwLeaveButton = __QWORD(dwPartyMemberSlot + OFFSET_SLOT_LEAVEBTN);
		if (dwLeaveButton)
			CUIButtonTouch(dwLeaveButton);
	}

}

void CParty::OpenPartyPopup()
{
	UINT_PTR dwPartyMemberSlot = GetMyPartyMemberSlot();
	DEBUG_PRINT(dwPartyMemberSlot);
	if (dwPartyMemberSlot)
	{
		UINT_PTR dwShowInfoBtn = __QWORD(dwPartyMemberSlot + OFFSET_SLOT_SHOWINFO);	// public class PartyMemberSlot : MonoBehaviour, public CUIButton ShowInfoPopup;
		if (dwShowInfoBtn)
			CUIButtonTouch(dwShowInfoBtn);
	}
}

UINT_PTR CParty::GetPartyPopupCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwPartyPopup = __Field(ADDR_FUNC_FIELD_GET_PARTYPOPUP);
	if (dwPartyPopup)
	{
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTYPOPUP_GET_CTRL), dwPartyPopup);
	}

	return dwCtrl;
}

BOOL CParty::TurnOnAutoInvite()
{
	BOOL bRet = FALSE;
	UINT_PTR dwCtrl = GetPartyPopupCtrl();
	if (dwCtrl != 0)
	{
		UINT_PTR dwAutoInviteBtn = __QWORD(dwCtrl + OFFSET_AUTOINVITE_BUTTON);
		if (dwAutoInviteBtn)
		{
			CUIButtonTouch(dwAutoInviteBtn);
		}
	}

	return bRet;
}

void CParty::ClosePartyPopup()
{
	UINT_PTR dwPartyPoupCtrl = GetPartyPopupCtrl();
	if (dwPartyPoupCtrl)
	{
		UINT_PTR dwCloseBtn = __QWORD(dwPartyPoupCtrl + OFFSET_PARTYPOPUP_CLOSE);
		if (dwCloseBtn)
			CUIButtonTouch(dwCloseBtn);
	}
}

void CParty::ShowPartyInfoPopup()
{
	UINT_PTR dwCtrl = GetPartyPopupCtrl();
	DEBUG_PRINT(dwCtrl);
	if (dwCtrl)
	{
		UINT_PTR dwChangePropertyBtn = __QWORD(dwCtrl + OFFSET_INFOBTN_PARTYPOPUP);
		if (dwChangePropertyBtn)
			CUIButtonTouch(dwChangePropertyBtn);
	}
}

UINT_PTR CParty::GetUserListSet()
{
	UINT_PTR dwUserListSet = 0;
	UINT_PTR dwUserList = __Field(ADDR_FUNC_FIELD_GET_USERLIST);
	if (dwUserList)
	{
		UINT_PTR dwUserListCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_USERLIST_GET_CTRL), dwUserList);
		if (dwUserListCtrl)
			dwUserListSet = __QWORD(dwUserListCtrl + OFFSET_USERLIST_USERLISTSET);
	}

	return dwUserListSet;
}

BOOL CParty::PartyKickOnUI()
{
	BOOL bRet = FALSE;
	UINT_PTR dwUserListSet = GetUserListSet();
	if (dwUserListSet)
	{
		UINT_PTR dwPartySet = __QWORD(dwUserListSet + OFFSET_USERLISTSET_PARTYSET);
		if (dwPartySet)
		{
			UINT_PTR dwKickBtn = __QWORD(dwPartySet + OFFSET_PARTYSET_KICK);
			if (dwKickBtn && GetGameCtrlActiveHierarchy(dwKickBtn))
			{
				CUIButtonTouch(dwKickBtn);
				bRet = TRUE;
			}
		}
	}

	return bRet;
}

UINT_PTR Get_PartyKickConfirmBtn()
{
	UINT_PTR dwBtnConfirm = 0;
	UINT_PTR dwUserListSet = g_Party.GetUserListSet();
	if (dwUserListSet)
	{
		UINT_PTR dwUserListPopup = __QWORD(dwUserListSet + OFFSET_USERLIST_POPUP);
		if (dwUserListPopup)
		{
			UINT_PTR dwPartyKick = __QWORD(dwUserListPopup + OFFSET_PARTY_KICK);
			if (dwPartyKick)
				dwBtnConfirm = __QWORD(dwPartyKick + OFFSET_KICK_CONFIRM); // MeedMakeOffset public class PartyKick : MonoBehaviour 
		}
	}

	return dwBtnConfirm;
}

BOOL CParty::IsPartyKickConfirmVisible()
{
	BOOL bRet = FALSE;
	UINT_PTR dwBtnConfirm = Get_PartyKickConfirmBtn();
	if (dwBtnConfirm)
		bRet = GetGameCtrlActiveHierarchy(dwBtnConfirm);

	return bRet;
}

void CParty::ConfirmKickParty()
{
	UINT_PTR dwBtnConfirm = Get_PartyKickConfirmBtn();
	if (dwBtnConfirm)
		CUIButtonTouch(dwBtnConfirm);
}

void CParty::CloseUserListOnUI()
{
	UINT_PTR dwUserListSet = GetUserListSet();
	if (dwUserListSet)
	{
		UINT_PTR dwCloseBtn = __QWORD(dwUserListSet + OFFSET_USERLISTSET_CLOSE);
		if (dwCloseBtn)
			CUIButtonTouch(dwCloseBtn);
	}
}