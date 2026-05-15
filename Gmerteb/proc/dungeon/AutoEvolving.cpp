#include "stdafx.h"
#include "../../core/EvolvingSystem.h"
#include "../../core/general.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoEvolving.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../../core/Character.h"
#include "../AutoMap.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoEvolving g_AutoEvolving;

CAutoEvolving::CAutoEvolving()
{
	InitStatus(TRUE);
}

CAutoEvolving::~CAutoEvolving()
{
}

void CAutoEvolving::InitStatus(BOOL bInitCount)
{
	m_nStatus = EESS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
}

void CAutoEvolving::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoEvolving::IsEnterable(DWORD dwEvolvingCount)
{
	BOOL bIsEnter = FALSE;

	if (g_Character.GetCurLevel() < 110)
		return bIsEnter;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwEvolvingDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwEvolvingCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_EvolvingSystem.GetTicketCount() > 0)
		{
			XMsg(L"[Evolving System] Evolving System Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEvolvingCount == e_DungeonEnterType_Free)
	{
		if (g_EvolvingSystem.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Evolving System] Evolving System Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEvolvingCount == e_DungeonEnterType_All)
	{
		if (g_EvolvingSystem.GetTicketCount() > 0)
		{
			XMsg(L"[Evolving System] Evolving System Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoEvolving::OnProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nStatus)
	{
	case EESS_Decide:
	{
		if (g_EvolvingSystem.IsDie() == TRUE)
		{
			XMsg(L"[Evolving System] Character Died");
			CAutoEngine::SleepEngine(1000);
			m_nStatus = EESS_Close;
			break;
		}

		static QWORD s_dwDungeonEnterTime = 0;
		if (g_EvolvingSystem.IsInDungeon() == TRUE)
		{
			if (s_dwDungeonEnterTime == 0)
				s_dwDungeonEnterTime = GetTickCount64();

			if (g_EvolvingSystem.IsHuntFinish() == TRUE || GetTickCount64() - s_dwDungeonEnterTime > 6 * 60 * 1000)
			{
				XMsg(L"[Evolving System] Hunt Finish.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EESS_Close;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(進化系統)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else
		{
			/*g_AutoHunt.Stop(TRUE);
			_SendLog(L"[進化系統] 檢查中");*/

			s_dwDungeonEnterTime = 0;
			if (IsEnterable(g_SettingInfo.GetDungeon()->dwEvolvingCount))
			{
				if (g_EvolvingSystem.IsOpenEnterWindow())
				{
					XMsg(L"[Evolving System] Move Enter Dungeon.");
					g_AutoHunt.Stop();
					m_nStatus = EESS_EnterDungeon;
					break;
				}
				else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Evolving) == FALSE)
				{
					XMsg(L"[Evolving System] Move Open Dungeon Window.");
					m_nStatus = EESS_OpenDungeon;
					break;
				}
			}

			g_nHuntStatus = e_HuntStatus_Decide;
			bRet = Proc_Continue;
		}
		break;
	}
	case EESS_OpenDungeon:
	{
		XMsg(L"[Evolving System] EESS_OpenDungeon");
		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(4)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_EvolvingSystem.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Evolving System] Open Evolving System");
			g_EvolvingSystem.OpenDungeon();
			CAutoEngine::SleepEngine(2000);
		}
		else
			m_nStatus = EESS_Decide;
		break;
	}
	case EESS_EnterDungeon:
	{
		XMsg(L"[Evolving System] EESS_EnterDungeon");

		if (g_EvolvingSystem.IsInDungeon())
		{
			m_dwEnterCount++;
			g_ComUIManager.SendDungeonCount(e_SO_UI_EvolvingCount, m_dwEnterCount);
			m_nStatus = EESS_Decide;
			break;
		}

		if (IsDie())
		{
			XMsg(L"[Evolving System] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else if (g_Party.IsInParty())
		{
			XMsg(L"[Evolving System] Leave party first");
			_SendLog(L"退出隊伍(9)");
			g_Party.LeaveParty();
			CAutoEngine::SleepEngine(1500);
			break;
		}
		else if (g_EvolvingSystem.GetEvolvingSystemEnterPopup())
		{
			XMsg(L"[Evolving System] Enter Evolving System");
			g_EvolvingSystem.EnterDungeon(0, 0, 0, 0);
			CAutoEngine::SleepEngine(5000);
			break;
		}
		else if (g_EvolvingSystem.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[Evolving System] Open Evolving Enter popup");
			g_EvolvingSystem.OpenEnterPopup();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else
		{
			XMsg(L"[Evolving System] Open Evolving Enter popup");
			g_EvolvingSystem.OpenDungeon();
			CAutoEngine::SleepEngine(2000);
			break;
		}
	}
	case EESS_Close:
	{
		XMsg(L"[Evolving System] EESS_Close");
		if (g_EvolvingSystem.IsHuntFinish() == TRUE)
		{
			XMsg(L"[Evolving System] Close Result popup.");
			CAutoEngine::SleepEngine(1000);
			g_EvolvingSystem.ExitDungeon();
		}
		m_nStatus = EESS_Exit;
		break;
	}
	case EESS_Exit:
	{
		XMsg(L"[Evolving System] EESS_Exit");
		if (g_EvolvingSystem.IsInDungeon() == TRUE)
		{
			XMsg(L"[Evolving System] Exit Dungeon. Go to Field.");
			g_EvolvingSystem.ExitDungeon();
		}
		else if (g_EvolvingSystem.IsOpenEnterWindow())
		{
			XMsg(L"[Mulung Dungeon] Close mulung panel");
			g_EvolvingSystem.CloseDungeon();
		}
		else
			m_nStatus = EESS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}
