#include "stdafx.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../../core/MonsterPark.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoMPark.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoMPark g_AutoMPark;

CAutoMPark::CAutoMPark()
{
	InitStatus(TRUE);
}

CAutoMPark::~CAutoMPark()
{
}

void CAutoMPark::InitStatus(BOOL bInitCount)
{
	m_nStatus = EMPDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
}

void CAutoMPark::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoMPark::IsEnterable(DWORD dwMParkCount)
{
	BOOL bIsEnter = FALSE;

	if (g_Character.GetCurLevel() < 140)
		return bIsEnter;

	if (IsTimeOver(g_SettingInfo.GetAdditional()->dwMParkStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwMParkCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_MonsterPark.GetTicketCount() > 0)
		{
			XMsg(L"[MonsterPark] MonsterPark dungeon Enterable(Once)");
			bIsEnter = TRUE;
		}
	}
	else if (dwMParkCount == e_DungeonEnterType_Free)
	{
		if (g_MonsterPark.GetFreeTicketCount() > 0)
		{
			XMsg(L"[MonsterPark] MonsterPark Enterable(Free)");
			bIsEnter = TRUE;
		}
	}
	else if (dwMParkCount == e_DungeonEnterType_All)
	{
		if (g_MonsterPark.GetTicketCount() > 0)
		{
			XMsg(L"[MonsterPark] MonsterPark Enterable(All)");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoMPark::OnProc()
{
	BOOL bRet = Proc_Return;

	if ((m_nStatus == EMPDS_Open || m_nStatus == EMPDS_Enter) && g_MonsterPark.IsHuntFinish() == TRUE)
	{
		XMsg(L"[MonsterPark2] Exit Dungeon");
		g_MonsterPark.Finish();
		CAutoEngine::SleepEngine(1000);
		return bRet;
	}

	switch (m_nStatus)
	{
	case EMPDS_Decide:
	{
		if (g_MonsterPark.IsInDungeon() == TRUE)
		{
			if (m_bEnterDungeon == FALSE)
			{
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_MonsterParkCount, m_dwEnterCount);
			}

			if (g_MonsterPark.IsHuntFinish() == TRUE || g_MonsterPark.IsDie() == TRUE || g_MonsterPark.IsFailDungeon())
			{
				XMsg(L"[MonsterPark] Dungeon Finish or character died.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EMPDS_Finish;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(怪物公園)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else
		{
			m_bEnterDungeon = FALSE;
			_SendLog(L"[怪物公園] 檢查中");

			if (g_MonsterPark.IsOpenEnterWindow() == TRUE)
			{
				if (g_MonsterPark.IsEnterableState() == TRUE)
				{
					XMsg(L"[MonsterPark] Move Enter Dungeon.(%d)", g_SettingInfo.GetDungeon()->dwPinkDifficulty);
					if (g_SettingInfo.GetDungeon()->dwPinkDifficulty != 0)
					{
						g_MonsterPark.SelectDungeonLevel(g_SettingInfo.GetDungeon()->dwPinkDifficulty - 1);
						CAutoEngine::SleepEngine(1500);
					}

					m_nStatus = EMPDS_Enter;
				}
				else
				{
					XMsg(L"[MonsterPark] Move Enter not enterable");
					m_dwEnterCount++;
					g_ComUIManager.SendDungeonCount(e_SO_UI_MonsterParkCount, m_dwEnterCount);
					g_MonsterPark.CloseDungeon();
					CAutoEngine::SleepEngine(1000);
				}
				break;
			}
			
			if (g_Schedule.IsFinishHuntArea(e_HuntArea_MonsterPark) == FALSE)
			{
				XMsg(L"[MonsterPark] Move Open Dungeon Window.");
				m_nStatus = EMPDS_Open;
			}
			else
			{
				XMsg(L"[MonsterPark] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EMPDS_Open:
	{
		XMsg(L"[MonsterPark] EMPDS_Open");

		if (g_Party.IsInParty())
		{
			XMsg(L"[Monster Park] Leave first first");
			_SendLog(L"退出隊伍(11)");
			g_Party.LeaveParty();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_MonsterPark.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[MonsterPark] Open Dungeon");
			g_MonsterPark.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMPDS_Decide;
		break;
	}
	case EMPDS_Enter:
	{
		XMsg(L"[MonsterPark] EMPDS_Enter");

		if (g_MonsterPark.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[MonsterPark] MonsterPark dungeon closed");
			m_nStatus = EMPDS_Decide;
			break;
		}

		if (IsDie())
		{
			XMsg(L"[MonsterPark] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else if (g_MonsterPark.GetEnterPopup())
		{
			XMsg(L"[MonsterPark] Confirm Enter Popup");
			g_MonsterPark.ConfirmEnterDungeon();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else if (g_MonsterPark.IsInDungeon() == FALSE)
		{
			XMsg(L"[MonsterPark] Enter Monster Park");
			g_MonsterPark.EnterDungeon();
			CAutoEngine::SleepEngine(3000);
			break;
		}
		m_nStatus = EMPDS_Decide;
		break;
	}
	case EMPDS_Finish:
	{
		XMsg(L"[MonsterPark] EMPDS_Finish");
		if (g_MonsterPark.IsHuntFinish() == TRUE || g_MonsterPark.IsDie() == TRUE || g_MonsterPark.IsFailDungeon())
		{
			XMsg(L"[MonsterPark] Exit Dungeon");
			g_MonsterPark.Finish();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		if (g_MonsterPark.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[MonsterPark] Close Dungeon Popup");
			g_MonsterPark.CloseDungeon();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nStatus = EMPDS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}