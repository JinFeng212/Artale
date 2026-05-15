#include "stdafx.h"
#include "../../core/GuildDungeon.h"
#include "../../core/Character.h"
#include "../../core/Party.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../../AutoEngine.h"
#include "AutoGuild.h"
#include "../../ComUIManager.h"

CAutoGuild g_AutoGuild;

CAutoGuild::CAutoGuild()
{
	InitStatus();
}

CAutoGuild::~CAutoGuild()
{
}

void CAutoGuild::InitStatus()
{
	m_nStatus = EGLS_Decide;
	m_bEnterDungeon = FALSE;
	m_nJoinTryCount = 0;
	m_bTryedOnceEnterGuild = FALSE;
}

BOOL CAutoGuild::OnProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nStatus)
	{
	case EGLS_Decide:
	{
		if (g_GuildDungeon.GetGuildLadderInterface())
		{
			if (m_bEnterDungeon == FALSE)
				m_bEnterDungeon = TRUE;
			XMsg(L"[GuildLadder] Wait Guild Dungeon Finish...");
			CAutoEngine::SleepEngine(5000);
		}
		else
		{
			if (m_bTryedOnceEnterGuild == TRUE && g_Character.GetGuildNo() == 0)
			{
				XMsg(L"[GuildLadder] Failed to enter guild");
				m_nStatus = EGLS_Finish;
				break;
			}

			if (m_bEnterDungeon || m_nJoinTryCount >= 3)
			{
				XMsg(L"[GuildLadder] Dungeon already finisehd");
				m_bEnterDungeon = TRUE;
				g_nHuntStatus = e_HuntStatus_Decide;
				g_ComUIManager.SendDungeonCount(e_SO_UI_GuildDungeon, 1);
				bRet = Proc_Continue;
				break;
			}

			if (m_bTryedOnceEnterGuild == FALSE && g_GuildDungeon.IsOpenGuildUnenterPopup())
			{
				XMsg(L"[GuildLadder] Move to join Guild");
				m_bTryedOnceEnterGuild = TRUE;
				m_nStatus = EGLS_Join;
				CAutoEngine::SleepEngine(1000);
				break;
			}

			if (g_GuildDungeon.GetGuildLadderPopupVisible())
			{
				XMsg(L"[GuildLadder] Ladder popup visible");
				if (g_GuildDungeon.IsDungeonEnterActive())
				{
					XMsg(L"[GuildLadder] Enterable dungeon");
					if (g_Party.IsInParty())
					{
						XMsg(L"[GuildLadder] Character is in party, Leave Party first");
						g_Party.LeaveParty();
						CAutoEngine::SleepEngine(2000);
						break;
					}
					g_GuildDungeon.EnterGuildLadderOnUp();
					CAutoEngine::SleepEngine(4000);
				}
				else
				{
					XMsg(L"[GuildLadder] Dungeon forbidden");
					m_nStatus = EGLS_Finish;
				}
				break;
			}

			if (g_GuildDungeon.GetGuildPopup())
			{
				XMsg(L"[GuildLadder] Open guild ladder popup");
				g_GuildDungeon.OpenGuildLadderPopup();
				CAutoEngine::SleepEngine(2000);
				break;
			}

			XMsg(L"[GuildLadder] Open Guild in Menu");
			g_GuildDungeon.OpenGuild();
			CAutoEngine::SleepEngine(3000);
		}
		break;
	}
	case EGLS_Join:
	{
		if (g_GuildDungeon.IsOpenGuildUnenterPopup())
		{
			XMsg(L"[GuildLadder] Show join popup");
			m_nJoinTryCount++;
			g_GuildDungeon.JoinButtonHandler();
		}
		else
		{
			XMsg(L"[GuildLadder] Move to join auto join");
			m_nStatus = EGLS_SelAllList;
		}
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case EGLS_SelAllList:
	{
		XMsg(L"[GuildLadder] Select all list tab");
		g_GuildDungeon.ChangeGuildSubTab(2);
		CAutoEngine::SleepEngine(3000);
		m_nStatus = EGLS_QuickJoin;
		break;
	}
	case EGLS_QuickJoin:
	{
		XMsg(L"[GuildLadder] Try to direct join");
		g_GuildDungeon.DirectJoinGuild();
		CAutoEngine::SleepEngine(2000);
		m_nStatus = EGLS_ConfirmJoin;
		break;
	}
	case EGLS_ConfirmJoin:
	{
		XMsg(L"[GuildLadder] Confirm quick join");
		g_GuildDungeon.QuickJoinOnUp();
		m_nStatus = EGLS_Decide;
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case EGLS_Finish:
	{
		if (g_Dungeon.IsOpenQuickContents() == TRUE)
		{
			XMsg(L"[GuildLadder] Close Quick Contents.");
			g_Dungeon.CloseQuickContents();
			CAutoEngine::SleepEngine(2000);
 		}
		else if (g_GuildDungeon.GetGuildLadderPopupSeasonReward())
		{
			XMsg(L"[GuildLadder] Close guild ladder season reward");
			g_GuildDungeon.CloseSeasonRewardPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_GuildDungeon.GetGuildLadderPopupVisible())
		{
			XMsg(L"[GuildLadder] Close guild ladder popup");
			g_GuildDungeon.CloseGuildLadderPopupCtrl();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_GuildDungeon.GetGuildPopup())
		{
			XMsg(L"[GuildLadder] Close guild popup");
			g_GuildDungeon.CloseGuildPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[GuildLadder] Finish, move to next hunt status");
			g_nHuntStatus = e_HuntStatus_Decide;
			m_bEnterDungeon = TRUE;
			g_ComUIManager.SendDungeonCount(e_SO_UI_GuildDungeon, 1);
			m_nStatus = EGLS_Decide;
		}
		break;
	}
	default:
		break;
	}
	return bRet;
}