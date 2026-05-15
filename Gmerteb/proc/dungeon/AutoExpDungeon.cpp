#include "stdafx.h"
#include "../../core/ExpTimeDungeon.h"
#include "../../core/dungeon.h"
#include "../../core/Character.h"
#include "../../core/general.h"
#include "../../core/Inven.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoExpDungeon.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"
#include "../../core/Party.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoExpTimeDG g_AutoExpTimeDG;

CAutoExpTimeDG::CAutoExpTimeDG()
{
	InitStatus(TRUE);
}

CAutoExpTimeDG::~CAutoExpTimeDG()
{
}

void CAutoExpTimeDG::InitStatus(BOOL bInitCount)
{
	m_nStatus = EXPDS_Decide;
	if (bInitCount == TRUE)
		m_bExpTimeDGClosed = FALSE;
}

BOOL CAutoExpTimeDG::IsEnterable()
{
	BOOL bIsEnter = FALSE;
	if (g_Character.GetCurLevel() < 170)
		return FALSE;

	if (m_bExpTimeDGClosed)
		bIsEnter = TRUE;

	if (g_ExpTimeDungeon.IsRemainTimeExist())
		bIsEnter = TRUE;

	return bIsEnter;
}

BOOL CAutoExpTimeDG::OnProc()
{
	BOOL bRet = Proc_Return;

	XMsg(L"[ExpTimeDungeon] Expedition Status:%d", m_nStatus);

	switch (m_nStatus)
	{
	case EXPDS_Decide:
	{
		if (g_ExpTimeDungeon.IsDie() == TRUE)
		{
			XMsg(L"[ExpTimeDungeon] Dungeon. Show Revive Window.");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_ExpTimeDungeon.IsInDungeon())
		{
			XMsg(L"[ExpTimeDungeon] Now in Dungeon,move to hunt");
			m_nStatus = EXPDS_Hunt;
			g_AutoHunt.Start(e_HuntType_Free);
		}
		else
		{
			if (m_bExpTimeDGClosed)
			{
				XMsg(L"[ExpTimeDungeon] Move to next schedule");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
			else if (g_ExpTimeDungeon.IsOpenEnterWindow() == TRUE)
			{
				if (g_ExpTimeDungeon.IsEnterableState() == FALSE)
				{
					XMsg(L"[ExpTimeDungeon] Can not enterable state");
					m_bExpTimeDGClosed = TRUE;
					m_nStatus = EXPDS_Exit;
					break;
				}
				XMsg(L"[ExpTimeDungeon] Enter Window opened, Enter dungeon");
				g_AutoHunt.Stop();
				g_ExpTimeDungeon.EnterDungeon();
				CAutoEngine::SleepEngine(3000);
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_ExpTimeDungeon) == FALSE)
			{
				XMsg(L"[ExpTimeDungeon] ExpTimeDungeon is not available");
				g_ExpTimeDungeon.OpenDungeon();
				CAutoEngine::SleepEngine(1500);
			}
			else
			{
				XMsg(L"[ExpTimeDungeon] ExpTimeDungeon is cleared");
				m_bExpTimeDGClosed = TRUE;
				m_nStatus = EXPDS_Exit;
			}
		}
		break;
	}
	case EXPDS_Hunt:
	{
		XMsg(L"[ExpTimeDungeon] EXPDS_Hunt");
		if (g_ExpTimeDungeon.IsDie() == TRUE)
		{
			XMsg(L"[ExpTimeDungeon] Died in Dungeon, move to decide");
			CAutoEngine::SleepEngine(2000);
			m_nStatus = EXPDS_Decide;
		}
		else if (g_ExpTimeDungeon.IsHuntFinish())
		{
			XMsg(L"[ExpTimeDungeon] Result window displayed, Hunt finished");
			g_ExpTimeDungeon.Finish();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_ExpTimeDungeon.IsInDungeon() == FALSE)
		{
			XMsg(L"[ExpTimeDungeon] Character is not in dungeon, move to decide");
			m_nStatus = EXPDS_Decide;
		}
		else
		{
			if (IsAutoPlaying() == FALSE)
			{
				_SendLog(L"開始AUTO(空間的邊界)");
				StartAutoPlay(TRUE);
				CAutoEngine::SleepEngine(2000);
			}
		}
	}
	break;
	case EXPDS_Exit:
	{
		XMsg(L"[ExpTimeDungeon] EMDS_Exit.");
		if (g_ExpTimeDungeon.IsOpenEnterWindow() == TRUE)
		{
			XMsg(L"[ExpTimeDungeon] Close Exp dungeon enter popup");
			g_ExpTimeDungeon.CloseDungeon();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		g_AutoHunt.Stop();

		m_bExpTimeDGClosed = TRUE;
		m_nStatus = EXPDS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}