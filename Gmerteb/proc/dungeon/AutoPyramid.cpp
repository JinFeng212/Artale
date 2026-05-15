#include "stdafx.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/PyramidDungeon.h"
#include "../../core/general.h"
#include "../../core/Party.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoPyramid.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoPyramid g_AutoPyramid;

CAutoPyramid::CAutoPyramid()
{
	InitStatus(TRUE);
}

CAutoPyramid::~CAutoPyramid()
{
}

void CAutoPyramid::InitStatus(BOOL bInitCount)
{
	m_nStatus = ENPS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
}

void CAutoPyramid::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoPyramid::IsEnterable(DWORD dwPyramidCount)
{
	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwPyramidDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwPyramidCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_PyramidDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Pyramid Dungeon] Pyramid dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwPyramidCount == e_DungeonEnterType_Free)
	{
		if (g_PyramidDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Pyramid Dungeon] Pyramid dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwPyramidCount == e_DungeonEnterType_All)
	{
		if (g_PyramidDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Pyramid Dungeon] Pyramid dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoPyramid::OnProc()
{
	BOOL bRet = Proc_Return;
	static QWORD s_dwWaitStartTime = 0; // ensure QWORD for wait start time consistency

	switch (m_nStatus)
	{
	case ENPS_Decide:
	{
		if (g_PyramidDungeon.IsInDungeon() == TRUE)
		{
			if (m_bEnterDungeon == FALSE)
			{
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_PyramidCount, m_dwEnterCount);
			}

			if (g_PyramidDungeon.IsHuntFinish() == TRUE)
			{
				XMsg(L"[Pyramid Dungeon] Hunt Finish.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = ENPS_Finish;
			}
			else
			{
				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(奈特的金字塔)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else if (g_PyramidDungeon.IsWaitRoom() == TRUE)
		{
			if (!s_dwWaitStartTime)
				s_dwWaitStartTime = GetTickCount64();
			m_bEnterDungeon = FALSE;
			if (g_PyramidDungeon.IsMasterWaitRoom() == TRUE)
			{
				DWORD dwMemberCount = g_PyramidDungeon.WaitRoomUserCount();
				XMsg(L"[Pyramid Dungeon] Waiting Member(%d/%d)", dwMemberCount, g_SettingInfo.GetDungeon()->dwPyramidPerson);
				if ((dwMemberCount >= 2 && dwMemberCount >= g_SettingInfo.GetDungeon()->dwPyramidPerson) || GetTickCount64() - s_dwWaitStartTime > 3 * 60 * 1000)
				{
					XMsg(L"[Pyramid Dungeon] Party Member [%d]. Enter Dungeon.", dwMemberCount);
					CAutoEngine::SleepEngine(500);
					m_nStatus = ENPS_EnterDungeon;
				}
				else
				{
					XMsg(L"[Pyramid Dungeon] I am party header. member lack. wait.");
				}
			}
			else
			{
				XMsg(L"[Pyramid Dungeon] I am party member. Waitting enter dungeon.");
			}
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			XMsg(L"[Pyramid Dungeon] Enter to waitroom from PartyMatchToolTip");
			s_dwWaitStartTime = 0;
			ParthMatchToolTipTryStart();
			CAutoEngine::SleepEngine(3000);
		}
		else if (IsDie())
		{
			XMsg(L"[Pyramid Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Pyramid Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else
		{
			/*if (m_bEnterDungeon)
			{
				XMsg(L"[Pyramid Dungeon] Dungeon already finisehd");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}*/

			m_bEnterDungeon = FALSE;

			/*_SendLog(L"[金字塔副本] 檢查中"); */

			if (g_PyramidDungeon.IsHuntFinish() == TRUE)
			{
				XMsg(L"[Pyramid Dungeon] Hunt Finish.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = ENPS_Finish;
			}
			else if (g_PyramidDungeon.IsOpenEnterWindow() == TRUE && g_PyramidDungeon.GetTicketCount() > 0)
			{
				XMsg(L"[Pyramid Dungeon] Move Enter Wait Room.");
				g_AutoHunt.Stop();
				m_nStatus = ENPS_EnterWaitRoom;
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Pyramid) == FALSE)
			{
				XMsg(L"[Pyramid Dungeon] Move Open Dungeon Window.");
				m_nStatus = ENPS_OpenDungeon;
			}
			else
			{
				XMsg(L"[Pyramid Dungeon] Next Hunt Area.");
				CAutoEngine::SleepEngine(5000);
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case ENPS_OpenDungeon:
	{
		XMsg(L"[Pyramid Dungeon] ENPS_OpenDungeon");
		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(6)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_PyramidDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Pyramid Dungeon] Open NetPyramid Dungeon.");
			g_PyramidDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = ENPS_Decide;
		break;
	}
	case ENPS_EnterWaitRoom:
	{
		XMsg(L"[Pyramid Dungeon] ENPS_EnterWaitRoom");

#if DEBUG_MODE
		if (g_PyramidDungeon.GetMultipleUseTicketPopup())
		{
			XMsg(L"[Pyramid Dungeon] Multiple ticket is set");
			g_PyramidDungeon.ConfirmMultipleTicketUse();
			CAutoEngine::SleepEngine(2000);
			break;
		}
#else
		if (g_PyramidDungeon.GetMultipleUseTicketPopup())
		{
			if (g_bUseMaxDungeonTicket == FALSE || g_PyramidDungeon.IsMultipleTicketSet())
			{
				XMsg(L"[Pyramid Dungeon] Multiple ticket is set");
				g_PyramidDungeon.ConfirmMultipleTicketUse();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			if (g_bUseMaxDungeonTicket)
			{
				XMsg(L"[Pyramid Dungeon] Confirm Multiple use ticket");
				g_PyramidDungeon.AddMultipleUseTicket();
				CAutoEngine::SleepEngine(1000);
			}
			break;
		}
#endif

		if (g_Party.IsInParty())
		{
			XMsg(L"[Pyramid Dungeon] Leave party first");
			_SendLog(L"退出隊伍(13)");
			g_Party.LeaveParty();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		E_NetPyramid_Difficulty nDifficulty = (E_NetPyramid_Difficulty)g_SettingInfo.GetDungeon()->dwPyramidDifficulty;
		XMsg(L"[Pyramid Dungeon] Select Difficulty [%d]", nDifficulty);
		if (IsDie())
		{
			XMsg(L"[Pyramid Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_PyramidDungeon.SelectDifficulty(nDifficulty) == TRUE)
		{
			XMsg(L"[Pyramid Dungeon] Success select difficulty");
			g_PyramidDungeon.EnterWaitRoom();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = ENPS_Decide;
		break;
	}
	case ENPS_EnterDungeon:
	{
		XMsg(L"[Pyramid Dungeon] ENPS_EnterDungeon");
		if (g_PyramidDungeon.IsWaitRoom() == TRUE)
		{
			XMsg(L"[Pyramid Dungeon] Start Dungeon in wait room.");
			//g_PyramidDungeon.EnterDungeon();
			g_Dungeon.StartDungeonInPartyTooltip();
			CAutoEngine::SleepEngine(2000);
		}
		m_nStatus = ENPS_Decide;
		break;
	}
	case ENPS_Finish:
	{
		XMsg(L"[Pyramid Dungeon] Exit Dungeon. Go to Field.");
		CAutoEngine::SleepEngine(5000);
		g_PyramidDungeon.Finish();
		m_nStatus = ENPS_Close;
		break;
	}
	case ENPS_Close:
	{
		XMsg(L"[Pyramid Dungeon] Close dungeon");
		if (g_PyramidDungeon.IsOpenEnterWindow())
		{
			XMsg(L"[Pyramid Dungeon] Close Pyramid enter dungeon popup");
			g_PyramidDungeon.CloseDungeon();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nStatus = ENPS_Decide;
	}
	default:
		break;
	}
	return bRet;
}