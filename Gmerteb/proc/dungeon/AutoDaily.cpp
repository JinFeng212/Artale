#include "stdafx.h"
#include "../../core/DailyDungeon.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoDaily.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoDaily g_AutoDaily;

CAutoDaily::CAutoDaily()
{
	InitStatus(TRUE);
}

CAutoDaily::~CAutoDaily()
{
}

void CAutoDaily::InitStatus(BOOL bInitCount)
{
	m_nStatus = EDDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
}

void CAutoDaily::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoDaily::IsEnterable(DWORD dwDailyCount)
{
	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwDailyDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	DWORD dwCurDay = GetCurrentDayOfWeek(g_SettingInfo.GetMajor()->dwContinent);
	XMsg(L"Current Day of Week:%d, %d", g_SettingInfo.GetDungeon()->dwDailyWeekEnd, dwCurDay);
	DWORD dwWeek = g_SettingInfo.GetDungeon()->dwDailyWeekEnd;
	if (dwWeek != e_Day_All && dwWeek != dwCurDay)
		return FALSE;

	if (dwDailyCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_DailyDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Daily Dungeon] Daily dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwDailyCount == e_DungeonEnterType_Free)
	{
		if (g_DailyDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Daily Dungeon] Daily dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwDailyCount == e_DungeonEnterType_Num || dwDailyCount == e_DungeonEnterType_All)
	{
		if (g_DailyDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Daily Dungeon] Daily dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	if (bIsEnter == FALSE && dwDailyCount == e_DungeonEnterType_Num && g_Character.GetCharacStarForce() >= 160)
	{
		int nFreeChaosTicket = g_DailyDungeon._GetFreeTicketCount(e_Ticket_DailyDungeonChaos);
		int nInvenChaosTicket = g_DailyDungeon._GetInvenTicketCoiunt(e_Ticket_DailyDungeonChaos);
		XMsg(L"[Daily Dungeon] Daily ChaosDungeon dungeon Check Enterable (%d,%d) Starforce Level:%d", nFreeChaosTicket, nInvenChaosTicket, g_Character.GetCharacStarForce());
		bIsEnter = (nFreeChaosTicket + nInvenChaosTicket) > 0;
	}

	return bIsEnter;
}

BOOL CAutoDaily::OnProc()
{
	BOOL bRet = Proc_Return;
	static BOOL bCheckOrgBoss = FALSE;
	static BOOL bUsedMaxTicket = FALSE;
	static BOOL s_bEnterConfirmed = FALSE;

	switch (m_nStatus)
	{
	case EDDS_Decide:
	{
		if (g_DailyDungeon.IsInDungeon() == TRUE)
		{
			s_bEnterConfirmed = FALSE;
			bCheckOrgBoss = FALSE;
			if (m_bEnterDungeon == FALSE)
			{
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_DailyCount, m_dwEnterCount);
			}

			if (g_DailyDungeon.IsHuntFinish() == TRUE || g_DailyDungeon.IsDie() == TRUE || g_DailyDungeon.IsFailDungeon() == TRUE)
			{
				XMsg(L"[Daily Dungeon] Dungeon Finish or character died.(%d)(%d)(%d)", g_DailyDungeon.IsHuntFinish(), g_DailyDungeon.IsDie(), g_DailyDungeon.IsFailDungeon());
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EDDS_Finish;
			}
			else
			{
				if(IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(每日地下城)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else
		{
			if (m_bEnterDungeon)
			{
				XMsg(L"[Daily Dungeon] Dungeon already finisehd");
				g_nHuntStatus = e_HuntStatus_Decide;
				bCheckOrgBoss = FALSE;
				bRet = Proc_Continue;
			}

			m_bEnterDungeon = FALSE;
			/*_SendLog(L"[每日地下城] 檢查中");*/

			if (g_DailyDungeon.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[Daily Dungeon] Move Enter Dungeon.");
				g_AutoHunt.Stop();
				m_nStatus = EDDS_SetBoss;
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Daily) == FALSE)
			{
				XMsg(L"[Daily Dungeon] Move Open Dungeon Window.");
				m_nStatus = EDDS_Open;
			}
			else
			{
				XMsg(L"[Daily Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EDDS_Open:
	{
		XMsg(L"[Daily Dungeon] EDDS_Open");

		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(2)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_DailyDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Daily Dungeon] Open Daily Dungeon.");
			g_DailyDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EDDS_Decide;
		break;
	}
	case EDDS_SetBoss:
	{
		XMsg(L"[Daily Dungeon] EDDS_SetBoss");

		if (g_Party.IsInParty())
		{
			XMsg(L"[Daily Dungeon] Leave party first");
			_SendLog(L"退出隊伍(5)");
			g_Party.LeaveParty();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		if (g_DailyDungeon.IsOpenEnterWindow() == TRUE)
		{
			/*if (bCheckOrgBoss == TRUE)
			{
				DWORD dwDayOfWeek = GetCurrentDayOfWeek(g_SettingInfo.GetMajor()->dwContinent);
				//g_DailyDungeon.SetBoss(nType);
				XMsg(L"[Daily Dungeon] WeekEnd Setting [%d], DailyType [%d]", g_SettingInfo.GetDungeon()->dwDailyWeekEnd, nType);
			}
			else
				XMsg(L"[Daily Dungeon] Try to enter current daily dungeon");*/
			if (g_SettingInfo.GetDungeon()->dwDailyDifficulty != e_DailyDifficulty_Default)
			{
				if (g_DailyDungeon.GetTicketCount() > 0 && g_SettingInfo.GetDungeon()->dwDailyDifficulty < e_DailyDifficulty_Hell)
				{
					XMsg(L"[Daily Dungeon] Normal Dungeon, select difficulty:%d", g_SettingInfo.GetDungeon()->dwDailyDifficulty + 2);
					g_DailyDungeon.SetDifficulty(g_SettingInfo.GetDungeon()->dwDailyDifficulty + 2);
				}
				else
				{
					XMsg(L"[Daily Dungeon] Chaos Dungeon, select chaos difficulty");
					g_DailyDungeon.SetDifficulty(5);
				}
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				if (g_Character.GetCharacStarForce() >= 160)
				{
					int nFreeChaosTicket = g_DailyDungeon._GetFreeTicketCount(e_Ticket_DailyDungeonChaos);
					int nInvenChaosTicket = g_DailyDungeon._GetInvenTicketCoiunt(e_Ticket_DailyDungeonChaos);
					int nChaosTicket = nFreeChaosTicket + nInvenChaosTicket;
					if (nChaosTicket == 0)
					{
						XMsg(L"[Daily Dungeon] Chaos Dungeon, select hard difficulty");
						g_DailyDungeon.SetDifficulty(4);
					}
				}
			}
		}
		m_nStatus = EDDS_Enter;
		bUsedMaxTicket = FALSE;
		break;
	}
	case EDDS_Enter:
	{
		XMsg(L"[Daily Dungeon] EDDS_Enter");

		if (bCheckOrgBoss == FALSE)
		{
			bCheckOrgBoss = TRUE;
			if (g_DailyDungeon.IsDailyDungeonEnterable() == FALSE)
			{
				XMsg(L"[Daily Dungeon] Current boss not enterable");
				m_nStatus = EDDS_SetBoss;
				break;
			}
		}

		// 0x44075C0
		// public DailyDungeon.EnterConfirmTicketSelect EnterConfirmTicketSelectPopup;
		// 0x440614C
		if (g_DailyDungeon.GetEnterConfirmTicketMaxBtn())
		{
			if (g_bUseMaxDungeonTicket == FALSE || bUsedMaxTicket == TRUE)
			{
				XMsg(L"[Daily Dungeon] Multiple ticket is set");
				g_DailyDungeon.ConfirmTicketPopup();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			if (g_bUseMaxDungeonTicket)
			{
				XMsg(L"[Daily Dungeon] Confirm Multiple use ticket");
				g_DailyDungeon.SetTicketMax();
				bUsedMaxTicket = TRUE;
				CAutoEngine::SleepEngine(1000);
			}
			break;
		}

		if (IsDie())
		{
			XMsg(L"[Daily Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Daily Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else if (g_DailyDungeon.IsInDungeon() == FALSE)
		{
			if (s_bEnterConfirmed == TRUE)
			{
				XMsg(L"[Daily Dungeon] Confirm other day confirm popup");
				g_DailyDungeon.EnterConfirm();
				CAutoEngine::SleepEngine(3000);
				s_bEnterConfirmed = FALSE;
			}
			else
			{
				XMsg(L"[Daily Dungeon] Try to enter daily dungeon");
				g_DailyDungeon.EnterDungeon();
				CAutoEngine::SleepEngine(2000);
				s_bEnterConfirmed = TRUE;
				break;
			}
		}
		m_nStatus = EDDS_Decide;
		break;
	}
	case EDDS_Retry:
	{
		XMsg(L"[Daily Dungeon] EDDS_Retry");
		if (g_DailyDungeon.IsHuntFinish() == TRUE || g_DailyDungeon.IsDie() == TRUE)
		{
			XMsg(L"[Daily Dungeon] Retry Dungeon.");
			g_DailyDungeon.Retry();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EDDS_Decide;
		break;
	}
	case EDDS_Finish:
	{
		XMsg(L"[Daily Dungeon] EDDS_Finish");
		if (g_DailyDungeon.IsHuntFinish() == TRUE || g_DailyDungeon.IsDie() == TRUE || g_DailyDungeon.IsFailDungeon() == TRUE)
		{
			XMsg(L"[Daily Dungeon] Exit Dungeon.");
			g_DailyDungeon.Finish();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EDDS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}