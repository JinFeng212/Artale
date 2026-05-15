#include "stdafx.h"
#include "../../core/EliteDungeon.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/Character.h"
#include "../../core/Party.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoElite.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../../core/Inven.h"
#include "../AutoMap.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoElite g_AutoElite;

CAutoElite::CAutoElite()
{
	InitStatus(TRUE);
}

CAutoElite::~CAutoElite()
{
}

void CAutoElite::InitStatus(BOOL bInitCount)
{
	m_bEnterDungeon = FALSE;
	m_nStatus = EEDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bFirstEnterTime = FALSE;
}

void CAutoElite::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoElite::IsEnterable(DWORD dwEliteCount)
{
	BOOL bIsEnter = FALSE;

	if (g_Character.GetCurLevel() < 100)
		return FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwEliteDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (g_SettingInfo.GetDungeon()->dwEliteLevel != 666)
	{
		if (g_Character.GetCurLevel() < (int)g_SettingInfo.GetDungeon()->dwEliteLevel)
			return FALSE;
	}

	if (dwEliteCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_EliteDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEliteCount == e_DungeonEnterType_Free)
	{
		if (g_EliteDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEliteCount == e_DungeonEnterType_All)
	{
		if (g_EliteDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoElite::OnProc()
{
	BOOL bRet = Proc_Return;

	static QWORD s_dwNoMonsterTime = 0;
	static DWORD s_bAdditionalRewardGet = FALSE;
	switch (m_nStatus)
	{
	case EEDS_Decide:
	{

#if 0
		if (g_EliteDungeon.GetMultipleUseTicketPopup())
		{
			XMsg(L"[Elite Dungeon] Multiple ticket is set");
			g_EliteDungeon.ConfirmMultipleTicketUse();
			CAutoEngine::SleepEngine(2000);
			break;
		}
#else
		if (g_EliteDungeon.GetMultipleUseTicketPopup())
		{
			if (g_bUseMaxDungeonTicket == FALSE || g_EliteDungeon.IsMultipleTicketSet())
			{
				XMsg(L"[Elite Dungeon] Multiple ticket is set");
				g_EliteDungeon.ConfirmMultipleTicketUse();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			if (g_bUseMaxDungeonTicket)
			{
				XMsg(L"[Elite Dungeon] Confirm Multiple use ticket");
				g_EliteDungeon.AddMultipleUseTicket();
				CAutoEngine::SleepEngine(1000);
			}
			break;
		}
#endif

		if (g_EliteDungeon.IsWaitRoom() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Move to Wait Room");
			m_nStatus = EEDS_WaitRoom;
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			XMsg(L"[Elite Dungeon] PartyMatchToolTip is displayed");
			ParthMatchToolTipTryStart();
			m_nStatus = EEDS_EnterDungeon;
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_EliteDungeon.IsInDungeon())
		{
			XMsg(L"[Elite Dungeon] Move to hunt status");
			m_nStatus = EEDS_Hunt;
			break;
		}
		else
		{
			XMsg(L"[Elite Dungeon] Check Enterable......");

			if (g_EliteDungeon.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[Elite Dungeon] Move Enter Wait Room.");
				g_AutoHunt.Stop();
				m_bFirstEnterTime = FALSE;
				m_nStatus = EEDS_EnterWaitRoom;
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Elite) == FALSE)
			{
				XMsg(L"[Elite Dungeon] Move Open Dungeon Window.");
				m_nStatus = EEDS_OpenDungeon;
			}
			else
			{
				XMsg(L"[Elite Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EEDS_WaitRoom:
	{
		if (g_EliteDungeon.IsWaitRoom() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Waitting enter dungeon.");

			if (g_EliteDungeon.GetPartyMatchCreatePopup())
			{
				XMsg(L"[Elite Dungeon] Try to create party");

				g_EliteDungeon.WaitRoomTryCreateParty();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			if (g_Party.GetDungeonPartyGroupInfo() == 0)
			{
				XMsg(L"[Elite Dungeon] Open Wait Room Create party popup");
				g_EliteDungeon.OpenWaitRoomPartyCreatePopup();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			DWORD dwMemberCount = g_EliteDungeon.WaitRoomUserCount();
			DEBUG_PRINT(dwMemberCount);
			DWORD dwMemberCount2 = g_Party.GetDungeonPartyMemberCount();
			if (g_EliteDungeon.IsMasterWaitRoom(TRUE) == TRUE || g_Character.IsDungeonPartyLeader())
			{
				XMsg(L"[Elite Dungeon] I am party master. Party Member [%d/%d]. Start Elite dungeon", dwMemberCount2, g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt);
				if (dwMemberCount2 < g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt)
				{
					XMsg(L"[Elite Dungeon] Party master, wait member to join");
					break;
				}
				if (IsOpenPartyMatchToolTip() == TRUE)
					g_Dungeon.StartDungeonInPartyTooltip();
				else
					g_EliteDungeon.StartDungeonInWaitRoom();
				m_nStatus = EEDS_EnterDungeon;
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				/*if (g_SettingInfo.GetAdditional()->bEliteQuickEnter == FALSE)
				{
					XMsg(L"[Elite Dungeon] I am party member, exit wait room");
					g_EliteDungeon.ExitDungeon();
				}
				else*/
				XMsg(L"[Elite Dungeon] I am party member, wait(%d)", dwMemberCount);
				CAutoEngine::SleepEngine(3000);
				break;
			}
		}
		else if (g_EliteDungeon.IsInDungeon())
		{
			XMsg(L"[Elite Dungeon] EEDS_WaitRoom, Move to hunt status");
			m_nStatus = EEDS_Hunt;
			break;
		}

		break;
	}
	break;
	case EEDS_OpenContents:
	{
		if (g_Dungeon.IsOpenQuickContents())
		{
			XMsg(L"[Elite Dungeon] Quick contents popup opened");
			m_nStatus = EEDS_OpenDungeon;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Elite Dungeon] Open Quick contents popup");
			g_Dungeon.OpenQuickContents();
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case EEDS_OpenDungeon:
	{
		XMsg(L"[Elite Dungeon] EEDS_OpenDungeon");

		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(4)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_EliteDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Elite Dungeon] Open Elite Dungeon.");
			g_EliteDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_EnterWaitRoom:
	{
		XMsg(L"[Elite Dungeon] EEDS_EnterWaitRoom");


		if (IsDie())
		{
			XMsg(L"[Elite Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			if (g_Party.IsInParty())
			{
				XMsg(L"[Elite Dungeon] Leave party first");
				_SendLog(L"退出隊伍(7)");
				g_Party.LeaveParty();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			DWORD dwEnterLevel = g_SettingInfo.GetDungeon()->dwEliteLevel;
			if (dwEnterLevel == 0)
				dwEnterLevel = g_Character.GetCurLevel();
			/*E_EliteDifficulty nMode = (E_EliteDifficulty)g_SettingInfo.GetDungeon()->dwEliteDifficulty;
			XMsg(L"[Elite Dungeon] Select Level [%d], Select Difficulty [%d]", dwEnterLevel, nMode);*/
				//Define_SetEnable(0x160);
			XMsg(L"[Elite Dungeon] Quick Start dungeon");
			g_EliteDungeon.EnterWaitRoom();
			CAutoEngine::SleepEngine(3000);
			m_bFirstEnterTime = TRUE;
			m_nStatus = EEDS_Decide;
		}
		break;
	}
	case EEDS_EnterConfirm:
	{
		XMsg(L"[Elite Dungeon] EEDS_EnterConfirm");
		g_EliteDungeon.EnterConfirm();
		CAutoEngine::SleepEngine(1000);
		s_bAdditionalRewardGet = FALSE;
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_EnterDungeon:
	{
		XMsg(L"[Elite Dungeon] EEDS_EnterDungeon");
		if (g_EliteDungeon.IsWaitRoom() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Start Dungeon in wait room.");
			//g_EliteDungeon.StartDungeonInWaitRoom();
			m_nStatus = EEDS_WaitRoom;
			CAutoEngine::SleepEngine(1000);
		}
		else if (g_EliteDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[Elite Dungeon] EEDS_EnterDungeon, move decide");
			m_dwEnterCount++;
			g_ComUIManager.SendDungeonCount(e_SO_UI_EliteCount, m_dwEnterCount);
			m_bEnterDungeon = TRUE;

			m_nStatus = EEDS_Hunt;
		}
		break;
	}
	case EEDS_Hunt:
	{
		if (g_EliteDungeon.IsHuntFinish() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Hunt Finish.");
			CAutoEngine::SleepEngine(4000);
			s_bAdditionalRewardGet = FALSE;
			m_nStatus = EEDS_Finish;
			break;
		}

		if (g_EliteDungeon.IsFailDungeon() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Hunt Fail.");
			CAutoEngine::SleepEngine(7000);
			m_nStatus = EEDS_Finish;
			break;
		}

		if (g_EliteDungeon.IsDie() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Character Die.");
			CAutoEngine::SleepEngine(1000);
			m_nStatus = EEDS_Revive;
			break;
		}

		if (g_EliteDungeon.IsInDungeon() == FALSE)
		{
			XMsg(L"[Elite Dungeon] Exited Dungeon,Move to decide");
			m_nStatus = EEDS_Finish;
			break;
		}

		int nCount = g_GameActor.GetMonsterCount();
		XMsg(L"[Elite Dungeon] Monster Count:%d", nCount);
		if (nCount == 0)
		{
			if(s_dwNoMonsterTime == 0)
				s_dwNoMonsterTime = GetTickCount64();
		}
		else
			s_dwNoMonsterTime = 0;

		if (s_dwNoMonsterTime > 0 && GetTickCount64() - s_dwNoMonsterTime > 2 * 60 * 1000)
		{
			XMsg(L"[Elite Dungeon] No monster for 2 minutes, exit elite dungeon");
			g_EliteDungeon.Return();
			m_nStatus = EEDS_Finish;
			break;
		}

		//XMsg(L"[Elite Dungeon] Start Auto Play");
		if (g_SettingInfo.GetDungeon()->dwEliteLevel == 666)
		{
			if (IsAutoPlaying() == TRUE)
			{
				XMsg(L"Stop Game Play<6>");
				StartAutoPlay(FALSE);
			}
		}
		else if (IsAutoPlaying() == FALSE)
		{
			_SendLog(L"開始AUTO(精英副本)");
			StartAutoPlay(TRUE);
			CAutoEngine::SleepEngine(2000);
		}
	}
	break;
	case EEDS_Revive:
	{
		XMsg(L"[Elite Dungeon] EEDS_Revive");
		if (g_EliteDungeon.IsDie() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Revive town.");
			CAutoEngine::SleepEngine(2000);
			g_EliteDungeon.Revive();
			break;
		}
		m_nStatus = EEDS_Finish;
		break;
	}
	case EEDS_Retry:
	{
		XMsg(L"[Elite Dungeon] EEDS_Retry");
		if (g_EliteDungeon.IsHuntFinish() == TRUE)
		{
			XMsg(L"[Elite Dungeon] Retry Dungeon. Go to Wait Room.");
			CAutoEngine::SleepEngine(1000);
			g_EliteDungeon.Retry();
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_Finish:
	{
		XMsg(L"[Elite Dungeon] EEDS_Finish");

		if (/*g_EliteDungeon.IsHuntFinish() == TRUE || */g_EliteDungeon.IsFailDungeon() == TRUE)
		{
#if 1	// Additional Reward
			
#endif
			/*if (g_EliteDungeon.GetTicketCount() > 0 && g_SettingInfo.GetAdditional()->bEliteRetryOnReward)
			{
				XMsg(L"[Elite Dungeon] Retry dungeon");
				g_EliteDungeon.Retry();
				m_nStatus = EEDS_EnterWaitRoom;
				break;
			}
			else*/
			{
				XMsg(L"[Elite Dungeon] Exit Dungeon. Go to Field.");
				g_EliteDungeon.Return();
			}
			CAutoEngine::SleepEngine(4 * 1000);
			break;
		}

		if (g_EliteDungeon.IsOpenEnterWindow())
		{
			XMsg(L"[Elite Dungeon] Close Dungeon");
			g_EliteDungeon.CloseDungeonEnter();
			break;
		}

		UINT_PTR dwBtnPtr = 0;
		if (IsNowTopWidget(L"EliteDungeonReward(Clone)", L"BtnReturn", FALSE, &dwBtnPtr))
		{
			XMsg(L"[Elite Dungeon] Rewaord Popup displayed2");
			CUIButtonTouch(dwBtnPtr);
			return Proc_Return;
		}

		if(g_EliteDungeon.IsInDungeon() == FALSE)
		{
			XMsg(L"[Elite Dungeon] Exited Dungeon,Move to decide");
			m_nStatus = EEDS_Decide;
			break;
		}
		break;
	}
	default:
		break;
	}
	return bRet;
}