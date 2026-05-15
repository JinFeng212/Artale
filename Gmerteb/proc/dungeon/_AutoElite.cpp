#include "../../common/type_define.h"
#include "../../common/addrpatch.h"
#include "../../common/common.h"
#include "../../common/variable.h"
#include "../../debug/log.h"
#include "../../core/EliteDungeon.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/Character.h"
#include "../../core/Party.h"
#include "../../network/network.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoElite.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"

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
}

void CAutoElite::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoElite::IsEnterable(DWORD dwEliteCount)
{
	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwEliteDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (dwEliteCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_EliteDungeon.GetTicketCount() > 0)
		{
			LOGD("[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEliteCount == e_DungeonEnterType_Free)
	{
		if (g_EliteDungeon.GetFreeTicketCount() > 0)
		{
			LOGD("[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwEliteCount == e_DungeonEnterType_All)
	{
		if (g_EliteDungeon.GetTicketCount() > 0)
		{
			LOGD("[Elite Dungeon] Elite dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoElite::OnProc()
{
	BOOL bRet = Proc_Return;

	static QWORD s_dwNoMonsterTime = 0;
	switch (m_nStatus)
	{
	case EEDS_Decide:
	{
		if (g_EliteDungeon.IsInDungeon() == TRUE)
		{
			if (m_bEnterDungeon == FALSE)
			{
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				GetNetwork()->SendDungeonCount(e_SO_UI_EliteCount, m_dwEnterCount);
			}

			if (g_EliteDungeon.IsDie() == TRUE)
			{
				LOGD("[Elite Dungeon] Character Die.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EEDS_Revive;
				break;
			}

			if (g_EliteDungeon.IsHuntFinish() == TRUE)
			{
				LOGD("[Elite Dungeon] Hunt Finish.");
				CAutoEngine::SleepEngine(7000);
				m_nStatus = EEDS_Finish;
				break;
			}

			if (g_EliteDungeon.IsFailDungeon() == TRUE)
			{
				LOGD("[Elite Dungeon] Hunt Fail.");
				CAutoEngine::SleepEngine(7000);
				m_nStatus = EEDS_Finish;
				break;
			}

			/*else if (g_EliteDungeon.IsClearEliteDungeon() == TRUE)
			{

			}*/
			if (g_GameActor.GetMonsterCount() == 0 && s_dwNoMonsterTime == 0)
				s_dwNoMonsterTime = GetTickCount64();
			else
				s_dwNoMonsterTime = 0;

			if (s_dwNoMonsterTime > 0 && GetTickCount64() - s_dwNoMonsterTime > 2 * 60 * 1000)
			{
				LOGD("[Elite Dungeon] No monster for 2 minutes, exit elite dungeon");
				m_nStatus = EEDS_Finish;
				break;
			}

			//LOGD("[Elite Dungeon] Start Auto Play");
			g_AutoHunt.Start(e_HuntType_Free);
			bRet = Proc_Continue;
		}
		else if (g_EliteDungeon.IsWaitRoom() == TRUE)
		{
			LOGD("[Elite Dungeon] Waitting enter dungeon.");
			m_bEnterDungeon = FALSE;
			if (g_EliteDungeon.IsMasterWaitRoom() == TRUE)
			{
				DWORD dwMemberCount = g_Party.GetDungeonPartyMemberCount();
				LOGD("[Elite Dungeon] I am party header. Party Member [%d/%d]. Start Elite dungeon", dwMemberCount, g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt);
				if (dwMemberCount >= g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt)
				{
					if (IsOpenPartyMatchToolTip() == TRUE)
						g_Dungeon.StartDungeonInPartyTooltip();
					else
						g_EliteDungeon.StartDungeonInWaitRoom();
					m_nStatus = EEDS_EnterDungeon;
				}
				else
				{ 
					LOGD("[Elite Dungeon] PartyMember lack (%d/%d) Waiting...", dwMemberCount, g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt);
				}
			}
			else
			{
				LOGD("[Elite Dungeon] I am party member, Wait dungeon start");
				//g_EliteDungeon.ExitDungeon();
			}
			CAutoEngine::SleepEngine(3000);
		}
		else if (IsOpenPartyMatchToolTip() == TRUE)
		{
			LOGD("[Elite Dungeon] Enter to waitroom from PartyMatchToolTip");
			ParthMatchToolTipTryStart();
			CAutoEngine::SleepEngine(3000);
		}
		/*else if (g_EliteDungeon.IsBossWarning() == TRUE)
		{
			LOGD("[Elite Dungeon] Boss Warning.");
		}*/
		else
		{
			if (m_bEnterDungeon)
			{
				LOGD("[Elite Dungeon] Dungeon already finisehd");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}

			m_bEnterDungeon = FALSE;
			LOGD("[Elite Dungeon] Auto Hunt stopping....");
			g_AutoHunt.Stop();
			LOGD("[Elite Dungeon] Auto Hunt Stopped......");

			/*if (g_EliteDungeon.IsEnterConfirm() == TRUE)
			{
				LOGD("[Elite Dungeon] Move Click Confirm.");
				m_nStatus = EEDS_EnterConfirm;
			}
			else if (g_GameActor.IsInTown() == FALSE)
			{
				LOGD("[Elite Dungeon] Character is not in town");
				g_AutoMap.ReturnTown();
				CAutoEngine::SleepEngine(2000);
			}
			else */
			if (g_EliteDungeon.IsOpenEnterWindow() == TRUE)
			{
				LOGD("[Elite Dungeon] Move Enter Wait Room.");
				m_nStatus = EEDS_EnterWaitRoom;
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_Elite) == FALSE)
			{
				LOGD("[Elite Dungeon] Move Open Dungeon Window.");
				m_nStatus = EEDS_OpenDungeon;
			}
			else
			{
				LOGD("[Elite Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EEDS_OpenDungeon:
	{
		LOGD("[Elite Dungeon] EEDS_OpenDungeon");
		if (g_EliteDungeon.IsOpenEnterWindow() == FALSE)
		{
			LOGD("[Elite Dungeon] Open Elite Dungeon.");
			g_EliteDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_EnterWaitRoom:
	{
		LOGD("[Elite Dungeon] EEDS_EnterWaitRoom");

#if DEBUG_MODE
		if (g_EliteDungeon.GetMultipleUseTicketPopup())
		{
			LOGD("[Elite Dungeon] Multiple ticket is set");
			g_EliteDungeon.ConfirmMultipleTicketUse();
			CAutoEngine::SleepEngine(2000);
			break;
		}
#else
		if (g_EliteDungeon.GetMultipleUseTicketPopup())
		{
			if (g_EliteDungeon.IsMultipleTicketSet())
			{
				LOGD("[Elite Dungeon] Multiple ticket is set");
				g_EliteDungeon.ConfirmMultipleTicketUse();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			LOGD("[Elite Dungeon] Confirm Multiple use ticket");
			g_EliteDungeon.AddMultipleUseTicket();
			CAutoEngine::SleepEngine(1000);
			break;
		}
#endif

		if (IsDie())
		{
			LOGD("[Elite Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			LOGD("[Elite Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else
		{
			if (g_Party.IsInParty())
			{
				LOGD("[Elite Dungeon] Leave party first");
				g_Party.LeaveParty();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			DWORD dwEnterLevel = g_SettingInfo.GetDungeon()->dwEliteLevel;
			if (dwEnterLevel == 0)
				dwEnterLevel = g_Character.GetCurLevel();
			/*E_EliteDifficulty nMode = (E_EliteDifficulty)g_SettingInfo.GetDungeon()->dwEliteDifficulty;
			LOGD("[Elite Dungeon] Select Level [%d], Select Difficulty [%d]", dwEnterLevel, nMode);*/
			if (g_EliteDungeon.SelectLevel(dwEnterLevel)/* && g_EliteDungeon.SelectDifficulty(nMode)*/)
			{
				LOGD("[Elite Dungeon] Success select level and difficulty");
				//Define_SetEnable(0x160);
				/*if (g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt <= 1)
				{
					LOGD("[Elite Dungeon] PartyMemberCount to gather<%d> Create wait room", g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt);
					g_EliteDungeon.CreateWaitRoom();
				}
				else*/
				{
					LOGD("[Elite Dungeon] PartyMemberCount to gather<%d> Enter wait room", g_SettingInfo.GetAdditional()->dwEliteDGPartyMemberCnt);
					g_EliteDungeon.EnterWaitRoom();
				}
				CAutoEngine::SleepEngine(3000);
			}
			m_nStatus = EEDS_Decide;
		}
		break;
	}
	case EEDS_EnterConfirm:
	{
		LOGD("[Elite Dungeon] EEDS_EnterConfirm");
		g_EliteDungeon.EnterConfirm();
		CAutoEngine::SleepEngine(1000);
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_EnterDungeon:
	{
		LOGD("[Elite Dungeon] EEDS_EnterDungeon");
		if (g_EliteDungeon.IsInDungeon() == TRUE)
		{
			m_nStatus = EEDS_Decide;
		}
		else if (g_EliteDungeon.IsWaitRoom() == TRUE)
		{
			LOGD("[Elite Dungeon] Start Dungeon in wait room.");
			g_EliteDungeon.StartDungeonInWaitRoom();
			CAutoEngine::SleepEngine(1000);
		}
		break;
	}
	case EEDS_Revive:
	{
		LOGD("[Elite Dungeon] EEDS_Revive");
		if (g_EliteDungeon.IsDie() == TRUE)
		{
			LOGD("[Elite Dungeon] Revive town.");
			CAutoEngine::SleepEngine(2000);
			g_EliteDungeon.Revive();
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_Retry:
	{
		LOGD("[Elite Dungeon] EEDS_Retry");
		if (g_EliteDungeon.IsHuntFinish() == TRUE)
		{
			LOGD("[Elite Dungeon] Retry Dungeon. Go to Wait Room.");
			CAutoEngine::SleepEngine(1000);
			g_EliteDungeon.Retry();
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	case EEDS_Finish:
	{
		LOGD("[Elite Dungeon] EEDS_Finish");
		if (g_EliteDungeon.IsHuntFinish() == TRUE || g_EliteDungeon.IsFailDungeon() == TRUE)
		{
			LOGD("[Elite Dungeon] Exit Dungeon. Go to Field.");
			CAutoEngine::SleepEngine(20 * 1000);
			g_EliteDungeon.Return();
		}
		m_nStatus = EEDS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}