#include "stdafx.h"
#include "../../core/MonsterDungeon.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoMonster.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoMonster g_AutoMonster;

CAutoMonster::CAutoMonster()
{
	InitStatus(TRUE);
}

CAutoMonster::~CAutoMonster()
{
}

void CAutoMonster::InitStatus(BOOL bInitCount)
{
	m_nStatus = EMHS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
}

void CAutoMonster::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoMonster::IsEnterable(DWORD dwMonsterCount)
{
	return FALSE;

	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwMonsterDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwMonsterCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_MonsterDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Monster Dungeon] Monster dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMonsterCount == e_DungeonEnterType_Free)
	{
		if (g_MonsterDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Monster Dungeon] Monster dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMonsterCount == e_DungeonEnterType_All)
	{
		if (g_MonsterDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Monster Dungeon] Monster dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoMonster::OnProc()
{
	BOOL bRet = Proc_Return;
	static QWORD s_dwWaitStartTime = 0;

	switch (m_nStatus)
	{
	case EMHS_Decide:
	{
		if (g_MonsterDungeon.IsInDungeon() == TRUE)
		{
			if (m_bEnterDungeon == FALSE)
			{
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_MonsterCount, m_dwEnterCount);
				m_bEnterDungeon = TRUE;
			}

			if (g_MonsterDungeon.IsHuntFinish() == TRUE)
			{
				XMsg(L"[Monster Dungeon] Hunt Finish.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EMHS_CloseReport;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(怪物狩獵團)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else if (g_MonsterDungeon.IsWaitRoom() == TRUE)
		{
			if (!s_dwWaitStartTime)
				s_dwWaitStartTime = GetTickCount64();
			m_bEnterDungeon = FALSE;
			if (g_MonsterDungeon.IsMasterWaitRoom() == TRUE)
			{
				DWORD dwMemberCount = g_MonsterDungeon.WaitRoomUserCount();
				if (dwMemberCount >= g_SettingInfo.GetDungeon()->dwMonsterPerson || GetTickCount64() - s_dwWaitStartTime > 30 * 1000)
				{
					XMsg(L"[Monster Dungeon] Party Member [%d]. Enter Dungeon.", dwMemberCount);
					CAutoEngine::SleepEngine(500);
					m_nStatus = EMHS_EnterDungeon;
				}
				else
				{
					XMsg(L"[Monster Dungeon] I am party header. member lack. wait.");
				}
			}
			else
			{
				XMsg(L"[Monster Dungeon] I am party member. Waitting enter dungeon.");
			}
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Enter to waitroom from PartyMatchToolTip");
			s_dwWaitStartTime = 0;
			ParthMatchToolTipTryStart();
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			m_bEnterDungeon = FALSE;
			/*_SendLog(L"[迷你副本] 檢查中"); */

			if (g_Schedule.IsFinishHuntArea(e_HuntArea_Monster) == FALSE)
			{
				if (g_MonsterDungeon.IsOpenEnterWindow() == TRUE)
				{
					g_AutoHunt.Stop();
					XMsg(L"[Monster Dungeon] Move Enter Wait Room.");
					m_nStatus = EMHS_EnterWaitRoom;
				}
				else
				{
					XMsg(L"[Monster Dungeon] Move Open Dungeon Window.");
					m_nStatus = EMHS_OpenDungeon;
				}
			}
			else 
			{
				if (g_MonsterDungeon.IsOpenEnterWindow() == TRUE)
				{
					XMsg(L"[Monster Dungeon] Move Close Dungeon Window.");
					m_nStatus = EMHS_CloseDungeon;
				}
				else
				{
					g_nHuntStatus = e_HuntStatus_Decide;
					bRet = Proc_Continue;
				}
			}
		}
		break;
	}
	case EMHS_OpenDungeon:
	{
		XMsg(L"[Monster Dungeon] EMHS_OpenDungeon");
		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(4)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_MonsterDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Monster Dungeon] Open Monster Dungeon.");
			g_MonsterDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMHS_Decide;
		break;
	}
	case EMHS_CloseDungeon:
	{
		XMsg(L"[Monster Dungeon] EMHS_CloseDungeon");
		if (g_MonsterDungeon.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Close Monster Dungeon.");
			g_MonsterDungeon.CloseDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMHS_Decide;
		break;
	}
	case EMHS_EnterWaitRoom:
	{
		XMsg(L"[Monster Dungeon] EMHS_EnterWaitRoom");
		if (IsDie())
		{
			XMsg(L"[Monster Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Monster Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else if (IsOpenPartyMatchToolTip())
		{
			XMsg(L"[Monster Dungeon] Try to enter from MatchToolTip");
			ParthMatchToolTipTryStart();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_MonsterDungeon.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Enter Wait Room.");
			g_MonsterDungeon.EnterWaitRoom();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMHS_Decide;
		break;
	}
	case EMHS_EnterDungeon:
	{
		XMsg(L"[Monster Dungeon] ENPS_EnterDungeon");
		if (g_MonsterDungeon.IsWaitRoom() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Start Dungeon in wait room.");
			g_MonsterDungeon.StartDungeonInWaitRoom();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMHS_Decide;
		break;
	}
	case EMHS_Revive:
	{
		XMsg(L"[Monster Dungeon] EMHS_Revive.");
		ReviveReturnSend();
		CAutoEngine::SleepEngine(1000);
		m_nStatus = EMHS_Decide;
		break;
	}
	case EMHS_CloseReport:
	{
		XMsg(L"[Monster Dungeon] EMHS_CloseReport.");
		if (g_MonsterDungeon.IsHuntFinish() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Close Report.");
			g_MonsterDungeon.CloseResult();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMHS_Finish;
		break;
	}
	case EMHS_Finish:
	{
		XMsg(L"[Monster Dungeon] EMHS_Finish.");
		if (g_MonsterDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[Monster Dungeon] Go out dungeon.");
			g_MonsterDungeon.ExitDungeon();
			CAutoEngine::SleepEngine(2000);
		}
		m_nStatus = EMHS_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}