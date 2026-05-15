#include "stdafx.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../../core/CookingDungeon.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "AutoCooking.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoCooking g_AutoCooking;

CAutoCooking::CAutoCooking()
{
	InitStatus(TRUE);
}

CAutoCooking::~CAutoCooking()
{
}

void CAutoCooking::InitStatus(BOOL bInitCount)
{
	m_nStatus = ECDS_Decide;
	if (bInitCount == TRUE)
	{
		m_bCookingDungeonCompleted = FALSE;
		m_dwEnterCount = 0;
	}
	m_bEnterDungeon = FALSE;
	m_bEnterTried = FALSE;
	m_nCookingIndex = 1;
	m_nCookSelCount = 0;
}

void CAutoCooking::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoCooking::IsEnterable(DWORD dwCookingCount)
{
	BOOL bIsEnter = FALSE;

	if (g_Character.GetCurLevel() < 60)
		return FALSE;

	/*if (m_bCookingDungeonCompleted == TRUE)
		return FALSE;*/

	if (IsTimeOver(g_SettingInfo.GetDungeon()->dwCookingDGStartTime, g_SettingInfo.GetMajor()->dwContinent) == FALSE)
		return FALSE;

	/*if (g_CookingDungeon.GetTicketCount() > 0)
		return TRUE;*/
	

	if (dwCookingCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_CookingDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Cooking Dungeon] Cooking dungeon Enterable(Once)");
			bIsEnter = TRUE;
		}
	}
	else if (dwCookingCount == e_DungeonEnterType_Free)
	{
		if (g_CookingDungeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Cooking Dungeon] Cooking dungeon Enterable(Free)");
			bIsEnter = TRUE;
		}
	}
	else if (dwCookingCount == e_DungeonEnterType_All)
	{
		if (g_CookingDungeon.GetTicketCount() > 0)
		{
			XMsg(L"[Cooking Dungeon] Cooking dungeon Enterable(All)");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoCooking::OnProc()
{
	BOOL bRet = Proc_Return;
	static int s_nTryCount = 0;
	//RefreshTopPanel();
	XMsg(L"CookingStatus:%d", m_nStatus);
#if 1
	switch (m_nStatus)
	{
	case ECDS_Decide:
	{
		BOOL bIsInDG = g_CookingDungeon.IsInDungeon();
		XMsg(L"IsIn Cooking Dungeon:%d", bIsInDG);
		if (bIsInDG == TRUE)
		{
			if (g_CookingDungeon.IsHuntFinish() == TRUE || g_CookingDungeon.IsDie() == TRUE || g_CookingDungeon.GetCommonDungeonExitPopupField())
			{
				XMsg(L"[Cooking Dungeon] Dungeon Finish or character died.");
				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_CookingCount, m_dwEnterCount);
				CAutoEngine::SleepEngine(1000);
				m_nStatus = ECDS_Finish;
			}
			else
			{
				if (g_CookingDungeon.IsSelectCookingVisible())
				{
					XMsg(L"SelectCooking Visible");
					if (g_CookingDungeon.SelectInterfaceCooking())
					{
						CAutoEngine::SleepEngine(1000);
						m_nStatus = ECDS_ConfirmCook;
						break;
					}
				}

				if (IsAutoPlaying() == FALSE)
				{
					_SendLog(L"開始AUTO(糖寶寶)");
					StartAutoPlay(TRUE);
					CAutoEngine::SleepEngine(2000);
				}
			}
		}
		else
		{
			if (m_bCookingDungeonCompleted == TRUE && g_AutoCooking.IsEnterable(g_SettingInfo.GetDungeon()->dwCookingCount) == FALSE)
			{
				XMsg(L"[Cooking Dungeon] Already accepted reward");
				if (g_CookingDungeon.IsOpenEnterWindow())
				{
					XMsg(L"[Cooking Dungeon] Close Dungeon");
					g_CookingDungeon.CloseDungeon();
					CAutoEngine::SleepEngine(1500);
					break;
				}

				if (g_Dungeon.IsOpenQuickContents())
				{
					XMsg(L"[Cooking Dungeon] Close Quick Contents");
					g_Dungeon.CloseQuickContents();
					CAutoEngine::SleepEngine(1500);
					break;
				}

				XMsg(L"[Cooking Dungeon] Next Hunt Area<2>");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
				break;
			}

			m_bEnterDungeon = FALSE;
			/*_SendLog(L"[湯寶寶] 檢查中");*/

			if (g_CookingDungeon.IsOpenEnterWindow() == TRUE)
			{
				XMsg(L"[Cooking Dungeon] Move Enter Dungeon.");
				g_AutoHunt.Stop();
				m_bEnterTried = FALSE;
				m_nCookingIndex = 0;
				m_nStatus = ECDS_Open;
			}
			else if (IsEnterable(g_SettingInfo.GetDungeon()->dwCookingCount) == TRUE)
			{
				XMsg(L"[Cooking Dungeon] Move Open Dungeon Window.");
				m_nStatus = ECDS_OpenContents;
			}
			else
			{
#if 0
				XMsg(L"[Cooking Dungeon] Next Hunt Area.");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
#else

				if (g_CookingDungeon.IsOpenEnterWindow())
				{
					XMsg(L"[Cooking Dungeon] Close Dungeon");
					g_CookingDungeon.CloseDungeon();
					CAutoEngine::SleepEngine(1500);
					break;
				}

				if (g_Dungeon.IsOpenQuickContents())
				{
					XMsg(L"[Cooking Dungeon] Close Quick Contents");
					g_Dungeon.CloseQuickContents();
					CAutoEngine::SleepEngine(1500);
					break;
				}

				XMsg(L"[Cooking Dungeon] Next Hunt Area<2>");
				g_nHuntStatus = e_HuntStatus_Decide;
				bRet = Proc_Continue;
				break;
#endif
			}
		}
		break;
	}
	case ECDS_ConfirmCook:
	{
		XMsg(L"[Cooking Dungeon] Confirm Select Cooking");
		g_CookingDungeon.ConfirmSelectCooking();
		m_nStatus = ECDS_Decide;
		CAutoEngine::SleepEngine(2000);
		break;
	}
	break;
	case ECDS_OpenContents:
	{
		if (g_Dungeon.IsOpenQuickContents())
		{
			XMsg(L"[Cooking Dungeon] Quick contents popup opened");
			m_nStatus = ECDS_Open;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Cooking Dungeon] Open Quick contents popup");
			g_Dungeon.OpenQuickContents();
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case ECDS_Open:
	{
		XMsg(L"[Cooking Dungeon] ECDS_Open");
		/*if (m_nCookingIndex >= 6)
		{
			XMsg(L"[Cooking Dungeon] Cooking dungeon failed");
			if(g_CookingDungeon.IsOpenEnterWindow())
				g_CookingDungeon.CloseDungeon();
			m_nStatus = ECDS_Finish;
			break;
		}*/
		if (IsInAnyDungeon())
		{
			_SendLog(L"逃脱副本(1)");
			g_Dungeon.ExitDungeonEx();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		//static BOOL bSelCook = FALSE;
		if (g_CookingDungeon.IsOpenEnterWindow() == FALSE)
		{
			XMsg(L"[Cooking Dungeon] Open Cooking Dungeon(%d)", m_nCookingIndex);
			//g_CookingDungeon.OpenDungeon(m_nCookingIndex);
			//bSelCook = FALSE;
			if (g_Dungeon.IsOpenQuickContents() == FALSE)
			{
				XMsg(L"[Cooking Dungeon] Quick contents popup not opened");
				m_nStatus = ECDS_OpenContents;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				g_CookingDungeon.OpenCookingDungeon();
				CAutoEngine::SleepEngine(3000);
			}
		}
		else
		{
			XMsg(L"[Cooking Dungeon] Cooking Dungeon is opened");
			if (g_CookingDungeon.IsCookingRewardAvailable() || g_CookingDungeon.GetTicketCount() == 0)
			{
				XMsg(L"[Cooking Dungeon] Cooking Dungeon Reward available");
				m_nStatus = ECDS_AcceptReward;
			}
			else
			{
				XMsg(L"[Cooking Dungeon] Cooking Dungeon ticket exist(%d+%d)", g_CookingDungeon.GetFreeTicketCount(), g_CookingDungeon.GetInvenTicketCoiunt());
				m_nCookSelCount = 0;
				m_bEnterTried = FALSE;
				m_nStatus = ECDS_SelectCook;
			}
		}
		break;
	}
	case ECDS_AcceptReward:
	{
		XMsg(L"[Cooking Dungeon] ECDS_AcceptReward");
		if (g_CookingDungeon.IsCookingRewardAvailable())
		{
			XMsg(L"[Cooking Dungeon] Accept Reward");
			g_CookingDungeon.AcceptReward();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Cooking Dungeon] Cooking Dungeon Completed");
			m_bCookingDungeonCompleted = TRUE;
			m_nStatus = ECDS_Decide;
		}
	}
	break;
	case ECDS_SelectCook:
	{
		if (IsNowTopWidget(L"CookingDungeonSubPopup(Clone)", NULL))
		{
			XMsg(L"[Cooking Dungeon] Reselect Popup Opened");
			g_CookingDungeon.SelectCookingInfo(0);
			m_nStatus = ECDS_OpenReselect;
			s_nTryCount = 0;
			CAutoEngine::SleepEngine(2000);
			break;
		}

#if 0
		if (g_CookingDungeon.GetCurrentCookIndex() == 0)
		{
			XMsg(L"[Cooking Dungeon] Toggle ingredient Cooking");
			m_nCookSelCount = 0;
			g_CookingDungeon.SetToggleCooking();
			m_nStatus = ECDS_SelIngredient;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Cooking Dungeon] Open Reselect Popup");
			g_CookingDungeon.OpenReselectPopup();
			//g_CookingDungeon.SelectCookingArrowBtnOnUp();
			CAutoEngine::SleepEngine(2000);
		}
#else
		if (g_CookingDungeon.GetCurrentCookIndex() == 2)
		{
			XMsg(L"[Cooking Dungeon] Cooking Selected");
			m_nStatus = ECDS_Enter;
			m_nEnterTryCnt = 0;
			CAutoEngine::SleepEngine(2000);
		}
		else if(g_CookingDungeon.GetCurrentCookIndex() < 2)
		{
			XMsg(L"[Cooking Dungeon] Move to right cook");
			g_CookingDungeon.SelectCookingArrowBtnOnUp();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_CookingDungeon.GetCurrentCookIndex() > 2)
		{
			XMsg(L"[Cooking Dungeon] Move to left cook");
			g_CookingDungeon.SelectCookingArrowLeftBtnOnUp();
			CAutoEngine::SleepEngine(2000);
		}
#endif
	}
	break;
	case ECDS_OpenReselect:
	{
		if (s_nTryCount > 4)
		{
			XMsg(L"[Cooking Dungeon] Reselect Popup Close");
			m_nStatus = ECDS_Close;
			s_nTryCount = 0;
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (IsNowTopWidget(L"CookingDungeonSubPopup(Clone)", NULL))
		{
			XMsg(L"[Cooking Dungeon] Confirm Reselect Popup");
			g_CookingDungeon.ConfirmReselectCook();
			s_nTryCount++;
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[Cooking Dungeon] SubPopup closed");
			m_nStatus = ECDS_SelectCook;
			CAutoEngine::SleepEngine(1000);
		}
	}
	break;
	case ECDS_SelIngredient:
	{
		if (m_nCookSelCount > 4)
		{
			XMsg(L"[Cooking Dungeon] Select Cooking finished");
			m_nCookSelCount = 0;
			m_nEnterTryCnt = 0;
			m_nStatus = ECDS_Enter;
		}
		else
		{
			XMsg(L"[Cooking Dungeon] Select Cook Ingredient(%d)", m_nCookSelCount);
			g_CookingDungeon.SelectCookngredient(m_nCookSelCount);
			m_nCookSelCount += 2;
		}
	}
	break;
	case ECDS_Enter:
	{
		XMsg(L"[Cooking Dungeon] ECDS_Enter");
		if (IsDie())
		{
			XMsg(L"[Cooking Dungeon] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		/*else if (g_GameActor.IsInTown() == FALSE)
		{
			XMsg(L"[Daily Dungeon] Character is not in town");
			g_AutoMap.ReturnTown();
			CAutoEngine::SleepEngine(2000);
		}*/

		if (IsNowTopWidget(L"CookingMultipleUseTicketPopup(Clone)", NULL))
		{
			_SendLog(L"進入湯寶寶");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_ENTER_COOKINGDG));
			/*m_nEnterTryCnt++;
			if (m_nEnterTryCnt > 3)
			{
				_SendLog(L"進入湯寶寶失敗");
				m_nStatus = ECDS_Close;
			}*/
			CAutoEngine::SleepEngine(1500);
			break;
		}

		if (g_CookingDungeon.IsInDungeon() == FALSE)
		{
			if (g_Party.IsInParty())
			{
				_SendLog(L"退出隊伍(4)");
				g_Party.LeaveParty();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			if (m_bEnterTried)
			{
				m_nCookingIndex++;
				XMsg(L"[Cooking Dungeon] Enter Cooking failed, try again(%d)", m_nCookingIndex);
				g_CookingDungeon.CloseDungeon();
				m_nStatus = ECDS_Decide;

				m_bEnterDungeon = TRUE;
				m_dwEnterCount++;
				g_ComUIManager.SendDungeonCount(e_SO_UI_CookingCount, m_dwEnterCount);
			}
			else
			{
				XMsg(L"[Cooking Dungeon] Enter Cooking ");
				g_CookingDungeon.EnterDungeon();
				m_bEnterTried = TRUE;
				CAutoEngine::SleepEngine(3000);
			}
		}
		else
			m_nStatus = ECDS_Decide;
		break;
	}
	case ECDS_Close:
	{
		XMsg(L"[Cooking Dungeon] ECDS_Close");
		if (GetUPanelWithName("AllClearPopup"))
		{
			XMsg(L"Exit Cooking Dungeon");
			g_CookingDungeon.Finish();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		g_CookingDungeon.Finish();

		/*if (IsMainInterfaceBackground() == FALSE)
		{
			XMsg(L"[MapleAdventure] Make background maininterface");
			InputKeyEscape();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else*/
		{
			m_bEnterDungeon = TRUE;
			m_dwEnterCount++;
			//g_ComUIManager.SendDungeonCount(e_SO_UI_CookingCount, m_dwEnterCount);
			m_nStatus = ECDS_Finish;
		}
		CAutoEngine::SleepEngine(2000);
		break;
	}
	break;
	case ECDS_Finish:
	{
		XMsg(L"[Cooking Dungeon] ECDS_Finish");

		/*if (GetUPanelWithName("AllClearPopup"))
		{
			XMsg(L"Exit Cooking Dungeon");
			g_CookingDungeon.Finish();
			CAutoEngine::SleepEngine(3000);
			break;
		}*/

		if (g_CookingDungeon.IsHuntFinish() == TRUE || g_CookingDungeon.IsDie() == TRUE || g_CookingDungeon.GetCommonDungeonExitPopupField())
		{
			XMsg(L"[Cooking Dungeon] Exit Dungeon");
			g_CookingDungeon.Finish();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_bEnterDungeon = FALSE;
		m_nStatus = ECDS_OpenContents;
		break;
	}
	default:
		break;
	}
#endif
	return bRet;
}