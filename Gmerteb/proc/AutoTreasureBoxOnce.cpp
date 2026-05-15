#include "stdafx.h"
#include "../core/general.h"
#include "../core/Inven.h"
#include "../core/Quest.h"
#include "../core/Character.h"
#include "../core/Shop.h"
#include "SettingInfo.h"
#include "../AutoEngine.h"
#include "AutoTreasureBoxOnce.h"
#include "../data/data.h"
#include "../core/core.h"
#include "../ComUIManager.h"

#define LD_CONNECT_REWARD_CHECK_INTERVAL	1000 * 60
#define LD_MAX_SELL_COUNT					3
#define MAX_DATA_LINE_LEN					512

CAutoBuyTreasureOnce g_AutoBuyTreasureOnce;

CAutoBuyTreasureOnce::CAutoBuyTreasureOnce()
{
	m_nTreasureSubBoxStatus = e_TreasureBox50_Decide;
	m_nSuperBoxStatus = e_TreasureBox50_Decide;
	m_bSuperBuyed = FALSE;
	InitStatus(TRUE);
}

CAutoBuyTreasureOnce::~CAutoBuyTreasureOnce()
{
}

void CAutoBuyTreasureOnce::InitStatus(BOOL bInitCount)
{
	if(bInitCount)
		m_bBuyedOnce = FALSE;
	if (bInitCount)
		m_bSuperBuyed = FALSE;
	m_nTreasureBox50Status = e_TreasureBox50_Decide;
}

BOOL CAutoBuyTreasureOnce::IsOpeningTreasureBox50()
{
	if (m_nTreasureBox50Status != e_TreasureBox50_Decide)
		return TRUE;
	if(m_nTreasureSubBoxStatus != e_TreasureBox50_Decide && m_nTreasureSubBoxStatus != e_TreasureBox50_Finish)
		return TRUE;
	return FALSE;
}

void CAutoBuyTreasureOnce::StartSubWeaponTreasure()
{
	m_nTreasureSubBoxStatus = e_TreasureBox50_Decide;
}

BOOL CAutoBuyTreasureOnce::IsSubWeaponFashion()
{
	PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo(GD_STR_SUB_WEAPON_EQUIP_NAME);
	if (pSuitItemInfo)
	{
		if (g_SettingInfo.GetForge()->bStopAtEpicGrade)
		{
			if (pSuitItemInfo->dwGrade >= e_Equip_Epic)
				return TRUE;
		}
		else
		{
			if (pSuitItemInfo->dwGrade >= e_Equip_Rare)
				return TRUE;
		}
	}

	return FALSE;
}

BOOL CAutoBuyTreasureOnce::OnOpenSubWeaponTreasureProc()
{
	return Proc_Continue;

	BOOL bRet = Proc_Return;
	static BOOL bFailByInven = FALSE;
	static QWORD m_dwLastPickTime = 0;

	if (g_Character.GetCurLevel() < 20)
		return Proc_Continue;

	UINT_PTR dwConfirmBtn = 0;
	if (m_nTreasureSubBoxStatus > e_TreasureBox50_Decide &&
		m_nTreasureSubBoxStatus != e_TreasureBox50_Finish)
	{
		if(IsNowTopWidget(L"GachaFailPopup(Clone)", L"Button_Confirm_280x70", FALSE, &dwConfirmBtn) == TRUE)
		{
			XMsg(L"[TreasureBox] Confirm Gacha fail popup(InvenSlot)");
			if (dwConfirmBtn)
				CUIButtonTouch(dwConfirmBtn);
			CAutoEngine::SleepEngine(1000);
			m_nTreasureSubBoxStatus = e_TreasureBox50_CloseDialog;
			bFailByInven = TRUE;
			return Proc_Return;
		}
		if (IsNowTopWidget(L"GachaResultPopup(Clone)", L"ButtonFlipAll", FALSE, &dwConfirmBtn) == TRUE)
		{
			XMsg(L"[TreasureBox] Filip All Cards");
			CUIButtonTouch(dwConfirmBtn);
			CAutoEngine::SleepEngine(8000);
			return Proc_Return;
		}
		if (IsNowTopWidget(L"GachaResultPopup(Clone)", L"ButtonConfirm", FALSE, &dwConfirmBtn) == TRUE)
		{
			XMsg(L"[TreasureBox] Confirm Cards Result");
			CUIButtonTouch(dwConfirmBtn);
			CAutoEngine::SleepEngine(1000);
			return Proc_Return;
		}
	}

	switch (m_nTreasureSubBoxStatus)
	{
	case e_TreasureBox50_Decide:
	{
		if (m_dwLastPickTime > 0 && GetTickCount64() - m_dwLastPickTime < 60 * 1000)
			return Proc_Continue;

		if (g_SettingInfo.GetForge()->dwSubWeaponLimitMeso == 0)
			g_SettingInfo.GetForge()->dwSubWeaponLimitMeso = 200;

		//XMsg(L"=======Check SubWEapon [%d][%lld/%d][%d]", g_SettingInfo.GetForge()->bStartSubWeapon, g_InvenInfo.GetGameMoney(), g_SettingInfo.GetForge()->dwSubWeaponLimitMeso * 10000, g_InvenInfo.IsSubWeaponFashion());
		if (g_SettingInfo.GetForge()->bStartSubWeapon && 
			g_InvenInfo.GetGameMoneyBonus() >= g_SettingInfo.GetForge()->dwSubWeaponLimitMeso * 10000 &&
			IsSubWeaponFashion() == FALSE)
		{
			XMsg(L"[TreasureBox] SubWeapon treasure box buyable");
			m_nTreasureSubBoxStatus = e_TreasureBox50_Open;
			if(g_InvenInfo.GetInvenSize() <= g_InvenInfo.GetInvenNumerableItemCount() + 30)
				g_bSellItemBeforeBuy = TRUE;
		}
		else
		{
			bRet = Proc_Continue;
		}
		break;
	}
	case e_TreasureBox50_Open:
	{
		XMsg(L"[TreasureBox] e_TreasureBox50_Open");
		if (g_InvenInfo.GetInvenFashionSubWeapon(g_SettingInfo.GetForge()->bStopAtEpicGrade) != NULL)
		{
			XMsg(L"[TreasureBox] SubWeapon is fashion");
			bFailByInven = FALSE;
			m_nTreasureSubBoxStatus = e_TreasureBox50_CloseDialog;
			break;
		}
		else if (g_Quest.IsQuestRewardPopupDisplayed())
		{
			XMsg(L"[NewTreasureBox] Recv quest reward if reward window is open");
			g_Quest.RewardConfimOnUp();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
		{
			XMsg(L"[TreasureBox] Opens treasure box");
			g_ShopInfo.OpenTreasureBoxDialog();

			CAutoEngine::SleepEngine(5000);
		}
		m_nTreasureSubBoxStatus = e_TreasureBox50_BuyBox;
		break;
	}
	case e_TreasureBox50_ClickBox:
	{
		XMsg(L"[TreasureBox50] Confirm buy treasure box");
		if (g_ShopInfo.IsGachaConfirmPopupVisible() == FALSE)
		{
			XMsg(L"Failed to open gacha confirm popup");
			m_nTreasureSubBoxStatus = e_TreasureBox50_Forbidden;
			break;
		}
		g_ShopInfo.ConfirmGachaPopup();
		m_nTreasureSubBoxStatus = e_TreasureBox50_BuyBox;
		CAutoEngine::SleepEngine(5000);

		break;
	}
	case e_TreasureBox50_Forbidden:
	{
		if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"Close popup until shop is closed");
			InputKeyEscape();
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"Close popup until shop is closed");
			m_nTreasureSubBoxStatus = e_TreasureBox50_Decide;
			m_dwLastPickTime = GetTickCount64() + 10 * 60 * 1000;
		}
	}
	break;
	case e_TreasureBox50_BuyBox:
	{
		XMsg(L"[TreasureBox50] e_TreasureBox50_BuyBox");
		BOOL bMoneyLack = g_InvenInfo.GetGameMoneyBonus() < g_SettingInfo.GetForge()->dwSubWeaponLimitMeso * 10000;
		BOOL bIsInvenWeaponFashion = g_InvenInfo.GetInvenFashionSubWeapon(g_SettingInfo.GetForge()->bStopAtEpicGrade) != NULL;
		BOOL bIsWeaponFashion = IsSubWeaponFashion();
		if (bIsWeaponFashion ||	bIsInvenWeaponFashion || bMoneyLack)
		{
			XMsg(L"[TreasureBox] SubWeapon is fashion(%d,%d,%d)", bMoneyLack, bIsInvenWeaponFashion, bIsWeaponFashion);
			bFailByInven = FALSE;
			m_nTreasureSubBoxStatus = e_TreasureBox50_CloseDialog;
			break;
		}

		if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
		{
			if (g_InvenInfo.GetGameMoneyBonus() >= 50 * 10000)
			{
				XMsg(L"[TreasureBox] Open New Treasure box");
				g_ShopInfo.OpenTenTimeNormalBox();
				m_nTreasureSubBoxStatus = e_TreasureBox50_ClickBox;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[TreasureBox] Close new treasure box");
				bFailByInven = FALSE;
				m_nTreasureSubBoxStatus = e_TreasureBox50_CloseDialog;
				CAutoEngine::SleepEngine(1000);
			}
		}
		else
		{
			XMsg(L"[TreasureBox] Gacha global is not opened");
			m_nTreasureSubBoxStatus = e_TreasureBox50_Open;
		}
		break;
	}
	case e_TreasureBox50_Close:
	{
		XMsg(L"[TreasureBox] e_TreasureBox50_Close");
		if (g_ShopInfo.IsOpenGachaFailPopup() == TRUE)
		{
			XMsg(L"[TreasureBox] Gacha failed");
			g_ShopInfo.ConfirmGachaFailPopup();
			CAutoEngine::SleepEngine(1000);
			m_nTreasureSubBoxStatus = e_TreasureBox50_Fail;
			break;
		}

		if (g_ShopInfo.IsOpenTreasureBox() == TRUE)
		{
			XMsg(L"[TreasureBox50] Close treasure box result");
			g_ShopInfo.CloseFreeTreasureBoxResult();
			CAutoEngine::SleepEngine(2000);
		}
		m_nTreasureSubBoxStatus = e_TreasureBox50_BuyBox;
		break;
	}
	case e_TreasureBox50_Fail:
	{
		XMsg(L"[TreasureBox] Close Gacha confirm popup by fail");
		if (g_ShopInfo.IsGachaConfirmPopupVisible())
		{
			g_ShopInfo.CancelGachaConfirmPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nTreasureSubBoxStatus = e_TreasureBox50_BuyBox;
		break;
	}
	case e_TreasureBox50_CloseDialog:
	{
		XMsg(L"[TreasureBox] e_TreasureBox50_CloseDialog");
		UINT_PTR dwConfirmBtn = 0;
		if (IsNowTopWidget(L"GachaConfirmPopup(Clone)", L"CancelButton", FALSE, &dwConfirmBtn) == TRUE)
		{
			XMsg(L"[TreasureBox] Close Buy Confirm popup(InvenSlot)");
			if (dwConfirmBtn)
				CUIButtonTouch(dwConfirmBtn);
			CAutoEngine::SleepEngine(1000);
			break;
		}
		if (g_ShopInfo.IsOpenShop())
		{
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		if (g_InvenInfo.IsOpenBag() == TRUE)
		{
			XMsg(L"[TreasureBox] Close Inventory");
			g_InvenInfo.CloseBag();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		m_dwLastPickTime = GetTickCount64();
		if (bFailByInven == TRUE)
			m_nTreasureSubBoxStatus = e_TreasureBox50_Decide;
		else
			m_nTreasureSubBoxStatus = e_TreasureBox50_Equip;
		break;
	}
	case e_TreasureBox50_Equip:
	{
		XMsg(L"[TreasureBox] e_TreasureBox50_Equip");
		if (IsSubWeaponFashion() == FALSE)
		{
			XMsg(L"[TreasureBox] SubWeapon No Fashion");
			PItemInfo  pItemInfo = g_InvenInfo.GetInvenFashionSubWeapon(g_SettingInfo.GetForge()->bStopAtEpicGrade);
			if (pItemInfo)
			{
				XMsg(L"[TreasureBox] Equip Fashion SubWeapon");
				g_InvenInfo.EquipItem(pItemInfo->dwNo);
				CAutoEngine::SleepEngine(1000);
				break;
			}
		}
		m_nTreasureSubBoxStatus = e_TreasureBox50_Finish;
		break;
	}
	break;
	case e_TreasureBox50_Finish:
	{
		m_nTreasureSubBoxStatus = e_TreasureBox50_Decide;
		break;
	}
	default:
		break;
	}
	return bRet;
}

BOOL CAutoBuyTreasureOnce::OnOpenTreasureBox50Proc()
{
	return Proc_Continue;

	BOOL bRet = Proc_Return;

	if (g_Character.GetCurLevel() < 30)
		return Proc_Continue;

	switch (m_nTreasureBox50Status)
	{
	case e_TreasureBox50_Decide:
	{
		if (IsBuyed() == FALSE && g_InvenInfo.GetGameMoneyBonus() >= 50 * 10000)
		{
			XMsg(L"[TreasureBox50] 50000 treasure box buyable");
			m_nTreasureBox50Status = e_TreasureBox50_Open;
		}
		else
		{
			XMsg(L"[TreasureBox50] Next Hunt Area.");
			g_nHuntStatus = e_HuntStatus_Decide;
			bRet = Proc_Continue;
		}
		break;
	}
	case e_TreasureBox50_Open:
	{
		XMsg(L"[TreasureBox50] e_TreasureBox50_Open");
		if (g_Quest.IsQuestRewardPopupDisplayed())
		{
			XMsg(L"[NewTreasureBox] Recv quest reward if reward window is open");
			g_Quest.RewardConfimOnUp();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
		{
			XMsg(L"[TreasureBox50] Opens treasure box");
			g_ShopInfo.OpenTreasureBoxDialog();

			CAutoEngine::SleepEngine(5000);
		}
		m_nTreasureBox50Status = e_TreasureBox50_BuyBox;
		break;
	}
	case e_TreasureBox50_ClickBox:
	{
		XMsg(L"[TreasureBox50] Confirm buy treasure box");
		g_ShopInfo.ConfirmGachaPopup();
		m_nTreasureBox50Status = e_TreasureBox50_Close;
		CAutoEngine::SleepEngine(5000);

		break;
	}
	case e_TreasureBox50_BuyBox:
	{
		XMsg(L"[TreasureBox50] e_TreasureBox50_BuyBox");

		if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
		{
			if (IsBuyed() == FALSE && g_InvenInfo.GetGameMoneyBonus() >= 50 * 10000)
			{
				XMsg(L"[TreasureBox50] Open New Treasure box");
				g_ShopInfo.OpenTenTimeNormalBox();
				m_nTreasureBox50Status = e_TreasureBox50_ClickBox;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[TreasureBox50] Close new treasure box");
				m_nTreasureBox50Status = e_TreasureBox50_Close;
				CAutoEngine::SleepEngine(1000);
			}
			g_ComUIManager.SendDungeonCount(e_SO_UI_TreasureBuyed, 1);
			SetBuyed(TRUE);
		}
		else
		{
			XMsg(L"[TreasureBox50] Gacha global is not opened");
			m_nTreasureBox50Status = e_TreasureBox50_Open;
		}
		break;
	}
	case e_TreasureBox50_Close:
	{
		XMsg(L"[TreasureBox50] e_TreasureBox50_Close");
		if (g_ShopInfo.IsOpenGachaFailPopup() == TRUE)
		{
			XMsg(L"[TreasureBox50] Gacha failed");
			g_ShopInfo.ConfirmGachaFailPopup();
			CAutoEngine::SleepEngine(1000);
			m_nTreasureBox50Status = e_TreasureBox50_Fail;
			break;
		}

		if (g_ShopInfo.IsOpenTreasureBox() == TRUE)
		{
			XMsg(L"[TreasureBox50] Close treasure box result");
			g_ShopInfo.CloseFreeTreasureBoxResult();
			CAutoEngine::SleepEngine(2000);
		}
		m_nTreasureBox50Status = e_TreasureBox50_CloseDialog;
		break;
	}
	case e_TreasureBox50_Fail:
	{
		XMsg(L"[TreasureBox50] Close Gacha confirm popup by fail");
		if (g_ShopInfo.IsGachaConfirmPopupVisible())
		{
			g_ShopInfo.CancelGachaConfirmPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nTreasureBox50Status = e_TreasureBox50_CloseDialog;
		break;
	}
	case e_TreasureBox50_CloseDialog:
	{
		XMsg(L"[TreasureBox50] e_TreasureBox50_CloseDialog");
		if (g_ShopInfo.IsOpenShop())
		{
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nTreasureBox50Status = e_TreasureBox50_Decide;
		break;
	}
	default:
		break;
	}
	
	return bRet;
}

BOOL CAutoBuyTreasureOnce::OnOpenSuperTreasureBoxProc()
{
	return Proc_Continue;

	BOOL bRet = Proc_Return;

	if (g_SettingInfo.GetForge()->bOpenSuperBox == FALSE)
		return Proc_Continue;
	if (g_Character.GetCurLevel() < 30)
		return Proc_Continue;

	switch (m_nSuperBoxStatus)
	{
	case e_TreasureBox50_Decide:
	{
		DWORD dwAmount = g_SettingInfo.GetForge()->dwSuperBoxMeso;
		if (dwAmount == 0)
			//dwAmount = 2000;
		dwAmount = 20;
		if (m_bSuperBuyed == FALSE && g_InvenInfo.GetGameMoneyBonus() >= dwAmount * 10000)
		{
			XMsg(L"[SuperBox]50000 treasure box buyable");
			m_nSuperBoxStatus = e_TreasureBox50_Open;
			break;
		}
		return Proc_Continue;
	}
	case e_TreasureBox50_Open:
	{
		XMsg(L"[SuperBox]e_TreasureBox50_Open");
		if (g_Quest.IsQuestRewardPopupDisplayed())
		{
			XMsg(L"[NewTreasureBox] Recv quest reward if reward window is open");
			g_Quest.RewardConfimOnUp();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
		{
			XMsg(L"[SuperBox]Opens treasure box");
			g_ShopInfo.OpenTreasureBoxDialog();

			CAutoEngine::SleepEngine(5000);
		}
		m_nSuperBoxStatus = e_TreasureBox50_BuyBox;
		break;
	}
	case e_TreasureBox50_ClickBox:
	{
		XMsg(L"[SuperBox]Confirm buy treasure box");
		g_ShopInfo.ConfirmGachaPopup();
		m_nSuperBoxStatus = e_TreasureBox50_Close;
		CAutoEngine::SleepEngine(5000);

		break;
	}
	case e_TreasureBox50_BuyBox:
	{
		XMsg(L"[SuperBox]e_TreasureBox50_BuyBox");

		if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
		{
			XMsg(L"[SuperBox]Open New Treasure box");
			g_ShopInfo.OpenTenTimeAdvancedBox();
			m_nSuperBoxStatus = e_TreasureBox50_ClickBox;
			CAutoEngine::SleepEngine(1000);
			//g_ComUIManager.SendDungeonCount(e_SO_UI_TreasureBuyed, 1);
			m_bSuperBuyed = TRUE;
		}
		else
		{
			XMsg(L"[SuperBox]Gacha global is not opened");
			m_nSuperBoxStatus = e_TreasureBox50_Open;
		}
		break;
	}
	case e_TreasureBox50_Close:
	{
		XMsg(L"[SuperBox]e_TreasureBox50_Close");
		if (g_ShopInfo.IsOpenGachaFailPopup() == TRUE)
		{
			XMsg(L"[SuperBox]Gacha failed");
			g_ShopInfo.ConfirmGachaFailPopup();
			CAutoEngine::SleepEngine(1000);
			m_nSuperBoxStatus = e_TreasureBox50_Fail;
			break;
		}

		if (g_ShopInfo.IsOpenTreasureBox() == TRUE)
		{
			XMsg(L"[SuperBox]Close treasure box result");
			g_ShopInfo.CloseFreeTreasureBoxResult();
			CAutoEngine::SleepEngine(2000);
		}
		m_nSuperBoxStatus = e_TreasureBox50_CloseDialog;
		break;
	}
	case e_TreasureBox50_Fail:
	{
		XMsg(L"[SuperBox]Close Gacha confirm popup by fail");
		if (g_ShopInfo.IsGachaConfirmPopupVisible())
		{
			g_ShopInfo.CancelGachaConfirmPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nSuperBoxStatus = e_TreasureBox50_CloseDialog;
		break;
	}
	case e_TreasureBox50_CloseDialog:
	{
		XMsg(L"[SuperBox]e_TreasureBox50_CloseDialog");
		if (g_ShopInfo.IsOpenShop())
		{
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nSuperBoxStatus = e_TreasureBox50_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}