#include "stdafx.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../../core/MTowerDungeon.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoMTower.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"

CAutoMTower g_AutoMTower;

CAutoMTower::CAutoMTower()
{
	InitStatus(TRUE);
}

CAutoMTower::~CAutoMTower()
{
}

void CAutoMTower::InitStatus(BOOL bInitCount)
{
	m_nStatus = EMTDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
}

void CAutoMTower::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoMTower::IsEnterable(DWORD dwMTowerCount)
{
	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwMTowerDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	/*if (dwMTowerCount == e_DungeonEnterType_One)
	{*/
		if (m_dwEnterCount < 1/* && g_MTowerDungeon.GetTicketCount() > 0*/)
		{
			XMsg(L"[MTower Dungeon] MTower dungeon Enterable(Once)");
			bIsEnter = TRUE;
		}
	/*}
	else if (dwMTowerCount == e_DungeonEnterType_Free)
	{
		if (g_MTowerDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[MTower Dungeon] MTower dungeon Enterable(Free)");
			bIsEnter = TRUE;
		}
	}
	else if (dwMTowerCount == e_DungeonEnterType_All)
	{
		if (g_MTowerDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[MTower Dungeon] MTower dungeon Enterable(All)");
			bIsEnter = TRUE;
		}
	}*/

	return bIsEnter;
}

BOOL CAutoMTower::OnProc()
{
	BOOL bRet = Proc_Return;
#if 0
	switch (m_nStatus)
	{
	case EMTDS_Decide:
	{
		if (g_MTowerDungeon.IsInDungeon() == TRUE)
		{
			if (m_bEnterDungeon == FALSE)
			{
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				GetNetwork()->SendDungeonCount(e_SO_UI_MTowerCount, m_dwEnterCount);
			}

			if (g_MTowerDungeon.IsHuntFinish() == TRUE || g_MTowerDungeon.IsDie() == TRUE)
			{
				XMsg(L"[MTower Dungeon] Dungeon Finish or character died.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EMTDS_Finish;
			}
			else
			{
				g_AutoHunt.Start(e_HuntType_Free);
				bRet = Proc_Continue;
			}
		}
		else
		{
			m_bEnterDungeon = FALSE;
			_SendLog(L"[M塔副本] 檢查中");

			if (m_dwEnterCount == 0 && g_MTowerDungeon.IsOpenEnterWindow() == TRUE)
			{
				if (g_MTowerDungeon.IsEnterableState() == TRUE)
				{
					XMsg(L"[MTower Dungeon] Move Enter Dungeon.");
					m_nStatus = EMTDS_Enter;
				}
				else
				{
					XMsg(L"[MTower Dungeon] Move Enter not enterable");
					m_dwEnterCount++;
					GetNetwork()->SendDungeonCount(e_SO_UI_MTowerCount, m_dwEnterCount);
					g_MTowerDungeon.CloseDungeon();
					CAutoEngine::SleepEngine(1000);
				}
				break;
			}
			
			if (m_dwEnterCount == 0 && g_Schedule.IsFinishHuntArea(e_HuntArea_MTower) == FALSE)
			{
				XMsg(L"[MTower Dungeon] Move Open Dungeon Window.");
				m_nStatus = EMTDS_Open;
			}
			else
			{
				XMsg(L"[MTower Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EMTDS_Open:
	{
		XMsg(L"[MTower Dungeon] EMTDS_Open");
		if (g_MTowerDungeon.IsOpenEnterWindow() == FALSE)
		{
			if (g_MTowerDungeon.IsOpenQuickContents())
			{
				XMsg(L"[MTower Dungeon] Open MTower Dungeon");
				g_MTowerDungeon.OpenDungeon();
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[MTower Dungeon] Open Quick Contents");
				g_MTowerDungeon.OpenQuickContents();
				CAutoEngine::SleepEngine(1000);
			}
			break;
		}
		m_nStatus = EMTDS_Decide;
		break;
	}
	case EMTDS_Enter:
	{
		XMsg(L"[MTower Dungeon] EMTDS_Enter");
		if (IsDie())
		{
			XMsg(L"[MTower Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Daily Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else if (g_MTowerDungeon.IsInDungeon() == FALSE)
		{
			XMsg(L"[MTower Dungeon] Enter MTower ");
			g_MTowerDungeon.EnterDungeon();
			CAutoEngine::SleepEngine(3000);
		}
		m_nStatus = EMTDS_Decide;
		break;
	}
	case EMTDS_Finish:
	{
		XMsg(L"[MTower Dungeon] EMTDS_Finish");
		if (g_MTowerDungeon.IsHuntFinish() == TRUE || g_MTowerDungeon.IsDie() == TRUE)
		{
			XMsg(L"[MTower Dungeon] Exit Dungeon");
			g_MTowerDungeon.Finish();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		if (g_MTowerDungeon.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[MTower Dungeon] Close Dungeon Popup");
			g_MTowerDungeon.CloseDungeon();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nStatus = EMTDS_Decide;
		break;
	}
	default:
		break;
	}
#endif
	return bRet;
}