#include "stdafx.h"
#include "../../core/MiniDungeon.h"
#include "../../core/dungeon.h"
#include "../../core/Character.h"
#include "../../core/general.h"
#include "../../core/Inven.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoMini.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"
#include "../../core/Party.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"
#include "../../core/Duty.h"

CAutoMini g_AutoMini;

CAutoMini::CAutoMini()
{
	InitStatus(TRUE);
}

CAutoMini::~CAutoMini()
{
}

void CAutoMini::InitStatus(BOOL bInitCount)
{
	m_nStatus = EMDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
}

void CAutoMini::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoMini::IsEnterable(DWORD dwMiniCount, DWORD dwMiniTime)
{
	BOOL bIsEnter = FALSE;

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwMiniDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return bIsEnter;

	if (GetAutoPlayTime() == 0)
		return bIsEnter;

	if (g_Duty.IsExistDailyHuntProcess() == FALSE)
		return bIsEnter;

	if (dwMiniCount == e_DungeonEnterType_One)
	{
		DWORD dwTicketCount = g_MiniDungeon.GetTicketCount();
		//XMsg(L"[Mini Dungeon] Ticket Count [%d]", dwTicketCount);
		if (m_dwEnterCount < 1 && g_MiniDungeon.IsEnoughTicket(dwTicketCount, (E_Mini_DG_PlayTime)dwMiniTime) == TRUE)
		{
			XMsg(L"[Mini Dungeon] Mini dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMiniCount == e_DungeonEnterType_Free)
	{
		DWORD dwTicketCount = g_MiniDungeon.GetFreeTicketCount();
		//XMsg(L"[Mini Dungeon] Free Ticket Count [%d]", dwTicketCount);
		if (g_MiniDungeon.IsEnoughTicket(dwTicketCount, (E_Mini_DG_PlayTime)dwMiniTime) > 0)
		{
			XMsg(L"[Mini Dungeon] Mini dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwMiniCount == e_DungeonEnterType_All)
	{
		DWORD dwTicketCount = g_MiniDungeon.GetTicketCount();
		//XMsg(L"[Mini Dungeon] Ticket Count [%d]", dwTicketCount);
		if (g_MiniDungeon.IsEnoughTicket(dwTicketCount, (E_Mini_DG_PlayTime)dwMiniTime) > 0)
		{
			XMsg(L"[Mini Dungeon] Mini dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoMini::OnProc()
{
	BOOL bRet = Proc_Return;

	static QWORD dwEnterPopupShowTime = 0;
	if (g_MiniDungeon.IsOpenEnterWindow() == TRUE)
	{
		if (dwEnterPopupShowTime == 0)
			dwEnterPopupShowTime = GetTickCount64();
		if (GetTickCount64() - dwEnterPopupShowTime > 40 * 1000)
		{
			dwEnterPopupShowTime = GetTickCount64();
			g_MiniDungeon.CloseMiniDungeonPopup();
		}
	}
	else
		dwEnterPopupShowTime = 0;


	if (m_nStatus != EMDS_Exit && (g_MiniDungeon.IsOpenResultWindow() == TRUE || IsNowTopWidget(L"MiniDungeon(Clone)", L"ExitBtn")))
	{
		XMsg(L"[Mini Dungeon] Mini dungeon is finished.");
		m_nStatus = EMDS_Exit;
	}

	switch (m_nStatus)
	{
	case EMDS_Decide:
	{
		if (g_MiniDungeon.IsInDungeon() == TRUE)
		{
			if (g_MiniDungeon.IsDie() == TRUE)
			{
				XMsg(L"[Mini Dungeon] Dungeon. Show Revive Window.");
				m_nStatus = EMDS_Revive;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				g_AutoHunt.Start(e_HuntType_Free);
			}

			g_AutoHunt.OnPickItemProc();
		}
		else
		{
			/*_SendLog(L"[怪物副本] 檢查中");*/

			if (g_MiniDungeon.IsOpenResultWindow() == TRUE)
			{
				XMsg(L"[Mini Dungeon] Mini dungeon is finished.");
				g_MiniDungeon.ClickExitButton();
				CAutoEngine::SleepEngine(1000);
			}
			else if (g_MiniDungeon.IsOpenConfirmWindow() == TRUE)
			{
				XMsg(L"[Mini Dungeon] Field. Show Confirm Window.");
				if (g_MiniDungeon.CheckDutySkip() == FALSE)
				{
					XMsg(L"[Mini Dungeon] Skip duty");
					CAutoEngine::SleepEngine(1000);
					break;
				}
				g_AutoHunt.Stop();
				m_nStatus = EMDS_ClickConfirm;
				CAutoEngine::SleepEngine(1000);
			}
			else if (g_MiniDungeon.IsOpenContinueWindow() == TRUE)
			{
				XMsg(L"[Mini Dungeon] Field. Show Continue Window.");
				g_AutoHunt.Stop();
				m_nStatus = EMDS_ClickContinue;
				CAutoEngine::SleepEngine(1000);
			}
			else if (g_MiniDungeon.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[Mini Dungeon] Field. Show Enter Window.");
				g_AutoHunt.Stop();
				m_nStatus = EMDS_SelectLevel;
				CAutoEngine::SleepEngine(1000);
			}
			else if ((g_bPlayMiniBeforeLogout == TRUE && (g_MiniDungeon.GetFreeTicketCount() > 0 || m_dwEnterCount == 0)) || g_Schedule.IsFinishHuntArea(e_HuntArea_Mini) == FALSE)
			{
				XMsg(L"[Mini Dungeon] Mini dungeon is not finish.");
				m_nStatus = EMDS_OpenMini;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[Mini Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				g_bPlayMiniBeforeLogout = FALSE;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EMDS_OpenMini:
	{
		XMsg(L"Open Mini Dungeon window.");
		if (g_Party.IsInParty())
		{
			_SendLog(L"退出隊伍(10)");
			XMsg(L"[MiniDungeon] Leave party before enter mini dungeon");
			g_Party.LeaveParty();
		}
		else if (g_MiniDungeon.IsOpenEnterWindow() == FALSE)
		{
			g_MiniDungeon.OpenDungeon();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_ClickContinue:
	{
		XMsg(L"Click continue button.");
		if (g_MiniDungeon.IsOpenContinueWindow() == TRUE)
		{
			g_MiniDungeon.ClickContinueButton();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_SelectLevel:
	{
		XMsg(L"[MiniDG] Auto Select Level");
		if (g_MiniDungeon.IsOpenEnterWindow() == FALSE)
		{
			m_nStatus = EMDS_Decide;
			break;
		}
		g_MiniDungeon.SetMonsterStage();
		m_nStatus = EMDS_CheckSelected;
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case EMDS_CheckSelected:
	{
		if (g_MiniDungeon.IsOpenEnterWindow() == FALSE)
		{
			m_nStatus = EMDS_Decide;
			break;
		}
		BOOL bExist = g_MiniDungeon.IsSelectedItemExist();
		XMsg(L"[MiniDG] Check Selected monster exist:%d", bExist);
		if (bExist)
		{
			XMsg(L"[MiniDG] Selected");
			m_nStatus = EMDS_SelectTime;
		}
		else
		{
			XMsg(L"[MiniDG] Select manually");
			g_MiniDungeon.SetMonsterStage(TRUE);
			CAutoEngine::SleepEngine(1000);
		}
	}
	break;
	case EMDS_SelectTime:
	{
		XMsg(L"Select play time.");
		if (g_MiniDungeon.IsOpenEnterWindow() == TRUE)
		{
			E_Mini_DG_PlayTime nPlayTime = (E_Mini_DG_PlayTime)g_SettingInfo.GetDungeon()->dwMiniTime;
			XMsg(L"Mini Dungeon play time = [%d]", nPlayTime);
			g_MiniDungeon.SetPlayTime(nPlayTime);

			/*if (g_InvenInfo.GetGoldLeaf() >= GD_MINI_MONSTER_BOOSTER_GOLD_LEAF)
			{
				g_MiniDungeon.SetBooster(e_Mini_Booster_Monster);
			}*/
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_ClickEnter;
		break;
	}
	case EMDS_ClickEnter:
	{
		XMsg(L"[Mini Dungeon] EMDS_ClickEnter.");
		if (IsDie())
		{
			XMsg(L"[Mini Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Mini Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/
		else if(g_MiniDungeon.IsOpenEnterWindow() == TRUE)
		{
			g_MiniDungeon.ClickEnterButton();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_ClickConfirm:
	{
		XMsg(L"[Mini Dungeon] EMDS_ClickConfirm.");
		g_MiniDungeon.ClickConfirmButton();
		CAutoEngine::SleepEngine(2000);
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_ClickRetryConfirm:
	{
		XMsg(L"[Mini Dungeon] EMDS_ClickRetryConfirm.");
		if (g_MiniDungeon.IsOpenConfirmWindow() == TRUE)
		{
			g_MiniDungeon.ClickRetryConfirmButton();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_Revive:
	{
		XMsg(L"[Mini Dungeon] EMDS_Revive.");
		if (g_MiniDungeon.IsDie() == TRUE)
		{
			g_AutoHunt.Stop();
			g_MiniDungeon.ClickReviveButton();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_Retry:
	{
		XMsg(L"[Mini Dungeon] EMDS_Retry.");
		if (g_MiniDungeon.IsOpenResultWindow() == TRUE)
		{
			g_MiniDungeon.ClickRetryButton();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = EMDS_Decide;
		break;
	}
	case EMDS_Exit:
	{
		XMsg(L"[Mini Dungeon] EMDS_Exit.");
		if (g_MiniDungeon.IsOpenResultWindow() == TRUE)
		{
			g_MiniDungeon.ClickExitButton();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		UINT_PTR dwCloseBtnPtr = 0;
		if (IsNowTopWidget(L"MiniDungeon(Clone)", L"ExitBtn", FALSE, &dwCloseBtnPtr))
		{
			_SendLog(L"迷你副本已完成");
			if (dwCloseBtnPtr != 0)
				CUIButtonTouch(dwCloseBtnPtr);
			CAutoEngine::SleepEngine(1000);
			break;
		}

		g_AutoHunt.Stop();

		m_dwEnterCount++;
		g_ComUIManager.SendDungeonCount(e_SO_UI_MiniCount, m_dwEnterCount);
		m_nStatus = EMDS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}