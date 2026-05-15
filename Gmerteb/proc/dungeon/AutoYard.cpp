#include "stdafx.h"
#include "../../core/AdventureYard.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/Quest.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoYard.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"
#include "../../core/option.h"
#include "../../core/GameMap.h"
#include "../AutoQuest.h"

CAutoYard g_AutoYard;

CAutoYard::CAutoYard()
{
	InitStatus(TRUE);
}

CAutoYard::~CAutoYard()
{
}

void CAutoYard::InitStatus(BOOL bInitCount)
{
	m_nStatus = EAYS_Decide;
}

BOOL CAutoYard::IsEnterable(DWORD dwDailyCount)
{
	if (g_Character.GetCurLevel() >= 20 && g_Character.GetCurLevel() < 100)
		return TRUE;

	return FALSE;
}

BOOL CAutoYard::OnProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nStatus)
	{
	case EAYS_Decide:
	{
		if (g_Character.GetCurLevel() < 50)
		{
			if (g_GameMap.GetCurWorldID() != 1 || g_GameMap.IsNavigationBanArea())
			{
				g_AutoQuest.OnProc();
				XMsg(L"[AdventureYard] In private quest area yet");
				break;
			}
		}

		if (g_SettingInfo.GetMajor()->bUseUIQuest == TRUE)
		{
			RefreshTopPanel();
			if (GetUPanelWithName("ActionCommandSkipInterface(Clone)") ||
				GetUPanelWithName("ActionCommandPopup(Clone)") ||
				GetUPanelWithName("QuestActionCommandInterface(Clone)"))
			{
				XMsg(L"[AdventureYard] Playing quest yet");
				break;
			}

			if (g_Quest.GetQuestDialogCtrl())
			{
				XMsg(L"[AdventureYard] Close quest dialog first");
				g_Quest._QuestDialog_Close();
				CAutoEngine::SleepEngine(1000);
				break;
			}
		}

		if (g_Quest.IsPlayingQuest())
		{
			XMsg(L"[AdventureYard] Stop auto quest");
			g_Quest.StopQuest();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (IsDie())
		{
			XMsg(L"[AdventureYard] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
		}

		if (g_AdventureYard.IsInDungeon() == TRUE)
		{
			static QWORD dwCheckTick = GetTickCount64();
			if (GetTickCount64() - dwCheckTick > 10 * 1000)
			{
				dwCheckTick = GetTickCount64();
				E_HuntStatus nHuntStatus = g_Schedule.GetHuntStatus(TRUE);
				XMsg(L"[AutoYard] Hunt Status:%d", nHuntStatus);
				if (nHuntStatus != e_HuntStatus_AdventureYard)
				{
					_SendLog(L"退出冒險修煉場2");
					/*if (IsAutoPlaying())
					{
						_SendLog(L"關閉AUTO(冒險修煉場)");
						StartAutoPlay(FALSE);
						CAutoEngine::SleepEngine(2000);
						break;
					}*/
					g_AdventureYard.Finish();
					CAutoEngine::SleepEngine(2000);
					break;
				}

				if (IsShowAutoPlayPopup() == TRUE)
				{
					XMsg(L"[AutoYard]Close Auto Play Popup");
					CloseAutoPlayPopup();
				}
			}

			g_AutoHunt.Start(e_HuntType_Free);

			/*if (IsAutoPlaying() == FALSE)
			{
				_SendLog(L"開始AUTO(每日地下城)");
				StartAutoPlay(TRUE);
				CAutoEngine::SleepEngine(2000);
			}*/
		}
		else
		{
			if (g_Quest.IsOpenCommonAlertPopup() == TRUE)
			{
				XMsg(L"Cofirm common alert popup");
				g_Quest.ClickCommonAlertConfirm();
				CAutoEngine::SleepEngine(3000);
				break;
			}

			if (g_AdventureYard.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[AdventureYard] Move Enter Dungeon.");
				g_AdventureYard.EnterDungeon();
				CAutoEngine::SleepEngine(3000);
			}
			else if (g_Schedule.IsFinishHuntArea(e_HuntArea_AdventureYard) == FALSE)
			{
				XMsg(L"[AdventureYard] Open Dungeon Window.");
				g_AdventureYard.OpenDungeon();
				CAutoEngine::SleepEngine(2000);
			}
			else
			{
				XMsg(L"[AdventureYard] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
			}
		}
		break;
	}
	case EAYS_Finish:
	{
		XMsg(L"[AdventureYard] EAYS_Finish");
		/*if (g_DailyDungeon.IsHuntFinish() == TRUE || g_DailyDungeon.IsDie() == TRUE || g_DailyDungeon.IsFailDungeon() == TRUE)
		{
			XMsg(L"[AdventureYard] Exit Dungeon.");
			g_DailyDungeon.Finish();
			CAutoEngine::SleepEngine(1000);
		}*/
		m_nStatus = EAYS_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}