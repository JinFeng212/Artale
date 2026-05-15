#include "stdafx.h"
#include "../../core/DimensionInvade.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/Party.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoDimension.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoDimension g_AutoDimension;

CAutoDimension::CAutoDimension()
{
	InitStatus();
}

CAutoDimension::~CAutoDimension()
{
}

void CAutoDimension::InitStatus()
{
	m_nStatus = EDIS_Decide;
	m_dwEnterCount = 0;
}

BOOL CAutoDimension::IsEnterable(DWORD dwDimensionCount)
{
	BOOL bIsEnter = FALSE;
	/*if (m_bEnterDungeon)
		return FALSE;*/
	/*if (g_DimensionInvade.GetTicketCount() == 0)
		return FALSE;*/

	if (g_Character.GetCurLevel() < 130)
		return FALSE;

	/*if (IsTimeOver(g_SettingInfo.GetDungeon()->dwMTowerDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == TRUE)
		return TRUE;*/

	if (dwDimensionCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_DimensionInvade.GetTicketCount() > 0)
		{
			XMsg(L"[DimensionInvade] dungeon Enterable(Once)");
			bIsEnter = TRUE;
		}
	}
	else if (dwDimensionCount == e_DungeonEnterType_Free)
	{
		if (g_DimensionInvade.GetFreeTicketCount() > 0)
		{
			XMsg(L"[DimensionInvade] Dungeon Enterable(Free)");
			bIsEnter = TRUE;
		}
	}
	else if (dwDimensionCount == e_DungeonEnterType_All)
	{
		if (g_DimensionInvade.GetTicketCount() > 0)
		{
			XMsg(L"[DimensionInvade] dungeon Enterable(All)");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

void CAutoDimension::SetEnteredDungeon(int nCount)
{
	m_dwEnterCount = nCount;
}

BOOL CAutoDimension::OnProc()
{
	BOOL bRet = Proc_Return;
	static QWORD s_dwWaitStartTime = 0;

	switch (m_nStatus)
	{
	case EDIS_Decide:
	{
		static QWORD s_dwDungeonEnterTime = 0;
		BOOL bIsInDungeon = g_DimensionInvade.IsInDungeon();
		XMsg(L"Is in Dimension Invade:%d, CDungeon::GetDungeonType():%d", bIsInDungeon, CDungeon::GetDungeonType());
		if (bIsInDungeon == TRUE)
		{
			if (g_DimensionInvade.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[DimensionInvade] Close Dimension Invade Enter popup");
				g_DimensionInvade.CloseDungeon();
				CAutoEngine::SleepEngine(2000);
				break;
			}
			if (g_DimensionInvade.IsOpenQuickContents())
			{
				XMsg(L"[DimensionInvade] Close Quick Contents in Dungeon");
				g_Dungeon.CloseQuickContents();
				CAutoEngine::SleepEngine(1000);
				break;
			}

			/*if (m_bEnterDungeon == FALSE)
				m_bEnterDungeon = TRUE;*/
			if (s_dwDungeonEnterTime == 0)
				s_dwDungeonEnterTime = GetTickCount64();

			if (g_DimensionInvade.IsHuntFinish() == TRUE /*|| g_DimensionInvade.IsDie() || GetTickCount64() - s_dwDungeonEnterTime > 7 * 60 * 1000*/)
			{
				XMsg(L"[DimensionInvade] Hunt Finish");
				CAutoEngine::SleepEngine(1000);
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_DimensionInvade, m_dwEnterCount);
				m_nStatus = EDIS_Finish;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(次元入侵)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}

				if (g_DimensionInvade.GetMultipleUseTicketPopup())
				{
					XMsg(L"[DimensionInvade] Multiple Use Ticket popup opened, Close");
					g_DimensionInvade.CancelMultipleUseTicket();
					break;
				}

				if (g_DimensionInvade.IsOpenEnterWindow() == TRUE)
				{
					XMsg(L"[DimensionInvade] Close Dimension Invade Enter popup2");
					g_DimensionInvade.CloseDungeon();
				}
			}
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			XMsg(L"[DimensionInvade] PartyMatch Tooltip displayed");
			s_dwDungeonEnterTime = 0;
			if (g_Party.IsDungeonPartyLeader())
			{
				int nMemberCount = g_Party.GetDungeonPartyMemberCount();
				XMsg(L"[DimensionInvade] Party Leader, Dungeon Party member count <%d>", nMemberCount);
				if (nMemberCount >= 3)
				{
					XMsg(L"[DimensionInvade] Start Dungeon");
					g_DimensionInvade.StartDungeonInPartyTooltip();
					CAutoEngine::SleepEngine(10000);
				}
				else
				{
					XMsg(L"[DimensionInvade] Waiting Party member to join");
					CAutoEngine::SleepEngine(1000);
				}
			}
			else
			{
				XMsg(L"[DimensionInvade] Party member, waiting to be started");
				CAutoEngine::SleepEngine(6000);
			}
		}
		else
		{
			s_dwDungeonEnterTime = 0;
			if (/*m_bEnterDungeon || */(g_DimensionInvade.GetTicketCount() == 0 && g_DimensionInvade.GetInvenTicketCoiunt() == 0))
			{
				XMsg(L"[DimensionInvade] Dungeon already finished(%d,%d,%d)", m_dwEnterCount, g_DimensionInvade.GetTicketCount(), g_DimensionInvade.GetInvenTicketCoiunt());
				m_nStatus = EDIS_Finish;
				break;
			}

			if (g_DimensionInvade.GetMultipleUseTicketPopup())
			{
				XMsg(L"[DimensionInvade] Multiple Use Ticket popup opened");
				m_nStatus = EDIS_MultiUseTicket;
				break;
			}
			else if (g_DimensionInvade.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[DimensionInvade] Quick Enter in Enter popup");
				if (g_Party.IsInParty())
				{
					XMsg(L"[DimensionInvade] Character is in party, leave party first");
					_SendLog(L"退出隊伍(6)");
					g_Party.LeaveParty();
					CAutoEngine::SleepEngine(1000);
					break;
				}
				g_DimensionInvade.OnQuickEnter();
				CAutoEngine::SleepEngine(5000);
			}
			else
			{
				if (IsInAnyDungeon())
				{
					_SendLog(L"逃脱副本(3)");
					g_Dungeon.ExitDungeonEx();
					CAutoEngine::SleepEngine(2000);
					break;
				}

				XMsg(L"[DimensionInvade] Open Dungeon Enter popup");
				g_DimensionInvade.OpenDungeon();
			}
			CAutoEngine::SleepEngine(2000);
		}
		break;
	}
	case EDIS_MultiUseTicket:
	{
		if (g_DimensionInvade.GetMultipleUseTicketPopup())
		{
			if (g_bUseMaxDungeonTicket == FALSE || g_DimensionInvade.IsMultipleTicketSet())
			{
				XMsg(L"[DimensionInvade] Multiple ticket is set");
				g_DimensionInvade.ConfirmMultipleTicketUse();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			if (g_bUseMaxDungeonTicket)
			{
				XMsg(L"[DimensionInvade] Add ticket");
				g_DimensionInvade.AddMultipleUseTicket();
				CAutoEngine::SleepEngine(1000);
			}
			break;
		}
		else
		{
			XMsg(L"[DimensionInvade] Multiple ticket use popup closed");
			CAutoEngine::SleepEngine(15000);
			m_nStatus = EDIS_Decide;
		}
	}
	break;
	case EDIS_Finish:
	{
		if (g_DimensionInvade.IsHuntFinish() == TRUE)
		{
			XMsg(L"[DimensionInvade] Close Result popup");
			g_DimensionInvade.ExitDungeon(TRUE);
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_DimensionInvade.IsDie() == TRUE)
		{
			XMsg(L"[DimensionInvade] Revive in dungeon");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_DimensionInvade.IsInDungeon() == TRUE)
		{
			XMsg(L"[DimensionInvade] Exit dungeon");
			g_DimensionInvade.ExitDungeon();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_DimensionInvade.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[DimensionInvade] Close Dimension Invade Enter popup");
			g_DimensionInvade.CloseDungeon();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_DimensionInvade.GetFreeTicketCount() == 0 && g_DimensionInvade.GetInvenTicketCoiunt() == 0)
		{
			XMsg(L"[DimensionInvade] Dungeon completed, move to next status");
			g_nHuntStatus = e_HuntStatus_Decide;
			g_ComUIManager.SendDungeonCount(e_SO_UI_DimensionInvade, m_dwEnterCount);
		}
		m_nStatus = EDIS_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}