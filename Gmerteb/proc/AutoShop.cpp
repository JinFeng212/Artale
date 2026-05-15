#include "stdafx.h"
#include <stdlib.h>
#include <vector>
#include "AutoShop.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/Inven.h"
#include "../core/Shop.h"
#include "../core/Mail.h"
#include "../core/Duty.h"
#include "../core/reward.h"
#include "../core/Forge.h"
#include "../core/GameMap.h"
#include "../core/Skill.h"
#include "../core/Auction.h"
#include "../core/Quest.h"
#include "AutoTreasureBoxOnce.h"
#include "SettingInfo.h"
#include "../AutoEngine.h"
#include "AutoHunt.h"
#include "AutoSkill.h"
#include "JewelCombine.h"
#include "AutoProtect.h"
#include "../core/EliteDungeon.h"
#include "AutoDuty.h"
#include "../core/core.h"
#include "../core/asmfunc.h"
#include "../ComUIManager.h"
#include "../data/data.h"
#include "AutoLogin.h"
#include "AutoForge.h"

CAutoShop g_AutoShop;

CAutoShop::CAutoShop()
{
	InitStatus();

	m_nSellBtnCount = 0;
	memset(m_arySellButtonList, 0, sizeof(m_arySellButtonList));

	m_nDisassemBtnCount = 0;
	memset(m_aryDisassemButtonList, 0, sizeof(m_aryDisassemButtonList));

	m_nBoostStatus = E_BOOST_DUTY_CHECK;
	InitShopSettingChange();
	m_pSubWBoxItemInfo = NULL;
	m_pGoldLeafBuyItem = NULL;
}

void CAutoShop::InitShopSettingChange()
{
	m_bChangedSellItemSetting = FALSE;
	m_bChangedDisassemItemSetting = FALSE;
}

CAutoShop::~CAutoShop()
{
}

void CAutoShop::InitDisassembleStatus(BOOL bFinished/*=FALSE*/)
{
	m_bDisassembledOnce = bFinished;
}

void CAutoShop::InitStatus()
{
	m_nChargeStatus = e_ChargeAutoPlayTime_Use;
	m_nInvenProcStatus = e_InvenProcStatus_None;
	m_nDisassembleStatus = e_DisassembleStatus_Open;
	m_nSellStatus = e_SellStatus_Open;
	m_nAbrasiveSellState = e_SellStatus_Open;
	m_nBuyStatus = e_BuyStatus_None;
	m_nGoldBuyStatus = e_BuyStatus_None;
	m_nGoldLeafStatus = e_DGBuyStatus_None;
	m_nInvenProcCount = 0;
	m_nTreasureStatus = e_TreasureStatus_Decide;
	m_nMiniTicketStatus = e_MiniTicketStatus_Init;
	m_nChoiceBoxStatus = e_ChoiceBoxStatus_Decide;
	m_nChoiceBoxPackage = e_ChoiceBoxStatus_Decide;
	m_nRandomBoxStatus = e_RandomBoxStatus_Decide;
	m_nNewTreasureBoxStatus = e_NewTreasureBox_Decide;

	m_bBuyReturnSheet = FALSE;
	m_bClassOptionChoiceBox = FALSE;
	m_bIsJobSelectBox = FALSE;
	m_bIsWhiteWeaponBox = FALSE;

	m_nAbrasiveCheckCount = 0;
	m_dwPrevSellTick = 0;
	m_dwLastAbrasiveSellTick = 0;
	m_bNewTreasureBoxBuyed = FALSE;
	m_bDisassembledOnce = FALSE;
}

BOOL CAutoShop::OnProc()
{
	BOOL bRet = Proc_Continue;

	XMsg(L"[XLOG][METALOGIC]-------------1----------------");
	if (g_SettingInfo.GetMajor()->bBuyFeverBuff)
	{
		bRet = OnBuyFeverBuffProc();
		if (bRet == Proc_Return)
			return bRet;
	}

	XMsg(L"[XLOG][METALOGIC]-------------3----------------");
	bRet = OnRestRewardProc();
	if (bRet == Proc_Return)
		return bRet;

#if 1
	XMsg(L"[XLOG][METALOGIC]-------------4----------------");
	bRet = OnConnectionRewardProc();
	if (bRet == Proc_Return)
		return bRet;
#endif

	XMsg(L"[XLOG][METALOGIC]-------------5----------------");
	bRet = OnDutyRewardProc();
	if (bRet == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][METALOGIC]-------------5<2>----------------");
	if (g_SettingInfo.GetMajor()->bNeverReceiveLevelupReward == FALSE)
	{
		bRet = g_Reward.OnRecvMapleMPassRewardProc();
		if (bRet == Proc_Return)
			return bRet;
	}

#if 0
	XMsg(L"[XLOG][METALOGIC]-------------5<3>----------------");
	if (g_SettingInfo.GetMajor()->bReceiveFootstepMission == TRUE)
	{
#if 0
		bRet = g_Reward.RecvFootStepRewardProc();
#else
		bRet = g_Reward.RecvIceAndBurnMissionProc();
#endif
		if (bRet == Proc_Return)
			return bRet;
	}
#endif

	XMsg(L"[XLOG][METALOGIC]-------------6----------------");

	if (g_bNoUseAllItem == FALSE)
	{
		bRet = g_AutoShop.OnUseMesoTicketProc();
		if (bRet == Proc_Return)
			return bRet;
	}

	bRet = OnBuySubWeaponProc();
	if (bRet == Proc_Return)
		return bRet;

	bRet = OnBuyShopItemProc();
	if (bRet == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][METALOGIC]-------------9----------------");
	bRet = OnSkillPointProc();
	if (bRet == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][METALOGIC]-------------10----------------");
	bRet = OnMountSkillProc();
	if (bRet == Proc_Return)
		return bRet;

	/*XMsg(L"-------------11----------------");
	bRet = OnTreasureBoxProc();
	if (bRet == Proc_Return)
		return bRet;*/

	XMsg(L"[XLOG][METALOGIC]-------------11----------------");
	bRet = OnOpenNewTreasureBoxProc();
	if (bRet == Proc_Return)
		return bRet;

	if (g_AutoBuyTreasureOnce.OnOpenSubWeaponTreasureProc() == Proc_Return)
		return Proc_Return;

	if (g_AutoBuyTreasureOnce.OnOpenSuperTreasureBoxProc() == Proc_Return)
		return Proc_Return;

	if (g_bNoUseAllItem == FALSE)
	{
		XMsg(L"[XLOG][METALOGIC]-------------12----------------");
		//if (g_JewelCombine.GetJewelRenewal() == 0)
		{
			bRet = OnOpenQuestRewardRandomBoxProc();
			if (bRet == Proc_Return)
				return bRet;
		}

		XMsg(L"[XLOG][METALOGIC]-------------13----------------");
		bRet = OnOpenQuestRewardBoxProc();
		if (bRet == Proc_Return)
			return bRet;

		XMsg(L"[XLOG][METALOGIC]-------------13(2)----------------");

		bRet = OpenBoxPackageProc();
		if (bRet == Proc_Return)
			return bRet;

		XMsg(L"[XLOG][METALOGIC]-------------14----------------");

		bRet = OpenChoiceBoxPackageProc();
		if (bRet == Proc_Return)
			return bRet;

		XMsg(L"[XLOG][METALOGIC]-------------15----------------");
		bRet = OnExpandSlotProc();
		if (bRet == Proc_Return)
			return bRet;
	}

	XMsg(L"[XLOG][METALOGIC]-------------16----------------");
	bRet = OnQuestThemeRewardProc();
	if (bRet == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][METALOGIC]-------------Finish----------------");
	return bRet;
}

BOOL CAutoShop::OnChargeAutoPlayTimeProc()
{
	BOOL bRet = Proc_Continue;

	if (g_Character.GetCurLevel() < 20)
	{
		return bRet;
	}

	switch (m_nChargeStatus)
	{
	case e_ChargeAutoPlayTime_Use:
	{
		QWORD dwPlayTime = GetAutoPlayTime();
		DWORD bIsFreeTime = IsAutoPlayPopup_IsFreeTime();

		/*static DWORD dwPrevCheckTime = GetTickCount64();
		if (GetTickCount64() - dwPrevCheckTime < 60 * 1000)
			break;
		dwPrevCheckTime = GetTickCount64();*/

		if (dwPlayTime <= 200 * 60 && IsAutoPlayPopup_IsFreeTime() == TRUE)
		{
			XMsg(L"[Charge AutoPlayTime] Use Free charge time. Current time [%d]", dwPlayTime);
			ChargeFreeAutoPlayTime();
			m_nChargeStatus = e_ChargeAutoPlayTime_Close;
			CAutoEngine::SleepEngine(1500);
			bRet = Proc_Return;
		}
		else if (g_SettingInfo.GetMajor()->bAutoChargeAutoHuntTime && IsAutoPlayPopup_IsFreeTime() == FALSE && dwPlayTime <= 200 * 60 && g_InvenInfo.IsExistChargeAutoPlayTime() == TRUE)
		{
			XMsg(L"[Charge AutoPlayTime] Exist charge auto play time ticket. Current time [%d]", dwPlayTime);
			g_InvenInfo.UseChargeAutoPlayTime();
			m_nChargeStatus = e_ChargeAutoPlayTime_Close;
			CAutoEngine::SleepEngine(1500);
			bRet = Proc_Return;
		}
		else if (IsShowAutoPlayPopup() == TRUE)
		{
			XMsg(L"[Charge AutoPlayTime] Unknown error. Open auto play popup.");
			m_nChargeStatus = e_ChargeAutoPlayTime_Close;
			bRet = Proc_Return;
		}
		break;
	}
	case e_ChargeAutoPlayTime_Close:
	{
		XMsg(L"[Charge AutoPlayTime] Close auto play popup.");
		if (IsShowAutoPlayPopup() == TRUE)
		{
			CloseAutoPlayPopup();
			CAutoEngine::SleepEngine(1000);
		}
		m_nChargeStatus = e_ChargeAutoPlayTime_Use;
		bRet = Proc_Return;
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoShop::OnRestRewardProc()
{
	BOOL bRet = Proc_Continue;

	static BOOL bSelTab = FALSE;
#if 1
	if (g_SettingInfo.GetMajor()->bRestReward == 1)
	{
		if (g_Reward.IsExistRestReward() == TRUE)
		{
			if (g_Reward.IsCombinedDutyPopupShow())
			{
				if (bSelTab == TRUE)
				{
					XMsg(L"[Rest Reward] Receive Rest Reward.");
					//g_Reward.RecvRestReward(0);
					g_Reward.RecvNewRestReward();
					CAutoEngine::SleepEngine(2000);
				}
				else
				{
					XMsg(L"[Rest Reward] Select rest reward tab");
					//CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMBINED_DUTY_CHANGE_TAB), 8, 1, -1);
					//g_Reward.SelectCombinedDutyTab(6);
					bSelTab = TRUE;
					CAutoEngine::SleepEngine(2000);
				}
			}
			else
			{
				XMsg(L"[Rest Reward] Open combined duty to receive Rest Reward");
				FnCallwith11Param(1, 0x227, 0x10, 0, 0, 1, 0, 0, 0, -1, 0, Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY)); // 0x11
				CAutoEngine::SleepEngine(5000);
			}
			bRet = Proc_Return;
		}
		else
		{
			if (bSelTab == TRUE)
			{
				if (g_Reward.IsCombinedDutyPopupShow() == TRUE)
				{
					g_Reward.CloseCombinedDuty();
					bSelTab = FALSE;
					CAutoEngine::SleepEngine(2000);
					bRet = Proc_Return;
				}
			}
		}
	}
#endif

	return bRet;
}

BOOL CAutoShop::OnConnectionRewardProc()
{
	BOOL bRet = Proc_Continue;
	static QWORD dwPrevCheckTime = 0;

	if (g_SettingInfo.GetMajor()->bEventReward == 1)
	{
		QWORD dwCurTime = GetTickCount64();
		if (dwCurTime - dwPrevCheckTime > LD_CONNECT_REWARD_CHECK_INTERVAL)
		{
			if (g_Reward.IsExistConnectionReward() == TRUE)
			{
				XMsg(L"[Connection Reward] Receive Connection Reward.");
				g_Reward.RecvConnectionReward();
				CAutoEngine::SleepEngine(1000);
				bRet = Proc_Return;
			}

			dwPrevCheckTime = dwCurTime;
		}
	}

	return bRet;
}

BOOL CAutoShop::OnRecvPostProc()
{
	BOOL bRet = Proc_Continue;

	if (g_EliteDungeon.IsInDungeon() == TRUE)
		return bRet;

	static QWORD s_dwPrevRecvPostTime = GetTickCount64();
	static int s_dwRecvPostInterval = 0;
	if (s_dwRecvPostInterval == 0)
		s_dwRecvPostInterval = 10;

	static int s_bRecvPostNum = 0;
	if (g_SettingInfo.GetMajor()->bRecvPost == 1 && GetTickCount64() - s_dwPrevRecvPostTime > s_dwRecvPostInterval * 1000)
	{
		XMsg(L"Check Exist mail(%d)", s_bRecvPostNum);
		s_dwPrevRecvPostTime = GetTickCount64();
		s_dwRecvPostInterval = 120 + rand() % 120;
		s_bRecvPostNum = s_bRecvPostNum + 1;

		/*if (g_Mail.GetNewMailCount(e_Mail_Type_User) > 0)
		{*/
			if (s_bRecvPostNum % 2 == 1)
			{
				XMsg(L"Check Exist user mail. Receive user mail.");
				if (g_Mail.AcceptMail(e_Mail_Type_User) == Proc_Return)
				{
					CAutoEngine::SleepEngine(500);
					bRet = Proc_Return;
				}
			}
			else
			{
				XMsg(L"Check Exist account mail. Receive account mail.");
				if (g_Mail.AcceptMail(e_Mail_Type_Account) == Proc_Return)
				{
					CAutoEngine::SleepEngine(500);
					bRet = Proc_Return;
				}
			}
		/*}*/
		//if (g_Mail.GetNewMailCount(e_Mail_Type_Account) > 0)
	}

	return bRet;
}

BOOL CAutoShop::OnDailyDutyRewardProc()
{
	DutyInfo* pDutyInfo = g_Duty.GetRecvDailyDuty();
	if (pDutyInfo != NULL)
	{
		XMsg(L"[DailyDuty] Receive daily duty");
		g_Duty.ReceiveDuty(pDutyInfo);
		CAutoEngine::SleepEngine(1000);
		return Proc_Return;
	}
		
	return Proc_Continue;
}

BOOL CAutoShop::OpenBoostDutyProc()
{
	static int s_nTryCnt = 0;
	switch (m_nBoostStatus)
	{
	case E_BOOST_DUTY_CHECK:
	{
		if (g_SettingInfo.GetMajor()->bAutoRune == FALSE)
			return Proc_Continue;
		if (g_Character.m_nCurOrderNo != 0)
			return Proc_Continue;

		static QWORD s_qwLastCheckTick = GetTickCount64();
		if (GetTickCount64() - s_qwLastCheckTick < 60 * 1000)
			return Proc_Continue;
		s_qwLastCheckTick = GetTickCount64();

		if (g_Character.GetCurLevel() >= 150 ||
			g_Duty.IsBoostDutyMissionOpened() == TRUE ||
			g_Duty.IsBoostDutyMissionAvailable() == FALSE)
			return Proc_Continue;

		m_nBoostStatus = E_BOOST_DUTY_BOOST;
	}
	break;
	case E_BOOST_DUTY_BOOST:
	{
		if (g_Duty.GetBoostDutyMission() == FALSE)
		{
			_SendLog(L"打開咪歐任務");
			g_Duty.OpenBoostDutyMission();
			CAutoEngine::SleepEngine(4000);
			break;
		}

		m_nBoostStatus = E_BOOST_DUTY_OPEN;
	}
	break;
	case E_BOOST_DUTY_OPEN:
	{
		if (g_Duty.IsBoostDutyMissionOpened())
		{
			XMsg(L"Boost Duty opened, move to close");
			m_nBoostStatus = E_BOOST_DUTY_CLOSE;
			break;
		}

		if (g_Duty.GetBoostDutySelectPopup())
		{
			XMsg(L"Select Boost Duty Character");
			g_Duty.SelectBoostDutyCharac();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		XMsg(L"Open Boost Duty Select Popup");
		s_nTryCnt++;
		if (s_nTryCnt >= 3)
		{
			XMsg(L"Boost Duty opened, move to close");
			m_nBoostStatus = E_BOOST_DUTY_CLOSE;
			break;
		}
		g_Duty.OpenBoostDutySelectPopup();
		CAutoEngine::SleepEngine(1000);
		break;
	}
	break;
	case E_BOOST_DUTY_CLOSE:
	{
		if (g_Duty.GetBoostDutyMission())
		{
			XMsg(L"Close Boost Duty Mission");
			g_Duty.CloseBoostDutyMission();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		m_nBoostStatus = E_BOOST_DUTY_FINISH;
	}
	case E_BOOST_DUTY_FINISH:
		return Proc_Continue;
	}

	return Proc_Return;
}

BOOL CAutoShop::OnDutyRewardProc()
{
	BOOL bRet = Proc_Continue;

	if (g_EliteDungeon.IsInDungeon())
		return bRet;

	MajorSetting* pMajorSetting = g_SettingInfo.GetMajor();

	DutyInfo* pDutyInfo = NULL;

	if (OpenBoostDutyProc() == Proc_Return)
		return Proc_Return;

	if (g_SettingInfo.GetMajor()->bAutoRune == TRUE &&
		g_Duty.IsBoostDutyRecvAvailable() &&
		g_Forge.IsOpenForge() == FALSE &&
		g_Duty.IsMeBoostDutyCharac() &&
		g_Duty.RecvBoostDutyChapterReward() == Proc_Return)
		return Proc_Return;

	if (pMajorSetting->bTaskReward == 1)
	{
		if (OnDailyDutyRewardProc() == Proc_Return)
			return Proc_Return;

		pDutyInfo = g_Duty.GetRecvDailyHunt();
		if (pDutyInfo == NULL)
			pDutyInfo = g_Duty.GetRecvWeeklyDuty();
		if (pDutyInfo == NULL)
			pDutyInfo = g_Duty.GetRecvWeeklyActiveMission();
		if (pDutyInfo == NULL)
			pDutyInfo = g_Duty.GetRecvArchieveDuty();
		if (pDutyInfo == NULL && 
			g_SettingInfo.GetMajor()->bAutoRune == TRUE &&
			g_Duty.IsBoostDutyRecvAvailable() && 
			g_Forge.IsOpenForge() == FALSE)
		{
			pDutyInfo = g_Duty.GetRecvBoostDuty();
		}


		static QWORD dwPrevTryTime = GetTickCount64();
		if (GetTickCount64() - dwPrevTryTime > 10 * 1000)
		{
			if (pDutyInfo != NULL)
			{
				XMsg(L"[Duty Reward] Recevie Duty Reward.");
				UINT_PTR dwRecv = g_Duty.ReceiveDuty(pDutyInfo);
				if (dwRecv != 0)
				{
					CAutoEngine::SleepEngine(1000);
					bRet = Proc_Return;
				}
			}
#if 0
			else
			{
				DWORD dwHour = GetCurrentHour();
				DWORD dwMinute = GetCurrentMinute();
				//XMsg(L"[Weekly Buy Duty] Recevie Duty Reward(%d) %d,%lld,%d", g_SettingInfo.GetMajor()->bBuyMesoReward, dwHour, g_InvenInfo.GetGameMoney(), g_Character.GetCurLevel());

				if (g_SettingInfo.GetMajor()->bBuyMesoReward)
				{
					if (dwHour >= 2 && g_InvenInfo.GetGameMoney() > 50 * 10000 && g_Character.GetCurLevel() > 40)
					{
						pDutyInfo = g_Duty.GetCollectEquipWeeklyDuty((WCHAR*)L"UsePotion");
						if (pDutyInfo == NULL)
							pDutyInfo = g_Duty.GetCollectEquipWeeklyDuty((WCHAR*)L"CollectEquipGrade");
						if (pDutyInfo == NULL)
							pDutyInfo = g_Duty.GetCollectEquipWeeklyDuty((WCHAR*)L"EquipLevelUp");
						if (pDutyInfo == NULL)
							pDutyInfo = g_Duty.GetCollectEquipWeeklyDuty((WCHAR*)L"KillMonster");
						if (pDutyInfo == NULL)
							pDutyInfo = g_Duty.GetCollectEquipWeeklyDuty((WCHAR*)L"DailyDungeonClear");
						if (pDutyInfo)
						{
							XMsg(L"[Duty Reward] Recevie Weekly Duty Reward with Adena");
							DWORD dwRecv = g_Duty.ReceiveBuyDuty(pDutyInfo);
							if (dwRecv != 0)
							{
								CAutoEngine::SleepEngine(1000);
								bRet = Proc_Return;
							}
						}
					}
				}
			}
#endif
			dwPrevTryTime = GetTickCount64();
		}
	}

	if (bRet != Proc_Return)
	{
		//XMsg(L"[Event Duty] Receive able duty count <%d>", g_Duty.GetRecvableEventRewardCnt());
		if (pMajorSetting->bEventReward == 1 && /*(g_Duty.CheckEventReward() || */g_Duty.GetRecvableEventRewardCnt() > 0/*)*/)
		{
			pDutyInfo = g_Duty.GetRecvEventDuty();
			if (pDutyInfo != NULL)
			{
				XMsg(L"[Duty Reward] Receive event reward[%s]", pDutyInfo->szType);
				g_Duty.SendEventDuty(pDutyInfo->dwId);
				CAutoEngine::SleepEngine(1000);
				bRet = Proc_Return;
			}
		}
	}

	return bRet;
}

BOOL CAutoShop::OnInvenProc()
{
	BOOL bRet = Proc_Continue;

	DWORD bDisassemble = g_SettingInfo.GetMajor()->bAutoDisassemble;
	DWORD bSell = g_SettingInfo.GetMajor()->bAutoSell;
	if (g_InvenInfo.GetInvenSize() <= g_InvenInfo.GetInvenNumerableItemCount())
		bSell = 1;
	if (g_AutoBuyTreasureOnce.IsOpeningTreasureBox50())
		return Proc_Continue;

	if (bDisassemble == 1 || bSell == 1)
	{
		bRet = Proc_Return;
		switch (m_nInvenProcStatus)
		{
		case e_InvenProcStatus_None:
		{
			if (g_bSellItemBeforeBuy || 
				((g_InvenInfo.GetInvenSize() <= g_InvenInfo.GetInvenNumerableItemCount() + GD_INVEN_FULL_DETECT_SLOT_COUNT) && GetTickCount64() - m_dwPrevSellTick > 5 * 60 * 1000))
			{
				XMsg(L"Inventory full or Dispose items before buying potion(%d, %d/%d)", g_bSellItemBeforeBuy, g_InvenInfo.GetInvenNumerableItemCount(), g_InvenInfo.GetInvenSize());
				m_nInvenProcStatus = e_InvenProcStatus_ReturnTown;
				//g_AutoHunt.Stop();
				g_AutoProtect.Pause();
				bRet = Proc_Return;
			}
			else
			{
				bRet = Proc_Continue;
				g_AutoProtect.Resume();
			}
			break;
		}
		case e_InvenProcStatus_ReturnTown:
		{
			if (g_SettingInfo.GetMajor()->bAutoChangeChannel == FALSE || g_GameMap.IsInTownMap())
			{
				XMsg(L"Start inventory proc");
				m_nInvenProcStatus = e_InvenProcStatus_Open;
			}
			else
			{
				/*
				if (g_GameMap.IsOpenWorldMap() == FALSE)
				{
					XMsg(L"[InvenProc] Open Map Window to Select Road");
					if (IsInAnyDungeon())
					{
						_SendLog(L"確認角色位置(5)");
						g_Dungeon.ExitDungeonEx();
						CAutoEngine::SleepEngine(3000);
						break;
					}
					g_GameMap.OpenWorldMap();
					CAutoEngine::SleepEngine(3000);
				}
				else
				{
					XMsg(L"[InvenProc] Move to e_InvenProcStatus_SelectTown");
					m_nInvenProcStatus = e_InvenProcStatus_SelectTown;
				}
				break;*/
				if (g_InvenInfo.GetReturnSheetCount() > 0)
					m_nInvenProcStatus = e_InvenProcStatus_UseRetureSheet;
				else
					m_nInvenProcStatus = e_InvenProcStatus_OpenShop;
			}
		}
		break;
		case e_InvenProcStatus_OpenShop:
		{
			XMsg(L"[InvenProc] Open shop.");
			g_ShopInfo.OpenShop();
			m_nInvenProcStatus = e_InvenProcStatus_ChangeGoodsTab;
			CAutoEngine::SleepEngine(5000);
			break;
		}
		break;
		case e_InvenProcStatus_ChangeGoodsTab:
		{
			XMsg(L"[InvenProc] Move Goods tab.");
			if (g_ShopInfo.GetSelectedSubTab() == 2)
			{
				XMsg(L"[InvenProc] Goods tab selected, move to buy");
				m_nInvenProcStatus = e_InvenProcStatus_BuyReturnSheet;
				g_ShopInfo.RefreshProductList(TRUE);
			}
			else
			{
				XMsg(L"[InvenProc] Select Goods tab.");
				CAutoEngine::SleepEngine(2000);
				g_ShopInfo.SelectPotionSubTab(2);
			}

			break;
		}
		break;
		case e_InvenProcStatus_BuyReturnSheet:
		{
			XMsg(L"[InvenProc] Buy Return Sheet.");
			g_ShopInfo.BuyReturnSheet(1);
			CAutoEngine::SleepEngine(2000);
			m_nInvenProcStatus = e_InvenProcStatus_CloseShop;
		}
		break;
		case e_InvenProcStatus_CloseShop:
		{
			XMsg(L"[InvenProc] e_InvenProcStatus_CloseShop");
			g_ShopInfo.CloseShop();
			m_nInvenProcStatus = e_InvenProcStatus_UseRetureSheet;
			CAutoEngine::SleepEngine(1000);
		}
		break;
		case e_InvenProcStatus_UseRetureSheet:
		{
			XMsg(L"[InvenProc] Move to e_InvenProcStatus_UseRetureSheet");
			g_InvenInfo.ReturnVillage();
			m_nInvenProcStatus = e_InvenProcStatus_Open;
			CAutoEngine::SleepEngine(3000);
			bRet = Proc_Return;
			break;
		}
		break;
		case e_InvenProcStatus_SelectTown:
		{
			XMsg(L"[InvenProc] e_InvenProcStatus_SelectTown");
			WCHAR szWorld[MEDIUM_STRING_LEN] = { 0, };
			UINT_PTR dwRoadPoint = 0, dwFlyweight = 0, dwDummy = 0;
			g_GameMap.GetRoadPoint(szWorld, dwRoadPoint, dwFlyweight, dwDummy);
			XMsg(L"[InvenProc] Town Road Flyweight:%X", dwRoadPoint);
			if (dwRoadPoint != 0)
			{
				XMsg(L"[InvenProc] Select Road");
				g_GameMap.SelectRoad(dwRoadPoint);
				m_nInvenProcStatus = e_InvenProcStatus_Teleport;
				CAutoEngine::SleepEngine(1500);
			}
			else
			{
				XMsg(L"[InvenProc] Not found Town, Move to next");
				g_GameMap.SelectNextWorldGroupSet();
				CAutoEngine::SleepEngine(500);
			}
		}
		break;
		case e_InvenProcStatus_Teleport:
		{
			XMsg(L"[InvenProc] e_InvenProcStatus_Teleport");
			g_GameMap.ClickTeleportButton();
			CAutoEngine::SleepEngine(2000);
			m_nInvenProcStatus = e_InvenProcStatus_TeleConfirm;
		}
		break;
		case e_InvenProcStatus_TeleConfirm:
		{
			XMsg(L"[InvenProc] e_InvenProcStatus_TeleConfirm");
			if (g_GameMap.IsOpenItemTeleportPopup() == TRUE)
			{
				XMsg(L"[InvenProc] Confirm Teleport");
				g_GameMap.ClickTeleportConfirm();
				m_nInvenProcStatus = e_InvenProcStatus_CloseMoveComplete;
				CAutoEngine::SleepEngine(4000);
			}
		}
		break;
		case e_InvenProcStatus_CloseMoveComplete:
		{
			if (g_GameMap.IsOpenTeleportComplete() == TRUE)
			{
				XMsg(L"[InvenProc] Close Teleport");
				g_GameMap.CloseTeleportComplete();
				CAutoEngine::SleepEngine(500);
			}
			m_nInvenProcStatus = e_InvenProcStatus_Open;
		}
		break;
		case e_InvenProcStatus_Open:
		{
			XMsg(L"Open inventory.");
			if (g_InvenInfo.IsOpenBag() == FALSE)
			{
				g_InvenInfo.OpenBag();
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				m_nInvenProcCount = 0;

				if (bDisassemble == 1/* && m_bDisassembledOnce == FALSE*/)
					m_nInvenProcStatus = e_InvenProcStatus_Disassemble;
				else if(bSell == 1)
					m_nInvenProcStatus = e_InvenProcStatus_Sell; 
				else 
					m_nInvenProcStatus = e_InvenProcStatus_Close;
				CAutoEngine::SleepEngine(6000);
			}
			bRet = Proc_Return;
			break;
		}
		case e_InvenProcStatus_Disassemble:
		{
			XMsg(L"Process disassemble.");
			bRet = OnDisassembleProc();
			if (bRet == Proc_Continue)
			{
				m_bDisassembledOnce = TRUE;
				m_nInvenProcCount = 0;
				if (bSell == 1)
					m_nInvenProcStatus = e_InvenProcStatus_Sell;
				else
					m_nInvenProcStatus = e_InvenProcStatus_Close;

				bRet = Proc_Return;
			}
			break;
		}
		case e_InvenProcStatus_Sell:
		{
			XMsg(L"Process sell.");
			bRet = OnSellItemProc();
			if (bRet == Proc_Continue)
			{
				m_dwPrevSellTick = GetTickCount64();
				m_nInvenProcStatus = e_InvenProcStatus_Close;
				bRet = Proc_Return;
			}
			break;
		}
		case e_InvenProcStatus_Close:
		{
			if (g_bSellItemBeforeBuy == TRUE)
				g_bSellItemBeforeBuy = FALSE;
			XMsg(L"Close inventory.");
			g_InvenInfo.CloseBag();
			m_nInvenProcStatus = e_InvenProcStatus_None;
			//GetNetwork()->SendCharInfoToUI();
			CAutoEngine::SleepEngine(2000);
			bRet = Proc_Return;
			break;
		}
		default:
			break;
		}
	}
	return bRet;
}

BOOL CAutoShop::OnDisassembleProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nDisassembleStatus)
	{
	case e_DisassembleStatus_Open:
	{
		XMsg(L"[Disassemble] Click disassemble button.");
		if (g_InvenInfo.IsShowDisassemble() == FALSE)
		{
			g_InvenInfo.ShowDisassemble();
			CAutoEngine::SleepEngine(3000);
		}
		m_nDisassembleStatus = e_DisassembleStatus_Start;
		break;
	}
	case e_DisassembleStatus_Start:
	{
		XMsg(L"[Disassemble] Click disassemble button in dissassemble dialog.");
		if (g_InvenInfo.IsShowDisassemble() == TRUE)
		{
			if (g_bChangeSellItemSetting && /*(IsSellAutoSettingValid(TRUE) == FALSE && */m_bChangedDisassemItemSetting == FALSE)
			{
				XMsg(L"[Disassemble] Open DisassemAutoSetting");

				m_nDisassemBtnCount = 0;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING; // public CUIButton IncludeMyRaceButton;
				m_nDisassemBtnCount++;
				if (g_bSellItemIncludeAccessory)
				{
					m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x10; // public CUIButton CheckAllEquipButton;
					m_nDisassemBtnCount++;
				}
				else
				{
					m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x18; // public CUIButton EquipWeaponButton;
					m_nDisassemBtnCount++;
					m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x28; // public CUIButton EquipArmorButton;
					m_nDisassemBtnCount++;
				}
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x48; // public CUIButton GradeNormalButton;
				m_nDisassemBtnCount++;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x50; // public CUIButton GradeRareButton;
				m_nDisassemBtnCount++;
				if (g_bSellItemIncludeEpicEquip)
				{
					m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x58; // 	public CUIButton GradeEpicButton;
					m_nDisassemBtnCount++;
				}
				if (g_bSellItemIncludeUniqEquip)
				{
					m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x60; // public CUIButton GradeUniqueButton;
					m_nDisassemBtnCount++;
				}
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x80; // public CUIButton PotentialNoneButton;
				m_nDisassemBtnCount++;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x88; // public CUIButton PotentialRareButton;
				m_nDisassemBtnCount++;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x90; // public CUIButton PotentialEpicButton;
				m_nDisassemBtnCount++;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0x98; // public CUIButton PotentialUniqueButton;
				m_nDisassemBtnCount++;
				m_aryDisassemButtonList[m_nDisassemBtnCount] = OFFSET_DISASSEM_AUTOSETTING + 0xA0; // public CUIButton PotentialLegendaryButton;
				m_nDisassemBtnCount++;

				m_bChangedDisassemItemSetting = TRUE;
				m_nDisassembleStatus = e_DisassembleStatus_OpenAutoSetting;
				break;
			}

			m_nDisassembleStatus = e_DisassembleStatus_Dissasem;
		}
		else
		{
			m_nDisassembleStatus = e_DisassembleStatus_Open;
		}
		break;
	}
	case e_DisassembleStatus_Dissasem:
	{
		if (g_InvenInfo.GetDisassembleCount() > 0 && m_nInvenProcCount < LD_MAX_SELL_COUNT)
		{
			m_nInvenProcCount++;
			g_InvenInfo.DisassembleAll();
			CAutoEngine::SleepEngine(3000);
			m_nDisassembleStatus = e_DisassembleStatus_Confirm;
		}
		else
		{
			m_nDisassembleStatus = e_DisassembleStatus_Close;
		}
	}
	break;
	case e_DisassembleStatus_OpenAutoSetting:
	{
		if (g_ShopInfo.GetDisassemSettingPopup() == 0)
		{
			XMsg(L"[Disassemble] Open Disassem setting popup");
			g_ShopInfo.OpenDisassemSettingPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			UINT_PTR dwBtn = GetInactiveDisassemButtton();
			if (dwBtn)
			{
				XMsg(L"[Disassemble] Activate Button(%X)", dwBtn);
				CUIButtonTouch(dwBtn);
				CAutoEngine::SleepEngine(500);
			}
			else
			{
				XMsg(L"[Disassemble] Activation complete");
				m_nDisassembleStatus = e_DisassembleStatus_Deactivate;
			}
		}
	}
	break;
	case e_DisassembleStatus_Deactivate:
	{
		if (g_ShopInfo.GetDisassemSettingPopup() == 0)
		{
			XMsg(L"[Disassemble] Disassem Auto Setting complete");
			m_nDisassembleStatus = e_DisassembleStatus_Dissasem;
			break;
		}

		UINT_PTR dwBtn = GetDeactivateDisassemButton();
		if (dwBtn)
		{
			XMsg(L"[Disassemble] Deactivate Button(%X)", dwBtn);
			CUIButtonTouch(dwBtn);
			CAutoEngine::SleepEngine(500);
		}
		else
		{
			XMsg(L"[Disassemble] DeActivation complete");
			UINT_PTR dwCtrl = g_ShopInfo.GetDisassemSettingPopup();
			if (dwCtrl)
				CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DISSASEM_AUTOSETTING_SAVE_CLOSE), dwCtrl);
			CAutoEngine::SleepEngine(1000);
		}
	}
	break;
	case e_DisassembleStatus_Confirm:
	{
		XMsg(L"[Disassemble] Click confirm button in disassemble confirm dialog.");
		g_InvenInfo.ConfirmDisassemble();
		CAutoEngine::SleepEngine(3000);
		m_nDisassembleStatus = e_DisassembleStatus_Unique;
		break;
	}
	case e_DisassembleStatus_Unique:
	{
		XMsg(L"[Disassemble] Check unique item.");
		if (g_InvenInfo.IsOpenCheckUniqueItem() == TRUE)
		{
			XMsg(L"[Disassemble] close checking unique item.");
			g_InvenInfo.CloseCheckUniqueItem();
			CAutoEngine::SleepEngine(1000);
		}
		m_nDisassembleStatus = e_DisassembleStatus_Result;
		break;
	}
	case e_DisassembleStatus_Result:
	{
		XMsg(L"[Disassemble] Click confirm button in disassemble dialog.");
		g_InvenInfo.ConfirmDisassembleResult();
		CAutoEngine::SleepEngine(3000);
		m_nDisassembleStatus = e_DisassembleStatus_Close;
		break;
	}
	case e_DisassembleStatus_Close:
	{
		XMsg(L"[Disassemble] Close disassemble dialog.");
		g_InvenInfo.CloseBag();
		CAutoEngine::SleepEngine(2000);
		g_ComUIManager.SendDungeonCount(e_SO_UI_DisassembleFinish, 1);
		m_nDisassembleStatus = e_DisassembleStatus_Open;
		bRet = Proc_Continue;
		break;
	}
	default:
		break;
	}

	return bRet;
}

UINT_PTR CAutoShop::GetInactiveSellButtton(DWORD& dwBtnOffset)
{
	UINT_PTR dwInactiveBtn = 0;
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl != 0)
	{
		for (int i = 0; i < m_nSellBtnCount; i++)
		{
			UINT_PTR dwBtn = __QWORD(dwCtrl + m_arySellButtonList[i]);
			if (dwBtn && CUIButton_Is_Active(dwBtn) == FALSE)
			{
				dwBtnOffset = m_arySellButtonList[i];
				dwInactiveBtn = dwBtn;
				break;
			}
		}
	}

	return dwInactiveBtn;
}

UINT_PTR CAutoShop::GetDeactivateSellButton()
{
	UINT_PTR dwInactiveBtn = 0;
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl != 0)
	{
		for (int i = OFFSET_SELL_AUTOSETTING + 8; i <= OFFSET_SELL_AUTOSETTING + 0x88; i += 8)
		{
			UINT_PTR dwBtn = __QWORD(dwCtrl + i);
			if (dwBtn && CUIButton_Is_Active(dwBtn))
			{
				BOOL bExist = FALSE;
				for (int ii = 0; ii < m_nSellBtnCount; ii++)
				{
					if (i == m_arySellButtonList[ii])
					{
						bExist = TRUE;
						break;
					}
				}

				if (bExist == FALSE)
				{
					dwInactiveBtn = dwBtn;
					break;
				}
			}
		}
	}

	return dwInactiveBtn;
}

BOOL ActivateAllPotionSell()
{
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl)
	{
		UINT_PTR dwPotionBtnList = __QWORD(dwCtrl + OFFSET_POTIONSETP_LIST);
		if (dwPotionBtnList)
		{
			UINT_PTR dwBtn = List_Get_Item(dwPotionBtnList, 0);
			if (dwBtn)
			{
				if (CUIButton_Is_Active(dwBtn))
					return TRUE;
				else
					CUIButtonTouch(dwBtn);
			}
		}
	}

	return FALSE;
}

BOOL ActivatePotionTab()
{
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl)
	{
		UINT_PTR dwTab2 = __QWORD(dwCtrl + OFFSET_SELL_AUTOSETTING - 0x38); // public CUIButton TabButton2;
		if (dwTab2)
		{
			if (CUIButton_Is_Active(dwTab2) == FALSE)
			{
				CUIButtonTouch(dwTab2);
			}
			else
				return TRUE;
		}
	}

	return FALSE;
}

void SetPotionRemainCount(BOOL bMp)
{
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl)
	{
		if(bMp)
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SET_MPPOTION_REMAIN_COUNT), dwCtrl, 200);
		else
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SET_HPPOTION_REMAIN_COUNT), dwCtrl, 200);
	}
}

void SetPotionStep(int nLevel)
{
	UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
	if (dwCtrl)
	{
		UINT_PTR dwList = __QWORD(dwCtrl + OFFSET_POTIONSETP_LIST);
		if (dwList)
		{
			int nCount = List_Get_Count(dwList);
			UINT_PTR dwButton = List_Get_Item(dwList, nLevel);
			if (dwButton)
				CUIButtonTouch(dwButton);
		}
	}
}

UINT_PTR CAutoShop::GetInactiveDisassemButtton()
{
	UINT_PTR dwInactiveBtn = 0;
	UINT_PTR dwCtrl = g_ShopInfo.GetDisassemSettingPopup();
	if (dwCtrl != 0)
	{
		for (int i = 0; i < m_nDisassemBtnCount; i++)
		{
			UINT_PTR dwBtn = __QWORD(dwCtrl + m_aryDisassemButtonList[i]);
			if (dwBtn && CUIButton_Is_Active(dwBtn) == FALSE)
			{
				dwInactiveBtn = dwBtn;
				break;
			}
		}
	}

	return dwInactiveBtn;
}

UINT_PTR CAutoShop::GetDeactivateDisassemButton()
{
	UINT_PTR dwInactiveBtn = 0;
	UINT_PTR dwCtrl = g_ShopInfo.GetDisassemSettingPopup();
	if (dwCtrl != 0)
	{
		for (int i = OFFSET_DISASSEM_AUTOSETTING + 8; i <= OFFSET_DISASSEM_AUTOSETTING + 0x78; i += 8)
		{
			UINT_PTR dwBtn = __QWORD(dwCtrl + i);
			if (dwBtn && CUIButton_Is_Active(dwBtn))
			{
				BOOL bExist = FALSE;
				for (int ii = 0; ii < m_nDisassemBtnCount; ii++)
				{
					if (i == m_aryDisassemButtonList[ii])
					{
						bExist = TRUE;
						break;
					}
				}

				if (bExist == FALSE)
				{
					dwInactiveBtn = dwBtn;
					break;
				}
			}
		}
	}

	return dwInactiveBtn;
}

BOOL CAutoShop::OnSellItemProc()
{
	BOOL bRet = Proc_Return;
	static DWORD dwConfirmCount = 0;
	static int nSellItemStackCount = 0;

	static UINT_PTR dwHaltDetectTime = 0;
	if (g_InvenInfo.GetSellItemInfoPopup())
	{
		if (dwHaltDetectTime == 0) dwHaltDetectTime = GetTickCount64();
		if (GetTickCount64() - dwHaltDetectTime > 60 * 1000)
		{
			XMsg(L"###################SellItemProcess Halt Detected####################");
			KillMe();
			return Proc_Return;
		}
	}
	else
		dwHaltDetectTime = 0;

	switch (m_nSellStatus)
	{
	case e_SellStatus_Open:
	{
		XMsg(L"Click sell button in inventory.");
		if (g_InvenInfo.GetSellItemPopup() == 0)
		{
			g_InvenInfo.ShowSellItemDialog();
			CAutoEngine::SleepEngine(5000);
			break;
		}

		m_nSellStatus = e_SellStatus_Start;
		nSellItemStackCount = g_InvenInfo.GetSellItemAllStackCount();
		DEBUG_PRINT(nSellItemStackCount);
		break;
	}
	case e_SellStatus_Start:
	{
		XMsg(L"[SellItem] Check Sell item list");
		if (g_InvenInfo.GetSellItemPopup())
		{
			if (g_bChangeSellItemSetting && /*IsSellAutoSettingValid() == FALSE && */m_bChangedSellItemSetting == FALSE)
			{
				XMsg(L"[SellItem] Open SellAutoSetting");

				m_arySellButtonList[0] = OFFSET_SELL_AUTOSETTING; // public CUIButton IncludeMyRaceButton;
				m_arySellButtonList[1] = OFFSET_SELL_AUTOSETTING + 0x18; // public CUIButton EquipWeaponButton;
				m_arySellButtonList[2] = OFFSET_SELL_AUTOSETTING + 0x28; // public CUIButton EquipArmorButton;
				m_arySellButtonList[3] = OFFSET_SELL_AUTOSETTING + 0x58; // public CUIButton GradeNormalButton;
				m_arySellButtonList[4] = OFFSET_SELL_AUTOSETTING + 0x60; // public CUIButton GradeRareButton;
				m_arySellButtonList[5] = OFFSET_SELL_AUTOSETTING + 0x90; // public CUIButton PotentialNoneButton;
				m_arySellButtonList[6] = OFFSET_SELL_AUTOSETTING + 0x98; // public CUIButton PotentialRareButton;
				m_arySellButtonList[7] = OFFSET_SELL_AUTOSETTING + 0xA0; // public CUIButton PotentialEpicButton;
				m_arySellButtonList[8] = OFFSET_SELL_AUTOSETTING + 0xA8; // public CUIButton PotentialUniqueButton;
				m_arySellButtonList[9] = OFFSET_SELL_AUTOSETTING + 0xB0; // public CUIButton PotentialLegendaryButton;
				m_nSellBtnCount = 10;
				if (g_bSellItemIncludeAccessory)
				{
					m_arySellButtonList[m_nSellBtnCount] = OFFSET_SELL_AUTOSETTING + 0x38; // public CUIButton EquipAccessoryButton;
					m_nSellBtnCount++;
				}
				if (g_bSellItemIncludeMisc)
				{
					m_arySellButtonList[m_nSellBtnCount] = OFFSET_SELL_AUTOSETTING + 0x40; // public CUIButton EquipEtcButton;
					m_nSellBtnCount++;
				}
				if (g_bSellItemIncludeEpicEquip)
				{
					m_arySellButtonList[m_nSellBtnCount] = OFFSET_SELL_AUTOSETTING + 0x68; // 	public CUIButton GradeEpicButton;
					m_nSellBtnCount++;
				}
				if (g_bSellItemIncludeUniqEquip)
				{
					m_arySellButtonList[m_nSellBtnCount] = OFFSET_SELL_AUTOSETTING + 0x70; // public CUIButton GradeUniqueButton;
					m_nSellBtnCount++;
				}
				m_arySellButtonList[m_nSellBtnCount++] = OFFSET_SELL_AUTOSETTING + 0x218;
				m_arySellButtonList[m_nSellBtnCount++] = OFFSET_SELL_AUTOSETTING + 0x220;
				m_arySellButtonList[m_nSellBtnCount++] = OFFSET_SELL_AUTOSETTING + 0x228;
				m_arySellButtonList[m_nSellBtnCount++] = OFFSET_SELL_AUTOSETTING + 0x230;
				m_arySellButtonList[m_nSellBtnCount++] = OFFSET_SELL_AUTOSETTING + 0x238;
				m_bChangedSellItemSetting = TRUE;
				m_nSellStatus = e_SellStatus_OpenAutoSetting;
				break;
			}

			m_nSellStatus = e_SellStatus_SellItem;
		}
		else
		{
			XMsg(L"[SellItem] SellItem Dlg is not shown");
			m_nSellStatus = e_SellStatus_Open;
		}
		break;
	}
	case e_SellStatus_SellItem:
	{
		/*if (nSellItemStackCount != g_InvenInfo.GetSellItemAllStackCount())
		{
			XMsg(L"[SellItem] Total item stack count is different(%d/%d)", g_InvenInfo.GetSellItemAllStackCount(), nSellItemStackCount);
			m_nSellStatus = e_SellStatus_Close;
			break;
		}*/

		DWORD dwSellItemCount = g_InvenInfo.GetSellItemCount();
		DEBUG_PRINT(dwSellItemCount);
		if (dwSellItemCount > 0 && m_nInvenProcCount < LD_MAX_SELL_COUNT)
		{
			XMsg(L"[SellItem] SellItemCount: %d, Click sell button [%d]", g_InvenInfo.GetSellItemCount(), m_nInvenProcCount);
			g_InvenInfo.ClickSellButton();
			CAutoEngine::SleepEngine(3000);
			dwConfirmCount = 0;
			m_nSellStatus = e_SellStatus_Confirm;
			m_nInvenProcCount++;
		}
		else
		{
			XMsg(L"[SellItem] SellItem Close dlg");
			m_nSellStatus = e_SellStatus_Close;
		}
	}
	break;
	case e_SellStatus_OpenAutoSetting:
	{
		if (g_ShopInfo.GetSellAutoSettingPopup() == 0)
		{
			XMsg(L"[SellItem] Open auto setting popup");
			g_ShopInfo.OpenSellAutoSettingPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			DWORD dwOffset = 0;
			UINT_PTR dwBtn = GetInactiveSellButtton(dwOffset);
			if (dwBtn)
			{
				XMsg(L"[SellItem] Activate Button(%llX) (%X)", dwBtn, dwOffset);
				CUIButtonTouch(dwBtn);
				CAutoEngine::SleepEngine(500);
			}
			else
			{
				XMsg(L"[SellItem] Activation complete");
				m_nSellStatus = e_SellStatus_Deactivate;
			}
		}
	}
	break;
	case e_SellStatus_Deactivate:
	{
		UINT_PTR dwBtn = GetDeactivateSellButton();
		if (dwBtn)
		{
			XMsg(L"[SellItem] Deactivate Button(%X)", dwBtn);
			CUIButtonTouch(dwBtn);
			CAutoEngine::SleepEngine(500);
		}
		else
		{
			XMsg(L"[SellItem] DeActivation complete");
			m_nSellStatus = e_SellStatus_PotionTab;
		}
	}
	break;
	case e_SellStatus_PotionTab:
	{
		XMsg(L"[SellItem] e_SellStatus_PotionTab");
		if (ActivatePotionTab() == TRUE)
		{
			XMsg(L"[SellItem] e_SellStatus_PotionTab, Activate tab");
			if (ActivateAllPotionSell() == TRUE)
			{
				XMsg(L"[SellItem] Set remain count");
				SetPotionRemainCount(FALSE);
				m_nSellStatus = e_SellStatus_Potion2;
			}
		}

		CAutoEngine::SleepEngine(500);
	}
	break;
	case e_SellStatus_Potion2:
	{
		XMsg(L"[SellItem] Set remain count2");
		SetPotionRemainCount(TRUE);
		CAutoEngine::SleepEngine(500);
		m_nSellStatus = e_SellStatus_SetPotionLevel;
	}
	break;
	case e_SellStatus_SetPotionLevel:
	{
		XMsg(L"[SellItem] e_SellStatus_SetPotionLevel");
		if (g_SettingInfo.GetMajor()->dwRestRewardType == 0)
		{
			m_nSellStatus = e_SellStatus_Potion3;
		}
		else
		{
			XMsg(L"[SellItem] e_SellStatus_SetPotionLevel(%d)", g_SettingInfo.GetMajor()->dwRestRewardType);
			SetPotionStep(g_SettingInfo.GetMajor()->dwRestRewardType);
			m_nSellStatus = e_SellStatus_Potion3;
			CAutoEngine::SleepEngine(100);
		}
	}
	break;
	case e_SellStatus_Potion3:
	{
		UINT_PTR dwCtrl = g_ShopInfo.GetSellAutoSettingPopup();
		if (dwCtrl == 0)
		{
			XMsg(L"[SellItem] Sell Auto Setting complete");
			m_nSellStatus = e_SellStatus_SellItem;
		}
		else
		{
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELLAUTOSETTING_SAVE_CLOSE), dwCtrl);
		}
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case e_SellStatus_Confirm:
	{
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellItem] Move to Reconfirm Status");
			m_nSellStatus = e_SellStatus_ReConfirm;
			break;
		}

		if (g_InvenInfo.GetSellItemInfoPopup())
		{
			if (dwConfirmCount < 3)
			{
				XMsg(L"[SellItem] Click confirm button<%d>", dwConfirmCount);
				g_InvenInfo.ClickConfirmSellButton();
				CAutoEngine::SleepEngine(4000);
			}
			else
			{
				XMsg(L"[SellItem] Click cancel button<%d>", dwConfirmCount);
				g_InvenInfo.ClickCancelSellButton();
				CAutoEngine::SleepEngine(1000);
				m_nSellStatus = e_SellStatus_Close;
			}
			dwConfirmCount++;
			break;
		}
		m_nSellStatus = e_SellStatus_ReConfirm;
		break;
	}
	case e_SellStatus_ReConfirm:
	{
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellItem]Click ReConfirm button");
			g_InvenInfo.ConfirmSellItemWarningPopup();
			CAutoEngine::SleepEngine(3000);
			//m_nSellStatus = e_SellStatus_Start;
		}
		else
		{
			XMsg(L"[SellItem] Recheck to open");
			m_nSellStatus = e_SellStatus_SellItem;
			CAutoEngine::SleepEngine(1000);
		}
		break;
	}
	case e_SellStatus_Close:
	{
		XMsg(L"[SellItem] Close sell dialog");
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellItem]Cancel confirm warning popup");
			g_InvenInfo.CancelSellWarningPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_InvenInfo.GetSellItemInfoPopup())
		{
			XMsg(L"[SellItem] Cancel confirm popup");
			g_InvenInfo.ClickCancelSellButton();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_InvenInfo.IsOpenBag())
		{
			XMsg(L"[SellItem] Close Inventory");
			g_InvenInfo.CloseBag();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_nSellStatus = e_SellStatus_Open;
		bRet = Proc_Continue;
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoShop::OnSellNormalAbrasiveProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nAbrasiveSellState)
	{
	case e_SellStatus_Open:
	{
		if (g_SettingInfo.GetMajor()->bSellNormalAbrasive == FALSE)
			return Proc_Continue;
		if (g_InvenInfo.GetNormalAbrasiveCount() < 3)
			return Proc_Continue;
		if (GetTickCount64() - m_dwLastAbrasiveSellTick < 5 * 60 * 1000)
			return Proc_Continue;

		m_nAbrasiveSellState = e_SellStatus_Start;
		m_nAbrasiveCheckCount = 0;
		XMsg(L"[SellAbrasive] Start Sell Normal Abrasive Items");
	}
	break;
	case e_SellStatus_Start:
	{
		if (g_InvenInfo.GetSellItemPopup() == 0)
		{
			XMsg(L"[SellAbrasive] Open Sell item dialog");
			g_InvenInfo.ShowSellItemDialog();
			CAutoEngine::SleepEngine(5000);
			break;
		}

		if (m_nAbrasiveCheckCount >= g_InvenInfo.GetItemCount())
		{
			XMsg(L"[SellAbrasive] Checked all inven item, sell item");
			m_nAbrasiveSellState = e_SellStatus_Sell;
			CAutoEngine::SleepEngine(1000);
			break;
		}

		PItemInfo pItemInfo = g_InvenInfo.GetNormalAbrasiveItemInfo(m_nAbrasiveCheckCount);
		if (pItemInfo)
		{
			XMsg(L"[SellAbrasive] Add normal abrasive item (%d)", m_nAbrasiveCheckCount);
			g_InvenInfo.AddSellItem(pItemInfo->qwPtr);
		}
		else
		{
			XMsg(L"[SellAbrasive] No item to add");
			m_nAbrasiveSellState = e_SellStatus_Sell;
			CAutoEngine::SleepEngine(1000);
		}
	}
	break;
	case e_SellStatus_Sell:
	{
		int dwSellItemCount = g_InvenInfo.GetSellItemCount();
		DEBUG_PRINT(dwSellItemCount);
		if (dwSellItemCount > 0)
		{
			XMsg(L"[SellAbrasive] SellItemCount: %d, Click sell button", g_InvenInfo.GetSellItemCount());
			g_InvenInfo.ClickSellButton();
			CAutoEngine::SleepEngine(3000);
			m_nAbrasiveSellState = e_SellStatus_Confirm;
		}
		else
		{
			XMsg(L"[SellAbrasive] SellItem Close dlg");
			m_nAbrasiveSellState = e_SellStatus_Close;
		}
	}
	break;
	case e_SellStatus_Confirm:
	{
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellAbrasive] Move to Reconfirm Status");
			m_nAbrasiveSellState = e_SellStatus_ReConfirm;
			break;
		}

		if (g_InvenInfo.GetSellItemInfoPopup())
		{
			XMsg(L"[SellAbrasive] Click confirm button");
			g_InvenInfo.ClickConfirmSellButton();
			CAutoEngine::SleepEngine(4000);
		}
		m_nAbrasiveSellState = e_SellStatus_ReConfirm;
		break;
	}
	case e_SellStatus_ReConfirm:
	{
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellAbrasive]Click ReConfirm button");
			g_InvenInfo.ConfirmSellItemWarningPopup();
			CAutoEngine::SleepEngine(3000);
			//m_nSellStatus = e_SellStatus_Start;
		}
		else
		{
			XMsg(L"[SellAbrasive] Finish abrasive sell");
			m_nAbrasiveSellState = e_SellStatus_Close;
			CAutoEngine::SleepEngine(1000);
		}
		break;
	}
	case e_SellStatus_Close:
	{
		XMsg(L"[SellAbrasive] Close sell dialog");
		if (g_InvenInfo.GetSellItemWarningPopup())
		{
			XMsg(L"[SellAbrasive] Cancel confirm warning popup");
			g_InvenInfo.CancelSellWarningPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_InvenInfo.GetSellItemInfoPopup())
		{
			XMsg(L"[SellAbrasive] Cancel confirm popup");
			g_InvenInfo.ClickCancelSellButton();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_InvenInfo.IsOpenBag())
		{
			XMsg(L"[SellAbrasive] Close Inventory");
			g_InvenInfo.CloseBag();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_nAbrasiveSellState = e_SellStatus_Open;
		m_dwLastAbrasiveSellTick = GetTickCount64();
		bRet = Proc_Continue;
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoShop::OnBuyPotionProc()
{
	BOOL bRet = Proc_Return;

	if (g_Character.GetCurLevel() == 0 || g_InvenInfo.GetGameMoney() <= 200000 || g_Character.GetCurLevel() < 50)
	{
		if (g_ShopInfo.IsOpenShop())
			g_ShopInfo.CloseShop();
		return Proc_Continue;
	}

	/*if (g_ShopInfo.GetShopItemCount() > 30)
	{
		g_ShopInfo.InitShopItem();
		m_nBuyStatus = e_BuyStatus_Close;
		return Proc_Continue;
	}*/

	if (g_Quest.GetQuestDialog() || g_Quest.IsQuestRewardPopupDisplayed())
		return Proc_Continue;

	switch (m_nBuyStatus)
	{
	case e_BuyStatus_None:
	{
		/*if (IsMainBackGround() == FALSE)
		{
			bRet = Proc_Continue;
			break;
		}*/

		int nBuyHpPotionCount = GetBuyHpPotionCount();
		int nBuyMpPotionCount = GetBuyMpPotionCount();
		XMsg(L"BuyHpCount (%d) BuyMpCount (%d) BuyReturnSheet:%d", nBuyHpPotionCount, nBuyMpPotionCount, m_bBuyReturnSheet);
		if (nBuyHpPotionCount > 0 || nBuyMpPotionCount > 0 || m_bBuyReturnSheet == TRUE)
		{
			XMsg(L"[BuyPotion] Buy item.");
			m_nBuyStatus = e_BuyStatus_Open;
			if (g_SettingInfo.GetMajor()->bAutoSell)
				g_bSellItemBeforeBuy = TRUE;
			else
				g_bSellItemBeforeBuy = FALSE;
		}
		else
		{
			bRet = Proc_Continue;
		}
		break;
	}
	case e_BuyStatus_Open:
	{
		if (g_bSellItemBeforeBuy == TRUE)
		{
			XMsg(L"[BuyPotion] Waiting selling item finish before buy potion...");
			break;
		}

		XMsg(L"[BuyPotion] e_BuyStatus_Open");
		if (g_Quest.GetQuestDialogCtrl())
		{
			XMsg(L"[BuyPotion] Close quest dialog first");
			g_Quest._QuestDialog_Close();
			CAutoEngine::SleepEngine(1000);
		}
		else if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"[BuyPotion] Shop is opened");
			g_ShopInfo.InitShopItem();
			m_nBuyStatus = e_BuyStatus_ChangeGoodsSub;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[BuyPotion] Open shop");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.OpenShop();
		}
		break;
	}
	case e_BuyStatus_ChangeMain:
	{
		XMsg(L"[BuyPotion] Move potion tab.");
		m_nBuyStatus = e_BuyStatus_ChangeHpSub;
		CAutoEngine::SleepEngine(1000);
		//g_ShopInfo.SelectPotionMainTab();
		break;
	}
	case e_BuyStatus_ChangeHpSub:
	{
		XMsg(L"[BuyPotion] e_BuyStatus_ChangeHpSub");
		g_ShopInfo.RefreshProductList(TRUE);
		if (g_ShopInfo.GetSelectedSubTab() == 0 && g_ShopInfo.GetShopItemCount() > 0)
		{
			XMsg(L"[BuyPotion] HP Potion tab selected, move to MP potion tab");
			m_nBuyStatus = e_BuyStatus_ChangeMpSub;
		}
		else
		{
			XMsg(L"[BuyPotion] Select HP Potion tab.");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.SelectPotionSubTab(0);
		}
		break;
	}
	case e_BuyStatus_ChangeMpSub:
	{
		XMsg(L"[BuyPotion] e_BuyStatus_ChangeMpSub");
		if (g_ShopInfo.GetSelectedSubTab() == 1)
		{
			XMsg(L"[BuyPotion] MP Potion tab selected, move to Goods tab");
			m_nBuyStatus = e_BuyStatus_ChangeGoodsSub;
			g_ShopInfo.RefreshProductList(TRUE);
		}
		else
		{
			XMsg(L"[BuyPotion] Select MP Potion tab.");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.SelectPotionSubTab(1);
		}
		break;
	}
	case e_BuyStatus_ChangeGoodsSub:
	{
		XMsg(L"[BuyPotion] e_BuyStatus_ChangeGoodsSub");
		//if (g_ShopInfo.GetSelectedSubTab() == 2)
		if (1)
		{
			XMsg(L"[BuyPotion] Goods tab selected, move to buy potion or returnsheet");
			g_ShopInfo.RefreshProductList(TRUE);
			if (m_bBuyReturnSheet == TRUE)
				m_nBuyStatus = e_BuyStatus_ReturnSheet;
			else
				m_nBuyStatus = e_BuyStatus_BuyHp;
		}
		else
		{
			XMsg(L"[BuyPotion] Select Goods tab.");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.SelectPotionSubTab(2);
		}
		break;
	}
	case e_BuyStatus_BuyHp:
	{
		XMsg(L"[BuyPotion] e_BuyStatus_BuyHp");
		if (g_SettingInfo.GetHunt()->bBuyHpPotion == 1)
		{
			int nCurLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), FALSE);
			int nPotionLevel = GetBuyPotionLevel((E_PotionBuyType)nCurLevel);
			DEBUG_PRINT(nPotionLevel);
			DWORD dwCount = GetBuyHpPotionCount();
			DEBUG_PRINT(dwCount);
			if (dwCount > 0)
			{
				XMsg(L"Buy HP Potion. Level = %d, Count = %d", nPotionLevel, dwCount);
				g_ShopInfo.BuyHpPotionItem(nPotionLevel, dwCount);
				CAutoEngine::SleepEngine(2000);
			}
		}
		else
			XMsg(L"No need to buy hp potion");

		m_nBuyStatus = e_BuyStatus_BuyMp;
		break;
	}
	case e_BuyStatus_BuyMp:
	{
		DWORD dwJob = g_Character.GetCurJob();
		if (g_SettingInfo.GetHunt()->bBuyMpPotion == 1/* &&
			(dwJob != e_JobType_AngelicBuster && 
				dwJob != e_JobType_DemonSlayer && dwJob != e_JobType_Aran && dwJob != e_JobType_DemonAvenger)*/)
		{
			int nCurMpLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), TRUE);
			int nPotionLevel = GetBuyPotionLevel((E_PotionBuyType)nCurMpLevel);
			DWORD dwCount = GetBuyMpPotionCount();
			if (dwCount > 0)
			{
				XMsg(L"Buy MP Potion. Level = %d, Count = %d", nPotionLevel, dwCount);
				g_ShopInfo.BuyMpPotionItem(nPotionLevel, dwCount);
				CAutoEngine::SleepEngine(2000);
			}
		}
		else
			XMsg(L"No need to buy mp potion");

		m_nBuyStatus = e_BuyStatus_Close;
		break;
	}
	case e_BuyStatus_ReturnSheet:
	{
		if (m_bBuyReturnSheet)
		{
			XMsg(L"[BuyPotionProc] Buy returnsheet");
			g_ShopInfo.BuyReturnSheet(1);
			CAutoEngine::SleepEngine(1000);
			m_bBuyReturnSheet = FALSE;
		}
		m_nBuyStatus = e_BuyStatus_Close;
		break;
	}
	case e_BuyStatus_Close:
	{
		XMsg(L"[BuyPotion] Close shop.");
		if (g_ShopInfo.IsOpenShop())
		{
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.CloseShop();
		}
		else
			m_nBuyStatus = e_BuyStatus_None;
		break;
	}
	default:
		break;
	}
	
	return bRet;
}

int CAutoShop::GetBuyHpPotionCount()
{
	int dwBuyCount = 0;
	if (g_SettingInfo.GetHunt()->bBuyHpPotion == 1)
	{
		int dwCurLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), FALSE);
		int dwBuyLevel = GetBuyPotionLevel((E_PotionBuyType)dwCurLevel);
		XMsg(L"Buy HP potion level:%d", dwBuyLevel);
		int dwInvenCount = g_InvenInfo.GetHpPotionCount(dwBuyLevel);
		XMsg(L"Inven HP potion Count:%d", dwInvenCount);
		if (dwInvenCount < LD_BUY_POTION_MIN_COUNT)
		{
			dwBuyCount = g_SettingInfo.GetHunt()->dwHpPotionCount;
		}
	}
	return dwBuyCount;
}

int CAutoShop::GetBuyMpPotionCount()
{
	int dwBuyCount = 0;
	DWORD dwJob = g_Character.GetCurJob();
	if (g_SettingInfo.GetHunt()->bBuyMpPotion == 1/* &&
		(dwJob != e_JobType_AngelicBuster && dwJob != e_JobType_DemonSlayer && dwJob != e_JobType_Aran && dwJob != e_JobType_DemonAvenger)*/)
	{
		int nCurMpLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), TRUE);
		int dwBuyLevel = GetBuyPotionLevel((E_PotionBuyType)nCurMpLevel);
		XMsg(L"Buy MP potion level:%d", dwBuyLevel);
		int dwInvenCount = g_InvenInfo.GetMpPotionCount(dwBuyLevel);
		XMsg(L"Inven MP potion Count:%d", dwInvenCount);
		if (dwInvenCount < LD_BUY_POTION_MIN_COUNT)
		{
			dwBuyCount = g_SettingInfo.GetHunt()->dwMpPotionCount;
		}
	}
	return dwBuyCount;
}

int CAutoShop::GetBuyPotionLevel(E_PotionBuyType nBuyType)
{
	int nPotionLevel;

	nPotionLevel = nBuyType + 3;

	return nPotionLevel;
}

BOOL CAutoShop::OnSkillPointProc()
{
	BOOL bRet = Proc_Continue;

	static QWORD dwPrevSkillUpTime = 0;
	if (GetTickCount64() - dwPrevSkillUpTime < 10 * 1000)
		return bRet;

	dwPrevSkillUpTime = GetTickCount64();
	static DWORD dwPrevUgradeSkillID = 0;

	if (g_SettingInfo.GetMajor()->bAutoSkillPoint == 1)
	{
		//XMsg(L"[Skill Point] Auto Skill Point. Current Skill Point = %d", g_Skill.GetTotalSkillPoint());
		g_Skill.CloseQuickSkillWnd();
		if (g_Skill.GetTotalSkillPoint() > 0)
		{
			XMsg(L"[Skill Point] Exist Skill Point.");
			for (int dwGrade = 0; dwGrade < 4; dwGrade++)
			{
				if (g_Skill.GetSkillPoint(dwGrade) > 0)
				{
					XMsg(L"[Skill Point] Grad [%d], Skill Point [%d]", dwGrade, g_Skill.GetSkillPoint(dwGrade));
					int dwSkillCount = g_Skill.GetSkillCount();
					SkillInfo* pSkillInfo = 0;
					for (int dwIndex = 0; dwIndex < dwSkillCount && bRet == Proc_Continue; dwIndex++)
					{
						pSkillInfo = g_Skill.GetSkillInfo(dwIndex);

						if (pSkillInfo != 0 && pSkillInfo->dwGrade == dwGrade && pSkillInfo->IsPassive() == TRUE && pSkillInfo->IsUpgrade() == TRUE)
						{
							//XMsg(L"[Skill Point] =========CheckPassive(%s,%d,%d)", pSkillInfo->szKrName, g_Skill.IsUpgradable(pSkillInfo), g_Skill.IsCoolTimeProgress(pSkillInfo));
							if (g_Skill.IsUpgradable(pSkillInfo) == TRUE && g_Skill.IsCoolTimeProgress(pSkillInfo) == 0)
							{
								XMsg(L"[Skill Point] Passive Skill Level up <%X> <%X>", pSkillInfo->dwId, pSkillInfo->dwSkillIndex);
								DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
								if (dwPrevUgradeSkillID != dwDetailID)
								{
									g_Skill.SkillUpgrade(dwDetailID);
									dwPrevUgradeSkillID = dwDetailID;
									bRet = Proc_Return;
									break;
								}
							}
						}
					}

					if (bRet == Proc_Continue)
					{
						for (int dwIndex = 0; dwIndex < dwSkillCount && bRet == Proc_Continue; dwIndex++)
						{
							pSkillInfo = g_Skill.GetSkillInfo(dwIndex);
							if (pSkillInfo != 0 && pSkillInfo->dwGrade == dwGrade && pSkillInfo->IsBuff() == TRUE && pSkillInfo->IsUpgrade() == TRUE)
							{
								//XMsg(L"[Skill Point] =========CheckByff(%s,%d,%d)", pSkillInfo->szKrName, g_Skill.IsUpgradable(pSkillInfo), g_Skill.IsCoolTimeProgress(pSkillInfo));
								if (g_Skill.IsUpgradable(pSkillInfo) == TRUE && g_Skill.IsCoolTimeProgress(pSkillInfo) == 0)
								{
									XMsg(L"[Skill Point] Buff Skill Level up <%X><%s>", pSkillInfo->dwId, pSkillInfo->szKrName);
									DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
									if (dwPrevUgradeSkillID != dwDetailID)
									{
										g_Skill.SkillUpgrade(dwDetailID);
										dwPrevUgradeSkillID = dwDetailID;
										bRet = Proc_Return;
										break;
									}
								}
							}
						}
					}

					if (bRet == Proc_Continue && g_Character.GetCurJob() == e_JobType_ArchMage)
					{
						pSkillInfo = g_Skill.GetSkillInfo(L"Skill_ArchMageIL_ChainLightning");
						if (g_Skill.IsActiveSkillUpgradable(pSkillInfo, dwGrade))
						{
							XMsg(L"[Skill Point] Active Skill Level up Skill_ArchMageIL_ChainLightning");
							DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
							if (dwPrevUgradeSkillID != dwDetailID)
							{
								g_Skill.SkillUpgrade(dwDetailID);
								dwPrevUgradeSkillID = dwDetailID;
								bRet = Proc_Return;
							}
						}

						if (bRet == Proc_Continue)
						{
							pSkillInfo = g_Skill.GetSkillInfo(L"Skill_ArchMageIL_Blizzard");
							if (g_Skill.IsActiveSkillUpgradable(pSkillInfo, dwGrade))
							{
								XMsg(L"[Skill Point] Active Skill Level up Skill_ArchMageIL_Blizzard");
								DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
								if (dwPrevUgradeSkillID != dwDetailID)
								{
									g_Skill.SkillUpgrade(dwDetailID);
									dwPrevUgradeSkillID = dwDetailID;
									bRet = Proc_Return;
								}
							}
						}

						if (bRet == Proc_Continue)
						{
							pSkillInfo = g_Skill.GetSkillInfo(L"Skill_ArchMageIL_FrozenOrb");
							if (g_Skill.IsActiveSkillUpgradable(pSkillInfo, dwGrade))
							{
								XMsg(L"[Skill Point] Active Skill Level up Skill_ArchMageIL_FrozenOrb");
								DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
								if (dwPrevUgradeSkillID != dwDetailID)
								{
									g_Skill.SkillUpgrade(dwDetailID);
									dwPrevUgradeSkillID = dwDetailID;
									bRet = Proc_Return;
								}
							}
						}
					}

					if (bRet == Proc_Continue)
					{
						for (int dwIndex = 0; dwIndex < dwSkillCount && bRet == Proc_Continue; dwIndex++)
						{
							pSkillInfo = g_Skill.GetSkillInfo(dwIndex);
							if (pSkillInfo != 0 && pSkillInfo->IsEqualGrade(dwGrade) == TRUE && pSkillInfo->IsUpgrade() == TRUE)
							{
								//XMsg(L"[Skill Point] =========CheckActive(%s,%d,%d)", pSkillInfo->szKrName, g_Skill.IsUpgradable(pSkillInfo), g_Skill.IsCoolTimeProgress(pSkillInfo));
								if (g_Skill.IsUpgradable(pSkillInfo) == TRUE && g_Skill.IsCoolTimeProgress(pSkillInfo) == 0)
								{
									XMsg(L"[Skill Point] Active Skill Level up = %X", pSkillInfo->dwId);
									DWORD dwDetailID = pSkillInfo->dwId + pSkillInfo->dwLevel - 1;
									if (dwPrevUgradeSkillID != dwDetailID)
									{
										g_Skill.SkillUpgrade(dwDetailID);
										dwPrevUgradeSkillID = dwDetailID;
										bRet = Proc_Return;
										break;
									}
								}
							}
						}
					}
				}
			}
		}
	}

	if (bRet == Proc_Return)
	{
		CAutoEngine::SleepEngine(1000);
	}

	return bRet;
}

BOOL CAutoShop::OnMountSkillProc()
{
	BOOL bRet = Proc_Continue;

	if (g_SettingInfo.GetMajor()->bReviveOrgPos)
	{
		if (g_AutoSkill.MountRecommendedSkillProc() == Proc_Return)
			return Proc_Return;
		if(g_Character.GetCurLevel() >= 100)
			return Proc_Continue;
	}

	static BOOL bOpenedSkill = FALSE;
	if (g_SettingInfo.GetMajor()->bUseSiaCustomSkill && g_Character.GetCurJob() == e_JobType_SiaAstelle && g_Character.GetCurLevel() >= 100)
	{
		BOOL bRetSIa = g_AutoSkill.MountSiaSkillProc();
		if (bRetSIa == Proc_Return)
		{
			if (g_Skill.IsOpenSkillMenu() == FALSE)
			{
				XMsg(L"[施亞] 打開技能窗口");
				bOpenedSkill = TRUE;
				g_Skill.OpenSkillMenu();
			}
			CAutoEngine::SleepEngine(3000);
			return Proc_Return;
		}
		if (bOpenedSkill && g_Skill.IsOpenSkillMenu() == TRUE)
		{
			XMsg(L"[施亞] 關閉技能窗口");
			g_Skill.CloseSkillMenu();
			bOpenedSkill = FALSE;
		}
		return Proc_Continue;
	}

	static QWORD s_dwPrevCheckTime = GetTickCount64();
	if (GetTickCount64() - s_dwPrevCheckTime < 5 * 1000)
		return Proc_Continue;
	s_dwPrevCheckTime = GetTickCount64();

	if (g_SettingInfo.GetMajor()->bAutoMountSkill == 0)
		return Proc_Continue;

	int nCurGrade = g_Character.GetCurSkillGrade();
	/*int nSlotIndex = g_Skill.GetSkillSlotToUnregist(nCurGrade);
	if (nSlotIndex != -1)
	{
		XMsg(L"[Mount Skill] Unregist Skill. Slot [%d]", nSlotIndex);
		g_Skill.UnregistSlot(nSlotIndex);
		CAutoEngine::SleepEngine(1000);
		return Proc_Return;
	}*/
	
	std::vector<PSkillInfo> aryMountSkillList;

	if (g_Character.GetCurJob() == e_JobType_Kinesis && g_Character.GetCurLevel() >= 60)
	{
		PSkillInfo pSkill1 = g_Skill.GetSkillInfo(L"Skill_Kinesis_PsychicClutch");
		PSkillInfo pSkill2 = g_Skill.GetSkillInfo(L"Skill_Kinesis_Ultimate_Trainwreck");
		if (pSkill1 && pSkill1->nQuickSlotIdx == -1)
		{
			XMsg(L"[SkillMount] Kinesis mount Skill_Kinesis_PsychicClutch skill");
			aryMountSkillList.push_back(pSkill1);
		}

		if (pSkill2 && pSkill2->nQuickSlotIdx == -1)
		{
			XMsg(L"[SkillMount] Kinesis mount Skill_Kinesis_Ultimate_Trainwreck skill");
			aryMountSkillList.push_back(pSkill2);
		}
	}
	else if (g_Character.GetCurLevel() < 100 || g_Skill.IsSkillToRegistExist() == FALSE)
	{
		int dwSkillCount = g_Skill.GetSkillCount();
		SkillInfo* pSkillInfo = NULL;
		for (int dwSkillIndex = 0; dwSkillIndex < dwSkillCount; dwSkillIndex++)
		{
			pSkillInfo = g_Skill.GetSkillInfo(dwSkillIndex);
			if (pSkillInfo->nQuickSlotIdx != -1) continue;
			BOOL bMount = FALSE;
			if (pSkillInfo != NULL)
			{
				if(g_Skill.IsPresetSkill(pSkillInfo->dwId))
					continue;
				if (g_Character.GetCurJob() == e_JobType_WildHunter)
				{
					if (wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_JaguarRider") == 0)
					{
						aryMountSkillList.push_back(pSkillInfo);
						continue;
					}
				}

				if (g_Character.GetCharJob() == e_JobType_Phantom && g_Character.GetCurLevel() >= 100)
				{
					if (pSkillInfo->dwId == 0x8D0F || pSkillInfo->dwId == 0x8D19)
					{
						//XMsg(L"[SkillMount] Phantom mount once skill of two");
						aryMountSkillList.push_back(pSkillInfo);
					}
				}
				else
				{
					if (pSkillInfo->IsActive() == TRUE)
					{
						if ((pSkillInfo->dwGrade >= nCurGrade || 
							(g_Character.GetCurJob() == e_JobType_PathFinder && nCurGrade == 3 && pSkillInfo->dwGrade == 2)) &&
							pSkillInfo->dwId != 0x8CB5 && pSkillInfo->dwId != 0x8CB4)
							aryMountSkillList.push_back(pSkillInfo);
					}
				}
			}
		}
	}
	else
	{
		PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
		PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();
		for (int i = 0; i < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT; i++)
		{
			//if(!pHuntSetting->aryMount100LvSkill[i]) continue;
			PAttackSkillSetting pSkill = NULL;
			if (i < GD_ATTACK_SKILL_COUNT)
				pSkill = &pHuntSetting->aryAttackSkill[i];
			else
				pSkill = &pAddSetting->aryAttackExSkill[i - GD_ATTACK_SKILL_COUNT];
			if(pSkill->szSkillName[0] == 0) continue;
			SkillInfo* pSkillInfo = g_Skill.GetSkillInfo(pSkill->szSkillName);
			if(pSkillInfo == NULL) continue;
			aryMountSkillList.push_back(pSkillInfo);
		}
	}

	srand(GetTickCount());
	if (aryMountSkillList.size() > 0)
	{
		do
		{
			int nSkillIdx = 0;
			if(aryMountSkillList.size() > 1)
				nSkillIdx = rand() % aryMountSkillList.size();
			SkillInfo* pSkillInfo = aryMountSkillList.at(nSkillIdx);

			aryMountSkillList.erase(aryMountSkillList.begin() + nSkillIdx);

			pSkillInfo = g_Skill.GetPresetSkillInfo(pSkillInfo);

			if (pSkillInfo && g_Skill.IsRegistSlot(pSkillInfo->dwPtr) == FALSE)
			{
				int nSlotIndex = g_Skill.GetEmptySlotIndex();
				if (nSlotIndex != -1)
				{
					XMsg(L"[Mount Skill] Regist Skill. Skill Ptr [%X], Id [%X], Level [%d], Slot [%d], RegistParam(%X)",
						pSkillInfo->dwPtr, pSkillInfo->dwId, pSkillInfo->dwLevel, nSlotIndex, pSkillInfo->dwId + pSkillInfo->dwLevel - 1);
					g_Skill.RegistSlot(nSlotIndex, pSkillInfo->dwId + pSkillInfo->dwLevel - 1);
					CAutoEngine::SleepEngine(1500);
					return Proc_Return;
				}
			}
		} while (aryMountSkillList.size() > 0);
	}

	return Proc_Continue;
}

BOOL CAutoShop::OnTreasureBoxProc()
{
	BOOL bRet = Proc_Continue;

	if (g_SettingInfo.GetMajor()->bFreeTreasure == 1 && g_Character.GetCurLevel() >= 5)
	{
		switch (m_nTreasureStatus)
		{
		case e_TreasureStatus_Decide:
		{
			if (g_ShopInfo.IsFreeTreasureBoxTime() == TRUE)
			{
				XMsg(L"[TreasureBox] Exist Treasure Box");
				m_nTreasureStatus = e_TreasureStatus_OpenDialog;
				bRet = Proc_Return;
			}
			break;
		}
		case e_TreasureStatus_OpenDialog:
		{
			XMsg(L"[TreasureBox] e_TreasureStatus_OpenDialog");
			//g_ShopInfo.CloseShop();
			if (g_Quest.IsQuestRewardPopupDisplayed())
			{
				XMsg(L"[TreasureBox] Recv quest reward if reward window is open");
				g_Quest.RewardConfimOnUp();
				CAutoEngine::SleepEngine(3000);
			}
			else if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
			{
				XMsg(L"[TreasureBox] Opens treasure box");
				g_ShopInfo.OpenTreasureBoxDialog();
				CAutoEngine::SleepEngine(5000);
			}
			m_nTreasureStatus = e_TreasureStatus_ClickBox;
			bRet = Proc_Return;
			break;
		}
		case e_TreasureStatus_ClickBox:
		{
			XMsg(L"[TreasureBox] e_TreasureStatus_ClickBox");
			if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
			{
				if (g_ShopInfo.IsFreeTreasureBoxTime() == TRUE)
				{
					g_ShopInfo.GetFreeTreasureBox();
					m_nTreasureStatus = e_TreasureStatus_CloseResult;
					CAutoEngine::SleepEngine(5000);
				}
				else
				{
					m_nTreasureStatus = e_TreasureStatus_CloseDialog;
					CAutoEngine::SleepEngine(1000);
				}
			}
			else
			{
				m_nTreasureStatus = e_TreasureStatus_OpenDialog;
			}
			bRet = Proc_Return;
			break;
		}
		case e_TreasureStatus_CloseResult:
		{
			XMsg(L"[TreasureBox] e_TreasureStatus_CloseResult");
			if (g_ShopInfo.IsOpenFreeTreasureBoxResult() == TRUE)
			{
				g_ShopInfo.CloseFreeTreasureBoxResult();
				CAutoEngine::SleepEngine(1000);
				break;
			}
			m_nTreasureStatus = e_TreasureStatus_CloseDialog;
			bRet = Proc_Return;
			break;
		}
		case e_TreasureStatus_CloseDialog:
		{
			XMsg(L"[TreasureBox] e_TreasureStatus_CloseDialog");
			if (g_ShopInfo.IsOpenShop())
			{
				g_ShopInfo.CloseShop();
				CAutoEngine::SleepEngine(1000);
				break;
			}
			m_nTreasureStatus = e_TreasureStatus_Decide;
			bRet = Proc_Return;
			break;
		}
		default:
			break;
		}
	}

	return bRet;
}

BOOL CAutoShop::IsOpeningNewTreasureBox()
{
	return m_nNewTreasureBoxStatus != e_NewTreasureBox_Decide;
}

BOOL CAutoShop::OnOpenNewTreasureBoxProc()
{
	BOOL bRet = Proc_Return;

	if (g_SettingInfo.GetMajor()->bFreeTreasure != 1 || g_Character.GetCurLevel() < 30)
		return Proc_Continue;

	switch (m_nNewTreasureBoxStatus)
	{
	case e_NewTreasureBox_Decide:
	{
		if (m_bNewTreasureBoxBuyed == FALSE && g_InvenInfo.GetGameMoneyBonus() >= GD_BUY_NEW_TREASUREBOX_LIMIT)
		//if (g_ShopInfo.IsNewTreasureBoxBuyed() == FALSE && g_InvenInfo.GetGameMoneyNormal() >= GD_BUY_NEW_TREASUREBOX_LIMIT)
		{
			XMsg(L"[NewTreasureBox] New treasure box buyable");
			m_nNewTreasureBoxStatus = e_NewTreasureBox_Open;
		}
		else
			bRet = Proc_Continue;
		break;
	}
	case e_NewTreasureBox_Open:
	{
		XMsg(L"[NewTreasureBox] e_NewTreasureBox_Open");
		//g_ShopInfo.CloseShop();
		if (g_Quest.IsQuestRewardPopupDisplayed())
		{
			XMsg(L"[NewTreasureBox] Recv quest reward if reward window is open");
			g_Quest.RewardConfimOnUp();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
		{
			XMsg(L"[NewTreasureBox] Opens treasure box");
			g_ShopInfo.OpenTreasureBoxDialog();

			CAutoEngine::SleepEngine(5000);
		}
		m_nNewTreasureBoxStatus = e_NewTreasureBox_BuyBox;
		break;
	}
	case e_NewTreasureBox_ClickBox:
	{
		XMsg(L"[NewTreasureBox] Confirm buy treasure box");
		if (g_ShopInfo.IsGachaConfirmPopupVisible())
		{
			g_ShopInfo.ConfirmGachaPopup();
			m_nNewTreasureBoxStatus = e_NewTreasureBox_Close;
		}
		else
		{
			XMsg(L"[NewTreasureBox] Treasure box is not buyable");
			m_nNewTreasureBoxStatus = e_NewTreasureBox_Fail;
		}
		CAutoEngine::SleepEngine(5000);

		break;
	}
	case e_NewTreasureBox_BuyBox:
	{
		XMsg(L"[NewTreasureBox] e_NewTreasureBox_BuyBox");

		if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
		{
			//if (g_ShopInfo.IsNewTreasureBoxBuyed() == FALSE && g_InvenInfo.GetGameMoneyNormal() >= GD_BUY_NEW_TREASUREBOX_LIMIT)
			if (g_InvenInfo.GetGameMoneyBonus() >= GD_BUY_NEW_TREASUREBOX_LIMIT)
			{
				XMsg(L"[NewTreasureBox] Open New Treasure box");
				g_ShopInfo.OpenTenTimeAdvancedBox();
				m_nNewTreasureBoxStatus = e_NewTreasureBox_ClickBox;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[NewTreasureBox] Close new treasure box");
				m_nNewTreasureBoxStatus = e_NewTreasureBox_Close;
				CAutoEngine::SleepEngine(1000);
			}
		}
		else
		{
			XMsg(L"[NewTreasureBox] Gacha global is not opened");
			m_nNewTreasureBoxStatus = e_NewTreasureBox_Open;
		}
		break;
	}
	case e_NewTreasureBox_Close:
	{
		XMsg(L"[NewTreasureBox] e_NewTreasureBox_Close");
		if (g_ShopInfo.IsOpenGachaFailPopup())
		{
			XMsg(L"[NewTreasureBox] Gacha failed");
			g_ShopInfo.ConfirmGachaFailPopup();
			CAutoEngine::SleepEngine(1000);
			m_nNewTreasureBoxStatus = e_NewTreasureBox_Fail;
			break;
		}

		if (g_ShopInfo.IsOpenTreasureBox() == TRUE)
		{
			XMsg(L"[NewTreasureBox] Close treasure box result");
			g_ShopInfo.CloseFreeTreasureBoxResult();
			CAutoEngine::SleepEngine(2000);
		}
		m_nNewTreasureBoxStatus = e_NewTreasureBox_CloseDialog;
		break;
	}
	case e_NewTreasureBox_Fail:
	{
		XMsg(L"[NewTreasureBox] Close Gacha confirm popup by fail");
		if (g_ShopInfo.IsGachaConfirmPopupVisible())
		{
			g_ShopInfo.CancelGachaConfirmPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nNewTreasureBoxStatus = e_NewTreasureBox_CloseDialog;
		break;
	}
	case e_NewTreasureBox_CloseDialog:
	{
		XMsg(L"[NewTreasureBox] e_NewTreasureBox_CloseDialog");
		if (g_ShopInfo.IsOpenShop())
		{
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_bNewTreasureBoxBuyed = TRUE;
		m_nNewTreasureBoxStatus = e_NewTreasureBox_Decide;
		break;
	}
	default:
		break;
	}
	
	return bRet;
}

int GetBoxIndexByJob(DWORD dwJob)
{
	int nBoxIndex = -1;
	if (dwJob == e_JobType_Evan)
		nBoxIndex = 11;
	else if (dwJob == e_JobType_Hero)
		nBoxIndex = 12;
	else if (dwJob == e_JobType_Shadower)
		nBoxIndex = 14;
	else if (dwJob == e_JobType_ArchMage)
		nBoxIndex = 13;
	else if (dwJob == e_JobType_buccaneer)
		nBoxIndex = 17;
	else if (dwJob == e_JobType_Mercedes)
		nBoxIndex = 15;
	else if (dwJob == e_JobType_Marksman)
		nBoxIndex = 16;
	else if (dwJob == e_JobType_Paladin)
		nBoxIndex = 18;
	else if (dwJob == e_JobType_Phantom)
		nBoxIndex = 19;
	else if (dwJob == e_JobType_ArchMage_Fire)
		nBoxIndex = 20;
	else if (dwJob == e_JobType_Luminous)
		nBoxIndex = 21;
	else if (dwJob == e_JobType_EunWol)
		nBoxIndex = 22;
	else if (dwJob == e_JobType_BattleMage)
		nBoxIndex = 23;
	else if (dwJob == e_JobType_Mechanic)
		nBoxIndex = 25;
	else if (dwJob == e_JobType_WildHunter)
		nBoxIndex = 24;
	else if (dwJob == e_JobType_Kaiser)
		nBoxIndex = 29;
	else if (dwJob == e_JobType_AngelicBuster)
		nBoxIndex = 30;
	else if (dwJob == e_JobType_DualBlade)
		nBoxIndex = 31;
	else if (dwJob == e_JobType_PathFinder)
		nBoxIndex = 32;
	else if (dwJob == e_JobType_Cannoneer)
		nBoxIndex = 33;
	else
		nBoxIndex = dwJob - 1;
	return nBoxIndex;
}

int CAutoShop::GetJobSelectBoxIndexByJob(DWORD dwJob)
{
	int nBoxIndex = -1;

if (dwJob == e_JobType_DarkKnight ||
	dwJob == e_JobType_BowMaster ||
	dwJob == e_JobType_NightLord ||
	dwJob == e_JobType_Bishop ||
	dwJob == e_JobType_Corsair ||
	dwJob == e_JobType_Shadower ||
	dwJob == e_JobType_Hero ||
	dwJob == e_JobType_ArchMage)
	nBoxIndex = 0;
else if (dwJob == e_JobType_DawnWarrior ||
	dwJob == e_JobType_WindArcher ||
	dwJob == e_JobType_NightWalker ||
	dwJob == e_JobType_BlazeWizard ||
	dwJob == e_JobType_ThunderBreaker)
	nBoxIndex = 1;
else if (dwJob == e_JobType_Aran)
nBoxIndex = 2;
else if (dwJob == e_JobType_Evan)
nBoxIndex = 3;
else if (dwJob == e_JobType_Mercedes)
nBoxIndex = 4;
else if (dwJob == e_JobType_buccaneer)
nBoxIndex = 5;
else if (dwJob == e_JobType_Marksman)
nBoxIndex = 6;
else if (dwJob == e_JobType_Paladin)
nBoxIndex = 7;
else if (dwJob == e_JobType_Phantom)
nBoxIndex = 8;
else if (dwJob == e_JobType_ArchMage_Fire)
nBoxIndex = 9;
else if (dwJob == e_JobType_Luminous)
nBoxIndex = 10;
else if (dwJob == e_JobType_EunWol)
nBoxIndex = 11;
else if (dwJob == e_JobType_BattleMage)
nBoxIndex = 12;
else if (dwJob == e_JobType_Mechanic)
nBoxIndex = 13;
else if (dwJob == e_JobType_WildHunter)
nBoxIndex = 14;
else if (dwJob == e_JobType_DemonSlayer)
nBoxIndex = 15;
else if (dwJob == e_JobType_DemonAvenger)
nBoxIndex = 16;
else if (dwJob == e_JobType_Xenon)
nBoxIndex = 17;
else if (dwJob == e_JobType_Kaiser)
nBoxIndex = 18;
else if (dwJob == e_JobType_AngelicBuster)
nBoxIndex = 19;
else if (dwJob == e_JobType_DualBlade)
nBoxIndex = 20;
else if (dwJob == e_JobType_PathFinder)
nBoxIndex = 21;
else if (dwJob == e_JobType_Cannoneer)
nBoxIndex = 22;
else if (dwJob == e_JobType_Kinesis)
nBoxIndex = 23;
else if (dwJob == e_JobType_Blaster)
nBoxIndex = 24;
else if (dwJob == e_JobType_Ark)
nBoxIndex = 25;
else if (dwJob == e_JobType_SiaAstelle)
nBoxIndex = 26;
else if (dwJob == e_JobType_Kanna)
nBoxIndex = 27;
else if (dwJob == e_JobType_Hoyoung)
nBoxIndex = 28;
else if (dwJob == e_JobType_Hayato)
nBoxIndex = 29;
else if (dwJob == e_JobType_Erel)
nBoxIndex = 30;
else if (dwJob == e_JobType_Lynn)
nBoxIndex = 31;
else if (dwJob == e_JobType_Lel)
nBoxIndex = 32;
else if (dwJob == e_JobType_Kain)
nBoxIndex = 33;
	return nBoxIndex;
}

int CheckM4UJobItem()
{
	int nBoxIdx = -1;

	DWORD dwJob = g_Character.GetCurJob();
	if (dwJob == e_JobType_Luminous)
		nBoxIdx = 0;
	else if (dwJob == e_JobType_Paladin)
		nBoxIdx = 1;
	else if (dwJob == e_JobType_DemonSlayer)
		nBoxIdx = 2;
	else if (dwJob == e_JobType_Phantom)
		nBoxIdx = 3;
	else if (dwJob == e_JobType_Bishop || dwJob == e_JobType_Evan || dwJob == e_JobType_ArchMage)
		nBoxIdx = 4;
	else if (dwJob == e_JobType_BlazeWizard || dwJob == e_JobType_ArchMage_Fire || dwJob == e_JobType_BattleMage)
		nBoxIdx = 5;
	else if (dwJob == e_JobType_DawnWarrior || dwJob == e_JobType_Hero)
		nBoxIdx = 6;
	else if (dwJob == e_JobType_DarkKnight)
		nBoxIdx = 8;
	else if (dwJob == e_JobType_Aran)
		nBoxIdx = 9;
	else if (dwJob == e_JobType_BowMaster || dwJob == e_JobType_WindArcher)
		nBoxIdx = 10;
	else if (dwJob == e_JobType_Marksman || dwJob == e_JobType_WildHunter)
		nBoxIdx = 11;
	else if (dwJob == e_JobType_NightLord || dwJob == e_JobType_NightWalker)
		nBoxIdx = 12;
	else if (dwJob == e_JobType_ThunderBreaker || dwJob == e_JobType_buccaneer || dwJob == e_JobType_EunWol)
		nBoxIdx = 13;
	else if (dwJob == e_JobType_Corsair || dwJob == e_JobType_Mechanic)
		nBoxIdx = 14;
	else if (dwJob == e_JobType_DemonAvenger)
		nBoxIdx = 17;
	else if (dwJob == e_JobType_Xenon)
		nBoxIdx = 18;
	else if (dwJob == e_JobType_Shadower)
		nBoxIdx = 16;
	else if (dwJob == e_JobType_Mercedes)
		nBoxIdx = 15;
	else if (dwJob == e_JobType_DualBlade)
		nBoxIdx = 19;
	else if (dwJob == e_JobType_PathFinder)
		nBoxIdx = 20;
	else if (dwJob == e_JobType_Cannoneer)
		nBoxIdx = 21;
	else if (dwJob == e_JobType_Kinesis)
		nBoxIdx = 22;
	else if (dwJob == e_JobType_Blaster)
		nBoxIdx = 23;
	else if (dwJob == e_JobType_Ark)
		nBoxIdx = 24;
	else if (dwJob == e_JobType_SiaAstelle)
		nBoxIdx = 25;
	else if (dwJob == e_JobType_Kanna)
		nBoxIdx = 26;
	else if (dwJob == e_JobType_Hoyoung)
		nBoxIdx = 27;
	else if (dwJob == e_JobType_Hayato)
		nBoxIdx = 28;
	else if (dwJob == e_JobType_Erel)
		nBoxIdx = 29;
	else if (dwJob == e_JobType_Lynn)
		nBoxIdx = 30;
	else if (dwJob == e_JobType_Lel)
		nBoxIdx = 31;
	else if (dwJob == e_JobType_Kain)
		nBoxIdx = 32;

	return nBoxIdx;
}

BOOL CAutoShop::OnOpenQuestRewardBoxProc()
{
	BOOL bRet = Proc_Continue;

	if (g_SettingInfo.GetMajor()->bOpenChoiceBox == 1)
	{
		switch (m_nChoiceBoxStatus)
		{
		case e_ChoiceBoxStatus_Decide:
		{
			static QWORD s_dwPrevCheckTime = 0;
			if (GetTickCount64() - s_dwPrevCheckTime < 20 * 1000)
				return Proc_Continue;
			s_dwPrevCheckTime = GetTickCount64();

			if (g_InvenInfo.GetQuestRewardBoxInfo(m_bIsJobSelectBox) != NULL || g_InvenInfo.GetM4UBoxItemInfo() != NULL)
			{
				m_nChoiceBoxStatus = e_ChoiceBoxStatus_Open;
				bRet = Proc_Return;
			}
			break;
		}
		case e_ChoiceBoxStatus_Open:
		{
			XMsg(L"[OpenChoiceBox] e_ChoiceBoxStatus_Open");
			PItemInfo pBoxInfo = g_InvenInfo.GetM4UBoxItemInfo();
			m_bIsWhiteWeaponBox = FALSE;
			if (pBoxInfo == NULL)
				pBoxInfo = g_InvenInfo.GetQuestRewardBoxInfo(m_bIsJobSelectBox);
			else
				m_bIsWhiteWeaponBox = TRUE;
			if (pBoxInfo != NULL)
			{
				XMsg(L"[OpenChoiceBox] Open Item Poup");
				g_InvenInfo.OpenItemPopup(pBoxInfo);
				m_nChoiceBoxStatus = e_ChoiceBoxStatus_ItemPopup;
				CAutoEngine::SleepEngine(2000);
				bRet = Proc_Return;
			}
			else
			{
				m_nChoiceBoxStatus = e_ChoiceBoxStatus_Decide;
			}
			break;
		}
		case e_ChoiceBoxStatus_ItemPopup:
		{
			if (g_InvenInfo.GetItemPopup())
			{
				XMsg(L"[OpenChoiceBox] Use Item Poup");
				g_InvenInfo.ConfirmUseItem();
			}
			else
			{
				XMsg(L"[OpenChoiceBox] Move to check");
				m_nChoiceBoxStatus = e_ChoiceBoxStatus_Check;
			}
			CAutoEngine::SleepEngine(1500);
		}
		break;
		case e_ChoiceBoxStatus_Check:
		{
			XMsg(L"[OpenChoiceBox] e_ChoiceBoxStatus_Check");
			if (g_InvenInfo.GetItemPopupBoxInfoChoicePopupControl() != 0)
			{
				DWORD dwJob = g_Character.GetCharJob();
				XMsg(L"[OpenChoiceBox] Character Job = %d", dwJob);
				if (dwJob >= 1)
				{
					int nBoxIndex = -1;
					if (m_bIsWhiteWeaponBox)
					{
						XMsg(L"[OpenChoiceBox] Box to open is type of M4U Box, Job = %d", dwJob);
						nBoxIndex = CheckM4UJobItem();
						XMsg(L"[OpenChoiceBox] ========================= Box Idx [%d] =======================", nBoxIndex);
					}
					else
					{
						if (m_bIsJobSelectBox)
						{
							XMsg(L"[OpenChoiceBox] Get Group Choice box");
							//nBoxIndex = GetJobSelectBoxIndexByJob(dwJob);
							nBoxIndex = g_InvenInfo.GetClassChoiceBoxIndex();
						}
						else
						{
							XMsg(L"[OpenChoiceBox] Get Job Choice box Index");
							nBoxIndex = GetBoxIndexByJob(dwJob);
						}
					}

					XMsg(L"[OpenChoiceBox] Box index [%d]", nBoxIndex);

					if (nBoxIndex < 0)
					{
						m_nChoiceBoxStatus = e_ChoiceBoxStatus_Close;
						break;
					}
					g_InvenInfo.CheckChoiceBoxItem(nBoxIndex);
					CAutoEngine::SleepEngine(1000);
				}
				bRet = Proc_Return;
			}
			m_nChoiceBoxStatus = e_ChoiceBoxStatus_Click;
			break;
		}
		case e_ChoiceBoxStatus_Click:
		{
			XMsg(L"[OpenChoiceBox] e_ChoiceBoxStatus_Click");
			g_InvenInfo.ClickUseChoiceBox();
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
			m_nChoiceBoxStatus = e_ChoiceBoxStatus_Close;
			break;
		}
		case e_ChoiceBoxStatus_Close:
		{
			XMsg(L"[OpenChoiceBox] e_ChoiceBoxStatus_Close");
			g_InvenInfo.CloseChoiceBoxResult();
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
			m_nChoiceBoxStatus = e_ChoiceBoxStatus_Decide;
			break;
		}
		default:
			break;
		}
	}

	return bRet;
}

BOOL CAutoShop::OpenBoxPackageProc()
{
	BOOL bRet = Proc_Continue;

	do 
	{
		UINT_PTR dwBoxInfoSuccessPopup = __Field(ADDR_FUNC_GET_ITEMBOX_POPUP);
		if (dwBoxInfoSuccessPopup)
		{
			UINT_PTR dwBoxInfoCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEMBOX_GET_CTRL), dwBoxInfoSuccessPopup);
			if (dwBoxInfoCtrl)
			{
				XMsg(L"[Open Box Package] Close open success popup");
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BOXINFO_POPUP_CLOSE));
				bRet = Proc_Return;
				break;
			}
		}

		static QWORD dwStaticPrevOpen = 0;
		if (GetTickCount64() - dwStaticPrevOpen < 20 * 1000)
			break;
		dwStaticPrevOpen = GetTickCount64();


		PItemInfo pCharacSlot = g_InvenInfo.GetItemByName(L"Extra_Character_Slot_Coupon");
		if (pCharacSlot)
		{
			XMsg(L"[Coupon] Use Character Slot Coupon");
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_SLOT_COUPON_SEND), (UINT_PTR)pCharacSlot->dwNo);
			bRet = Proc_Return;
			break;
		}

		if (g_SettingInfo.GetMajor()->bOpenChoiceBox == TRUE)
		{
			PItemInfo pAutoBoxInfo = g_InvenInfo.GetBoxAutojobRandomBox();
			if (pAutoBoxInfo)
			{
				XMsg(L"[Open Box Package] Autojob Random Box Box package Found");
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_BOX_AUTOJOB_RANDOM_BOX), pAutoBoxInfo->dwNo, pAutoBoxInfo->dwStrategy);
				break;
			}

			PItemInfo pBoxItemInfo = g_InvenInfo.GetBoxPackageInfo();
			if (pBoxItemInfo)
			{
				XMsg(L"[Open Box Package] Box package no[%llX] [%d]", pBoxItemInfo->dwNo, pBoxItemInfo->dwCount);
				g_InvenInfo.OpenBoxPackage(pBoxItemInfo);
				break;
			}

			PItemInfo pBoxInfo = g_InvenInfo.GetMultipleRandomBox();
			if (pBoxInfo)
			{
				XMsg(L"[Open Box Package] Dimension Invade Random Box package Found");
				if (g_InvenInfo.QA_UseMultipleRandomBoxSend(pBoxInfo) == Proc_Return)
				{
					bRet = Proc_Return;
					break;
				}
			}
		}

		if (g_SettingInfo.GetMajor()->bOpenAdventureBox == TRUE)
		{
			PItemInfo pBoxItemInfo = g_InvenInfo.GetAdventureBoxInfo();
			if (pBoxItemInfo)
			{
				XMsg(L"[Adventure Box] Adventuer Box item no[%llX] [%d]", pBoxItemInfo->dwNo, pBoxItemInfo->dwCount);
				g_InvenInfo.OpenBoxPackage(pBoxItemInfo);
				bRet = Proc_Return;
				break;
			}

			if (pBoxItemInfo == NULL)
			{
				pBoxItemInfo = g_InvenInfo.GetAdventureAutoJobRandomBox();
				if (pBoxItemInfo)
				{
					XMsg(L"[Adventure Box] Adventuer AutoJobRandomBox item no[%llX] [%d]", pBoxItemInfo->dwNo, pBoxItemInfo->dwCount);
					g_InvenInfo.OpenQuestRewardRandomBox(pBoxItemInfo->dwNo);
					bRet = Proc_Return;
					break;
				}
			}

			PItemInfo pBoxInfo = g_InvenInfo.GetPetBoxPackageInfo();
			if (pBoxInfo)
			{
				g_InvenInfo.OpenBoxPackage(pBoxInfo);
				bRet = Proc_Return;
			}
		}
	} while (FALSE);

	return bRet;
}

PItemInfo GetChoiceBoxPackageInfo(BOOL& bClassBox)
{
	PItemInfo pBoxInfo = NULL;
	if (g_SettingInfo.GetMajor()->bOpenChoiceBox == TRUE)
	{
		for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
		{
			PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
			if(pItemInfo == NULL) continue;
			if (g_InvenInfo.IsRemainDateValid(pItemInfo) == FALSE) continue;
			if (wcsstr(pItemInfo->szEnName, GD_STR_BOX_EPIC_ABRASIVE_PACKAGE) != NULL ||
				wcsstr(pItemInfo->szEnName, GD_STR_BOX_UNIQUE_ABRASIVE_PACKAGE) != NULL ||
				wcsstr(pItemInfo->szEnName, GD_STR_BOX_MAPLE_ADVENTURE_REWARD_1) != NULL ||
				wcsstr(pItemInfo->szEnName, L"_Abrasive_Choice_Box") != NULL ||
				wcsstr(pItemInfo->szKrName, L"研磨石選擇箱") != NULL ||
				wcsstr(pItemInfo->szKrName, L"怪物收藏蛋選擇箱") != NULL)
			{
				XMsg(L"[Open Choice Box Package] Choice Box package found");
				pBoxInfo = pItemInfo;
				bClassBox = FALSE;
				break;
			}

			if (/*wcsstr_16_32(pItemInfo->szEnName, (WCHAR*)GD_STR_ALL_BOX_WEAPON) != NULL 
				|| wcsstr_16_32(pItemInfo->szEnName, (WCHAR*)GD_STR_ALL_BOX_ARMOR) != NULL
				|| */wcsstr(pItemInfo->szEnName, L"NU_Event_BoxPackage_Armor") != NULL
				|| wcsstr(pItemInfo->szEnName, L"NU_Event_BoxPackage_Weapon") != NULL ||
				wcscmp(pItemInfo->szEnName, L"EpisodeDungeon_Gloves_Coice_Box") == 0 ||
				wcsstr(pItemInfo->szEnName, L"Comeback_Unique_Armor") != NULL)
			{
				XMsg(L"[Open Choice Box Package] All Box Choice Box package found");
				pBoxInfo = pItemInfo;
				bClassBox = TRUE;
				break;
			}
		}
	}

	if (g_SettingInfo.GetMajor()->bOpenAdventureBox == TRUE)
	{
		for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
		{
			PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
			if (g_InvenInfo.IsRemainDateValid(pItemInfo) == FALSE) continue;
			if (pItemInfo && (wcscmp(pItemInfo->szEnName, (WCHAR*)GD_STR_BOX_ADVENTURE_ARMOR_UNIQUE) == 0 ||
				wcscmp(pItemInfo->szEnName, (WCHAR*)GD_STR_BOX_ADVENTURE_ARMOR_MYTHIC) == 0))
			{
				XMsg(L"[Adventure Box] Event_All_Select_Box_Armor Box found");
				pBoxInfo = pItemInfo;
				bClassBox = TRUE;
				break;
			}
		}
	}
	return pBoxInfo;
}

BOOL CAutoShop::OpenChoiceBoxPackageProc()
{
	BOOL bRet = Proc_Continue;

	switch (m_nChoiceBoxPackage)
	{
	case e_ChoiceBoxStatus_Decide:
	{
		static QWORD s_dwPrevCheckTime = 0;
		if (GetTickCount64() - s_dwPrevCheckTime < 20 * 1000)
			return Proc_Continue;
		s_dwPrevCheckTime = GetTickCount64();

		if (GetChoiceBoxPackageInfo(m_bClassOptionChoiceBox) != NULL)
		{
			m_nChoiceBoxPackage = e_ChoiceBoxStatus_Open;
			bRet = Proc_Return;
		}
		break;
	}
	case e_ChoiceBoxStatus_Open:
	{
		XMsg(L"[Open Choice Box Package] e_ChoiceBoxStatus_Open, ClassOption(%d)", m_bClassOptionChoiceBox);
		PItemInfo pBoxInfo = GetChoiceBoxPackageInfo(m_bClassOptionChoiceBox);
		if (pBoxInfo != NULL)
		{
			g_InvenInfo.OpenItemPopup(pBoxInfo);
			m_nChoiceBoxPackage = e_ChoiceBoxStatus_ItemPopup;
			CAutoEngine::SleepEngine(2000);
			bRet = Proc_Return;
		}
		else
		{
			m_nChoiceBoxPackage = e_ChoiceBoxStatus_Decide;
		}
		break;
	}
	case e_ChoiceBoxStatus_ItemPopup:
	{
		if (g_InvenInfo.GetItemPopup())
		{
			XMsg(L"[Open Choice Box Package] Use Item Poup");
			g_InvenInfo.ConfirmUseItem();
		}
		else
		{
			XMsg(L"[Open Choice Box Package] Move to check");
			m_nChoiceBoxPackage = e_ChoiceBoxStatus_Check;
		}
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case e_ChoiceBoxStatus_Check:
	{
		XMsg(L"[Open Choice Box Package] e_ChoiceBoxStatus_Check");
		if (g_InvenInfo.GetItemPopupBoxInfoChoicePopupControl() != 0)
		{
			int nIdx = 0;
			if (m_bClassOptionChoiceBox == FALSE)
				nIdx = 1;
			else
			{
				E_JobType nJobType = (E_JobType)g_Character.GetCurJob();
				XMsg(L"[Open Choice Box Package] Character Job Type:%d", nJobType);
				nIdx = g_InvenInfo.GetClassChoiceBoxIndex();
				XMsg(L"[Open Choice Box Package] Character Job Type:%d, Index:%d", nJobType, nIdx);
			}

			if (nIdx < 0)
			{
				m_nChoiceBoxPackage = e_ChoiceBoxStatus_Close;
				break;
			}

			g_InvenInfo.CheckChoiceBoxItem(nIdx);
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
		}
		m_nChoiceBoxPackage = e_ChoiceBoxStatus_IncreaseMax;
		break;
	}
	case e_ChoiceBoxStatus_IncreaseMax:
	{
		g_InvenInfo.IncreaseMaxChoiceItem();
		m_nChoiceBoxPackage = e_ChoiceBoxStatus_Click;
		CAutoEngine::SleepEngine(1000);
		break;
	}
	case e_ChoiceBoxStatus_Click:
	{
		XMsg(L"[Open Choice Box Package] e_ChoiceBoxStatus_Click");
		g_InvenInfo.ClickUseChoiceBox();
		CAutoEngine::SleepEngine(1000);
		bRet = Proc_Return;
		m_nChoiceBoxPackage = e_ChoiceBoxStatus_Close;
		break;
	}
	case e_ChoiceBoxStatus_Close:
	{
		XMsg(L"[Open Choice Box Package] e_ChoiceBoxStatus_Close");
		g_InvenInfo.CloseChoiceBoxResult();
		CAutoEngine::SleepEngine(1000);
		bRet = Proc_Return;
		m_nChoiceBoxPackage = e_ChoiceBoxStatus_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoShop::OnOpenQuestRewardRandomBoxProc()
{
	BOOL bRet = Proc_Return;

	static QWORD s_dwLastOpenTime = 0;

	if (g_SettingInfo.GetMajor()->bOpenChoiceBox == 0)
		return Proc_Continue;

	switch (m_nRandomBoxStatus)
	{
	case e_RandomBoxStatus_Decide:
	{
		if (GetTickCount64() - s_dwLastOpenTime < 20 * 1000)
			return Proc_Continue;
		s_dwLastOpenTime = GetTickCount64();

		if (g_InvenInfo.GetQuestRewardRandomBox() != 0)
		{
			m_nRandomBoxStatus = e_RandomBoxStatus_Open;
			CAutoEngine::SleepEngine(1000);
		}
		else
			return Proc_Continue;
	}
	case e_RandomBoxStatus_Open:
	{
		XMsg(L"[OpenRandomBox] e_RandomBoxStatus_Open");

		if (g_InvenInfo.IsOpenRandomBoxResultPopup() == TRUE)
		{
			XMsg(L"[OpenRandomBox] Result Popup displayed");
			m_nRandomBoxStatus = e_RandomBoxStatus_Close;
			break;
		}

		QWORD dwItemNo = g_InvenInfo.GetQuestRewardRandomBox();
		if (dwItemNo != 0)
		{
			XMsg(L"[OpenRandomBox] Open Random Box. %llX", dwItemNo);
			g_InvenInfo.OpenQuestRewardRandomBox(dwItemNo);
			CAutoEngine::SleepEngine(4000);
		}
		else
		{
			XMsg(L"[OpenRandomBox] No Reward random box<2>");
			m_nRandomBoxStatus = e_RandomBoxStatus_Close;
		}

		break;
	}
	case e_RandomBoxStatus_Close:
	{
		XMsg(L"[OpenRandomBox] e_RandomBoxStatus_Close");
		/*if (g_InvenInfo.IsOpenRandomBoxResultPopup() == TRUE)
		{
			XMsg(L"[OpenRandomBox] Close Result.");
			g_InvenInfo.CloseRandomBoxResultPopup();
			CAutoEngine::SleepEngine(1000);
		}*/
		m_nRandomBoxStatus = e_RandomBoxStatus_Decide;
		s_dwLastOpenTime = GetTickCount64();
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoShop::OnBuyFeverBuffProc()
{
	BOOL bRet = Proc_Continue;
	static QWORD qwPrevBuyTick = 0;
	if (GetTickCount64() - qwPrevBuyTick < 10 * 1000)
		return bRet;
	qwPrevBuyTick = GetTickCount64();

	if (g_InvenInfo.GetGameMoney() >= GD_FEVER_BUFF_BUY_MONEY && g_Character.GetCurLevel() >= 10)
	{
		DWORD dwBuyIndex = g_Skill.GetBuyFeverBuffIndex();
		if (dwBuyIndex != 0)
		{
			XMsg(L"[Buy Fever] Buy Fever Buff. [%X]", dwBuyIndex);
			g_Skill.BuyFeverBuff(dwBuyIndex);
			CAutoEngine::SleepEngine(500);
			bRet = Proc_Return;
		}
	}

	return bRet;
}

BOOL CAutoShop::OnExpandSlotProc()
{
	BOOL bRet = Proc_Continue;

	static QWORD s_dwPrevTick = 0;
	static QWORD s_dwInterval = 20 * 1000;
	if (GetTickCount64() - s_dwPrevTick < s_dwInterval)
		return Proc_Continue;
	s_dwPrevTick = GetTickCount64();

	if (g_Character.GetCurLevel() >= 20)
	{
		if (g_bAutoUseInvenExpand)
		{
			PItemInfo pBagInfo = g_InvenInfo.GetItemInfoByWName(GD_STR_EXPAND_BAG_TICKET_NAME);
			if (pBagInfo != NULL)
			{
				XMsg(L"[ExpandSlot] Expand Bag Slot.");
				g_InvenInfo.UseExpandBagTicket(pBagInfo->dwNo, pBagInfo->dwCount);
				CAutoEngine::SleepEngine(500);
				bRet = Proc_Return;
			}
		}

		if (g_bAutoUseStoreExpand && bRet == Proc_Continue)
		{
			QWORD dwStoragaSlotItemNo = g_InvenInfo.GetItemNo(GD_STR_EXPAND_STORAGE_TICKET_NAME, TRUE);
			if (dwStoragaSlotItemNo != 0)
			{
				s_dwInterval = 500;
				XMsg(L"[ExpandSlot] Exist Storage Expand Item.");
				if (g_InvenInfo.IsOpenStorage() == TRUE)
				{
					XMsg(L"[ExpandSlot] Close Storage.");
					g_InvenInfo.CloseStorage();
					CAutoEngine::SleepEngine(500);
				}
				else
				{
					if (g_InvenInfo.GetStorageFlyweight() != 0)
					{
						g_InvenInfo.UseExpandStorageTicket(dwStoragaSlotItemNo);
						CAutoEngine::SleepEngine(500);
						XMsg(L"[Use Expand Storage Ticket] %llX", dwStoragaSlotItemNo);
					}
					else
					{
						XMsg(L"[ExpandSlot] Open Storage.");
						g_InvenInfo.OpenStorage();
						CAutoEngine::SleepEngine(3000);
					}
				}

				bRet = Proc_Return;
			}
			else
				s_dwInterval = 20 * 1000;
		}
	}

	return bRet;
}

BOOL CAutoShop::OnBuyMiniTicketProc()
{
	BOOL bRet = Proc_Continue;

#if 0
	switch (m_nMiniTicketStatus)
	{
	case e_MiniTicketStatus_Init:
	{
		if (g_SettingInfo.GetMajor()->bUseGuildAttendance == 1)
		{
			QWORD dwCash = g_InvenInfo.GetCash();
			if (dwCash > 5)
			{
				XMsg(L"[Buy Mini] Cash Exist [%llu]", dwCash);
				m_nMiniTicketStatus = e_MiniTicketStatus_OpenShop;
				CAutoEngine::SleepEngine(1000);
				bRet = Proc_Return;
			}
		}
		break;
	}
	case e_MiniTicketStatus_OpenShop:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_OpenShop");
		if (g_ShopInfo.IsOpenShop() == FALSE)
		{
			g_ShopInfo.OpenCashShop();
			CAutoEngine::SleepEngine(3000);
			XMsg(L"[Buy Mini] Open Cash Shop");
		}
		m_nMiniTicketStatus = e_MiniTicketStatus_ChangeMainTab;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ChangeMainTab:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ChangeMainTab");
		g_ShopInfo.SelectGameMainTab();
		CAutoEngine::SleepEngine(1000);
		m_nMiniTicketStatus = e_MiniTicketStatus_ChangeSubTab;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ChangeSubTab:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ChangeSubTab");
		g_ShopInfo.InitShopItem();
		g_ShopInfo.SelectGameEaseSubTab();
		CAutoEngine::SleepEngine(1000);
		m_nMiniTicketStatus = e_MiniTicketStatus_InsertCard;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_InsertCard:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_InsertCard");
		DWORD dwCash = g_InvenInfo.GetCash();
		DWORD dwCount = dwCash / 5;
		if (dwCount > 20)
			dwCount = 20;
		
		XMsg(L"[Buy Mini] Insert Card Count [%d]", dwCount);
		for (DWORD i = 0; i < dwCount; i++)
		{
			g_ShopInfo.InsertMiniTicketCard();
		}
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_ClickAllBuy;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ClickAllBuy:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ClickAllBuy");
		g_ShopInfo.ClickBtnAllBuy();
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_ClickPrepareConfirm;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ClickPrepareConfirm:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ClickPrepareConfirm");
		g_ShopInfo.ClickPrepareConfirm();
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_ClickBuy;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ClickBuy:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ClickBuy");
		g_ShopInfo.ClickBuy();
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_ClickBuyConfirm;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ClickBuyConfirm:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ClickBuyConfirm");
		g_ShopInfo.ClickBuyConfirm();
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_ClickSuccessConfirm;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_ClickSuccessConfirm:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_ClickSuccessConfirm");
		g_ShopInfo.ClickSuccessConfirm();
		CAutoEngine::SleepEngine(1000);
		m_nMiniTicketStatus = e_MiniTicketStatus_CloseCashShop;
		bRet = Proc_Return;
		break;
	}
	case e_MiniTicketStatus_CloseCashShop:
	{
		XMsg(L"[Buy Mini] e_MiniTicketStatus_CloseCashShop");
		g_ShopInfo.CloseShop();
		CAutoEngine::SleepEngine(500);
		m_nMiniTicketStatus = e_MiniTicketStatus_Init;
		bRet = Proc_Return;
		break;
	}
	default:
		break;
	}
#endif
	return bRet;
}

BOOL CAutoShop::OnQuestThemeRewardProc()
{
	BOOL bRet = Proc_Continue;

	if (g_SettingInfo.GetMajor()->bQuestReward == 1)
	{
		QuestTheme* pQuestTheme = g_Quest.GetRewardQuestTheme();
		if (pQuestTheme != NULL)
		{
			g_Quest.RewardQuestTheme(pQuestTheme->dwThemeIndex);
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
		}
	}

	return bRet;
}

void CAutoShop::BuyReturnSheet()
{
	m_bBuyReturnSheet = TRUE;
}

BOOL CAutoShop::IsSellAutoSettingValid(BOOL bDissasem/*=FALSE*/)
{
	BOOL bValid = FALSE;

	TCHAR szFileName[MAX_STRING_LEN] = { 0 };
	TCHAR szNPACode[LONG_STRING_LEN] = { 0, };

	g_Character.GetNPACode(szNPACode);

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);

	wsprintf(szFileName, L"%sHighPriorityPlayerPrefs_%s.txt", tszPath, szNPACode);
	XMsg(L"[ChangeItemSellSetting] ItemSetting File Path : %s", szFileName);


	char szSampleSetting[256] = { 0, };
	char szDisassemSampleSetting[256] = { 0, };

	strcpy(szSampleSetting, ",Weapon:Armor");
	if (g_bSellItemIncludeAccessory)
	{
		strcat(szSampleSetting, ":Accessorry");
		strcpy(szDisassemSampleSetting, ",All");
	}
	else
		strcpy(szDisassemSampleSetting, ",Weapon:Armor");

	if(g_bSellItemIncludeMisc)
		strcat(szSampleSetting, ":Etc");

	strcat(szSampleSetting, "/Normal:Rare");
	strcpy(szDisassemSampleSetting, "/Normal:Rare");

	if (g_bSellItemIncludeEpicEquip)
	{
		strcat(szSampleSetting, ":Epic");
		strcat(szDisassemSampleSetting, ":Epic");
	}

	if (g_bSellItemIncludeUniqEquip)
	{
		strcat(szSampleSetting, ":Unique");
		strcat(szDisassemSampleSetting, ":Unique");
	}
	strcat(szSampleSetting, "/0:200:200/None:Rare:Epic:Unique:Legendary/-1/True//0:0/True/True");
	XMsg(szSampleSetting);

	char szLine[MAX_DATA_LINE_LEN] = { 0, };
	FILE* fpFile = _wfopen(szFileName, L"rt");

	if (fpFile != 0)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			XMsg(L"Line: %s", szLine);
			if (bDissasem == FALSE)
			{
				if (strstr(szLine, GD_STR_SELLITEM_SETTING_KEYWORD) != NULL)  //Found standard setting
				{
					XMsg("[ChangeItemSellSetting] Found standard sell item setting(%s)(%s)", szLine, szSampleSetting);
					if (strstr(szLine, szSampleSetting) != NULL)
					{
						bValid = TRUE;
						break;
					}
				}
			}
			else
			{
				if (strstr(szLine, GD_STR_DISASSEM_SETTING_KEYWORD) != NULL)
				{
					XMsg("[ChangeItemSellSetting] Found standard disassemble item setting(%s)", szLine);
					if (strstr(szLine, szDisassemSampleSetting) != NULL)
					{
						bValid = TRUE;
						break;
					}
				}
			}
		}

		fclose(fpFile);
	}

	return bValid;
}

BOOL CAutoShop::ChangeItemSellSetting()
{
	TCHAR szFileName[MAX_STRING_LEN] = { 0 };
	TCHAR szNPACode[LONG_STRING_LEN] = { 0, };

	g_Character.GetNPACode(szNPACode);

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);

	wsprintf(szFileName, L"%sHighPriorityPlayerPrefs_%s.txt", tszPath, szNPACode);
	XMsg(L"[ChangeItemSellSetting] ItemSetting File Path : %s", szFileName);

	char szItemSellSettingKeyWord[LONG_STRING_LEN] = { 0, };
	sprintf(szItemSellSettingKeyWord, "%s%lld", GD_STR_SELLITEM_SETTING_KEYWORD, g_Character.GetMyCharacterNo());
	XMsg(L"[ChangeItemSellSetting] szItemSellSettingKeyWord : %s", szItemSellSettingKeyWord);

	char szStandardItemSetting[MAX_STRING_LEN] = { 0, };
	sprintf(szStandardItemSetting, "%s%lld,31,6,0", GD_STR_SELLITEM_SETTING_KEYWORD, g_Character.GetMyCharacterNo());

	char szSampleSetting[256] = { 0, };

	if (g_bSellItemIncludeAccessory)
		strcpy(szSampleSetting, ",All");
	else
		strcpy(szSampleSetting, ",Weapon:Armor");

	strcat(szSampleSetting, "/Normal:Rare");

	if (g_bSellItemIncludeEpicEquip)
		strcat(szSampleSetting, ":Epic");

	if(g_bSellItemIncludeUniqEquip)
		strcat(szSampleSetting, ":Unique");
	strcat(szSampleSetting, "/0:200:200/None:Rare:Epic:Unique:Legendary/-1/True//0:0/True/True");
	strcat(szStandardItemSetting, szSampleSetting);

	char szLine[MAX_DATA_LINE_LEN] = { 0, };
	FILE* fpFile = _wfopen(szFileName, L"rt");

	int nValid = 0;
	if (fpFile != 0)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			XMsg("Line: %s", szLine);
			if (strstr(szLine, GD_STR_SELLITEM_SETTING_KEYWORD) != NULL) 
			{
				if (strstr(szLine, szSampleSetting) != NULL)
					nValid += 2;
				XMsg("[ChangeItemSellSetting] Found standard sell item setting(%s)(%s) Valid:(%d)", szLine, szSampleSetting, nValid);
			}

			if (strstr(szLine, GD_STR_DISASSEM_SETTING_KEYWORD) != NULL)
			{
				if(strstr(szLine, ",All/Normal:Rare:Epic:") != NULL)
					nValid += 3;
				XMsg("[ChangeItemSellSetting] Found standard disassemble item setting(%s) Valid:(%d)", szLine, nValid);
			}
		}

		fclose(fpFile);

		if (nValid >= 5)
			return FALSE;
	}
	else
	{
		XMsg(L"[ChangeItemSellSetting] File Not found:%s", szFileName);
		return FALSE;
	}

	XMsg(L"[ChangeItemSellSetting] Setting is different, Rewrite sample setting");
	TCHAR szTempFile[MAX_STRING_LEN] = { 0, };

	wsprintf(szTempFile, L"%s\\HighPriorityPlayerPrefs_Temp.txt", tszPath);

	FILE* fpWriteFile = _wfopen(szTempFile, L"wt");
	FILE* fpReadFile = _wfopen(szFileName, L"rt");

	char szStandardDisassemSetting[MAX_STRING_LEN] = { 0, };
	sprintf(szStandardDisassemSetting, "%s%lld,20,4,0,All/Normal:Rare:Epic", GD_STR_DISASSEM_SETTING_KEYWORD, g_Character.GetMyCharacterNo());

	if (g_bSellItemIncludeUniqEquip)
		strcat(szStandardDisassemSetting, ":Unique");

	strcat(szStandardDisassemSetting, ":/None:Rare:Epic:Unique:Legendary:/-1/True");

	XMsg(L"[ChangeItemSellSetting] ===============DisassemSetting (%s)===================", szStandardDisassemSetting);
	XMsg(L"[ChangeItemSellSetting] ===============SellItemAutoSetting (%s)===================", szStandardItemSetting);

	char szDisassemSettingKeyWord[MAX_STRING_LEN] = { 0, };
	sprintf(szDisassemSettingKeyWord, "%s%lld", GD_STR_DISASSEM_SETTING_KEYWORD, g_Character.GetMyCharacterNo());
	XMsg(L"[ChangeItemSellSetting] ==========2=====DisassemKeyword (%s)===================", szDisassemSettingKeyWord);
	if (fpWriteFile && fpReadFile)
	{
		XMsg(L"[ChangeItemSellSetting] ==========3========================");
		BOOL bWrite = FALSE;
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpReadFile))
		{
			if (strstr(szLine, szItemSellSettingKeyWord) != NULL || strstr(szLine, szDisassemSettingKeyWord) != NULL)
				continue;
			XMsg("[ChangeItemSellSetting] write[%s]", szLine);
			fputs(szLine, fpWriteFile);
			if (strstr(szLine, "CashBoxCombine_") != NULL)
			{
				XMsg(L"[ChangeItemSellSetting] ==========55[%s]", szStandardItemSetting);
				fputs(szStandardItemSetting, fpWriteFile);
				fwrite("\n", sizeof(char), 1, fpWriteFile);
				XMsg(L"[ChangeItemSellSetting] ==========66[%s]", szStandardDisassemSetting);
				fputs(szStandardDisassemSetting, fpWriteFile);
				fwrite("\n", sizeof(char), 1, fpWriteFile);
				XMsg(L"[ChangeItemSellSetting] ==========77========================");
				bWrite = TRUE;
			}
		}
		XMsg(L"[ChangeItemSellSetting] ==========4========================");
		//fseek(fpWriteFile, 0, SEEK_END);
		if (bWrite == FALSE)
		{
			XMsg("[ChangeItemSellSetting] ==========5[%s]", szStandardItemSetting);
			fputs(szStandardItemSetting, fpWriteFile);
			fwrite("\n", sizeof(char), 1, fpWriteFile);
			XMsg("[ChangeItemSellSetting] ==========6[%s]", szStandardDisassemSetting);
			fputs(szStandardDisassemSetting, fpWriteFile);
			fwrite("\n", sizeof(char), 1, fpWriteFile);
			XMsg(L"[ChangeItemSellSetting] ==========7========================");
		}
		fclose(fpReadFile);
		fclose(fpWriteFile);
	}
	XMsg(L"[ChangeItemSellSetting] ==========9========================");
	CopyFile(szTempFile, szFileName, 0);
	DeleteFile(szTempFile);

	XMsg(L"[ChangeItemSellSetting] Writing Setting finished(%d)", nValid);
	if(nValid == 2)
		return FALSE;
	
	return TRUE;
}

BOOL CAutoShop::OnUseMesoTicketProc()
{
	char szTicketName[MEDIUM_STRING_LEN] = { 0, };

	if (g_bAutoUseMesoTicket == FALSE)
		return Proc_Continue;

	static QWORD dwPrevCheckTime = 0;
	if (GetTickCount64() - dwPrevCheckTime < 10 * 1000)
		return Proc_Continue;
	dwPrevCheckTime = GetTickCount64();

	PItemInfo pMesoTicketInfo = g_InvenInfo.GetMesoExchangeTicket();
	if (pMesoTicketInfo)
	{
		XMsg(L"[Meso ticket] Use meso ticket [%lld][%s]", pMesoTicketInfo->dwNo, pMesoTicketInfo->szEnName);
		g_InvenInfo.UseMesoTicketItem(pMesoTicketInfo->dwNo);
		return Proc_Return;
	}

	return Proc_Continue;
}

BOOL CAutoShop::OnBuySubWeaponProc()
{
	BOOL bRet = Proc_Return;
	static QWORD s_qwPrevCheckTick = GetTickCount64();

	switch (m_nGoldBuyStatus)
	{
	case e_BuyStatus_None:
	{
		if (GetTickCount64() - s_qwPrevCheckTick < 60 * 1000)
			return Proc_Continue;
		s_qwPrevCheckTick = GetTickCount64();

		if (g_SettingInfo.GetForge()->bBuySubWeaponBox == FALSE)
			return Proc_Continue;

		if (g_Character.GetCurLevel() < (int)g_SettingInfo.GetForge()->dwSubWeaponBuyLevel)
			return Proc_Continue;
		XMsg(L"[SubWBox] =======4===============");

		if (g_InvenInfo.GetGoldLeaf() < 1000)
			return Proc_Continue;
		XMsg(L"[SubWBox] =======5===============");

		PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic)
		{
			XMsg(L"[SubWBox] Alrady equiping epic subweapon");
			return Proc_Continue;
		}
		XMsg(L"[SubWBox] =======6===============");

		PItemInfo pBagExist = g_InvenInfo.GetItemByNameEx(L"史詩輔助武器箱", TRUE);
		if (pBagExist)
		{
			XMsg(L"[SubWBox] Alrady have epic subweapon Box");
			return Proc_Continue;
		}
		XMsg(L"[SubWBox] =======7===============");

		PItemInfo pBagSubWeapon = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME);
		if (pBagSubWeapon && pBagSubWeapon->dwGrade >= e_Equip_Epic)
		{
			XMsg(L"[SubWBox] Alrady have epic subweapon");
			return Proc_Continue;
		}
		XMsg(L"[SubWBox] =======8===============");

		g_ShopInfo.RefreshGoaldleafProduct(TRUE); 
		XMsg(L"[SubWBox] =======9===============");
		//m_pSubWBoxItemInfo = g_ShopInfo.GetShopItemInfo(L"MesoDiscount_10_NoExchange");
		m_pSubWBoxItemInfo = g_ShopInfo.GetShopItemInfo(L"PackageItems_SecondWeaponBox_Epic");
		if (m_pSubWBoxItemInfo == NULL)
		{
			XMsg(L"[SubWBox] No shop Item SecondWeaponBox Found###");
			return Proc_Continue;
		}

		XMsg(L"Buyed:%d/%d,%X,%X", m_pSubWBoxItemInfo->nBuyedCnt, m_pSubWBoxItemInfo->nMaxBuyCnt, m_pSubWBoxItemInfo->dwProductListIndex, m_pSubWBoxItemInfo->dwItemIndex);
		if (m_pSubWBoxItemInfo->nBuyedCnt >= m_pSubWBoxItemInfo->nMaxBuyCnt)
		{
			XMsg(L"[SubWBox] Already Buyed all box");
			return Proc_Continue;
		}

		XMsg(L"[SubWBox] Open Shop to buy");
		m_nGoldBuyStatus = e_BuyStatus_Open;
	}
	case e_BuyStatus_Open:
	{
		XMsg(L"[SubWBox] e_BuyStatus_Open");
		if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"[SubWBox] Shop is opened");
			m_nGoldBuyStatus = e_BuyStatus_BuyHp;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[SubWBox] Open shop");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.OpenShop(1);
		}
		break;
	}
	case e_BuyStatus_BuyHp:
	{
		XMsg(L"[SubWBox] e_BuyStatus_BuyHp(%X,%X)", m_pSubWBoxItemInfo->dwProductListIndex, m_pSubWBoxItemInfo->dwItemIndex);
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_pSubWBoxItemInfo->dwProductListIndex, m_pSubWBoxItemInfo->dwItemIndex, 2, 1, 0, 0);
		CAutoEngine::SleepEngine(2000);
		m_nGoldBuyStatus = e_BuyStatus_Close;
		break;
	}
	case e_BuyStatus_Close:
	{
		XMsg(L"[SubWBox] Close shop.");
		if (g_ShopInfo.IsOpenShop())
		{
			CAutoEngine::SleepEngine(2000);
			g_ShopInfo.CloseShop();
		}
		else
			m_nGoldBuyStatus = e_BuyStatus_None;
		break;
	}
	default:
		break;
	}

	return bRet;
}

WCHAR g_aryBuyShopItemInfo[][MEDIUM_STRING_LEN] = {
	L"GLS_Event_DailyDungeon_EnterTicket_Period",
	L"GLS_GoldLeaf_MiniDengen_EnterTicket",
	L"GLS_GoldLeaf_NetPyramid_EnterTicket",
	L"GLS_GoldLeaf_MulungDojo_EnterTicket",
	L"GLS_Event_Evolving_EnterTicket",
};

ShopItemInfo* CAutoShop::GetGoldLeafItemToBuy(int &nCount)
{
	ShopItemInfo* pBuyInfo = NULL;

	do
	{
		XMsg(L"Goldleaf:%d", g_InvenInfo.GetGoldLeaf());
		if (g_InvenInfo.GetGoldLeaf() < 400)
			break;

		BOOL bTradePermit = (g_SettingInfo.GetShop()->bNoBuyAfterAuction == FALSE || g_Auction.GetTradePermit() == FALSE);
		XMsg(L"TragePermit:%d", bTradePermit);
		if (bTradePermit && g_SettingInfo.GetShop()->bBuyDailyDGSheet)
		{
			PShopItemInfo pShopInfo = g_ShopInfo.GetShopItemInfo(L"GLS_Event_DailyDungeon_EnterTicket_Period");
			if (pShopInfo && pShopInfo->nBuyedCnt < pShopInfo->nMaxBuyCnt && g_InvenInfo.GetGoldLeaf() >= pShopInfo->dwPrice)
			{
				if (g_SettingInfo.GetShop()->nBuyDailyDGCount != 0 || pShopInfo->nBuyedCnt == 0)
				{
					if (g_SettingInfo.GetShop()->nBuyDailyDGCount == 0)
						nCount = 1;
					else
						nCount = pShopInfo->nMaxBuyCnt - pShopInfo->nBuyedCnt;
					int nAvaCount = (int)(g_InvenInfo.GetGoldLeaf() / pShopInfo->dwPrice);
					if (nCount > nAvaCount)
						nCount = nAvaCount;

					pBuyInfo = pShopInfo;
					break;
				}
			}
		}

		if (bTradePermit && g_SettingInfo.GetShop()->bBuyMiniDGSheet)
		{
			PShopItemInfo pShopInfo = g_ShopInfo.GetShopItemInfo(L"GLS_GoldLeaf_MiniDengen_EnterTicket");
			if (pShopInfo && pShopInfo->nBuyedCnt < pShopInfo->nMaxBuyCnt && g_InvenInfo.GetGoldLeaf() >= pShopInfo->dwPrice)
			{
				if (g_SettingInfo.GetShop()->nBuyMiniCount != 0 || pShopInfo->nBuyedCnt == 0)
				{
					if (g_SettingInfo.GetShop()->nBuyMiniCount == 0)
						nCount = 1;
					else
						nCount = pShopInfo->nMaxBuyCnt - pShopInfo->nBuyedCnt;
					int nAvaCount = (int)(g_InvenInfo.GetGoldLeaf() / pShopInfo->dwPrice);
					if (nCount > nAvaCount)
						nCount = nAvaCount;
					pBuyInfo = pShopInfo;
					break;
				}
			}
		}

		/*if ((bTradePermit || (g_SettingInfo.GetShop()->bBuyPyramidForRepair && g_AutoForge.IsNeedScrollMaterial())) && g_SettingInfo.GetShop()->bBuyPyramidSheet)
		{
			PShopItemInfo pShopInfo = g_ShopInfo.GetShopItemInfo(L"GLS_GoldLeaf_NetPyramid_EnterTicket");
			if (pShopInfo && pShopInfo->nBuyedCnt < pShopInfo->nMaxBuyCnt && g_InvenInfo.GetGoldLeaf() >= pShopInfo->dwPrice)
			{
				if (g_SettingInfo.GetShop()->nBuyPyramidCount != 0 || pShopInfo->nBuyedCnt == 0)
				{
					if (g_SettingInfo.GetShop()->nBuyPyramidCount == 0)
						nCount = 1;
					else
						nCount = pShopInfo->nMaxBuyCnt - pShopInfo->nBuyedCnt;
					int nAvaCount = g_InvenInfo.GetGoldLeaf() / pShopInfo->dwPrice;
					if (nCount > nAvaCount)
						nCount = nAvaCount;
					pBuyInfo = pShopInfo;
					break;
				}
			}
		}*/

		if (bTradePermit && g_SettingInfo.GetShop()->bBuyMulungSheet)
		{
			PShopItemInfo pShopInfo = g_ShopInfo.GetShopItemInfo(L"GLS_GoldLeaf_MulungDojo_EnterTicket");
			if (pShopInfo && pShopInfo->nBuyedCnt < pShopInfo->nMaxBuyCnt && g_InvenInfo.GetGoldLeaf() >= pShopInfo->dwPrice)
			{
				if (g_SettingInfo.GetShop()->nBuyMulungCount != 0 || pShopInfo->nBuyedCnt == 0)
				{
					if (g_SettingInfo.GetShop()->nBuyMulungCount == 0)
						nCount = 1;
					else
						nCount = pShopInfo->nMaxBuyCnt - pShopInfo->nBuyedCnt;
					int nAvaCount = (int)(g_InvenInfo.GetGoldLeaf() / pShopInfo->dwPrice);
					if (nCount > nAvaCount)
						nCount = nAvaCount;
					pBuyInfo = pShopInfo;
					break;
				}
			}
		}

		if (bTradePermit && g_SettingInfo.GetShop()->bBuyEvolvingSheet)
		{
			PShopItemInfo pShopInfo = g_ShopInfo.GetShopItemInfo(L"GLS_Event_Evolving_EnterTicket");
			if (pShopInfo && pShopInfo->nBuyedCnt < pShopInfo->nMaxBuyCnt && g_InvenInfo.GetGoldLeaf() >= pShopInfo->dwPrice)
			{
				if (g_SettingInfo.GetShop()->nEvolvingCount != 0 || pShopInfo->nBuyedCnt == 0)
				{
					if (g_SettingInfo.GetShop()->nEvolvingCount == 0)
						nCount = 1;
					else
						nCount = pShopInfo->nMaxBuyCnt - pShopInfo->nBuyedCnt;
					int nAvaCount = (int)(g_InvenInfo.GetGoldLeaf() / pShopInfo->dwPrice);
					if (nCount > nAvaCount)
						nCount = nAvaCount;
					pBuyInfo = pShopInfo;
					break;
				}
			}
		}
	} while (FALSE);

	return pBuyInfo;
}

BOOL CAutoShop::OnBuyShopItemProc()
{
	BOOL bRet = Proc_Return;
	static QWORD s_qwPrevCheckTick = GetTickCount64();
	static int s_nBuyCount = 0;

	switch (m_nGoldLeafStatus)
	{
	case e_DGBuyStatus_None:
	{
		if (GetTickCount64() - s_qwPrevCheckTick < 60 * 1000)
			return Proc_Continue;
		s_qwPrevCheckTick = GetTickCount64();

		if (g_Character.GetCurLevel() < 100)
			return Proc_Continue;

		m_nGoldLeafStatus = e_DGBuyStatus_Check;
		XMsg(L"[GoldLeaf] Move to e_DGBuyStatus_Check");
	}
	break;
	case e_DGBuyStatus_Check:
	{
		g_ShopInfo.RefreshGoaldleafProduct(TRUE);

		s_nBuyCount = 0;
		m_pGoldLeafBuyItem = GetGoldLeafItemToBuy(s_nBuyCount);
		
		if (m_pGoldLeafBuyItem)
		{
			XMsg(L"[GoldLeaf] Open Shop to buy(%s)(%d/%d)", m_pGoldLeafBuyItem->szItemKrName, m_pGoldLeafBuyItem->nBuyedCnt, m_pGoldLeafBuyItem->nMaxBuyCnt);
			m_nGoldLeafStatus = e_DGBuyStatus_Open;
			break;
		}
		else
		{
			s_qwPrevCheckTick = GetTickCount64();
			m_nGoldLeafStatus = e_DGBuyStatus_None;
			return Proc_Continue;
		}
		break;
	}
	case e_DGBuyStatus_Open:
	{
		XMsg(L"[GoldLeaf] e_BuyStatus_Open");
		if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"[GoldLeaf] Shop is opened");
			m_nGoldLeafStatus = e_DGBuyStatus_Buy;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[GoldLeaf] Open shop");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.OpenShop(1);
		}
		break;
	}
	case e_DGBuyStatus_Buy:
	{
		XMsg(L"[GoldLeaf] e_DGBuyStatus_Buy(%X,%X)", m_pGoldLeafBuyItem->dwProductListIndex, m_pGoldLeafBuyItem->dwItemIndex);
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_pGoldLeafBuyItem->dwProductListIndex, m_pGoldLeafBuyItem->dwItemIndex, 2, s_nBuyCount, 0, 0);
		CAutoEngine::SleepEngine(2000);
		m_nGoldLeafStatus = e_DGBuyStatus_ReCheck;
		break;
	}
	case e_DGBuyStatus_ReCheck:
	{
		XMsg(L"[GoldLeaf] e_DGBuyStatus_ReCheck");

		g_ShopInfo.RefreshGoaldleafProduct(TRUE);

		s_nBuyCount = 0;
		m_pGoldLeafBuyItem = GetGoldLeafItemToBuy(s_nBuyCount);
		if(m_pGoldLeafBuyItem)
			m_nGoldLeafStatus = e_DGBuyStatus_Check;
		else
			m_nGoldLeafStatus = e_DGBuyStatus_Close;
	}
	break;
	case e_DGBuyStatus_Close:
	{
		XMsg(L"[GoldLeaf] Close shop.");
		if (g_ShopInfo.IsOpenShop())
		{
			CAutoEngine::SleepEngine(2000);
			g_ShopInfo.CloseShop();
		}
		else
			m_nGoldLeafStatus = e_DGBuyStatus_None;
		break;
	}
	default:
		break;
	}

	return bRet;
}