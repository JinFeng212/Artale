#include "stdafx.h"
#include "AutoExpedition.h"
#include "../../core/ExpeditionDungeon.h"
#include "../AutoHunt.h"
#include "../SettingInfo.h"
#include "../../AutoEngine.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/GameLogin.h"
#include "../../core/Character.h"
#include "../../core/GameMap.h"
#include "../../core/Party.h"
#include "../AutoMap.h"
#include "../AutoSkill.h"
#include "../AutoLogin.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoExpedition g_AutoExpedition;

CAutoExpedition::CAutoExpedition()
{
	InitStatus();

	m_nExpStatus = e_Exp_Watch;
	m_nExpModeStep = 0;
	m_nCurExpCharacIdx = 0;
	m_nPrevLoginedCharacIdx = -1;
	m_bExpCircuitFinished = FALSE;
}

CAutoExpedition::~CAutoExpedition()
{
}

void CAutoExpedition::InitStatus()
{
	m_nStatus = e_ExpeditionStatus_Decide;
	m_nEnterDungeonCount = 0;
	m_nTryEnterCount = 0;
	m_nExpeditionStep = -1;
}

BOOL CAutoExpedition::IsExpeditionOpenTime(int& nStep)
{
	BOOL bOpen = FALSE;

	QWORD dwCurUtcNow = DateTime_get_UtcNow();
	int dwCurMinute = DateTime_get_Minute(dwCurUtcNow);

	DWORD dwContinent = g_SettingInfo.GetMajor()->dwContinent;
	if (((dwContinent == e_ContinentType_America && IsInTimePeriod(dwContinent, 10, 10)) ||
		(dwContinent != e_ContinentType_America && IsInTimePeriod(dwContinent, 12, 12))) /*&&
		dwCurMinute >= HIWORD(g_SettingInfo.GetAdditional()->dwExpeditionDGStartTime12)*/)
	{
		nStep = 1;
		bOpen = TRUE;
	}

	if (((dwContinent == e_ContinentType_America && IsInTimePeriod(dwContinent, 18, 18)) ||
		(dwContinent != e_ContinentType_America && IsInTimePeriod(dwContinent, 20, 20))) /*&&
		dwCurMinute >= HIWORD(g_SettingInfo.GetAdditional()->dwExpeditionDGStartTime20)*/)
	{
		nStep = 2;
		bOpen = TRUE;
	}

	return bOpen;
}

BOOL CAutoExpedition::IsEnterable()
{
	BOOL bOpen = IsExpeditionOpenTime(m_nExpeditionStep);
	if (bOpen == FALSE)
		return FALSE;

	return (m_nEnterDungeonCount & m_nExpeditionStep) == 0;
}

BOOL CAutoExpedition::IsExpditionCircuitRunning()
{
	return g_SettingInfo.GetAdditional()->bDoExpCircuit && IsExpeditionOpenTime(m_nExpeditionStep) && m_nExpStatus > e_Exp_Watch;
}

BOOL CAutoExpedition::OnCircuitExpProc()
{
	//XMsg(L"Cirucitstatus:%d", m_nExpStatus);

	if (m_nExpStatus == e_Exp_Hunt)
	{
		if (IsExpeditionOpenTime(m_nExpeditionStep) == FALSE)
		{
			XMsg(L"[ExpCrt] Start Exp Circuit Finished(NotTime)");
			m_nExpStatus = e_Exp_Logout;
		}
	}

	switch (m_nExpStatus)
	{
	case e_Exp_Watch:
	{
		if (g_bLoginedToGame == FALSE)
			return Proc_Continue;
		if(g_SettingInfo.GetAdditional()->bDoExpCircuit == FALSE)
			return Proc_Continue;
		if (m_bExpCircuitFinished == FALSE)
		{
			if (IsExpeditionOpenTime(m_nExpeditionStep))
			{
				XMsg(L"[ExpCrt] Start Exp Circuit, Step:%d", m_nExpeditionStep);
				StartAutoPlay(FALSE);
				m_nExpStatus = e_Exp_Logout;
				m_nPrevLoginedCharacIdx = g_Character.m_nCurOrderNo;
				m_nCurExpCharacIdx = g_SettingInfo.GetMajor()->dwCharacter;
				return Proc_Return;
			}
		}
		else
		{
			if (IsExpeditionOpenTime(m_nExpeditionStep) == FALSE)
				m_bExpCircuitFinished = FALSE;
		}
		return Proc_Continue;
	}
	break;
	case e_Exp_Logout:
	{
		XMsg(L"[ExpCrt] e_Exp_Logout, Step:%d", m_nExpeditionStep);

		UINT_PTR dwLobbyCtrl = g_GameLogin.GetLobbyCharacControl();
		if (dwLobbyCtrl)
		{
			XMsg(L"[ExpCrt] Logouted to Lobby");
			m_nExpStatus = e_Exp_SelCharac;
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			XMsg(L"[ExpCrt] Logout to Lobby");
			g_AutoLogin.ReturnLobby();
			CAutoEngine::SleepEngine(15000);
		}
	}
	break;
	case e_Exp_SelCharac:
	{
		XMsg(L"[ExpCrt] Start Exp Circuit, CurCharacIdx:%d", m_nCurExpCharacIdx);
		g_GameLogin.RefreshCharacterSlotCount(TRUE);
		int nLastCharIdx = g_SettingInfo.GetMajor()->dwCharacter + g_SettingInfo.GetMajor()->dwChangeCharacterRange - 1;
		XMsg(L"[ExpCrt] Set Last Char Idx:%d/%d", nLastCharIdx, g_GameLogin.GetCreatedSlotCnt());
		if (g_GameLogin.GetCreatedSlotCnt() - 1 < nLastCharIdx)
			nLastCharIdx = g_GameLogin.GetCreatedSlotCnt() - 1;
		if (IsExpeditionOpenTime(m_nExpeditionStep) == FALSE || m_nCurExpCharacIdx > nLastCharIdx)
		{
			XMsg(L"[ExpCrt] Exp Circuit Finished, No character to play");
			m_nExpStatus = e_Exp_Finish;
			break;
		}
		PCharacterSlotInfo pSlotInfo = g_GameLogin.GetCharacterSlotInfo(m_nCurExpCharacIdx);
		if (pSlotInfo->dwLevel < 100)
		{
			XMsg(L"[ExpCrt] Skip level low character, Level:%d", pSlotInfo->dwLevel);
			m_nCurExpCharacIdx++;
			break;
		}

		if (g_GameLogin.SelectLobbyCharacter(m_nCurExpCharacIdx))
		{
			XMsg(L"[ExpCrt] Character Slot Selected:%d", m_nCurExpCharacIdx);
			m_nExpStatus = e_Exp_StartGame;
			CAutoEngine::SleepEngine(15000);
			break;
		}
		CAutoEngine::SleepEngine(3000);
	}
	break;
	case e_Exp_StartGame:
	{
		XMsg(L"[ExpCrt] Entered with selected character");
		g_GameLogin.StartMapleStoryGame();
		CAutoEngine::SleepEngine(12000);
		if(m_bExpCircuitFinished == TRUE)
			m_nExpStatus = e_Exp_Watch;
		else
			m_nExpStatus = e_Exp_WaitLogin;
	}
	break;
	case e_Exp_WaitLogin:
	{
		DWORD dwCurWorldId = g_GameMap.GetCurWorldID();
		XMsg(L"[ExpCrt] Cur World Id:%d", dwCurWorldId);
		if (dwCurWorldId != 0)
		{
			XMsg(L"[ExpCrt] Logined to Game, Start Expedition");
			m_nStatus = e_ExpeditionStatus_Decide;
			m_nExpStatus = e_Exp_Hunt;
			m_nExpModeStep = 0;
		}
		CAutoEngine::SleepEngine(5000);
	}
	break;
	case e_Exp_Hunt:
	{
		if (GetTickCount64() - g_dwSendCharacInfoTime > 7 * 1000)
		{
			g_ComUIManager.SendCharInfoToUI();
			g_dwSendCharacInfoTime = GetTickCount64();
		}

		if (OnProc() == Proc_Continue)
		{
			XMsg(L"[ExpCrt] Hunt Finished, Cur CharIdx%d->%d", m_nCurExpCharacIdx, m_nCurExpCharacIdx + 1);
			m_nExpStatus = e_Exp_Logout;
			m_nCurExpCharacIdx++;
		}
	}
	break;
	case e_Exp_Finish:
	{
		XMsg(L"[ExpCrt] Expedition Circuit finished, Enter as original character(%d)", m_nPrevLoginedCharacIdx);
		if (g_GameLogin.SelectLobbyCharacter(m_nPrevLoginedCharacIdx))
		{
			XMsg(L"[ExpCrt] Prev Character Slot Selected:%d", m_nPrevLoginedCharacIdx);
			m_nExpStatus = e_Exp_StartGame;
			m_bExpCircuitFinished = TRUE;
		}
	}
	break;
	}

	return Proc_Return;
}

BOOL CAutoExpedition::OnProc()
{
	BOOL bRet = Proc_Continue;
	static QWORD s_dwWaitStartTime = 0;
	static QWORD s_dwDungeonEnterTime = 0;
	static BOOL s_bCheckPartyMemCnt = FALSE;

	XMsg(L"CAutoExpedition:%d", m_nStatus);
	switch (m_nStatus)
	{
	case e_ExpeditionStatus_Decide:
	{

		if (g_ExpeditionDungeon.IsInDungeon() == FALSE && IsDie())
		{
			XMsg(L"[ExpeditionDungeon] Died outside, revive");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(5000);
			break;
		}

		if (g_ExpeditionDungeon.IsInDungeon() == TRUE)
		{
			/*if ((m_nEnterDungeonCount & m_nExpeditionStep) == 0)
				m_nEnterDungeonCount |= m_nExpeditionStep;*/

			if (g_ExpeditionDungeon.GetBossResultPopup() == TRUE || g_ExpeditionDungeon.IsDie())
			{
				XMsg(L"[ExpeditionDungeon] Hunt Finish or Died");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = e_ExpeditionStatus_Finish;
			}
			else
			{
				if (s_dwDungeonEnterTime == 0)
					s_dwDungeonEnterTime = GetTickCount64();
				/*
				if (GetTickCount64() - s_dwDungeonEnterTime < 3000)
				{
					XMsg(L"[ExpeditionDungeon] Move to left");

					g_Character.GoRight();
				}
				else if (GetTickCount64() - s_dwDungeonEnterTime < 5000)
				{
					XMsg(L"[ExpeditionDungeon] stop moving");
					g_Character.StopLeftRight(TRUE);
				}
				else if(GetTickCount64() - s_dwDungeonEnterTime > 8000 && GetTickCount64() - s_dwDungeonEnterTime < 2 * 60 * 1000)
				{
					XMsg(L"[ExpeditionDungeon] Use attack skill in dungeon");
					g_AutoSkill.UseAttackSkill(TRUE);
				}
				else */

				XMsg(L"[ExpeditionDungeon] DungeonParty Mem Count:%d", g_Party.GetPartyMemberCount());
				if (GetTickCount64() - s_dwDungeonEnterTime > 8000)
				{
					//if (s_bCheckPartyMemCnt == FALSE)
					{
						//s_bCheckPartyMemCnt = TRUE;
						if (g_Party.GetPartyMemberCount() < (int)g_SettingInfo.GetAdditional()->dwMinPartyMemberCnt)
						{
							XMsg(L"[ExpeditionDungeon] Exit Dungeon by party member lack(%d/%d)", g_Party.GetPartyMemberCount(), g_SettingInfo.GetAdditional()->dwMinPartyMemberCnt);
							g_ExpeditionDungeon.ExitDungeon();
							m_nStatus = e_ExpeditionStatus_Finish;
							CAutoEngine::SleepEngine(5000);
							break;
						}
					}
				}

				if (GetTickCount64() - s_dwDungeonEnterTime > 3 * 60 * 1000)
				{
					XMsg(L"[ExpeditionDungeon] Dungeon Timeout, finish dungeon");
					CAutoEngine::SleepEngine(1000);
					m_nStatus = e_ExpeditionStatus_Finish;
				}
				CAutoEngine::SleepEngine(3000);
			}
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			XMsg(L"[ExpeditionDungeon] PartyMatch Tooltip displayed");
			if (!g_dwPartyMatchStartTime)
				g_dwPartyMatchStartTime = GetTickCount64();
			if (GetTickCount64() - g_dwPartyMatchStartTime > 6 * 60 * 1000)
			{
				XMsg(L"[ExpeditionDungeon] Dungeon Party Timeout");
				m_nStatus = e_ExpeditionStatus_Finish;
				ClosePartyMatchToolTip();
				g_dwPartyMatchStartTime = 0;
				break;
			}

			if (g_Party.IsDungeonPartyLeader())
			{
				int nMemberCount = g_Party.GetDungeonPartyMemberCount();
				XMsg(L"[ExpeditionDungeon] Party Leader, Dungeon Party member count <%d>", nMemberCount);
				if (nMemberCount >= 8)
				{
					XMsg(L"[ExpeditionDungeon] Start Dungeon");
					g_ExpeditionDungeon.StartDungeonInPartyTooltip();
					CAutoEngine::SleepEngine(5000);
				}
				else
				{
					XMsg(L"[ExpeditionDungeon] Waiting Party member to join");
					CAutoEngine::SleepEngine(2000);
				}
			}
			else
			{
				XMsg(L"[ExpeditionDungeon] Party member, waiting to be started");
				CAutoEngine::SleepEngine(7000);
			}
		}
		else
		{
			s_bCheckPartyMemCnt = FALSE;
			/*if (m_nEnterDungeonCount & m_nExpeditionStep)
			{
				XMsg(L"[ExpeditionDungeon] Dungeon already finished");
				m_nStatus = e_ExpeditionStatus_Finish;
				break;
			}*/

			if (g_ExpeditionDungeon.IsWaitRoom())
			{
				XMsg(L"[ExpeditionDungeon] Exit wait room");
				g_ExpeditionDungeon.ExitWaitRoom();
				CAutoEngine::SleepEngine(3000);
				m_nStatus = e_ExpeditionStatus_Finish;
				break;
			}

			if (g_ExpeditionDungeon.IsOpenDungeon() == TRUE)
			{
				IsExpeditionOpenTime(m_nExpeditionStep);
				m_nStatus = e_ExpeditionStatus_SelDGType;
				//g_ExpeditionDungeon.EnterOnUp();
			}
			else
			{
				if (g_dwPartyMatchStartTime == 0)
				{
					XMsg(L"[ExpeditionDungeon] Open Dungeon Enter popup,DG Step:%d", m_nExpModeStep);
					g_ExpeditionDungeon.OpenDungeon();
				}
			}
			CAutoEngine::SleepEngine(4000);
		}
		break;
	}
	case e_ExpeditionStatus_SelDGType:
	{
		if (m_nExpModeStep >= 4)
		{
			XMsg(L"[ExpeditionDungeon] No Dungeon to do");
			m_nStatus = e_ExpeditionStatus_Finish;
			break;
		}

		if (g_SettingInfo.GetAdditional()->aryGoExpDungeon[m_nExpModeStep] == FALSE)
		{
			m_nExpModeStep++;
			XMsg(L"[ExpeditionDungeon] DG Step:%d Not Set to Go", m_nExpModeStep);
			break;
		}

		int nLevel = 0;
		if (m_nExpModeStep == 0 || m_nExpModeStep == 2)
			nLevel = 100;
		if (m_nExpModeStep == 1)
			nLevel = 110;
		if (m_nExpModeStep == 3)
			nLevel = 120;

		int nCurLevel = g_Character.GetPlayerLevel();
		if (nCurLevel < nLevel)
		{
			XMsg(L"[ExpeditionDungeon] DG Step:%d Level lack(%d/%d)", m_nExpModeStep, nCurLevel, nLevel);
			m_nExpModeStep++;
			break;
		}
		g_ExpeditionDungeon.SelectBoss(m_nExpModeStep);
		m_nStatus = e_ExpeditionStatus_SelMode;
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case e_ExpeditionStatus_SelMode:
	{
		int nDiff = 0;
		if (m_nExpModeStep == 0 || m_nExpModeStep == 1)
			nDiff = 1;
		if (m_nExpModeStep == 2 || m_nExpModeStep == 3)
			nDiff = 0;
		XMsg(L"[ExpeditionDungeon] Select Difficulty:%d", nDiff);
		g_ExpeditionDungeon.SelectMode(nDiff);
		CAutoEngine::SleepEngine(1000);
		m_nStatus = e_ExpeditionStatus_Enter;
	}
	break;
	case e_ExpeditionStatus_Enter:
	{
		BOOL bEnterable = g_ExpeditionDungeon.IsEnterAvailable();
		XMsg(L"[Expedition] Enterable:%d", bEnterable);
		if (bEnterable)
		{
			UINT_PTR dwBtn = g_ExpeditionDungeon.GetEnterButton();
			CUIButtonTouch(dwBtn);
			m_nStatus = e_ExpeditionStatus_Decide;
			CAutoEngine::SleepEngine(4000);
		}
		else
		{
			m_nStatus = e_ExpeditionStatus_Finish;
		}
	}
	break;
	case e_ExpeditionStatus_Finish:
	{
		g_dwPartyMatchStartTime = 0;
		s_dwDungeonEnterTime = 0;

		if (g_ExpeditionDungeon.GetBossResultPopup() == TRUE)
		{
			XMsg(L"[ExpeditionDungeon] Close Result popup");
			g_ExpeditionDungeon.ExitDungeon();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_ExpeditionDungeon.IsDie() == TRUE)
		{
			XMsg(L"[ExpeditionDungeon] Revive in dungeon");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_ExpeditionDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[ExpeditionDungeon] Exit dungeon");
			g_ExpeditionDungeon.ExitDungeon();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_ExpeditionDungeon.IsOpenDungeon() == TRUE)
		{
			XMsg(L"[ExpeditionDungeon] Close Expedition Enter popup");
			g_ExpeditionDungeon.CloseEnterPopup();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_ExpeditionDungeon.IsWaitRoom())
		{
			XMsg(L"[ExpeditionDungeon] Finish, Exit wait room");
			g_ExpeditionDungeon.ExitWaitRoom();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		XMsg(L"[ExpeditionDungeon] Dungeon completed(%d)", m_nExpModeStep);
		if (m_nExpModeStep >= 4)
		{
			XMsg(L"[ExpeditionDungeon] Dungeon All mode completed");
			m_nStatus = e_ExpeditionStatus_Decide;
			return Proc_Continue;
		}
		m_nExpModeStep++;
		//g_nHuntStatus = e_HuntStatus_Decide;
		//m_nEnterDungeonCount |= m_nExpeditionStep;
		//GetNetwork()->SendDungeonCount(e_SO_UI_ExpeditionDungeon, m_nEnterDungeonCount);
		m_nStatus = e_ExpeditionStatus_Decide;
		break;
	}
	default:
		break;
	}

	return Proc_Return;
}

