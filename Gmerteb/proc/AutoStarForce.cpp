#include "stdafx.h"
#include "AutoStarForce.h"
#include <inttypes.h>
#include "../core/Party.h"
#include "../core/Core.h"
#include "../core/MonsterPark.h"
#include "../core/GameMap.h"
#include "../core/general.h"
#include "../core/Quest.h"
#include "../core/Character.h"
#include "../core/dungeon.h"
#include "SettingInfo.h"
#include "AutoHunt.h"
#include "Schedule.h"
#include "AutoParty.h"
#include "dungeon/AutoMini.h"
#include "../AutoEngine.h"
#include "../ComUIManager.h"

CAutoStarForce g_AutoStarForce;

CAutoStarForce::CAutoStarForce()
{
	m_eStatus = e_SFS_Init;
	m_dwJoinTime = 0;
	m_dwWorldIDToEnter = 0;
	m_nCurGroupPartyIdx = 0;
	m_nGroupPartyCount = 0;
	m_dwUserSearchTime = 0;
	m_dwUserRequestSendTime = 0;
}

CAutoStarForce::~CAutoStarForce()
{

}

int CAutoStarForce::GetWorldIdBySetting()
{
	int nStarLevel = GetStarforceLevelToEnter();
	XMsg(L"Star Level to Enter:%d", nStarLevel);
	_stStarForceInfo* pWorld = g_StarForce.GetStarForceField(nStarLevel);

	if (pWorld)
		return pWorld->dwID;
	return 0;
}

int CAutoStarForce::GetStarforceLevelToEnter()
{
	_stStarForceInfo* pWorld = NULL;
	int nStarForce = 0;
	//if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce)
	{
		if (g_AutoParty.GetPartyShareStarforceLevel() > 0)
			nStarForce = g_AutoParty.GetPartyShareStarforceLevel();

		if (nStarForce == 0)
		{
			if (g_SettingInfo.GetForge()->bUseStarforceBeginner && g_Character.GetCurLevel() < (int)g_SettingInfo.GetForge()->dwStarforceBeginnerLevel)
			{
				if (g_SettingInfo.GetForge()->bUseBestBeginnerStarforce)
				{
					pWorld = g_StarForce.GetEnterableBestStarForce();
					if (pWorld)
						nStarForce = pWorld->nStarForce;
				}
				else
					nStarForce = g_SettingInfo.GetForge()->dwStarforceBeginnerHuntLevel;
			}
		}
	}

	if (nStarForce == 0)
	{
		if (g_SettingInfo.GetStarForce()->bEnterBestStarForce)
		{
			pWorld = g_StarForce.GetEnterableBestStarForce();
			if (pWorld)
			{
				XMsg(L"[StarForce] GetEnterableBestStarForce, Best StarForce Level (%d)", pWorld->nStarForce);
				nStarForce = pWorld->nStarForce;
			}
		}
		else
			nStarForce = g_SettingInfo.GetStarForce()->dwStarForceLevel;
	}
	return nStarForce;
}

BOOL CAutoStarForce::InitStatus()
{
	m_eStatus = e_SFS_Init;
	return FALSE;
}

BOOL CAutoStarForce::IsFindingStarforceParty()
{
	if (g_StarForce.IsOpenedDlg() && m_eStatus != e_SFS_WaitPartyJoin)
		return TRUE;
	return FALSE;
}

BOOL CAutoStarForce::OnProc()
{
	static QWORD s_qwCharacterNo = 0;
	static int s_nCheckedMemberCnt = 0;

	BOOL bRet = Proc_Return;

	XMsg(L"Starforce status:%d", m_eStatus);

	if (IsInAnyDungeon())
	{
		_SendLog(L"確認角色位置(2)");
		g_Dungeon.ExitDungeonEx();
		return Proc_Return;
	}

	switch (m_eStatus)
	{
	case e_SFS_Init:
	{
		g_AutoHunt.Stop();
		if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce)
		{
			if (g_Party.IsInParty())
			{
				XMsg(L"[Auto StarForce] LeaveParty before starforeceparty");
				_SendLog(L"退出隊伍(星力戰場)");
				g_Party.LeaveParty();
				break;
			}
		}

		XMsg(L"===========1=============");

		if (g_MonsterPark.IsHuntFinish() == TRUE)
		{
			_SendLog(L"[星力]退出怪物公園");
			g_MonsterPark.Finish();
			CAutoEngine::SleepEngine(4000);
			break;
		}

		XMsg(L"===========2=============(%d)", g_SettingInfo.GetStarForce()->dwMaxStarLevel);

		if (g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce) == FALSE || 
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_NoHunt) == FALSE || 
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_OnlyAuto) == FALSE ||
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_Offline) == FALSE)
		{
			XMsg(L"===========3=============");
			if (g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_NoHunt))
				g_bWorldHuntNoSkill = TRUE;
			else if (g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce) || 
				g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_OnlyAuto) ||
				g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_Offline))
				g_bWorldHuntNoSkill = FALSE;
			XMsg(L"===========4=============");

			if (g_AutoParty.Stop() == FALSE)
			{
				if (g_StarForce.IsInStarForce(GetStarforceLevelToEnter()) == TRUE)
				{
					if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce && g_Party.IsInParty() == FALSE)
					{
						XMsg(L"[Auto StarForce] In Correct starforce, but not in party");
						m_eStatus = e_SFS_OpenDlg;
						CAutoEngine::SleepEngine(1000);
						break;
					}
					m_eStatus = e_SFS_Hunting;
					XMsg(L"[Auto StarForce] e_SFS_Init => e_SFS_Hunting");
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					m_eStatus = e_SFS_OpenDlg;
					XMsg(L"[Auto StarForce] e_SFS_Init => e_SFS_OpenDlg");
					CAutoEngine::SleepEngine(1000);
				}
			}
		}
		else
		{
			m_eStatus = e_SFS_Finish;
			bRet = Proc_Continue;
		}
		break;
	}
	case e_SFS_OpenDlg:
	{
		XMsg(L"[Auto StarForce] Open Enter Dialog");

		if (g_Quest._QuestPanel_IsFocusNavigation())
		{
			XMsg(L"[Auto StarForce] Stop Quest Navigation");
			g_Quest.StopQuestNavigation();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_StarForce.IsOpenedDlg())
		{
			m_eStatus = e_SFS_WaitList;
			XMsg(L"[Auto StarForce] e_SFS_OpenDlg => e_SFS_WaitList");
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			g_StarForce.OpenStarForceDlg();
			CAutoEngine::SleepEngine(3000);
		}
		break;
	}
	case e_SFS_WaitList:
	{
		XMsg(L"[Auto StarForce] e_SFS_WaitList");
		if (g_StarForce.RefreshStarForceList())
		{
			m_eStatus = e_SFS_Enter;
			if (g_SettingInfo.GetShared()->bSelectFullParty)
			{
				s_nCheckedMemberCnt = g_SettingInfo.GetShared()->dwFullPartyCnt;
			}
			else
				s_nCheckedMemberCnt = 0;

			XMsg(L"[Auto StarForce] e_SFS_WaitList => e_SFS_Enter(%d)", s_nCheckedMemberCnt);
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Auto StarForce] Wait StarForce Field list...");
		}
		break;
	}
	case e_SFS_Enter:
	{
		XMsg(L"Starforce e_SFS_Enter");
		m_dwWorldIDToEnter = GetWorldIdBySetting();
		if (!m_dwWorldIDToEnter)
		{
			CAutoEngine::SleepEngine(1000);
			XMsg(L"[Auto StarForce] No exist starforce field ...");
			m_eStatus = e_SFS_Init;
		}
		else
		{
			if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce)
			{
				XMsg(L"Starforce Is in party:%d", g_Party.IsInParty());
				if (g_Party.IsInParty() == FALSE)
				{
					XMsg(L"[Auto StarForce] e_SFS_Enter => e_SFS_FindParty");
					m_eStatus = e_SFS_FindParty;
					break;
				}
			}

			XMsg(L"Close starforce");
			g_StarForce.CloseStarForceDlg();
			g_StarForce.EnterStarForceField(m_dwWorldIDToEnter);
			XMsg(L"[Auto StarForce] e_SFS_Enter => e_SFS_Hunting");
			m_eStatus = e_SFS_Hunting;
		}
		break;
	}
	case e_SFS_FindParty:
	{
		XMsg(L"[Auto StarForce] e_SFS_FindParty, Open World Party List -> e_SFS_GetGroupList(%d)", m_dwWorldIDToEnter);

		if (g_StarForce.IsOpenedDlg() == FALSE)
		{
			m_eStatus = e_SFS_OpenDlg;
			break;
		}

		if (g_StarForce.SelectCanPartyJoinMode() == FALSE)
		{
			XMsg(L"[Auto StarForce] Select Can Party Join Mode");
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_eStatus = e_SFS_GetGroupList;
		m_nCurGroupPartyIdx = 0;
		s_qwCharacterNo = 0;
		//CAutoEngine::SleepEngine(2000);
		CAutoEngine::SleepEngine(9000);
		g_StarForce.SelectStarforceWithWorldID(m_dwWorldIDToEnter);
		XMsg(L"[Auto StarForce] ======55");

		break;
	}
	case e_SFS_GetGroupList:
	{
		if (g_StarForce.IsOpenedDlg() == FALSE)
		{
			m_eStatus = e_SFS_OpenDlg;
			break;
		}
		XMsg(L"[Auto StarForce] e_SFS_GetGroupList");
		g_Party.RefreshStarforceParty(TRUE);
		m_nGroupPartyCount = g_Party.GetStarforcePartyCount();
		if (g_Party.GetStarforcePartyCount() > 0)
		{
			PStarPartyInfo pPartyInfo = g_Party.GetBestStarforceParty(s_nCheckedMemberCnt);
			if (pPartyInfo == NULL)
			{
				if (m_nGroupPartyCount >= 10)
				{
					XMsg(L"[Auto StarForce] Show more partygroup");
					g_StarForce.ShowMoreStarforceGroup();
					CAutoEngine::SleepEngine(5000);
				}
				else
				{
					m_eStatus = e_SFS_NoPartyToJoin;
					XMsg(L"[Auto StarForce] No party to join2");
				}
			}
			else
			{
				XMsg(L"[Auto StarForce] Join Party(%d/%d)", pPartyInfo->nIndex, m_nGroupPartyCount);
				g_Party.SelectCurStarPartyGroup(pPartyInfo->nIndex);
				g_Party.AddBannedStarParty(pPartyInfo->qwCharacterNo);
				CAutoEngine::SleepEngine(1500);
				m_eStatus = e_SFS_JoinParty;
			}
		}
		else
		{
			XMsg(L"[Auto StarForce] No party to join<2>");
			m_eStatus = e_SFS_NoPartyToJoin;
		}

		break;
	}
	case e_SFS_SurveyParty:
	{
		if (g_StarForce.IsOpenedDlg() == FALSE)
		{
			m_eStatus = e_SFS_OpenDlg;
			break;
		}
		XMsg(L"[Auto StarForce] e_SFS_SurveyParty");
		if (m_nCurGroupPartyIdx >= m_nGroupPartyCount)
		{
			XMsg(L"[Auto StarForce] No party group to join in current page");
			if (m_nGroupPartyCount >= 10)
			{
				XMsg(L"[Auto StarForce] Show more starforce group");
				g_StarForce.ShowMoreStarforceGroup();
				CAutoEngine::SleepEngine(2000);
				m_eStatus = e_SFS_GetGroupList;
			}
			else
			{
				XMsg(L"[Auto StarForce] No party to join<3>");
				m_eStatus = e_SFS_NoPartyToJoin;
			}
			break;
		}

		PStarPartyInfo pPartyInfo = g_Party.GetStarforcePartyInfo(m_nCurGroupPartyIdx);
		if (pPartyInfo->dwUserCount < pPartyInfo->dwMaxUserCount && pPartyInfo->bUsePassword == FALSE && pPartyInfo->dwLimitLevelMin == 0 && pPartyInfo->bAutoJoin == FALSE)
		{
			XMsg(L"[Auto StarForce] Try to Search Leader Info (%s)", pPartyInfo->szLeaderName);
			g_Party.ResetSearchCharacterMemo();
			g_Party.SetSearchingPlayer(TRUE);
			g_Party.SendUserMiniView(pPartyInfo->dwLeaderName, pPartyInfo->qwCharacterNo);
			m_eStatus = e_SFS_WaitSearchUser;
			m_dwUserSearchTime = GetTickCount64();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Auto StarForce] Increase party group idx (%d/%d)", m_nCurGroupPartyIdx + 1, m_nGroupPartyCount);
			m_nCurGroupPartyIdx++;
		}

		break;
	}
	case e_SFS_WaitSearchUser:
	{
		XMsg(L"[Auto StarForce] e_SFS_WaitSearchUser, Waiting search result...");
		if (GetTickCount64() - m_dwUserSearchTime > 4 * 1000)
		{
			XMsg(L"[Auto StarForce] e_SFS_WaitSearchUser, Search failed!!!");
			m_eStatus = e_SFS_CheckResult;
		}

		break;
	}
	case e_SFS_CheckResult:
	{
		XMsg(L"[Auto StarForce] e_SFS_CheckResult");

		g_Party.SetSearchingPlayer(FALSE);
		if (g_Party.IsSearchCharacterMemoValid())
		{
			PStarPartyInfo pPartyInfo = g_Party.GetStarforcePartyInfo(m_nCurGroupPartyIdx);
			XMsg(L"[Auto StarForce] Character memo valid, Send join request, CharacterNo:%llX, Name:%s)", pPartyInfo->qwCharacterNo, pPartyInfo->szLeaderName);
#if 0
			g_Party.InviteSend(pPartyInfo->qwCharacterNo, pPartyInfo->szLeaderName);
			m_dwUserRequestSendTime = GetTickCount64();
			m_eStatus = e_SFS_WaitPartyJoin;
#else
			g_Party.SelectCurStarPartyGroup(m_nCurGroupPartyIdx);
			CAutoEngine::SleepEngine(1500);
			m_eStatus = e_SFS_JoinParty;
#endif
		}
		else
		{
			XMsg(L"[Auto StarForce] Character memo not valid, move to survey (%d/%d)", m_nCurGroupPartyIdx, m_nGroupPartyCount);
			m_nCurGroupPartyIdx++;
			m_eStatus = e_SFS_SurveyParty;
		}

		break;
	}
	case e_SFS_JoinParty:
	{
		XMsg(L"[Auto StarForce] e_SFS_JoinParty, Try to join party");

		g_StarForce.PartyJoin();
		m_eStatus = e_SFS_WaitPartyJoin;
		m_dwUserRequestSendTime = GetTickCount64();
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case e_SFS_WaitPartyJoin:
	{
		XMsg(L"[Auto StarForce] e_SFS_WaitPartyJoin");

		if (g_StarForce.GetStarForceWarpPartyPopup())
		{
			XMsg(L"[Auto StarForce] e_SFS_WaitPartyJoin, Confirm dialog opened, send request");
			g_StarForce.SendPartyJoinRequest();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_Party.IsInParty())
		{
			XMsg(L"[Auto StarForce] ============ Party joined ============");
			CAutoEngine::SleepEngine(5000);
			m_eStatus = e_SFS_Hunting;
			break;
		}

		if (GetTickCount64() - m_dwUserRequestSendTime > 10 * 1000)
		{
			XMsg(L"[Auto StarForce] Party join request failed (%d/%d)", m_nCurGroupPartyIdx, m_nGroupPartyCount);
			m_nCurGroupPartyIdx++;
			m_eStatus = e_SFS_Enter;
		}

		CAutoEngine::SleepEngine(1000);
		break;
	}
	case e_SFS_NoPartyToJoin:
	{
		XMsg(L"[Auto StarForce] e_SFS_NoPartyToJoin, Create party(%d) (%d)-(%d)", g_SettingInfo.GetParty()->bBanishIdlePlayer, g_SettingInfo.GetShared()->bSelectFullParty, s_nCheckedMemberCnt);
		if (g_SettingInfo.GetShared()->bSelectFullParty && s_nCheckedMemberCnt > 0)
		{
			s_nCheckedMemberCnt = 0;
			m_eStatus = e_SFS_FindParty;
		}
		else
			m_eStatus = e_SFS_CreateParty;
		/*g_Party.CreateParty(g_SettingInfo.GetParty()->bBanishIdlePlayer, FALSE, TRUE);
		CAutoEngine::SleepEngine(1000);
		m_eStatus = e_SFS_Enter;*/
		break;
	}
	case e_SFS_CreateParty:
	{
		if (g_Party.IsInParty() == FALSE)
		{
			if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose"))
			{
				XMsg(L"[Auto Party] Create Party");
				g_Party.CreateParty(g_SettingInfo.GetParty()->bBanishIdlePlayer, FALSE, TRUE);
				CAutoEngine::SleepEngine(1000);
				break;
			}

			XMsg(L"[RandomParty] Open Create party");
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CREATE_POPUP_OPEN), 0);
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_eStatus = e_SFS_ClosePartyPopup;
	}
	break;
	case e_SFS_ClosePartyPopup:
	{
		UINT_PTR qwCloseBtn = 0;
		if (IsNowTopWidget(L"PartyCreateVer3Popup(Clone)", L"ButtonPopupClose", FALSE, &qwCloseBtn))
		{
			XMsg(L"[RandomParty] Close Party popup");
			CUIButtonTouch(qwCloseBtn);
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_eStatus = e_SFS_Enter;
	}
	break;
	case e_SFS_Hunting:
	{
		XMsg(L"[Auto StarForce] Hunting.................");
		if (g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce) == TRUE && 
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_NoHunt) == TRUE && 
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_OnlyAuto) == TRUE &&
			g_Schedule.IsFinishHuntArea(e_HuntArea_StarForce_Offline) == TRUE)
		{
			XMsg(L"[Auto StarForce] Auto StarForce must exit.");
			m_eStatus = e_SFS_Finish;
		}
		else
		{
			static QWORD qwPrevCheckTick = 0;
			if (GetTickCount64() - qwPrevCheckTick > 15 * 1000)
			{
				qwPrevCheckTick = GetTickCount64();
				if (g_StarForce.IsInStarForce(GetStarforceLevelToEnter()) == FALSE)
				{
					XMsg(L"[Auto StarForce] Character is not in correct StarForce(%d)(%d)", GetStarforceLevelToEnter(), g_SettingInfo.GetStarForce()->dwMaxStarLevel);
					m_eStatus = e_SFS_Init;
					break;
				}
			}

			g_AutoHunt.Start(e_HuntType_Paid);

			if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode != e_PartyHunt_Starforce)
			{
				if (g_AutoParty.IsStart() == FALSE)
				{
					XMsg(L"[Auto StarForce] Start party hunt");
					g_AutoParty.Start(FALSE, FALSE, g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Random);
				}
			}
			else
			{
				if (g_Party.IsInParty() == FALSE)
				{
					XMsg(L"[Auto StarForce] Not in Party, (starforce party mode)");
					m_eStatus = e_SFS_OpenDlg;
					break;
				}
				else
				{
					static QWORD s_dwAonePartyTick = 0;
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
				}
			}

			if (IsAutoPlaying() == TRUE)
			{
				if (g_nUseRotateMode == 1)
				{
					g_SettingInfo.LoadGameData();

					GameSaveData* pData = g_SettingInfo.GetDailyData();
					PRotAccData pRotData = g_SettingInfo.GetRotateAccountData(g_wszCurAccountName);

					pRotData->nLastConCharacIdx = g_Character.m_nCurOrderNo;
					pRotData->qwAutoExpireTime = GetTickCount64() + GetAutoPlayTime() * 1000;
					g_ComUIManager.SendDStringPacket(e_SO_UI_ExitGame_OfflineHunt, g_Character.m_nCurOrderNo, g_wszCurAccountName);
					g_SettingInfo.SaveGameData();
					return Proc_Return;
				}

				if (g_bUseKeepEmul == TRUE && g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_Offline))
				{
					if (g_SettingInfo.GetSchedule()->dwReconnectTime == 0)
						g_SettingInfo.GetSchedule()->dwReconnectTime = 5;
					g_ComUIManager.SendEventPacketToUI(e_SO_UI_ExitGame_No_AutoHunt_Time, g_SettingInfo.GetSchedule()->dwReconnectTime, 1111);
					return Proc_Return;
				}
			}
			bRet = Proc_Continue;
		}

		break;
	}
	case e_SFS_Finish:
	{
		g_AutoHunt.Stop();
		g_AutoParty.Stop();

		g_nHuntStatus = e_HuntStatus_Decide;
		m_eStatus = e_SFS_Init;
		bRet = Proc_Continue;
		break;
	}
	default:
		break;
	}

	return bRet;
}
