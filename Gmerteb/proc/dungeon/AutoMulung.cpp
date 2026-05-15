#include "stdafx.h"
#include "../../core/MulungDungeon.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/Party.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoMulung.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoMulung g_AutoMulung;

CAutoMulung::CAutoMulung()
{
	InitStatus(TRUE);
}

CAutoMulung::~CAutoMulung()
{
}

void CAutoMulung::InitStatus(BOOL bInitCount)
{
	m_nStatus = EMDDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
}

void CAutoMulung::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoMulung::IsEnterable(DWORD dwMulungCount)
{
	BOOL bIsEnter = FALSE;

	if (g_Character.GetCurLevel() < 105)
		return FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwMulungDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwMulungCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_MulungDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Mulung Dungeon] Mulung dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMulungCount == e_DungeonEnterType_Free)
	{
		if (g_MulungDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Mulung Dungeon] Mulung dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMulungCount == e_DungeonEnterType_All)
	{
		if (g_MulungDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Mulung Dungeon] Mulung dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	if (bIsEnter)
	{
		XMsg(L"[Mulung Dungeon] FreeTicketCount:%d TicketCount:%d", g_MulungDungeon.GetFreeTicketCount(), g_MulungDungeon.GetTicketCount());
	}

	return bIsEnter;
}

BOOL CAutoMulung::OnProc()
{
	BOOL bRet = Proc_Return;
	static BOOL bSetMaxTicket = FALSE;

	switch (m_nStatus)
	{
	case EMDDS_Decide:
	{
		if (g_MulungDungeon.IsInDungeon() == TRUE)
		{
			if (g_MulungDungeon.IsHuntFinish() == TRUE)
			{
				XMsg(L"[Mulung Dungeon] Hunt Finish.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EMDDS_Close;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(武陵道场)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else
		{
			/*_SendLog(L"[武陵副本] 檢查中"); */
			if (g_MulungDungeon.IsHuntFinish() == TRUE)
			{
				XMsg(L"[Mulung Dungeon] Close Result popup2.");
				g_MulungDungeon.ExitMulungDungeon();
				CAutoEngine::SleepEngine(4000);
				break;
			}

			if (g_MulungDungeon.IsDie() == TRUE)
			{
				XMsg(L"[Mulung Dungeon] Character Die.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EMDDS_Close;
			}
			if (IsEnterable(g_SettingInfo.GetDungeon()->dwMulungCount) && g_MulungDungeon.IsOpenEnterWindow())
			{
				XMsg(L"[Mulung Dungeon] Move Enter Dungeon.");
				g_AutoHunt.Stop();
				m_nStatus = EMDDS_EnterDungeon;
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Mulung) == FALSE)
			{
				XMsg(L"[Mulung Dungeon] Move Open Dungeon Window.");
				m_nStatus = EMDDS_OpenDungeon;
			}
			else
			{
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EMDDS_OpenDungeon:
	{
		XMsg(L"[Mulung Dungeon] EMDDS_OpenDungeon");

		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(5)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_MulungDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Mulung Dungeon] Open Mulung Dungeon.");
			g_MulungDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(2000);
		}
		m_nStatus = EMDDS_Decide;
		break;
	}
	case EMDDS_EnterDungeon:
	{
		XMsg(L"[Mulung Dungeon] EMDDS_EnterDungeon");
		if (IsDie())
		{
			XMsg(L"[Mulung Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		/*else if (g_GameActor.IsInTown() == FALSE || IsInAnyDungeon() == TRUE)
		{
			XMsg(L"[Mulung Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
			break;
		}*/
		else if (g_Party.IsInParty())
		{
			_SendLog(L"退出隊伍(12)");
			g_Party.LeaveParty();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		else if (g_MulungDungeon.GetMulungDojoEnterPopupNew())
		{
			XMsg(L"[Mulung Dungeon] Enter Mulung Dungeon.");
			if (bSetMaxTicket == FALSE)
			{
				XMsg(L"[Mulung Dungeon] Set Max ticket");
				bSetMaxTicket = TRUE;
				g_MulungDungeon.OnMaxTicket();
				break;
			}
			else
				g_MulungDungeon.EnterDungeon();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_MulungDungeon.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[Mulung Dungeon] Open MulungDojo Enter popup New");
			g_MulungDungeon.OpenMulungDojoEnterPopupNew();
			bSetMaxTicket = FALSE;
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_dwEnterCount++;
		g_ComUIManager.SendDungeonCount(e_SO_UI_MulungCount, m_dwEnterCount);
		m_nStatus = EMDDS_Decide;
		break;
	}
	case EMDDS_Close:
	{
		XMsg(L"[Mulung Dungeon] EMDDS_Close");
		if (g_MulungDungeon.IsHuntFinish() == TRUE)
		{
			XMsg(L"[Mulung Dungeon] Close Result popup.");
			g_MulungDungeon.ExitMulungDungeon();
			CAutoEngine::SleepEngine(3000);
			//g_MulungDungeon.CloseResult();
			break;
		}
		m_nStatus = EMDDS_Exit;
		break;
	}
	case EMDDS_Exit:
	{
		XMsg(L"[Mulung Dungeon] EMDDS_Exit");
		/*if (g_MulungDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[Mulung Dungeon] Exit Dungeon. Go to Field.");
			g_MulungDungeon.ExitDungeon();
		}
		else */
		if(g_MulungDungeon.IsOpenEnterWindow())
		{
			XMsg(L"[Mulung Dungeon] Close mulung panel");
			g_MulungDungeon.CloseMulungDungeon();
		}
		else
			m_nStatus = EMDDS_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}