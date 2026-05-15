#include "stdafx.h"
#include "AutoInit.h"
#include "../core/dungeon.h"
#include "../core/Skill.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/Auction.h"
#include "../core/Quest.h"
#include "../core/Forge.h"
#include "../core/Shop.h"
#include "SettingInfo.h"
#include "../core/core.h"
#include "../AutoEngine.h"
#include "../ComUIManager.h"

CAutoInit g_AutoInit;

CAutoInit::CAutoInit()
{
	m_bDayPass = FALSE;
	ResetInit();
}

CAutoInit::~CAutoInit()
{
}

BOOL CAutoInit::IsInitializeFinished()
{
	return !m_bInit;
}

void CAutoInit::ResetInit(BOOL bDayPass/*=FALSE*/)
{
	XMsg(L"[Auto Init] Reset Initialize Game Info =================");
	m_bInit = TRUE;
	m_nStatus = e_InitStatus_None;
	if (bDayPass == TRUE)
		m_bDayPass = TRUE;
	srand(GetTickCount());
	m_dwWaitTimeMiliSecond = (rand() % 600) * 1000;
	m_dwCalcStartTime = 0;
}

void CAutoInit::ResetOnlyAuction()
{
	m_bInit = TRUE;
	m_nStatus = e_InitStatus_OpenAuction;
}

BOOL CAutoInit::OnProc()
{
	BOOL bRet = Proc_Continue;

	if (g_Character.GetCurLevel() < 15)
		return bRet;

	if (g_Skill.GetGlobalFeverBuffCtrl() == 0 && (g_Quest.GetQuestDialogCtrl() || g_Quest.GetQuestRewardPopupCtrl()))
		return bRet;

	if (m_bInit == TRUE)
	{
		if (m_dwCalcStartTime == 0)
			m_dwCalcStartTime = GetTickCount64();
#if 0
		if (GetTickCount64() - m_dwCalcStartTime < m_dwWaitTimeMiliSecond)
			return bRet;
#endif

		if (g_Forge.IsOpenForge() || g_ShopInfo.IsOpenShop()/* || g_Auction.IsOpenAuction()*/)
			return bRet;

		static QWORD s_dwLastActionTime = 0;

		bRet = Proc_Return;
		switch (m_nStatus)
		{
		case e_InitStatus_None:
		{
			s_dwLastActionTime = 0;
			m_nStatus = e_InitStatus_OpenMenu;
			break;
		}
		case e_InitStatus_OpenMenu:
		{
			if (IsMainMenuOpen())
				m_nStatus = e_InitStatus_CloseMenu;
			else
			{
				OpenMainMenu();
			}
			CAutoEngine::SleepEngine(3000);
		}
		break;
		case e_InitStatus_CloseMenu:
		{
			if (IsMainMenuOpen())
			{
				CloseMainMenu();
				CAutoEngine::SleepEngine(1000);
			}
			else
				m_nStatus = e_InitStatus_OpenQuickContents;
		}
		break;
		case e_InitStatus_OpenQuickContents:
		{
			if (g_SettingInfo.GetAdditional()->bHuntMiniBeforeLogout == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Daily) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Mini) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Elite) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Mulung) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Evolving) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Pyramid) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Monster) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_GuildLadder) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Dimension) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Expedition) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_Cooking) == FALSE &&
				g_SettingInfo.IsExistSchedule(e_HuntArea_MonsterPark) == FALSE)
			{
				XMsg(L"[Auto Init] No need to open quick contents");
				m_nStatus = e_InitStatus_CloseQuickContents;
				break;
			}

			if (s_dwLastActionTime == 0)
				s_dwLastActionTime = GetTickCount64();

			if (GetTickCount64() - s_dwLastActionTime > 60 * 1000)
			{
				XMsg(L"[Auto Init] OpenQuickContents Failed, finish init proc");
				s_dwLastActionTime = 0;
				m_nStatus = e_InitStatus_CloseFeverBuff;
				break;
			}

			XMsg(L"[Auto Init] e_InitStatus_OpenQuickContents");
			if (g_Dungeon.IsOpenQuickContents() == FALSE)
			{
				g_Dungeon.OpenQuickContents();
				XMsg(L"[Auto Init] Open Quick Contents.");
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				m_nStatus = e_InitStatus_CloseQuickContents;
				CAutoEngine::SleepEngine(12000);
			}
			break;
		}
		case e_InitStatus_CloseQuickContents:
		{
			XMsg(L"[Auto Init] e_InitStatus_CloseQuickContents");
// 			if (g_Dungeon.IsOpenQuickContents() == TRUE)
// 			{
				g_Dungeon.CloseQuickContents();
				XMsg(L"[Auto Init] Close Quick Contents.");
				CAutoEngine::SleepEngine(2000);
// 			}
// 			else
// 			{
				XMsg(L"[Auto Init] UseAuctionGlobal [%d] CurLevel [%d]", g_bUseAuctionGlobal, g_Character.GetCurLevel());
				if(g_bUseAuctionGlobal == TRUE && g_Character.GetCurLevel() > 35)
					m_nStatus = e_InitStatus_OpenAuction;
				else
					m_nStatus = e_InitStatus_OpenFeverBuff;
//			}
			break;
		}
		case e_InitStatus_OpenAuction:
		{
			XMsg(L"[Auto Init] e_InitStatus_OpenAuction");

			if (g_bAutoTradeMode == FALSE && (g_bUseAuctionGlobal == FALSE || g_SettingInfo.GetAuction()->bUse == FALSE))
			{
				XMsg(L"[Auto Init] No need to open auction");
				m_nStatus = e_InitStatus_CloseAuction;
				break;
			}

			if (g_Auction.IsOpenAuction())
			{
				m_nStatus = e_InitStatus_CloseAuction;
			}
			else
			{
				g_Auction.OpenAuction();
				XMsg(L"[Auto Init] Open auction");
				CAutoEngine::SleepEngine(5000);
			}
			break;
		}
		case e_InitStatus_CloseAuction:
		{
			if (g_Auction.IsOpenAuction())
			{
				if (m_bDayPass == TRUE)
				{
					g_Auction.ResetAuctionTodayBuyCount();
					_SendLog(L"Reset Auction buyed count <%d>", g_Auction.GetAuctionTodayBuyCount());
					m_bDayPass = FALSE;
				}
				g_Auction.CloseAuction();
				XMsg(L"[Auto Init] Auction is opened, close auction");
			}
			else
			{
				m_nStatus = e_InitStatus_OpenFeverBuff;
			}
			break;
		}
		case e_InitStatus_OpenFeverBuff:
		{
			XMsg(L"[Auto Init] e_InitStatus_OpenFeverBuff");
			if (g_SettingInfo.GetMajor()->bBuyFeverBuff == FALSE)
			{
				XMsg(L"[Auto Init] Not set to buy feverbuff, no open dlg");
				m_nStatus = e_InitStatus_CloseFeverBuff;
				break;
			}

			if (g_Skill.GetGlobalFeverBuffCtrl() == 0)
			{
				XMsg(L"[Auto Init] Open Fever buy dialog");
				g_Skill.OpenFeverDlg();
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[Auto Init] Fever buy dialog is opened");
				m_nStatus = e_InitStatus_CloseFeverBuff;
			}
			break;
		}
		case e_InitStatus_CloseFeverBuff:
		{
			XMsg(L"[Auto Init] e_InitStatus_CloseFeverBuff");
			if (g_Skill.GetGlobalFeverBuffCtrl())
			{
				XMsg(L"[Auto Init] Close Fever buy dialog");
				//SetClickButtonWithoutHandle();
				g_Skill.CloseFeverDlg();
				CAutoEngine::SleepEngine(500);
			}
			/*else if (IsAutoPlaying() == TRUE)
			{
				XMsg(L"[Auto Init] Stop Auto Playing");
				StartAutoPlay(FALSE);
				CAutoEngine::SleepEngine(1000);
			}*/
			else
			{
				/*if (g_Character.IsPlayerMemoValid() == FALSE)
				{
					char* szCharacterMemo = GetRandomMemoString();
					XMsg(L"[Auto Init] Set Random Player Memo(%s)", szCharacterMemo);
					g_Character.SetPlayerMemo(szCharacterMemo);
					CAutoEngine::SleepEngine(2000);
					break;
				}*/
				if(m_bDayPass == FALSE && IsInAnyDungeon())
				{
					_SendLog(L"確認角色位置");
					g_Dungeon.ExitDungeonEx();
					break;
				}
				m_nStatus = e_InitStatus_None;
				m_dwCalcStartTime = 0;
				m_bInit = FALSE;
			}
			break;
		}
		default:
			break;
		}
	}

	return bRet;
}