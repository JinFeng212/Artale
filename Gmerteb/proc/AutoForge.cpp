#include "stdafx.h"
#include "AutoForge.h"
#include "../core/Inven.h"
#include "../core/Forge.h"
#include "../core/Character.h"
#include "../core/Shop.h"
#include "../core/Quest.h"
#include "../core/Skill.h"
#include "../core/general.h"
#include "../AutoEngine.h"
#include "SettingInfo.h"
#include "../data/data.h"
#include "../core/core.h"
#include "../ComUIManager.h"

CAutoForge g_AutoForge;

CAutoForge::CAutoForge()
{
	InitLevelupStatus();
	InitEnchantStatus();
	InitComposeStatus();
	m_pRankupEquipInfo = NULL;
	m_pComposeBaseItem = NULL;
	m_pComposeMaterialItem = NULL;
	m_nOpenBoxStatus = e_TreasureStatus_None;
	m_dwLastLevelupTime = 0;
	m_bEnchantedItem = FALSE;
	m_bStopEnchantItem = FALSE;
	m_dwWeaponComposeTime = 0;
	m_dwComposeWeaponJob = 0;

	m_pDirectUpgradeSheet = NULL;
	m_pTargetEquipItem = NULL;
	m_nRestoreStatus = e_RestoreStatus_Check;
	m_nRepairStatus = e_RepairEquip_Check;
	m_pUnSealedItemForScroll = NULL;
	m_nDirUpStatus = e_DirectUpgrade_Check;
}

CAutoForge::~CAutoForge()
{
}

void CAutoForge::InitLevelupStatus()
{
	m_nLevelupStatus = e_LevelupStatus_None;
	m_pLevelupEquipInfo = NULL;
	m_bWeaponMode = FALSE;
	m_pMaterialItemUID = 0;

	m_nMaterialCount = 0;
}

void CAutoForge::InitEnchantStatus()
{
	m_nEnchantStatus = EECS_None;
	m_pEnchantEquipInfo = NULL;
	m_nEnchantLevel = 0;
}

BOOL CAutoForge::OnEquipItemProc()
{
	BOOL bRet = Proc_Continue;

	do
	{
		if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox)
		{
			PItemInfo pSuitBeltInfo = g_InvenInfo.GetSuitItemInfo(GD_STR_SUN_BELT);
			PItemInfo pBagBeltInfo = g_InvenInfo.GetBagItemInfoMaxGrade(GD_STR_SUN_BELT);
			if (pBagBeltInfo && (pSuitBeltInfo == NULL || pSuitBeltInfo->dwGrade < pBagBeltInfo->dwGrade))
			{
				XMsg(L"[AutoForge] Equip sun bet, Grade[%d]", pBagBeltInfo->dwGrade);
				g_InvenInfo.EquipItem(pBagBeltInfo->dwNo);
				CAutoEngine::SleepEngine(2000);
				bRet = Proc_Return;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox)
		{
			PItemInfo pSuitGloveInfo = g_InvenInfo.GetSuitItemInfo(g_aryMuspellGloveName[g_Character.GetJobBranch()]);
			PItemInfo pBagGloveInfo = g_InvenInfo.GetBagItemInfoMaxGrade(g_aryMuspellGloveName[g_Character.GetJobBranch()]);
			if (pBagGloveInfo && (pSuitGloveInfo == NULL || pSuitGloveInfo->dwGrade < pBagGloveInfo->dwGrade))
			{
				XMsg(L"[AutoForge] Equip muspell glove, Grade[%d]", pBagGloveInfo->dwGrade);
				g_InvenInfo.EquipItem(pBagGloveInfo->dwNo);
				CAutoEngine::SleepEngine(2000);
				bRet = Proc_Return;
				break;
			}
		}

#if !PRODUCT_LOG_MODE
		if (g_SettingInfo.GetMajor()->bAutoEquip && IsComposingItem() == FALSE)
		{
			PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			if (pWeaponInfo == NULL)
			{
				XMsg(L"[AutoForge:OnEquipItemProc] No weapon equiped");
				pWeaponInfo = g_InvenInfo.GetBestInvenWeaponInfo();
				if (pWeaponInfo)
				{
					XMsg(L"[AutoForge:OnEquipItemProc] Try to equip best weapon, Grade[%d] Level[%d]", pWeaponInfo->dwGrade, pWeaponInfo->dwEquipLevel);
					g_InvenInfo.EquipItem(pWeaponInfo->dwNo);
					CAutoEngine::SleepEngine(2000);
					bRet = Proc_Return;
				}
			}
		}
#endif
	} while (FALSE);

	return bRet;
}

BOOL CAutoForge::IsSunBeltCompleted(BOOL bOnlyLevelup/*=FALSE*/)
{
	BOOL bBeltCompleted = FALSE;
	if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox == FALSE)
		return TRUE;
	PItemInfo pBeltInfo = g_InvenInfo.GetSuitItemInfo(GD_STR_SUN_BELT);
	if (pBeltInfo == NULL) return FALSE;
	if (g_SettingInfo.GetForge()->bForgeBelt2Epic)
	{
		if (pBeltInfo->dwGrade == e_Equip_Epic)
		{
			if (pBeltInfo->dwEquipLevel >= pBeltInfo->dwEquipMaxLevel)
			{
				if (bOnlyLevelup == TRUE)
					bBeltCompleted = TRUE;
				if (g_SettingInfo.GetForge()->bEnchantEpicBelt)
				{
					if (pBeltInfo->dwEnchantLevel >= 10)
					{
						bBeltCompleted = TRUE;
					}
				}
				else
					bBeltCompleted = TRUE;
			}
		}
		else if (pBeltInfo->dwGrade >= e_Equip_Unique)
		{
			bBeltCompleted = TRUE;
		}
	}
	else
		bBeltCompleted = TRUE;
	return bBeltCompleted;
}

BOOL CAutoForge::IsMuspellGloveCompleted(BOOL bOnlyLevelup/*=FALSE*/)
{
	BOOL bGloveCompleted = FALSE;
	if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox == FALSE)
		return TRUE;
	PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo(g_aryMuspellGloveName[g_Character.GetJobBranch()]);
	if (pGloveInfo == NULL) return FALSE;
	if (g_SettingInfo.GetForge()->bForgeGlove2Rare)
	{
		if (pGloveInfo->dwGrade >= e_Equip_Epic)
		{
			bGloveCompleted = TRUE;
		}
		else if (pGloveInfo->dwEquipLevel >= pGloveInfo->dwEquipMaxLevel)
		{
			if (pGloveInfo->dwGrade == e_Equip_Rare)
			{
				if (bOnlyLevelup == TRUE)
					bGloveCompleted = TRUE;
				if (g_SettingInfo.GetForge()->bEnchantRareGlove)
				{
					if (pGloveInfo->dwEnchantLevel >= 10)
					{
						bGloveCompleted = TRUE;
					}
				}
				else
					bGloveCompleted = TRUE;
			}
			else if (pGloveInfo->dwGrade == e_Equip_Normal)
			{
				if (g_InvenInfo.IsExistNormalArmorRankupStone() == FALSE)
					bGloveCompleted = TRUE;
			}
		}
	}
	else
		bGloveCompleted = TRUE;
	return bGloveCompleted;
}

BOOL CAutoForge::IsWeaponCompleted(BOOL bOnlyLevelup/*=FALSE*/)
{
	BOOL bWeaponCompleted = FALSE;
	if (g_SettingInfo.GetForge()->bForgeWeapon == FALSE)
		return TRUE;
	PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
	if (pWeaponInfo == NULL) return FALSE;
	if (pWeaponInfo->dwGrade >= e_Equip_Unique)
	{
		bWeaponCompleted = TRUE;
	}
	else if (g_SettingInfo.GetForge()->bForgeWeapon2Epic)
	{
		if (pWeaponInfo->dwGrade == e_Equip_Epic)
		{
			if (pWeaponInfo->dwEquipLevel >= pWeaponInfo->dwEquipMaxLevel)
			{
				if (g_SettingInfo.GetForge()->bComposeEpicWeapon == FALSE)
				{
					/*if (bOnlyLevelup == TRUE)
						bWeaponCompleted = TRUE;
					else if (g_SettingInfo.GetForge()->bEnchantEpicWeapon)
					{
						if (pWeaponInfo->dwEnchantLevel >= 10)
						{
							bWeaponCompleted = TRUE;
						}
					}
					else*/
					bWeaponCompleted = TRUE;
				}
			}
		}
	}
	else
		bWeaponCompleted = TRUE;
	return bWeaponCompleted;
}

BOOL CAutoForge::CheckItemToCompose()
{
	BOOL bCompose = FALSE;
	do
	{
		// 메소가 기준값보다 작으면 진행안함
		if (g_InvenInfo.GetGameMoney() < GD_COMPOSE_ITEM_MONEY_LIMIT)
			break;

		/*
		if (IsSunBeltCompleted(TRUE) == FALSE) break;

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox && g_SettingInfo.GetForge()->bForgeGlove2Rare && IsSunBeltCompleted(TRUE) && g_InvenInfo.IsExistNormalArmorRankupStone() == FALSE)
		{
		PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo((WCHAR*)g_aryMuspellGloveName[g_Character.GetJobBranch()]);
		if (pGloveInfo == NULL) break;
		if (pGloveInfo->dwGrade != e_Equip_Normal) break;
		if (pGloveInfo->dwEquipLevel < pGloveInfo->dwEnchantMaxLevel) break;
		PItemInfo pBagInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_Rare);
		if (pBagInfo && pBagInfo->dwEquipLevel == pBagInfo->dwEquipMaxLevel && g_Forge.IsComposeAvailableItem(pBagInfo->dwPtr))
		{
		XMsg(L"[Compose Weapon] Try to compose two normal gloves");
		m_pComposeBaseItem = pGloveInfo;
		m_pComposeMaterialItem = pBagInfo;
		bCompose = TRUE;
		break;
		}
		}

		if (IsMuspellGloveCompleted(TRUE) == FALSE) break;*/

		if (g_SettingInfo.GetForge()->bForgeWeapon && g_SettingInfo.GetForge()->bComposeEpicWeapon)
		{
			PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			if (pWeaponInfo == NULL) break;
			if (pWeaponInfo->dwGrade != e_Equip_Epic)
				break;
			if (pWeaponInfo->dwEquipLevel < pWeaponInfo->dwEquipMaxLevel) break;
			PItemInfo pBagInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_Epic, TRUE);
			if (pBagInfo && pBagInfo->dwEquipLevel == pBagInfo->dwEquipMaxLevel/* && g_Forge.IsComposeAvailableItem(pBagInfo->dwPtr)*/)
			{
				XMsg(L"[Compose Weapon] Try to compose weapon");
				m_pComposeBaseItem = pWeaponInfo;
				m_pComposeMaterialItem = pBagInfo;
				bCompose = TRUE;
				break;
			}
		}
	} while (FALSE);

	if (bCompose == FALSE)
	{
		m_pComposeBaseItem = NULL;
		m_pComposeMaterialItem = NULL;
	}
	return bCompose;
}

BOOL CAutoForge::OnComposeProc()
{
	if (g_SettingInfo.GetForge()->bComposeEpicWeapon)
	{
		switch (m_nComposeStatus)
		{
		case e_ComposeStatus_None:
		{
			static QWORD dwPrevCheck = GetTickCount64();
			if (GetTickCount64() - dwPrevCheck < 20 * 1000)
				return Proc_Continue;
			dwPrevCheck = GetTickCount64();

			if (CheckItemToCompose() == TRUE)
			{
				if (m_pComposeBaseItem->dwGrade == m_pComposeMaterialItem->dwGrade &&
					m_pComposeBaseItem->dwEquipLevel == m_pComposeBaseItem->dwEquipMaxLevel &&
					m_pComposeMaterialItem->dwEquipLevel == m_pComposeMaterialItem->dwEquipMaxLevel)
				{
					XMsg(L"[ComposeItem] Compose Item exist (%d,%d)(%d,%d)", m_pComposeBaseItem->dwGrade, m_pComposeBaseItem->dwEquipLevel, m_pComposeMaterialItem->dwGrade, m_pComposeMaterialItem->dwEquipLevel);
					m_qwComposeBaseItemNo = m_pComposeBaseItem->dwNo;
					m_qwComposeMaterialItemNo = m_pComposeMaterialItem->dwNo;
					m_nComposeStatus = e_ComposeStatus_Unequip;
					break;
				}
			}
			return Proc_Continue;
		}
		case e_ComposeStatus_Unequip:
		{
			XMsg(L"[ComposeItem] e_ComposeStatus_Unequip(%d,%d)(%d,%d)", m_pComposeBaseItem->dwGrade, m_pComposeBaseItem->dwEquipLevel, m_pComposeMaterialItem->dwGrade, m_pComposeMaterialItem->dwEquipLevel);
			if (m_pComposeBaseItem != NULL)
			{
				g_InvenInfo.EquipItem(m_pComposeBaseItem->dwNo, TRUE);
				m_nComposeStatus = e_ComposeStatus_Open;
				m_dwWeaponComposeTime = 0;
				m_dwComposeWeaponJob = 0;
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				m_nComposeStatus = e_ComposeStatus_None;
			}
			break;
		}
		case e_ComposeStatus_Open:
		{
			if (g_Forge.IsOpenForge() == FALSE)
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Open forge dialog");
				g_Forge.OpenForge(e_ForgeOpenType_Compose);
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Forge dialog is opened");
				m_nComposeStatus = e_ComposeStatus_SelBase;
			}
			break;
		}
		break;
		case e_ComposeStatus_SelBase:
		{
			if (g_Forge.ConfirmLockedItem() == TRUE)
			{
				XMsg(L"[Compose] <e_ComposeStatus_SelBase> Confirm unlock item");
				CAutoEngine::SleepEngine(1000);
				break;
			}

			UINT_PTR qwBaseItem = g_Forge.GetComposeBaseItem();
			if (qwBaseItem)
			{
				PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByPtr(qwBaseItem);
				if (pItemInfo && pItemInfo->dwNo == m_qwComposeBaseItemNo)
				{
					XMsg(L"[Compose] <e_ComposeStatus_SelBase> Base Item registered");
					m_nComposeStatus = e_ComposeStatus_SelMaterial;
					break;
				}
			}

			if (g_Forge.SelectForgeItemSlot(m_qwComposeBaseItemNo))
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Select Base Item");
				CAutoEngine::SleepEngine(1500);
			}
			/*else
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Select Base Item Failed");
				m_nComposeStatus = e_ComposeStatus_Close;
			}*/
		}
		break;
		case e_ComposeStatus_SelMaterial:
		{
			if (g_Forge.ConfirmLockedItem() == TRUE)
			{
				XMsg(L"[Compose] <e_ComposeStatus_SelMaterial> Confirm unlock item");
				CAutoEngine::SleepEngine(1000);
				break;
			}

			UINT_PTR qwBaseItem = g_Forge.GetComposeMaterialItem();
			if (qwBaseItem)
			{
				PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByPtr(qwBaseItem);
				if (pItemInfo && pItemInfo->dwNo == m_qwComposeMaterialItemNo)
				{
					XMsg(L"[Compose] <e_ComposeStatus_SelBase> Material Item registered");
					m_nComposeStatus = e_ComposeStatus_Compose;
					break;
				}
			}

			if (g_Forge.SelectForgeItemSlot(m_qwComposeMaterialItemNo))
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Select Material Item");
				CAutoEngine::SleepEngine(1500);
			}
			/*else
			{
				XMsg(L"[Compose] <e_ComposeStatus_Open> Select Material Item Failed");
				m_nComposeStatus = e_ComposeStatus_Close;
			}*/
		}
		break;
		case e_ComposeStatus_Compose:
		{
			if (m_qwComposeMaterialItemNo == 0)
			{
				XMsg(L"[ComposeItem] No material item found");
				m_nComposeStatus = e_ComposeStatus_Close;
				break;
			}

#if 0
			if (g_InvenInfo.GetItemInfoByItemNo(m_qwComposeMaterialItemNo) != NULL)
			{
				XMsg(L"[ComposeItem] e_ComposeStatus_Compose. Try to compose two item");
				m_dwComposeWeaponJob = m_pComposeBaseItem->dwJob;
				g_Forge.ComposeItemSend(m_qwComposeBaseItemNo, m_qwComposeMaterialItemNo);
				m_dwWeaponComposeTime = GetTickCount64();

				CAutoEngine::SleepEngine(3000);
			}
#endif
			if (g_Forge.ComposeItemExecute())
			{
				XMsg(L"[ComposeItem] Compose available");
				CAutoEngine::SleepEngine(6000);
				m_nComposeStatus = e_ComposeStatus_Close;
			}
			else
			{
				XMsg(L"[ComposeItem] Compose failed");
				m_nComposeStatus = e_ComposeStatus_Close;
			}
			break;
		}
		case e_ComposeStatus_Close:
		{
			if (g_Forge.CloseComposeResult() == TRUE)
			{
				XMsg(L"[ComposeItem] Close Compose Result");
				_SleepEngine(1000);
				break;
			}

			if (g_Forge.IsOpenForge())
			{
				XMsg(L"[ComposeItem] Close Forge");
				g_Forge.CloseForge();
				_SleepEngine(1000);
				break;
			}

			m_pComposeBaseItem = NULL;
			m_pComposeMaterialItem = NULL;
			m_qwComposeBaseItemNo = 0;
			m_qwComposeMaterialItemNo = 0;
			m_nComposeStatus = e_ComposeStatus_None;
		}
		break;
		default:
			break;
		}

		return Proc_Return;
	}

	return Proc_Continue;
}

BOOL CAutoForge::IsComposingItem()
{
	return m_nComposeStatus != e_ComposeStatus_None;
}

BOOL CAutoForge::IsDoingLevelUp()
{
	return m_nLevelupStatus != e_LevelupStatus_None;
}

void CAutoForge::InitComposeStatus()
{
	m_nComposeStatus = e_ComposeStatus_None;
	m_qwComposeBaseItemNo = 0;
	m_qwComposeMaterialItemNo = 0;
}

BOOL CAutoForge::OnEquipValuateProc()
{
	BOOL bRet = Proc_Continue;


	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 10 * 1000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();

	if (g_InvenInfo.GetGameMoney() >= 100 * 10000)
	{
		PItemInfo pItemInfo = g_InvenInfo.GetValuateEquip();
		if (pItemInfo != NULL)
		{
			XMsg(L"[AutoEquip] Exist Valuate Item. No = %llX", pItemInfo->dwNo);
			g_InvenInfo.ValuateItem(pItemInfo->dwNo);
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
		}
	}

	return bRet;
}

int CAutoForge::GetPotionBuyNeedMoney()
{
	int nPotionMoney = 0;
	if (g_SettingInfo.GetHunt()->bBuyHpPotion == TRUE)
	{
		int nHpPotionLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), FALSE);
		if (nHpPotionLevel < e_PotionBuyType_Equal || nHpPotionLevel >= e_PotionBuyType_Num)
			nHpPotionLevel = e_PotionBuyType_Equal;
		nPotionMoney += g_SettingInfo.GetHunt()->dwHpPotionCount * g_aryPotionCostByLevel[nHpPotionLevel];
	}

	if (g_SettingInfo.GetHunt()->bBuyMpPotion == TRUE)
	{
		//int nMpPotionLevel = g_SettingInfo.GetHunt()->dwMpPotionLevel;
		int nMpPotionLevel = g_SettingInfo.GetCurPotionLevel(g_Character.GetCurLevel(), TRUE);
		if (nMpPotionLevel < e_PotionBuyType_Equal || nMpPotionLevel >= e_PotionBuyType_Num)
			nMpPotionLevel = e_PotionBuyType_Equal;
		nPotionMoney += g_SettingInfo.GetHunt()->dwMpPotionCount * g_aryPotionCostByLevel[nMpPotionLevel];
	}

	return nPotionMoney;
}

BOOL CAutoForge::IsDoingEnchant()
{
	return m_nEnchantStatus != EECS_None;
}

BOOL CAutoForge::IsEnchantableState()
{
#if 1
	return (IsWeaponStartable() == FALSE || IsWeaponCompleted() == TRUE) && g_Character.GetCharacStarForce() < (int)g_SettingInfo.GetForge()->dwEnchantStarforceLevel;
#else
	if (g_Character.GetCurLevel() >= 30 && g_Character.GetCharacStarForce() < g_SettingInfo.GetForge()->dwEnchantStarforceLevel)
		return TRUE;

	return FALSE;
#endif
}

BOOL CAutoForge::IsWeaponStartable()
{
	if (g_Character.GetCurLevel() >= 30)
		return TRUE;
	//return g_Character.GetCharacStarForce() >= g_SettingInfo.GetForge()->dwWeaponStartStarforceLevel;
	//(g_SettingInfo.GetForge()->bUseStarforceBeginner && g_Character.GetCharacStarForce() >= g_SettingInfo.GetForge()->dwStarforceBeginnerEnchantLevel)
	return FALSE;
}

BOOL CAutoForge::OnProc()
{
	//XMsg(L"[Forge]==========1===========");
	if (DropCureAllPotionProc() == Proc_Return)
		return Proc_Return;

	//XMsg(L"[Forge]==========2===========");
	if (DropEnchantSheetProc() == Proc_Return)
		return Proc_Return;

	//XMsg(L"[Forge]==========3===========");
	if (OnQuickSkillProc() == Proc_Return)
		return Proc_Return;
	//XMsg(L"==========2===========");

	//XMsg(L"[Forge]==========4===========");
	if (g_bValuateSuitItem)
	{
		if (OnEquipValuateProc() == Proc_Return)
			return Proc_Return;
	}
	//XMsg(L"[Forge]==========5===========");

	/*if (g_Character.GetCurLevel() <= g_SettingInfo.GetSchedule()->dwThresholdLevel0 || g_Quest.IsPlayingQuest() == TRUE)
	return Proc_Continue;*/

	/*if (OnEquipItemProc() == Proc_Return)
	return Proc_Return;*/

	/*if (OnOpenNormalBoxProc() == Proc_Return)
	return Proc_Return;*/
	//XMsg(L"==========3(%d)===========", IsDoingEnchant());

	int nTargetStarForce = g_SettingInfo.GetForge()->dwEnchantStarforceLevel;
	/*if (nTargetStarForce < 10 || nTargetStarForce > 10000)
	nTargetStarForce = 10;*/

	//XMsg(L"[Forge]==========6===========");
	if (IsDoingEnchant() || (g_Quest.IsQuestRewardPopupDisplayed() == 0 && g_Quest.GetQuestDialog() == 0))
	{
		//XMsg(L"[ForgeProcess] Check forge (%d, %d)", IsWeaponStartable(), !IsDoingEnchant());
		if ((IsComposingItem() || IsDoingLevelUp() || IsWeaponStartable() || IsWeaponCompleted()) && !IsDoingEnchant())
		{
			//XMsg(L"[ForgeProcess] Check levelup (%d, %d) WeaponCompleted:%d, Composing:%d, levelingup:%d", g_Character.GetCharacStarForce(), nTargetStarForce, IsWeaponCompleted(), IsComposingItem(), IsDoingLevelUp());
			//if ((g_Character.GetCharacStarForce() >= nTargetStarForce) || IsWeaponCompleted() == FALSE || IsComposingItem() || IsDoingLevelUp())
			//XMsg(L"[Forge]==========7===========");
			if (OnLevelupProc() == Proc_Return)
				return Proc_Return;

			//XMsg(L"[Forge]==========8===========");
			if (OnComposeProc() == Proc_Return)
				return Proc_Return;

			//XMsg(L"[Forge]==========9===========");
			if (OnRankupProc() == Proc_Return)
				return Proc_Return;
		}
		
		//XMsg(L"==========4(%d)===========", IsComposingItem());
		//XMsg(L"[Forge]==========10===========");
		if (IsComposingItem() == FALSE)
		{
			//XMsg(L"[ForgeProcess] Check forge enchant, IsDoingEnchant:%d, Enchantstartable:%d", IsDoingEnchant(), IsEnchantableState());
			if (IsDoingEnchant() || IsEnchantableState())
			{
				if (OnEnchantProc() == Proc_Return)
					return Proc_Return;
			}
		}
	}
	else
	{
		XMsg(L"[ForgeProcess] Quest dialog is opened");
	}
	//XMsg(L"[Forge]==========11===========");

	if (g_AutoForge.OnRestoreEquipProc() == Proc_Return)
		return Proc_Return;
	//XMsg(L"[Forge]==========12===========");
	if(g_AutoForge.OnRepairEquipProc() == Proc_Return)
		return Proc_Return;
	if (g_AutoForge.EventDirectUpgradeProc() == Proc_Return)
		return Proc_Return;
	//XMsg(L"[Forge]==========13===========");
	if (g_AutoForge.DropJewelProc() == Proc_Return)
		return Proc_Return;
	if (g_AutoForge.DropItemProc() == Proc_Return)
		return Proc_Return;
	if(g_AutoForge.OnStarforceLvUpProc() == Proc_Return)
		return Proc_Return;
	//XMsg(L"[Forge]==========14===========");

	return Proc_Continue;
}

BOOL CAutoForge::OnOpenNormalBoxProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nOpenBoxStatus)
	{
	case e_TreasureStatus_None:
	{
		if (CheckNormalBoxToOpen() == TRUE)
		{
			XMsg(L"[e_TreasureStatus_None] Start open normal box");
			m_nOpenBoxStatus = e_TreasureStatus_Decide;
		}
		else
			bRet = Proc_Continue;
		break;
	}
	case e_TreasureStatus_Decide:
	{
		// 머니조건이 맞으면 상자열기 시작
		if (g_InvenInfo.GetGameMoney() < GD_OPEN_NORMAL_BOX_BASE_MONEY)
		{
			XMsg(L"[OpenNormalBox] Lack money to open normal box");
			m_nOpenBoxStatus = e_TreasureStatus_None;
			break;
		}
		XMsg(L"[OpenNormalBox] Open Treasure dialog");
		m_nOpenBoxStatus = e_TreasureStatus_OpenDialog;
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case e_TreasureStatus_OpenDialog:
	{
		XMsg(L"[OpenNormalBox] e_TreasureStatus_OpenDialog");
		// 먼저 보물상자열기 창을 연다
		if (g_ShopInfo.IsOpenTreasureBox() == FALSE)
		{
			XMsg(L"[OpenNormalBox] Open Treasure dialog");
			g_ShopInfo.OpenTreasureBoxDialog();
			CAutoEngine::SleepEngine(5000);
		}
		else
			m_nOpenBoxStatus = e_TreasureStatus_ClickBox;
		break;
	}
	case e_TreasureStatus_ClickBox:
	{
		XMsg(L"[OpenNormalBox] e_TreasureStatus_ClickBox");
		if (g_ShopInfo.IsOpenCompleteTreasureBox() == TRUE)
		{
			XMsg(L"[OpenNormalBox] Open ten-time normal box");
			g_ShopInfo.SelectGachaIndex(2);
			g_ShopInfo.OpenTenTimeNormalBox();
			m_nOpenBoxStatus = e_TreasureStatus_CloseResult;
			CAutoEngine::SleepEngine(5000);
		}
		else
		{
			m_nOpenBoxStatus = e_TreasureStatus_OpenDialog;
		}
		break;
	}
	case e_TreasureStatus_CloseResult:
	{
		XMsg(L"[TreasureBox] e_TreasureStatus_CloseResult");
		// 상자열기 결과팝업이 뜨면 닫아준다.
		if (g_ShopInfo.IsOpenFreeTreasureBoxResult() == TRUE)
		{
			g_ShopInfo.CloseFreeTreasureBoxResult();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_nOpenBoxStatus = e_TreasureStatus_CloseDialog;
		break;
	}
	case e_TreasureStatus_CloseDialog:
	{
		XMsg(L"[TreasureBox] e_TreasureStatus_CloseDialog");
		if (g_ShopInfo.IsOpenShop())
		{
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		else
			m_nOpenBoxStatus = e_TreasureStatus_None;
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoForge::CheckNormalBoxToOpen()
{
	if (g_InvenInfo.GetSuitItemCount() == 0)
		return FALSE;
	// 기준머니보다 작으면 상자열기를 시도하지 않는다.
	if (g_InvenInfo.GetGameMoney() < GD_OPEN_NORMAL_BOX_BASE_MONEY)
		return FALSE;
	// 인벤에 공간이 11개보다 작다면 상자열기를 시도하지 않는다.
	if (g_InvenInfo.GetInvenSize() <= g_InvenInfo.GetInvenNumerableItemCount() + 11)
		return FALSE;

	// 태양벨트를 얻기 위해서 상자열기를 시작한다
	if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox)
	{
		// 현재 장착된 태양벨트가있는지 판단
		PItemInfo pBeltInfo = g_InvenInfo.GetSuitItemInfo(GD_STR_SUN_BELT);
		if (pBeltInfo == NULL)
		{
			XMsg(L"[OpenNormalBox] Start opening box to get Sun Belt");
			return TRUE;
		}
	}

	// 명중장갑을 얻기 위해서 상자열기를 시작한다
	if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox && IsSunBeltCompleted(TRUE) == TRUE)
	{
		// 현재 장착된 명중장갑이 있는지 판단
		PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo(g_aryMuspellGloveName[g_Character.GetJobBranch()]);
		if (pGloveInfo == NULL)
		{
			XMsg(L"[OpenNormalBox] Start opening box to get hit gloves");
			return TRUE;
		}
	}
	return FALSE;
}

BOOL IsRankupStoneExist(E_Equip_Grade nEquipGrade, BOOL bWeapon)
{
	BOOL bExist = FALSE;
	if (nEquipGrade == e_Equip_Normal)
	{
		if (bWeapon == TRUE)
			bExist = g_InvenInfo.IsExistNormalWeaponRankupStone();
		else
			bExist = g_InvenInfo.IsExistNormalArmorRankupStone();
	}
	else if (nEquipGrade == e_Equip_Rare)
	{
		if (bWeapon == TRUE)
			bExist = g_InvenInfo.IsExistRareWeaponRankupStone();
		else
			bExist = g_InvenInfo.IsExistRareArmorRankupStone();
	}
	return bExist;
}

BOOL CAutoForge::CheckItemToRankup()
{
	BOOL bExist = FALSE;
	do
	{
		// 메소가 기준 등급업그레이드값보다 적다면 진행안함
		if (g_InvenInfo.GetGameMoney() < GD_RANKUP_ITEM_MONEY_LIMIT)
			break;

		// 태양벨트를 상자에서 얻도록 설정되여있고 벨트를 에픽까지 업그레이드하도록 설정되여있는가 판단
		/*if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox && g_SettingInfo.GetForge()->bForgeBelt2Epic)
		{
		PItemInfo pBeltInfo = g_InvenInfo.GetSuitItemInfo((WCHAR*)GD_STR_SUN_BELT);
		// 장착된 태양벨트가 에픽등급보다 작고 만렙이 되였다면 방어구 업그레이드석이 있는가 판단하여 업그레이드를 진행한다
		if (pBeltInfo && pBeltInfo->dwGrade < e_Equip_Epic && pBeltInfo->dwEquipLevel == pBeltInfo->dwEquipMaxLevel)
		{
		if (IsRankupStoneExist((E_Equip_Grade)pBeltInfo->dwGrade, FALSE))
		{
		XMsg(L"[CheckRankup] Start Rankup Sun Belt, Grade(%d)", pBeltInfo->dwGrade);
		// 업그레이드할 장비를 설정한다
		m_pRankupEquipInfo = pBeltInfo;
		bExist = TRUE;
		break;
		}
		}
		}

		// 태양벨트에 대한 레벨업 완성이 안되였다면 더 검사를 하지 않음
		if (IsSunBeltCompleted(TRUE) == FALSE) break;

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox && g_SettingInfo.GetForge()->bForgeGlove2Rare)
		{
		PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo((WCHAR*)g_aryMuspellGloveName[g_Character.GetJobBranch()]);
		// 장착한 명중장갑이 노말이고 만렙이 되였다면 방어구 업그레이드석이 있는가 판단하여 업그레이드를 진행한다
		if (pGloveInfo && pGloveInfo->dwGrade < e_Equip_Rare && pGloveInfo->dwEquipLevel == pGloveInfo->dwEquipMaxLevel)
		{
		if (IsRankupStoneExist((E_Equip_Grade)pGloveInfo->dwGrade, FALSE))
		{
		XMsg(L"[CheckRankup] Start Rankup Muspell glove, Grade(%d)", pGloveInfo->dwGrade);
		m_pRankupEquipInfo = pGloveInfo;
		bExist = TRUE;
		break;
		}
		}
		}

		// 명중장갑에 대한 레벨업 완성이 안되였다면 더 검사를 하지 않음
		if (IsMuspellGloveCompleted(TRUE) == FALSE) break;*/

		if (g_SettingInfo.GetForge()->bForgeWeapon && g_SettingInfo.GetForge()->bForgeWeapon2Epic)
		{
			PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			// 무기가 에픽등급보다 낮고 만렙이 되였다면 무기업그레이드 강화석이 있는가 판단하여 업그레이드를 진행한다.
			if (pWeaponInfo && pWeaponInfo->dwGrade < e_Equip_Epic && pWeaponInfo->dwEquipLevel == pWeaponInfo->dwEquipMaxLevel)
			{
				if (IsRankupStoneExist((E_Equip_Grade)pWeaponInfo->dwGrade, TRUE))
				{
					XMsg(L"[CheckRankup] Start Rankup weapon, Grade(%d)", pWeaponInfo->dwGrade);
					m_pRankupEquipInfo = pWeaponInfo;
					bExist = TRUE;
					break;
				}
			}
		}

		if (g_SettingInfo.GetForge()->bUpgradeLongcoat)
		{
			PItemInfo pLongcoatInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			// 장착된 갑옷이 에픽등급보다 작고 만렙이 되였다면 방어구 업그레이드석이 있는가 판단하여 업그레이드를 진행한다
			if (pLongcoatInfo && pLongcoatInfo->dwGrade < e_Equip_Unique && pLongcoatInfo->dwEquipLevel == pLongcoatInfo->dwEquipMaxLevel)
			{
				if (IsRankupStoneExist((E_Equip_Grade)pLongcoatInfo->dwGrade, FALSE))
				{
					XMsg(L"[CheckRankup] Start Rankup Longcoat, Grade(%d)", pLongcoatInfo->dwGrade);
					// 업그레이드할 장비를 설정한다
					m_pRankupEquipInfo = pLongcoatInfo;
					bExist = TRUE;
					break;
				}
			}
		}
		/*if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox && g_SettingInfo.GetForge()->bForgeGlove2Rare)
		{
			PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo((WCHAR*)g_aryMuspellGloveName[g_Character.GetJobBranch()]);
			// 장착한 명중장갑이 노말이고 만렙이 되였다면 방어구 업그레이드석이 있는가 판단하여 업그레이드를 진행한다
			if (pGloveInfo && pGloveInfo->dwGrade < e_Equip_Rare && pGloveInfo->dwEquipLevel == pGloveInfo->dwEquipMaxLevel)
			{
				if (IsRankupStoneExist((E_Equip_Grade)pGloveInfo->dwGrade, FALSE))
				{
					XMsg(L"[CheckRankup] Start Rankup Muspell glove, Grade(%d)", pGloveInfo->dwGrade);
					m_pRankupEquipInfo = pGloveInfo;
					bExist = TRUE;
					break;
				}
			}
		}*/
	} while (FALSE);

	if (bExist == FALSE)
		m_pRankupEquipInfo = NULL;
	return bExist;
}

PItemInfo CAutoForge::GetEnchantableEquip(int& nEnchantCost)
{
	PItemInfo pEnchantItemInfo = NULL;
	PItemInfo pSuitItemInfo = NULL;
	int nMinEnchantCost = 1000000000;
	do
	{
		XMsg(L"=========7=========");
		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
		XMsg(L"=========8=========(%d)(%d/%d)(%d/%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, pSuitItemInfo->dwEnchantLevel, g_SettingInfo.GetForge()->dwEnchantWeaponStarLevel);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantWeapon == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwEnchantWeaponStarLevel))
		{
			XMsg(L"=========8=========(%d,%d)(%d)", g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel], nMinEnchantCost, g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr));
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Weapon Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantSubWeapon == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwSubWeaponEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] SubWeapon Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel * 2 + 1]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		
		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantClothes == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwClothesEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Longcoat Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CLOTHES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantClothes == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwClothesEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Clothes Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_PANTS_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantClothes == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwClothesEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Pants Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
		if (pSuitItemInfo == NULL)
			pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantCap == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwCapEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Cap Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantGlove == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwEnchantGlovelStarLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Gloves Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantShoes == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwShoesEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Shoes Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantLongcoat == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwLongcoatEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Cape Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantShoulder == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwShoulderEnchantLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Shoulder Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Rare && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel && (g_SettingInfo.GetForge()->bEnchantBelt == FALSE || pSuitItemInfo->dwEnchantLevel < g_SettingInfo.GetForge()->dwEnchantBeltStarLevel))
		{
			if (g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel] < nMinEnchantCost && g_Forge.IsAvailableEnchantItem(pSuitItemInfo->qwPtr))
			{
				XMsg(L"[GetEnchantableEquip] Belt Enchantable, Grade:%d, Enchat:(%d/%d) Cost(%d)", pSuitItemInfo->dwGrade, pSuitItemInfo->dwEnchantLevel, pSuitItemInfo->dwEnchantMaxLevel, g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel]);
				pEnchantItemInfo = pSuitItemInfo;
				nMinEnchantCost = g_aryEnchantItemCost[pSuitItemInfo->dwEnchantLevel];
			}
		}
	} while (FALSE);

	nEnchantCost = nMinEnchantCost;
	return pEnchantItemInfo;
}

BOOL CAutoForge::CheckItemToEnchant(BOOL bRecheck/*=FALSE*/)
{
	BOOL bExist = FALSE;
	XMsg(L"[CheckItemToEnchant] ---------1----------");

	if (g_Character.GetCurLevel() < 30)
		return FALSE;

	int nPotionMoney = GetPotionBuyNeedMoney();
	XMsg(L"[CheckItemToEnchant] ---------2----------");

	if(g_SettingInfo.GetForge()->bUseStarforceBeginner && 
		g_Character.GetCurLevel() < (int)g_SettingInfo.GetForge()->dwStarforceBeginnerLevel &&
		g_Character.GetCharacStarForce() >= (int)g_SettingInfo.GetForge()->dwStarforceBeginnerEnchantLevel)
		return FALSE;
	XMsg(L"[CheckItemToEnchant] ---------3----------");

	int nEnchantCost = 0;
	PItemInfo pItemInfo = GetEnchantableEquip(nEnchantCost);
	XMsg(L"[CheckEnchantItem] EnchantCost:%d", nEnchantCost);
	XMsg(L"[CheckItemToEnchant] ---------4----------");

	__int64 nMoney = 0;
	if (g_SettingInfo.GetForge()->bUseOnlyRedGold)
		nMoney = g_InvenInfo.GetGameMoneyBonus();
	else
		nMoney = g_InvenInfo.GetGameMoney();
	XMsg(L"[CheckItemToEnchant] ---------5----------");

	if (pItemInfo != NULL)
	{
		//if (bRecheck == FALSE)
		{
			//XMsg(L"[CheckEnchantItem] GameMoney:%d, needMoney:%d", (int)g_InvenInfo.GetGameMoney(), g_SettingInfo.GetForge()->dwEnchantMoneyAmount * 10000 + nPotionMoney);
			if (g_SettingInfo.GetForge()->bCheckEnchantMoney &&
				nMoney < g_SettingInfo.GetForge()->dwEnchantMoneyAmount * 10000 + nPotionMoney)
				return FALSE;
		}

		//XMsg(L"[CheckEnchantItem] GameMoney:%d, needMoney:%d", (int)g_InvenInfo.GetGameMoney(), nPotionMoney + nEnchantCost + 50000);
		if (nMoney > (nPotionMoney + nEnchantCost + 50000))
		{
			m_pEnchantEquipInfo = pItemInfo;
			bExist = TRUE;
		}
	}
	return bExist;
}

BOOL CAutoForge::IsAllItemLevelupCompleted()
{
	BOOL bAllEquipCompleted = FALSE;
	do 
	{
		if (IsWeaponCompleted() == FALSE)
			break;

		if (g_SettingInfo.GetForge()->bForgeClothes)
		{
			PItemInfo pClothesInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			if (pClothesInfo && pClothesInfo->bSealed == FALSE && pClothesInfo->dwEquipLevel < pClothesInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Clothes] Check Clothes Completed (%d/%d) grade(%d)", pClothesInfo->dwEquipLevel, pClothesInfo->dwEquipMaxLevel, pClothesInfo->dwGrade);
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeCap)
		{
			PItemInfo pCapInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
			if (pCapInfo == NULL)
				pCapInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
			if (pCapInfo && pCapInfo->bSealed == FALSE && pCapInfo->dwEquipLevel < pCapInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Cap] Check Cap Completed (%d/%d) grade(%d)", pCapInfo->dwEquipLevel, pCapInfo->dwEquipMaxLevel, pCapInfo->dwGrade);
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeShoes)
		{
			PItemInfo pShoesInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
			if (pShoesInfo && pShoesInfo->bSealed == FALSE && pShoesInfo->dwEquipLevel < pShoesInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Shoes] Check Shoes Completed (%d/%d) grade(%d)", pShoesInfo->dwEquipLevel, pShoesInfo->dwEquipMaxLevel, pShoesInfo->dwGrade);
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox)
		{
			PItemInfo pBeltInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
			if (pBeltInfo && pBeltInfo->bSealed == FALSE && pBeltInfo->dwEquipLevel < pBeltInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Belt] Check Belt Completed (%d/%d) grade(%d)", pBeltInfo->dwEquipLevel, pBeltInfo->dwEquipMaxLevel, pBeltInfo->dwGrade);
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox)
		{
			PItemInfo pGloveInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
			if (pGloveInfo && pGloveInfo->bSealed == FALSE && pGloveInfo->dwEquipLevel < pGloveInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Gloves] Check Gloves Completed (%d/%d) grade(%d)", pGloveInfo->dwEquipLevel, pGloveInfo->dwEquipMaxLevel, pGloveInfo->dwGrade);
				break;
			}
		}

		// 기타 장비를 인챈트하도록 설정되여있지 않으면 검사를 더 이상 하지 않는다.
		//if (g_SettingInfo.GetForge()->bForgeExtraEquip == FALSE) break;

		if (g_SettingInfo.GetForge()->bForgeShoulder)
		{
			PItemInfo pShoulderInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
			if (pShoulderInfo && pShoulderInfo->bSealed == FALSE && pShoulderInfo->dwEquipLevel < pShoulderInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Shoulder] Check Shoulder Completed (%d/%d) grade(%d)", pShoulderInfo->dwEquipLevel, pShoulderInfo->dwEquipMaxLevel, pShoulderInfo->dwGrade);
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bUpgradeLongcoat)
		{
			PItemInfo pLongcoatInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			if (pLongcoatInfo && pLongcoatInfo->dwGrade < e_Equip_Epic)
			{
				//XMsg(L"[Longcoat] Long coat is normal or rare grade, No completed");
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeLongcoat)
		{
			PItemInfo pCapeInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
			if (pCapeInfo && pCapeInfo->bSealed == FALSE && pCapeInfo->dwEquipLevel < pCapeInfo->dwEquipMaxLevel)
			{
				//XMsg(L"[Longcoat] Check Longcoat Completed (%d/%d) grade(%d)", pCapeInfo->dwEquipLevel, pCapeInfo->dwEquipMaxLevel, pCapeInfo->dwGrade);
				break;
			}
		}

		bAllEquipCompleted = TRUE;
	} while (FALSE);

	return bAllEquipCompleted;
}

BOOL CAutoForge::CheckItemToLevelup()
{
	BOOL bExist = FALSE;
	do
	{
		if (m_dwLastLevelupTime > 0 && GetTickCount64() - m_dwLastLevelupTime < 2 * 60 * 1000)
			break;

		__int64 nMoney = 0;
		if (g_SettingInfo.GetForge()->bUseOnlyRedGold)
			nMoney = g_InvenInfo.GetGameMoneyBonus();
		else
			nMoney = g_InvenInfo.GetGameMoney();
		if (nMoney < GD_LEVELUP_ITEM_MONEY_LIMIT) break;

		PItemInfo pWeaponPowder = g_InvenInfo.GetWeaponAbrasiveItemInfo();
		PItemInfo pArmorPowder = g_InvenInfo.GetArmorAbrasiveItemInfo();

		BOOL bWeaponPowderExist = FALSE;
		if (g_SettingInfo.GetForge()->bShareEquipAbrasive)
			bWeaponPowderExist = pWeaponPowder != NULL || pArmorPowder != NULL;
		else
			bWeaponPowderExist = pWeaponPowder != NULL;

		BOOL bArmorPowderExist = FALSE;
		if (g_SettingInfo.GetForge()->bShareEquipAbrasive)
			bArmorPowderExist = pWeaponPowder != NULL || pArmorPowder != NULL;
		else
			bArmorPowderExist = pArmorPowder != NULL;

		/*if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox && g_SettingInfo.GetForge()->bForgeBelt2Epic && IsSunBeltCompleted(TRUE) == FALSE)
		{
		PItemInfo pBeltInfo = g_InvenInfo.GetSuitItemInfo(GD_STR_SUN_BELT);
		if (pBeltInfo == NULL) break;
		if (pBeltInfo->dwGrade <= (int)e_Equip_Epic)
		{
		if (pBeltInfo->dwEquipLevel < pBeltInfo->dwEquipMaxLevel)
		{
		XMsg(L"[Levelup] start to level up sun belt (%d/%d) grade(%d)", pBeltInfo->dwEquipLevel, pBeltInfo->dwEquipMaxLevel, pBeltInfo->dwGrade);
		m_pLevelupEquipInfo = pBeltInfo;
		bExist = TRUE;
		break;
		}
		}
		}

		if (IsSunBeltCompleted(TRUE) == FALSE) break;

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox && IsMuspellGloveCompleted(TRUE) == FALSE)
		{
		PItemInfo pGloveInfo = g_InvenInfo.GetSuitItemInfo(g_aryMuspellGloveName[g_Character.GetJobBranch()]);
		if (pGloveInfo == NULL) break;

		if(pGloveInfo->dwGrade == (int)e_Equip_Normal && pGloveInfo->dwEquipLevel < pGloveInfo->dwEquipMaxLevel)
		{
		XMsg(L"[Levelup] start to level up normal muspell glove (%d/%d) grade(%d)", pGloveInfo->dwEquipLevel, pGloveInfo->dwEquipMaxLevel, pGloveInfo->dwGrade);
		m_pLevelupEquipInfo = pGloveInfo;
		bExist = TRUE;
		break;
		}

		if (g_SettingInfo.GetForge()->bForgeGlove2Rare && pGloveInfo->dwGrade == (int)e_Equip_Rare)
		{
		if (pGloveInfo->dwEquipLevel < pGloveInfo->dwEquipMaxLevel)
		{
		XMsg(L"[Levelup] start to level up rare muspell glove (%d/%d) grade(%d)", pGloveInfo->dwEquipLevel, pGloveInfo->dwEquipMaxLevel, pGloveInfo->dwGrade);
		m_pLevelupEquipInfo = pGloveInfo;
		bExist = TRUE;
		break;
		}
		// 				else if
		// 				{
		// 					if (pGloveInfo->dwGrade == (int)e_Equip_Normal)
		// 					{
		// 						PItemInfo pBagGloveInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_Normal);
		// 						if (pBagGloveInfo && pBagGloveInfo->dwEquipLevel < pBagGloveInfo->dwEquipMaxLevel)
		// 						{
		// 							XMsg(L"[Levelup] start to level up sub muspell glove (%d/%d) grade(%d)", pBagGloveInfo->dwEquipLevel, pBagGloveInfo->dwEquipMaxLevel, pBagGloveInfo->dwGrade);
		// 							m_pLevelupEquipInfo = pBagGloveInfo;
		// 							bExist = TRUE;
		// 							break;
		// 						}
		// 					}
		// 				}
		}
		}

		if (IsSunBeltCompleted(TRUE) == FALSE || IsMuspellGloveCompleted(TRUE) == FALSE) break;*/

		if (g_SettingInfo.GetForge()->bForgeWeapon && bWeaponPowderExist && IsWeaponCompleted(TRUE) == FALSE)
		{
			PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			if (pWeaponInfo == NULL) break;
			if (g_SettingInfo.GetForge()->bForgeWeapon2Epic)
			{
				if (pWeaponInfo->dwGrade <= (int)e_Equip_Epic && pWeaponInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pWeaponInfo->qwPtr))
				{
					if (pWeaponInfo->dwEquipLevel < pWeaponInfo->dwEquipMaxLevel)
					{
						XMsg(L"[Levelup] start to level up Weapon (%d/%d) grade(%d)", pWeaponInfo->dwEquipLevel, pWeaponInfo->dwEquipMaxLevel, pWeaponInfo->dwGrade);
						m_bWeaponMode = TRUE;
						m_pLevelupEquipInfo = pWeaponInfo;
						bExist = TRUE;
						break;
					}
				}
			}

			if (g_SettingInfo.GetForge()->bComposeEpicWeapon &&
				pWeaponInfo &&
				pWeaponInfo->dwGrade == e_Equip_Epic &&
				pWeaponInfo->dwEquipLevel == pWeaponInfo->dwEquipMaxLevel)
			{
				PItemInfo pBagWeaponInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_Epic, TRUE);
				if (pBagWeaponInfo == NULL) break;
				if (pBagWeaponInfo->dwEquipLevel < pBagWeaponInfo->dwEquipMaxLevel && pBagWeaponInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pBagWeaponInfo->qwPtr))
				{
					XMsg(L"[Levelup] start to level up compose sub Weapon (%d/%d) grade(%d)", pBagWeaponInfo->dwEquipLevel, pBagWeaponInfo->dwEquipMaxLevel, pBagWeaponInfo->dwGrade);
					m_bWeaponMode = TRUE;
					m_pLevelupEquipInfo = pBagWeaponInfo;
					bExist = TRUE;
					break;
				}
			}
		}

		if (/*IsSunBeltCompleted(TRUE) == FALSE || IsMuspellGloveCompleted(TRUE) == FALSE || */IsWeaponCompleted(TRUE) == FALSE) break;

		if (g_SettingInfo.GetForge()->bForgeWeapon && bWeaponPowderExist && g_SettingInfo.GetForge()->bForgeUniqueWeapon)
		{
			PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			if (pWeaponInfo && pWeaponInfo->dwGrade >= e_Equip_Unique && pWeaponInfo->dwEquipLevel < pWeaponInfo->dwEquipMaxLevel && pWeaponInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pWeaponInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up Unique Weapon (%d/%d) grade(%d)", pWeaponInfo->dwEquipLevel, pWeaponInfo->dwEquipMaxLevel, pWeaponInfo->dwGrade);
				m_bWeaponMode = TRUE;
				m_pLevelupEquipInfo = pWeaponInfo;
				bExist = TRUE;
				break;
			}
		}

		if (IsWeaponCompleted() == FALSE)
			break;

		if (g_Character.GetCharacStarForce() < (int)g_SettingInfo.GetForge()->dwEnchantStarforceLevel)
		{
			if(g_SettingInfo.GetForge()->bLevelUpFirst == FALSE)
				break;

			if (g_Character.GetCharacStarForce() < g_SettingInfo.GetForge()->dwLevelUpFLevel)
				break;

			if (g_SettingInfo.GetForge()->bCheckLevelFMoney == TRUE && g_InvenInfo.GetGameMoney() < g_SettingInfo.GetForge()->dwLevelUpFMoney * 10000)
				break;
		}

		if (bArmorPowderExist == FALSE)
			break;

		if (g_SettingInfo.GetForge()->bForgeClothes/* && g_SettingInfo.GetForge()->bLevelupClothes*/)
		{
			PItemInfo pClothesInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			// 			if (pClothesInfo == NULL)
			// 				pClothesInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CLOTHES_EQUIP_NAME);
			if (pClothesInfo && pClothesInfo->dwEquipLevel < pClothesInfo->dwEquipMaxLevel && pClothesInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pClothesInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up clothes (%d/%d) grade(%d)", pClothesInfo->dwEquipLevel, pClothesInfo->dwEquipMaxLevel, pClothesInfo->dwGrade);
				m_pLevelupEquipInfo = pClothesInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeCap)
		{
			PItemInfo pCapInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
			if (pCapInfo == NULL)
				pCapInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
			if (pCapInfo && pCapInfo->dwEquipLevel < pCapInfo->dwEquipMaxLevel && pCapInfo->bSealed == FALSE && g_Forge.IsLevelupAvailable(pCapInfo))
			{
				XMsg(L"[Levelup] start to level up cap (%d/%d) grade(%d)", pCapInfo->dwEquipLevel, pCapInfo->dwEquipMaxLevel, pCapInfo->dwGrade);
				m_pLevelupEquipInfo = pCapInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeShoes)
		{
			PItemInfo pShoesInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
			if (pShoesInfo && pShoesInfo->dwEquipLevel < pShoesInfo->dwEquipMaxLevel && pShoesInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pShoesInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up Shoes (%d/%d) grade(%d)", pShoesInfo->dwEquipLevel, pShoesInfo->dwEquipMaxLevel, pShoesInfo->dwGrade);
				m_pLevelupEquipInfo = pShoesInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bGetForgeBeltFromBox)
		{
			PItemInfo pBeltInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
			if (pBeltInfo && pBeltInfo->dwEquipLevel < pBeltInfo->dwEquipMaxLevel && pBeltInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pBeltInfo->qwPtr) && wcscmp(pBeltInfo->szEnName, (WCHAR*)L"NettsPyramid_Belt_Rare_Lv60_00_Pharaoh_Belt") != 0)
			{
				XMsg(L"[Levelup] start to level up belt (%d/%d) grade(%d)", pBeltInfo->dwEquipLevel, pBeltInfo->dwEquipMaxLevel, pBeltInfo->dwGrade);
				m_bWeaponMode = FALSE;
				m_pLevelupEquipInfo = pBeltInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bGetForgeGloveFromBox)
		{
			PItemInfo pGloveInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
			if (pGloveInfo && pGloveInfo->dwEquipLevel < pGloveInfo->dwEquipMaxLevel && pGloveInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pGloveInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up gloves (%d/%d) grade(%d)", pGloveInfo->dwEquipLevel, pGloveInfo->dwEquipMaxLevel, pGloveInfo->dwGrade);
				m_bWeaponMode = FALSE;
				m_pLevelupEquipInfo = pGloveInfo;
				bExist = TRUE;
				break;
			}
		}

		//if (g_SettingInfo.GetForge()->bForgeExtraEquip == FALSE) break;

		if (g_SettingInfo.GetForge()->bForgeShoulder)
		{
			PItemInfo pShoulderInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
			if (pShoulderInfo && pShoulderInfo->dwEquipLevel < pShoulderInfo->dwEquipMaxLevel && pShoulderInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pShoulderInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up Shoulder (%d/%d) grade(%d)", pShoulderInfo->dwEquipLevel, pShoulderInfo->dwEquipMaxLevel, pShoulderInfo->dwGrade);
				m_pLevelupEquipInfo = pShoulderInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bForgeLongcoat)
		{
			PItemInfo pCapeInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
			if (pCapeInfo && pCapeInfo->dwEquipLevel < pCapeInfo->dwEquipMaxLevel && pCapeInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pCapeInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up Longcoat (%d/%d) grade(%d)", pCapeInfo->dwEquipLevel, pCapeInfo->dwEquipMaxLevel, pCapeInfo->dwGrade);
				m_pLevelupEquipInfo = pCapeInfo;
				bExist = TRUE;
				break;
			}
		}

		if (g_SettingInfo.GetForge()->bUpgradeLongcoat)
		{
			PItemInfo pLongcoatInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			if (pLongcoatInfo && pLongcoatInfo->dwGrade < e_Equip_Epic && pLongcoatInfo->dwEquipLevel < pLongcoatInfo->dwEquipMaxLevel && pLongcoatInfo->bSealed == FALSE && g_Forge.IsLevelupAvailableItem(pLongcoatInfo->qwPtr))
			{
				XMsg(L"[Levelup] start to level up normal or rare Longcoat (%d/%d) grade(%d)", pLongcoatInfo->dwEquipLevel, pLongcoatInfo->dwEquipMaxLevel, pLongcoatInfo->dwGrade);
				m_pLevelupEquipInfo = pLongcoatInfo;
				bExist = TRUE;
				break;
			}
		}
	} while (FALSE);

	if (bExist == FALSE)
		m_pLevelupEquipInfo = NULL;
	return bExist;
}

BOOL CAutoForge::OnLevelupProc()
{
	static QWORD dwLevelupStartTime = 0;
	static QWORD dwRegistMaterialTick = 0;
	BOOL bRet = Proc_Return;

	if (m_nLevelupStatus != e_LevelupStatus_None &&
		m_nLevelupStatus != e_LevelupStatus_Close &&
		m_nLevelupStatus != e_LevelupStatus_Open &&
		m_nLevelupStatus != e_LevelupStatus_Decide &&
		g_Forge.IsOpenForge() == FALSE)
	{
		XMsg(L"[AutoLevelup] Forge is no opened in levelup progress (%d)", m_nLevelupStatus);
		m_nLevelupStatus = e_LevelupStatus_None;
	}

	switch (m_nLevelupStatus)
	{
	case e_LevelupStatus_None:
	{
		static QWORD qwLastTick = 0;
		if (GetTickCount64() - qwLastTick < 60 * 1000)
			return Proc_Continue;

		qwLastTick = GetTickCount64();

		if (CheckItemToLevelup() == TRUE)
		{
			m_nLevelupStatus = e_LevelupStatus_Decide;
			m_pMaterialItemUID = 0;
		}
		else
			bRet = Proc_Continue;
		break;
	}
	case e_LevelupStatus_Decide:
	{
		XMsg(L"[AutoLevelup] <e_LevelupStatus_Decide> Open Level up");

		__int64 nMoney = 0;
		if (g_SettingInfo.GetForge()->bUseOnlyRedGold)
			nMoney = g_InvenInfo.GetGameMoneyBonus();
		else
			nMoney = g_InvenInfo.GetGameMoney();

		if (nMoney < GD_LEVELUP_ITEM_MONEY_LIMIT)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Decide> No enough money");
			m_nLevelupStatus = e_LevelupStatus_Close;
			break;
		}

		if (m_pLevelupEquipInfo == NULL)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Decide> Levelup equip is null");
			m_nLevelupStatus = e_LevelupStatus_Close;
			break;
		}

		if (m_pLevelupEquipInfo->dwEquipLevel < m_pLevelupEquipInfo->dwEquipMaxLevel)
		{
			PItemInfo pMaterialInfo = NULL;
			if (m_bWeaponMode)
			{
				pMaterialInfo = g_InvenInfo.GetWeaponAbrasiveItemInfo(NULL, m_pLevelupEquipInfo);
				if (pMaterialInfo == NULL && wcsstr(m_pLevelupEquipInfo->szEnName, L"BurningEvent_") == NULL && g_SettingInfo.GetForge()->bShareEquipAbrasive)
					pMaterialInfo = g_InvenInfo.GetArmorAbrasiveItemInfo(NULL, m_pLevelupEquipInfo);
			}
			else
			{
				pMaterialInfo = g_InvenInfo.GetArmorAbrasiveItemInfo(NULL, m_pLevelupEquipInfo);
				if (pMaterialInfo == NULL && wcsstr(m_pLevelupEquipInfo->szEnName, L"BurningEvent_") == NULL && g_SettingInfo.GetForge()->bShareEquipAbrasive)
					pMaterialInfo = g_InvenInfo.GetWeaponAbrasiveItemInfo(NULL, m_pLevelupEquipInfo);
			}

			if (pMaterialInfo)
			{
				XMsg(L"[AutoLevelup] <e_LevelupStatus_Decide> , Levelup item exist");
				m_nLevelupStatus = e_LevelupStatus_Open;
				m_pMaterialItemUID = pMaterialInfo->dwNo;
			}
			else
			{
				XMsg(L"[AutoLevelup] <e_LevelupStatus_Decide> No more abrasive material");
				m_nLevelupStatus = e_LevelupStatus_Close;
			}
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_LevelupResult> Item reached to MAX level");
			m_nLevelupStatus = e_LevelupStatus_Close;
		}
		break;
	}
	case e_LevelupStatus_Open:
	{
		if (g_Forge.IsOpenForge() == FALSE)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Open> Open forge dialog");
			g_Forge.OpenForge(e_ForgeOpenType_LevelUp);
			CAutoEngine::SleepEngine(7000);
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Open> Forge dialog is opened");
			m_nLevelupStatus = e_LevelupStatus_RegistBase;
		}
		break;
	}
	case e_LevelupStatus_RegistBase:
	{
		if (g_Forge.GetLevelupBaseItem() == 0/*!= m_pLevelupEquipInfo->dwPtr*/)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistBase> try to regist base item (%s)", m_pLevelupEquipInfo->szKrName);

			g_Forge.RegistBaseItem(m_pLevelupEquipInfo->qwPtr);
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistBase> Try to regist material");
			m_nLevelupStatus = e_LevelupStatus_RegistMaterial;
			dwRegistMaterialTick = GetTickCount64();
			m_aryMaterialList.clear();
		}
		break;
	}
	case e_LevelupStatus_RegistMaterial:
	{
		if(GetTickCount64() - dwRegistMaterialTick > 90 * 1000)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistMaterial> Regist material timeout");
			m_nLevelupStatus = e_LevelupStatus_Levelup;
			break;
		}

		if (g_Forge.IsAbrasiveCountPopupOpened())
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistMaterial> Abrasive count popup opened:%llX", m_pMaterialItemUID);
			m_nLevelupStatus = e_LevelupStatus_SetAvrasiveConfirm;
			g_Forge.IncreaseMaxAbrasive();
			m_aryMaterialList.push_back(m_pMaterialItemUID);
			CAutoEngine::SleepEngine(1500);
			break;
		}

		if (m_pMaterialItemUID)
		{
			PItemInfo pMaterialInfo = g_InvenInfo.GetItemInfoByItemNo(m_pMaterialItemUID);
			int nCount = 0;
			if(pMaterialInfo)
				nCount = pMaterialInfo->dwCount;
			/*if (nCount > 99)
				nCount = 99;*/

			if (nCount > 0)
			{
				XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistMaterial> Regist abrasive material(%d)", nCount);

				dwLevelupStartTime = GetTickCount64();
				//m_nLevelupStatus = e_LevelupStatus_Levelup;
				CAutoEngine::SleepEngine(1500);

				g_Forge.RegistMaterialItem(pMaterialInfo->qwPtr, 1);
			}
			/*else
			{
				XMsg(L"[AutoLevelup] <e_LevelupStatus_RegistMaterial> No abrasive material");
				m_nLevelupStatus = e_LevelupStatus_Close;
			}*/
		}
		break;
	}
	case e_LevelupStatus_SetAvrasiveConfirm:
	{
		__int64 nMoney = 0;
		if (g_SettingInfo.GetForge()->bUseOnlyRedGold)
			nMoney = g_InvenInfo.GetGameMoneyBonus();
		else
			nMoney = g_InvenInfo.GetGameMoney();

		if (g_Forge.IsAbrasiveCountPopupOpened())
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_SetAvrasiveConfirm> Confirm Abrasive Popup");
			g_Forge.ConfirmAbrasiveCountPopup();
			CAutoEngine::SleepEngine(1500);
			break;
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_SetAvrasiveConfirm> Abrasive registered");

			PItemInfo pMaterialInfo = NULL;
			/*if (g_bUseAbrasiveAtOnce)
			{*/
				if (g_Forge.IsLevelupMaxLevel() == FALSE)
				{
					if (g_Forge.GetLevelupRequireMeso() < nMoney - 50 * 10000)
					{
						if (m_bWeaponMode)
						{
							pMaterialInfo = g_InvenInfo.GetWeaponAbrasiveItemInfo(&m_aryMaterialList, m_pLevelupEquipInfo);
							if (pMaterialInfo == NULL && g_SettingInfo.GetForge()->bShareEquipAbrasive)
								pMaterialInfo = g_InvenInfo.GetArmorAbrasiveItemInfo(&m_aryMaterialList, m_pLevelupEquipInfo);
						}
						else
						{
							pMaterialInfo = g_InvenInfo.GetArmorAbrasiveItemInfo(&m_aryMaterialList, m_pLevelupEquipInfo);
							if (pMaterialInfo == NULL && g_SettingInfo.GetForge()->bShareEquipAbrasive)
								pMaterialInfo = g_InvenInfo.GetWeaponAbrasiveItemInfo(&m_aryMaterialList, m_pLevelupEquipInfo);
						}
					}
					else
						_SendLog(L"[升级]楓幣不足(%lld/%d) ***", nMoney, g_Forge.GetLevelupRequireMeso());
				}
				else
					_SendLog(L"[升级] 裝備已到達最高級");
			/*}*/

			if (pMaterialInfo)
			{
				_SendLog(L"[升级] 找到別的裝備粉煤");
				m_nLevelupStatus = e_LevelupStatus_RegistMaterial;
				m_pMaterialItemUID = pMaterialInfo->dwNo;
			}
			else
			{
				_SendLog(L"[升级] 開始升級");
				m_nLevelupStatus = e_LevelupStatus_Levelup;
			}
		}
	}
	break;
	case e_LevelupStatus_Levelup:
	{
		__int64 nMoney = 0;
		if (g_SettingInfo.GetForge()->bUseOnlyRedGold)
			nMoney = g_InvenInfo.GetGameMoneyBonus();
		else
			nMoney = g_InvenInfo.GetGameMoney();

		if (g_Forge.GetLevelupRequireMeso() >= nMoney)
		{
			_SendLog(L"[升級裝備] 不足金幣");
			m_dwLastLevelupTime = GetTickCount64();
			m_nLevelupStatus = e_LevelupStatus_Close;
			break;
		}

		if (GetTickCount64() - dwLevelupStartTime > 120 * 1000)
		{
			XMsg(L"[AutoLevelup] ############ Levelup Exception! ##############");
			m_dwLastLevelupTime = GetTickCount64();
			m_nLevelupStatus = e_LevelupStatus_Close;
			break;
		}

		if (g_Forge.IsLevelupBtnEnabled() == FALSE)
		{
			XMsg(L"[AutoLevelup] Levelup button is disabled");
			m_nLevelupStatus = e_LevelupStatus_Close;
			break;
		}

		if (g_Forge.IsOpenLevelupResult() == FALSE)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Levelup> Try to levelup base item");
			g_Forge.LevelupExecute(m_pLevelupEquipInfo->qwPtr);
			CAutoEngine::SleepEngine(4000);
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Levelup> Go to close levelup result");
			m_nLevelupStatus = e_LevelupStatus_LevelupResult;
		}
		break;
	}
	case e_LevelupStatus_LevelupResult:
	{
		XMsg(L"[AutoLevelup] <e_LevelupStatus_LevelupResult>");
		if (g_Forge.IsOpenLevelupResult() == TRUE)
		{
			XMsg(L"[AutoLevelup] Levelup result is shown");
			g_Forge.CloseLevelupResult();
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			XMsg(L"[AutoLevelup] Levelup result is closed, recheck levelup condition");

			if (g_Forge.GetLevelupBaseItem() != 0)
			{
				XMsg(L"[AutoLevelup] Release Levelup Base Item");
				g_Forge.ReleaseLevelupBaseItem();
				CAutoEngine::SleepEngine(1500);
				break;
			}

			if (/*g_bUseAbrasiveAtOnce && */CheckItemToLevelup())
			{
				m_nLevelupStatus = e_LevelupStatus_Decide;
			}
			else
				m_nLevelupStatus = e_LevelupStatus_Close;
		}
		break;
	}
	case e_LevelupStatus_Close:
	{
		if (g_Forge.IsOpenForge() == TRUE)
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Close> Close Forge");
			g_Forge.CloseForge();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[AutoLevelup] <e_LevelupStatus_Close> Change state to NONE state");
			m_nLevelupStatus = e_LevelupStatus_None;
		}
		break;
	}
	default:
	{
		XMsg(L"[AutoLevelup] ############## Unknown Levelup Status(%d) ##############", m_nLevelupStatus);
		bRet = Proc_Continue;
		break;
	}
	}

	return bRet;
}

BOOL CAutoForge::OnRankupProc()
{
	BOOL bRet = Proc_Continue;

	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 20 * 1000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();

	if (CheckItemToRankup() == FALSE)
		return bRet;

	if (m_pRankupEquipInfo != NULL)
	{
		XMsg(L"[AutoForge] Rankup Item Grade = %d", m_pRankupEquipInfo->dwGrade);
		g_Forge.RankingUp(m_pRankupEquipInfo->dwNo);
		CAutoEngine::SleepEngine(3000);
		m_pRankupEquipInfo = NULL;
		bRet = Proc_Return;
	}

	return bRet;
}

BOOL CAutoForge::OnEnchantProc()
{
	XMsg(L"EnchantStatus:%d", m_nEnchantStatus);

	BOOL bRet = Proc_Return;
	if ((m_nEnchantStatus == EECS_RegistBase ||
		m_nEnchantStatus == EECS_Enchant ||
		m_nEnchantStatus == EECS_StopMiniGame) && g_Forge.IsOpenForge() == FALSE)
	{
		XMsg(L"[Enchat] Forge is no opened in enchant progress (%d)", m_nEnchantStatus);
		m_nEnchantStatus = EECS_None;
	}

	switch (m_nEnchantStatus)
	{
	case EECS_None:
	{
		if (CheckItemToEnchant() == TRUE)
			m_nEnchantStatus = EECS_Decide;
		else
			bRet = Proc_Continue;
		break;
	}
	case EECS_Decide:
	{
		XMsg(L"[Enchat] Go to open forge to start enchant");
		/*m_pDirectUpgradeSheet = g_Forge.GetDirectUpgradeSheet(m_pTargetEquipItem);
		if (m_pDirectUpgradeSheet != NULL && m_pTargetEquipItem != NULL)
		{
			XMsg(L"[Enchat] Start Enchant item with Direct Sheet");
			m_nEnchantStatus = EECS_OpenDirectUpgradePopup;
			break;
		}*/

		if (m_pEnchantEquipInfo != NULL && g_Forge.IsAvailableEnchantItem(m_pEnchantEquipInfo->qwPtr))
		{
			m_nEnchantStatus = EECS_Open;
		}
		else
		{
			XMsg(L"[Enchat] No item to enchant");
		}
		break;
	}
	case EECS_Open:
	{
		if (g_Forge.IsOpenForge() == TRUE)
		{
			XMsg(L"[Enchat] Forge opened by this proc, go to register");
			if (m_pEnchantEquipInfo == NULL)
			{
				XMsg(L"[Enchant] Exception! Item ptr is null");
				m_nEnchantStatus = EECS_Finish;
				break;
			}

			if (m_pEnchantEquipInfo->dwEnchantLevel < m_pEnchantEquipInfo->dwEnchantMaxLevel)
			{
				XMsg(L"[Enchant] Go to enchant item base (%d/%d)", m_pEnchantEquipInfo->dwEnchantLevel, m_nEnchantLevel);
				m_nEnchantStatus = EECS_RegistBase;
			}
			else
			{
				XMsg(L"[Enchant] Enchant max level reached");
				m_nEnchantStatus = EECS_Finish;
				break;
			}
		}
		else
		{
			XMsg(L"[Enchat] Open forge at enchant tab");
			g_Forge.OpenForge(e_ForgeOpenType_Enchant);
			CAutoEngine::SleepEngine(2000);
		}
		break;
	}
	case EECS_RegistBase:
	{
		if (g_Forge.GetEnchantSelectedItem() == m_pEnchantEquipInfo->qwPtr)
		{
			XMsg(L"[Enchant] Item selected, go to check MesoDiscount");
			m_bEnchantedItem = FALSE;
			m_nEnchantStatus = EECS_MesoDiscount;
		}
		else
		{
#if 0
			g_Forge.RegistBaseItem(m_pEnchantEquipInfo->qwPtr);
#else
			g_Forge.EnchantCaptureBase(m_pEnchantEquipInfo->qwPtr);
#endif
			CAutoEngine::SleepEngine(2000);
			XMsg(L"[Enchant] Register weapon item");
		}
		break;
	}
	case EECS_MesoDiscount:
	{
		XMsg(L"[Enchant] Check MesoDiscount");
		if (g_Forge.IsEnchantableState() == FALSE)
		{
			XMsg(L"[Enchant] No Enchantable State");
			m_nEnchantStatus = EECS_Finish;
			break;
		}

		//m_nEnchantStatus = EECS_Enchant;
#if 1
		if (g_SettingInfo.GetForge()->bUseMesoDiscount == FALSE)
		{
			XMsg(L"[Enchant] No Use Meso Discount");
			m_nEnchantStatus = EECS_Enchant;
			break;
		}
		if (g_Forge.IsMesoDiscountAvailable() == FALSE)
		{
			XMsg(L"[Enchant] Meso Discount not available");
			m_nEnchantStatus = EECS_Enchant;
			break;
		}

		if (g_Forge.IsMesoDiscountChecked())
		{
			XMsg(L"[Enchant] Meso Discount checked");
			m_nEnchantStatus = EECS_Enchant;
			break;
		}
#endif
		XMsg(L"[Enchant] Check Meso Discount");
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case EECS_CheckCouponDiscount:
	{
		XMsg(L"[Enchant] Check not show again");
		g_Forge.CheckDoNotShowAgain();
		CAutoEngine::SleepEngine(1500);
		m_nEnchantStatus = EECS_CloseCouponDiscount;
	}
	break;
	case EECS_CloseCouponDiscount:
	{
		XMsg(L"[Enchant] Close Discount Coupon popup");
		g_Forge.UseMesoSaleScroll();
		CAutoEngine::SleepEngine(500);
		m_nEnchantStatus = EECS_Enchant;
	}
	break;
	case EECS_Enchant:
	{
		if (IsNowTopWidget(L"DiscountCouponpopup(Clone)", L"Btn_Close") == TRUE || g_Forge.GetMesoSaleScrollPopup())
		{
			XMsg(L"[Enchant] Discount Coupon popup opened");
			m_nEnchantStatus = EECS_CheckCouponDiscount;
			break;
		}

		if (g_Forge.IsUpgradeResultPopupVisible() == TRUE)
		{
			XMsg(L"[Enchant] Upgrade result popup is visible2");
			m_nEnchantStatus = EECS_CloseResult;
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (m_bEnchantedItem == TRUE && g_Forge.IsNeedOpenWarningPopup())
		{
			XMsg(L"[Enchat] Close Scroll Ask Warning popup");
			m_bEnchantedItem = FALSE;
			g_Forge.AcceptAskScrollPopup();
			if (g_SettingInfo.GetForge()->bUseStarCatch)
				CAutoEngine::SleepEngine(5000);
			else
				CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Forge.IsUpgradeMiniGamePopupVisible())
		{
			XMsg(L"[Enchat] Upgrade mini game is visible");
			m_nEnchantStatus = EECS_StopMiniGame;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			if (g_Forge.SetUseStarCatch(!g_SettingInfo.GetForge()->bUseStarCatch) == FALSE)
			{
				XMsg(L"[Enchant] Set Use Star Catch(%d)", !g_SettingInfo.GetForge()->bUseStarCatch);
				CAutoEngine::SleepEngine(1000);
				break;
			}
			XMsg(L"[Enchant] Enchant selected item");
			g_Forge.EnchantSelectedItem();
			m_bEnchantedItem = TRUE;
			if(g_SettingInfo.GetForge()->bUseStarCatch)
				CAutoEngine::SleepEngine(4000);
			else
				CAutoEngine::SleepEngine(2000);
		}
		break;
	}
	case EECS_StopMiniGame:
	{
		if (g_Forge.IsUpgradeResultPopupVisible() == TRUE)
		{
			XMsg(L"[Enchant] Upgrade result popup is visible");
			m_nEnchantStatus = EECS_CloseResult;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Enchant] Waiting mini game is closed...");
			if (g_Forge.IsUpgradeMiniGamePopupVisible())
			{
				XMsg(L"[Enchant] Stop mini game");
				g_Forge.StopMiniGame();
				CAutoEngine::SleepEngine(4000);
			}
			else
			{
				XMsg(L"[Enchant] Upgrade result popup is visible");
				m_nEnchantStatus = EECS_CloseResult;
				CAutoEngine::SleepEngine(2000);
			}
		}
		break;
	}
	case EECS_CloseResult:
	{
		if (g_Forge.IsUpgradeResultPopupVisible() == TRUE)
		{
			XMsg(L"[Enchant] Close upgrade result popup");
			g_Forge.CloseUpgradeResultPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Enchant] Forge is finished, retry");
			if (IsEnchantableState() == TRUE)
			{
				g_Forge.SetEnchantSelectedItem(0);
				PItemInfo pPrevItemInfo = m_pEnchantEquipInfo;
				if (CheckItemToEnchant(TRUE) == TRUE)
				{
					if (pPrevItemInfo == m_pEnchantEquipInfo)
					{
						XMsg(L"[Enchant] Enchant this item once more");
						m_nEnchantStatus = EECS_Open;
						m_bEnchantedItem = FALSE;
						break;
					}
					else
					{
						XMsg(L"[Enchant] Item to enchant is diffrent from this one, go to regist");
						m_nEnchantStatus = EECS_RegistBase;
						m_bEnchantedItem = FALSE;
						break;
					}
				}
			}

			m_nEnchantStatus = EECS_Finish;
		}
	}
	break;
	case EECS_OpenDirectUpgradePopup:
	{
		XMsg(L"[Enchant] Open DirectUpgrade Popup");
		if (g_Forge.IsOpenDirectUpgradePopup())
		{
			XMsg(L"[Enchant] DirectUpgrade Popup opened");
			m_nEnchantStatus = EECS_SetTargetEquip;
		}
		else
		{
			XMsg(L"[Enchant] Try to open Direct Upgrade Popup");
			g_Forge.OpenDirectUpgradePopup(m_pDirectUpgradeSheet->qwPtr);
			CAutoEngine::SleepEngine(1500);
		}
	}
	break;
	case EECS_SetTargetEquip:
	{
		XMsg(L"[Enchant] Set Direct popup target item");
		g_Forge.SetDirectUpgradeTargetItem(m_pTargetEquipItem->qwPtr);
		CAutoEngine::SleepEngine(1000);
		m_nEnchantStatus = EECS_ConfirmUpgrade;
	}
	break;
	case EECS_ConfirmUpgrade:
	{
		XMsg(L"[Enchant] Confirm Direct Upgrade");
		g_Forge.ConfirmDirectUpgrade();
		CAutoEngine::SleepEngine(2000);
		m_nEnchantStatus = EECS_None;
	}
	break;
	case EECS_Finish:
	{
		// 더 할게 없으면 인챈트창을 닫고 끝낸다
		if (g_Forge.IsOpenForge())
		{
			g_Forge.CloseForge();
			XMsg(L"[Enchant] Close forge");
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Enchant] Forge is closed, go to decide");
			g_Forge.SetEnchantSelectedItem(0);
			m_nEnchantStatus = EECS_None;
		}
	}
	break;
	default:
		break;
	}

	return bRet;
}

BOOL IsNotEquipItem(PItemInfo pItemInfo)
{
	if(wcsstr(pItemInfo->szKrName, L"湯寶寶的料理") != NULL ||
		wcsstr(pItemInfo->szKrName, L"不滅的法老腰帶") != NULL)
		return TRUE;

	return FALSE;
}

BOOL CAutoForge::OnRecheckEquipProc()
{
	PItemInfo pBetterEquip = NULL;

	do
	{
		static QWORD s_dwPrevReCheckTime = 0;
		if (GetTickCount64() - s_dwPrevReCheckTime < 10 * 1000)
			break;
		s_dwPrevReCheckTime = GetTickCount64();

		if (g_SettingInfo.GetForge()->bBuySubWeaponBox)
		{
			PItemInfo pSubWeapon = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME);
			if (pSubWeapon == NULL || pSubWeapon->dwGrade < e_Equip_Epic)
			{
				PItemInfo pBagSubWeapon = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME);
				if (pBagSubWeapon && pBagSubWeapon->dwGrade == e_Equip_Epic)
				{
					_SendLog(_T("【裝備副手】"));
					g_InvenInfo.EquipItem(pBagSubWeapon->dwNo);
					return Proc_Return;
				}
			}
		}

		if (g_SettingInfo.GetMajor()->bEquipLelEvent && g_Character.GetCurJob() == e_JobType_Lel)
		{
			PItemInfo pWScroll = g_InvenInfo.GetItemByNameEx(L"傑伊希恩日蝕鐘擺[B]", TRUE);
			if (pWScroll)
			{
				PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
				if (pSuitItemInfo == NULL || pWScroll->dwGrade > pSuitItemInfo->dwGrade)
				{
					pBetterEquip = pWScroll;
					break;
				}
			}

			PItemInfo pAScroll = g_InvenInfo.GetItemByNameEx(L"伊克雷帝霓翎服[B]", TRUE);
			if (pAScroll)
			{
				PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
				if (pSuitItemInfo == NULL || pAScroll->dwGrade > pSuitItemInfo->dwGrade)
				{
					pBetterEquip = pAScroll;
					break;
				}
			}
		}

		int nLevel = g_Character.GetCurLevel();
		if (nLevel >= 100 && g_Character.GetCharacStarForce() >= 50)
			break;
		if (nLevel >= 110 && g_Character.GetCharacStarForce() >= 86)
			break;

		PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check Weapon");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice Weapon");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}
		//
		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
		if (pSuitItemInfo == NULL)
			pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check Hat");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
			if (pBetterEquip == NULL)
				pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice Hat");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
		if (pSuitItemInfo)
			XMsg(L"[EquipRecheck] Gloves Encahnt Level:%d", pSuitItemInfo->dwEnchantLevel);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check GLOVES");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice GLOVES");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CLOTHES_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check CLOTHES");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_CLOTHES_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice CLOTHES");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check LONGCOAT");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice LONGCOAT");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_PANTS_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check PANTS");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_PANTS_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice PANTS");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check SHOULDER");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice SHOULDER");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check SHOES");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice SHOES");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check BELT");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice BELT");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
		if (pSuitItemInfo == NULL || pSuitItemInfo->dwEnchantLevel < 10)
		{
			XMsg(L"[EquipRecheck] Check CAPE");
			pBetterEquip = g_InvenInfo.GetBestInvenEnchantInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
			if (pBetterEquip)
			{
				if (pSuitItemInfo == NULL ||
					pBetterEquip->dwGrade > pSuitItemInfo->dwGrade ||
					(pBetterEquip->dwGrade == pSuitItemInfo->dwGrade && pBetterEquip->dwEnchantLevel > pSuitItemInfo->dwEnchantLevel))
				{
					XMsg(L"[EquipRecheck] Found Nice CAPE");
					break;
				}
				else
					pBetterEquip = NULL;
			}
		}
	} while (FALSE);

	if (pBetterEquip != NULL)
	{
		XMsg(L"[EquipRecheck] Equip better equip item2");
		_SendLog(_T("自動裝備【%s】"), pBetterEquip->szKrName);
		g_InvenInfo.EquipItem(pBetterEquip->dwNo);
		CAutoEngine::SleepEngine(1000);
		return Proc_Return;
	}

	return Proc_Continue;
}

BOOL CAutoForge::OnEquipBetterEquipProc()
{
	BOOL bRet = Proc_Continue;
	if (g_SettingInfo.GetMajor()->bAutoEquip == FALSE)
		return bRet;

	if (IsComposingItem() == TRUE)
		return Proc_Continue;

	static BOOL bSendSuper = FALSE;
	if (g_InvenInfo.GetMapleSuperWeaponItem() != NULL)
	{
		//XMsg(L"[AutoBetterEquip] **************** Maple Super Weapon Found ****************");
		if (bSendSuper == FALSE)
		{
			XMsg(L"[AutoBetterEquip] **************** Maple Super Weapon ****************");
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_VeryGoodEquip);
			bSendSuper = TRUE;
		}
	}

	PItemInfo pWeaponInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
#if 0
	if (pWeaponInfo && g_InvenInfo.IsMapleSuperEquip(pWeaponInfo))
	{
		XMsg(L"[AutoBetterEquip] Unequip equiped MapleSuper Weapon");
		g_InvenInfo.EquipItem(pWeaponInfo->dwNo, TRUE);
		CAutoEngine::SleepEngine(1000);
		return Proc_Return;
	}
#endif

	do
	{
		static QWORD s_dwPrevCheckTime = 0;
		static int s_nDelaySecond = 0;
		if (g_InvenInfo.IsQuickEquipManagerOpen())
		{
			if (s_dwPrevCheckTime == 0)
			{
				s_dwPrevCheckTime = GetTickCount64();
				s_nDelaySecond = 3 + rand() % 3;
			}
			if (GetTickCount64() - s_dwPrevCheckTime < s_nDelaySecond * 1000)
				return Proc_Continue;

			XMsg(L"[OnEquipBetterEquipProc] Quick Equip Manager Opened");
			if (g_Quest.GetQuestDialog() || g_Quest.IsQuestRewardPopupDisplayed())
				return Proc_Continue;
			/* {
				XMsg(L"[AutoBetterEquip] Close Quest Dialog");
				g_Quest._QuestDialog_Close();
				CAutoEngine::SleepEngine(1000);
				return Proc_Return;
			}
			XMsg(L"[OnEquipBetterEquipProc] =============<1>===========");

			if (g_Quest.IsQuestRewardPopupDisplayed())
			{
				XMsg(L"[AutoBetterEquip] Get Quest Reward");
				g_Quest.RewardConfimOnUp();
				CAutoEngine::SleepEngine(1500);
				return Proc_Return;
			*/
			XMsg(L"[OnEquipBetterEquipProc] =============<2>===========");

			QWORD dwItemNo = g_InvenInfo.GetQuickEquipItemNo();

			XMsg(L"[OnEquipBetterEquipProc] Quick Equip Item[%llX]", dwItemNo);

			BOOL bSuperEquip = g_InvenInfo.IsMapleSuperEquip(dwItemNo);
			if (bSuperEquip == TRUE)
			{
				XMsg(L"[AutoBetterEquip] QuickEquip, Maple super equip, no equip");
				if (g_InvenInfo.QuickEquipClose() == 1)
				{
					CAutoEngine::SleepEngine(1000);
					bRet = Proc_Return;
					break;
				}
			}
			else
			{
				PItemInfo pQuickItem = g_InvenInfo.GetItemInfoByItemNo(dwItemNo);
				if (pQuickItem && IsNotEquipItem(pQuickItem))
				{
					XMsg(L"[AutoBetterEquip] QuickEquip, Not equip item");
					if (g_InvenInfo.QuickEquipClose() == 1)
					{
						CAutoEngine::SleepEngine(1000);
						bRet = Proc_Return;
						break;
					}
				}

				if (pQuickItem && pQuickItem->dwGrade == e_Equip_Unique)
				{
					if (wcscmp(pQuickItem->szEquipEnName, (WCHAR*)GD_STR_WEAPON_EQUIP_NAME) == 0)
					{
						if ((m_dwWeaponComposeTime > 0 && GetTickCount64() - m_dwWeaponComposeTime < 15 * 1000) &&
							(pWeaponInfo == NULL || pWeaponInfo->dwGrade < e_Equip_Unique))
						{
							XMsg(L"[AutoBetterEquip] Quick Equip, Equip composed unique weapon");
							/*if (g_Quest.IsPlayingQuest())
							{
								XMsg(L"[AutoBetterEquip] Stop quest before auto equip");
								g_Quest.StopQuest();
								CAutoEngine::SleepEngine(1500);
								bRet = Proc_Return;
								break;
							}*/
							g_InvenInfo.QuickEquipConfrim();
							CAutoEngine::SleepEngine(1000);
							bRet = Proc_Return;
							break;
						}
					}
				}

				XMsg(L"[OnEquipBetterEquipProc] Setting [%d][%d]", g_nHuntStatus == e_HuntStatus_Quest, g_SettingInfo.GetMajor()->bAutoEquip);
				if (g_nHuntStatus == e_HuntStatus_Quest || g_SettingInfo.GetMajor()->bAutoEquip)
				{
					XMsg(L"[AutoBetterEquip] Better Equip item found, ItemNo = %llX", dwItemNo);

					/*if (g_Quest.IsPlayingQuest())
					{
						XMsg(L"[AutoBetterEquip] Stop quest before auto equip");
						g_Quest.StopQuest();
						CAutoEngine::SleepEngine(1500);
						bRet = Proc_Return;
						break;
					}*/

					/*DWORD dwCloseBtnPtr = 0;
					if (IsNowTopWidget(L"CommonAlertPopup(Clone)", L"btnCancel", FALSE, &dwCloseBtnPtr) == TRUE)
					{
						XMsg(L"[AutoBetterEquip] Common alert popup show");
						DWORD dwAlertDlg = g_Quest.GetCommonAlertPopup();
						if (dwAlertDlg)
							CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMMON_ALERT_DO_CONFIRM), dwAlertDlg);
						bRet = Proc_Return;
						break;
					}*/

					if (g_InvenInfo.QuickEquipConfrim() == 1)
					{
						CAutoEngine::SleepEngine(1000);
						bRet = Proc_Return;
						break;
					}
				}
				else
				{
					XMsg(L"[AutoBetterEquip] QuickEquip, no quest status nor check autoequip");
					if (g_InvenInfo.QuickEquipClose() == 1)
					{
						CAutoEngine::SleepEngine(1000);
						bRet = Proc_Return;
						break;
					}
				}
			}
		}
		else
			s_dwPrevCheckTime = 0;

		PItemInfo pBagWeaponInfo = NULL;

		if (m_dwWeaponComposeTime > 0 && GetTickCount64() - m_dwWeaponComposeTime < 15 * 1000)
		{
			if (pWeaponInfo == NULL || pWeaponInfo->dwGrade < e_Equip_Unique)
			{
				XMsg(L"[BetterEquipProc] Equip unique weapon after composing");
				pBagWeaponInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_Unique, TRUE, TRUE);
			}
		}

		if (pBagWeaponInfo == NULL && (g_SettingInfo.GetMajor()->bAutoEquip || pWeaponInfo == NULL))
		{
			//XMsg(L"[BetterEquipProc] Auto equip best weapon");
			pBagWeaponInfo = g_InvenInfo.GetBagMaxLevelEquip(e_Equip_None, TRUE, TRUE);
		}

		if (pBagWeaponInfo && g_InvenInfo.IsMapleSuperEquip(pBagWeaponInfo) == FALSE)
		{
			if (pWeaponInfo == NULL ||
				pBagWeaponInfo->dwGrade > pWeaponInfo->dwGrade ||
				(pBagWeaponInfo->dwGrade == pWeaponInfo->dwGrade && pBagWeaponInfo->dwEquipLevel > pWeaponInfo->dwEquipLevel))
			{
				XMsg(L"[Compose Weapon] Current equip is worse then inven equipment, Equip epic best weapon");
				g_qwPrevEuipedEquipment = pBagWeaponInfo->dwNo;
				g_InvenInfo.EquipItem(pBagWeaponInfo->dwNo);
				bRet = Proc_Return;
				CAutoEngine::SleepEngine(1000);
			}
		}

		static QWORD qwPrevCheckTick = 0;
		if (GetTickCount64() - qwPrevCheckTick < 10 * 1000)
			break;
		qwPrevCheckTick = GetTickCount64();

		PItemInfo pEyeInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_EYEACC_EQUIP_NAME);
		if (pEyeInfo == NULL)
		{
			PItemInfo pInvenEye = g_InvenInfo.GetBestInvenEquipInfo((WCHAR*)GD_STR_EYEACC_EQUIP_NAME);
			if (pInvenEye)
			{
				XMsg(L"[EquipBetterEquip] Equip EyeAcc item");
				g_InvenInfo.EquipItem(pInvenEye->dwNo);
				bRet = Proc_Return;
				CAutoEngine::SleepEngine(1000);
			}
		}

		PItemInfo pMedalInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_MEDAL_EQUIP_NAME);
		if (pMedalInfo == NULL)
		{
			PItemInfo pInvenMedal = g_InvenInfo.GetBestInvenEquipInfo((WCHAR*)GD_STR_MEDAL_EQUIP_NAME);
			if (pInvenMedal)
			{
				XMsg(L"[EquipBetterEquip] Equip Medal item");
				g_InvenInfo.EquipItem(pInvenMedal->dwNo);
				bRet = Proc_Return;
				CAutoEngine::SleepEngine(1000);
			}
		}

		PItemInfo pForeheadInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_FOREHEAD_EQUIP_NAME);
		if (pForeheadInfo == NULL)
		{
			PItemInfo pInvenForehead = g_InvenInfo.GetBestInvenEquipInfo((WCHAR*)GD_STR_FOREHEAD_EQUIP_NAME);
			if (pInvenForehead)
			{
				XMsg(L"[EquipBetterEquip] Equip Forehead item");
				g_InvenInfo.EquipItem(pInvenForehead->dwNo);
				bRet = Proc_Return;
				CAutoEngine::SleepEngine(1000);
			}
		}
	} while (FALSE);
	
	return bRet;
}

BOOL CAutoForge::OnQuickSkillProc()
{
	BOOL bRet = Proc_Continue;

	if (g_Skill.CloseQuickSkillWnd() == TRUE)
	{
		CAutoEngine::SleepEngine(1000);
		bRet = Proc_Return;
	}

	return  bRet;
}

void CAutoForge::StartRestoreProc()
{
	m_nRestoreStatus = e_RestoreStatus_Check;
}

BOOL CAutoForge::IsNeedScrollMaterial()
{
	if (g_SettingInfo.GetForge()->bRepairEquip == FALSE)
		return FALSE;
	if (g_InvenInfo.GetSealedEquipment() == NULL)
		return FALSE;
	PItemInfo pRestoreScroll = g_InvenInfo.GetItemByNameEx((WCHAR*)L"_RestoreScroll");
	if (pRestoreScroll != NULL)
		return FALSE;
	PItemInfo pInvenUnique = g_InvenInfo.IsInvenUniqueItemExist();
	if (pInvenUnique != NULL)
		return FALSE;

	return TRUE;
}

BOOL CAutoForge::OnRepairEquipProc()
{
	switch (m_nRepairStatus)
	{
	case e_RepairEquip_Check:
	{
		if (g_SettingInfo.GetForge()->bRepairEquip == FALSE)
			return Proc_Continue;

		static QWORD dwPrevCheckTick = 0;
		if (GetTickCount64() - dwPrevCheckTick > 7 * 60 * 1000)
		{
			dwPrevCheckTick = GetTickCount64();

			if (g_InvenInfo.GetSealedEquipment() != NULL)
			{
				PItemInfo pRestoreScroll = g_InvenInfo.GetItemByNameEx((WCHAR*)L"_RestoreScroll");
				if (pRestoreScroll != NULL)
				{
					XMsg(L"[RepairEquip] Found Restore Scroll and Sealed Equipment");
					m_nRepairStatus = e_RepairEquip_Open;
					break;
				}
				else
				{
					if (g_SettingInfo.GetForge()->bCheckRepairMoney == TRUE)
					{
						if (g_SettingInfo.GetForge()->bRepairOnlyRedGold)
						{
							if (g_InvenInfo.GetGameMoneyBonus() < g_SettingInfo.GetForge()->dwRepairMoneyVal * 10000)
							{
								XMsg(L"[RepairEquip] Not enough Red Gold");
								return Proc_Continue;
							}
						}
						else
						{
							if (g_InvenInfo.GetGameMoney() < g_SettingInfo.GetForge()->dwRepairMoneyVal * 10000)
							{
								XMsg(L"[RepairEquip] Not enough Gold");
								return Proc_Continue;
							}
						}
					}

					m_pUnSealedItemForScroll = g_InvenInfo.IsInvenUniqueItemExist();
					if (m_pUnSealedItemForScroll != NULL)
					{
						XMsg(L"[RepairEquip] Try to Make Scroll(%s)", m_pUnSealedItemForScroll->szKrName);
						g_bCraftRestoreScroll = TRUE;
						break;
					}
				}
			}
			
		}

		return Proc_Continue;
	}
	break;
	case e_RepairEquip_Open:
	{
		if (g_Forge.GetCommonItemUsePopupCtrl())
		{
			XMsg(L"[RepairEquip] Alchemy Control is opened");
			m_nRepairStatus = e_RepairEquip_Select;
			break;
		}
		
		if (g_InvenInfo.IsOpenBag() == FALSE)
		{
			XMsg(L"[RepairEquip] Open Bag");
			g_InvenInfo.OpenBag();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			PItemInfo pRestoreScroll = g_InvenInfo.GetItemByNameEx((WCHAR*)L"_RestoreScroll");
			if (pRestoreScroll)
			{
				XMsg(L"[RepairEquip] Use Alchemy Scroll");
				g_InvenInfo.UseRestoreScroll(pRestoreScroll);
				CAutoEngine::SleepEngine(1500);
			}
			else
			{
				XMsg(L"[RepairEquip] No found Alchemy Scroll");
				m_nRepairStatus = e_RepairEquip_Close;
			}
		}
	}
	break;
	case e_RepairEquip_Select:
	{
		if (g_Forge.ConfirmAlchemyPopup())
		{
			XMsg(L"[RepairEquip] Confirm Alchemy Popup");
			CAutoEngine::SleepEngine(1000);
			m_nRepairStatus = e_RepairEquip_Close;
			break;
		}

		if (g_Forge.GetCommonItemUsePopupCtrl())
		{
			UINT_PTR dwItem = g_Forge.GetFirstSealedItem();
			if (dwItem == 0)
			{
				XMsg(L"[RepairEquip] No item to Select");
				m_nRepairStatus = e_RepairEquip_Close;
			}
			else
			{
				/*PItemInfo pItem = g_InvenInfo.GetItemInfoByPtr(dwItem);
				if (pItem == NULL)*/
				PItemInfo pItem = g_InvenInfo.GetSuitItemInfoByPtr(dwItem);

				if (pItem && pItem->bIsLocked)
				{
					XMsg(L"[RepairEquip] Unlock Item");
					g_InvenInfo.UnlockItem(pItem->dwNo);
					CAutoEngine::SleepEngine(1500);
				}
				else
				{
					XMsg(L"[RepairEquip] Select first Sealed Item");
					g_Forge.SelectFirstSealedItem();
					m_nRepairStatus = e_RepairEquip_Confirm;
					CAutoEngine::SleepEngine(1500);
				}
			}
		}
	}
	break;
	case e_RepairEquip_Confirm:
	{
		XMsg(L"[RepairEquip] Confirm Restore Item");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_COMMONUSE_ITEM));
		CAutoEngine::SleepEngine(1500);
		m_nRepairStatus = e_RepairEquip_Close;
	}
	break;
	case e_RepairEquip_Close:
	{
		if (g_Forge.GetCommonItemUsePopupCtrl())
		{
			XMsg(L"[RepairEquip] Close Alchemy Control");
			g_Forge.CloseCommonItemUse();
			CAutoEngine::SleepEngine(1000);
		}
		else if (g_InvenInfo.IsOpenBag())
		{
			XMsg(L"[RepairEquip] Close Bag");
			g_InvenInfo.CloseBag();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[RepairEquip] Change state to Check");
			m_nRepairStatus = e_RepairEquip_Check;
		}
	}
	break;
	default:
		break;
	}

	return Proc_Return;
}

BOOL CAutoForge::OnRestoreEquipProc()
{
	if (g_SettingInfo.GetForge()->bRepairEquip == FALSE || g_Character.GetCurLevel() < (int)g_SettingInfo.GetForge()->dwRepairEquipLevel)
		return Proc_Continue;

	if (m_nRestoreStatus > e_RestoreStatus_Check)
	{
		if (g_Forge.ConfirmLockedItem())
		{
			XMsg(L"[Alchemy] Confirm Locked Item");
			if (m_nRestoreStatus == e_RestoreStatus_Craft)
				m_nRestoreStatus = e_RestoreStatus_Sel_Material;
			CAutoEngine::SleepEngine(1500);
			return Proc_Return;
		}

		if (ConfirmConfirmPopup())
		{
			XMsg(L"[Alchemy] Confirm Craft");
			CAutoEngine::SleepEngine(6000);
			return Proc_Return;
		}

		UINT_PTR dwCloseBtnPtr = 0;
		if (IsNowTopWidget(L"Alchemy(Clone)", L"Button_Confirm", FALSE, &dwCloseBtnPtr) == TRUE)
		{
			XMsg(L"[Alchemy] Confirm Craft Result");
			if (dwCloseBtnPtr != 0)
				CUIButtonTouch(dwCloseBtnPtr);
			CAutoEngine::SleepEngine(1000);
		}
	}

	switch (m_nRestoreStatus)
	{
	case e_RestoreStatus_Check:
	{
		if (g_bCraftRestoreScroll == FALSE || g_InvenInfo.GetGameMoney() < GD_ENCHANT_ITEM_MONEY_MIN)
			return Proc_Continue;

		m_pUnSealedItemForScroll = g_InvenInfo.IsInvenUniqueItemExist();
		if (m_pUnSealedItemForScroll != NULL)
		{
			XMsg(L"MakeScroll, Name:%s, ItemNo:%llX", m_pUnSealedItemForScroll->szKrName, m_pUnSealedItemForScroll->dwNo);
			m_nRestoreStatus = e_RestoreStatus_Open;
			break;
		}
		else
		{
			g_bCraftRestoreScroll = FALSE;
			return Proc_Continue;
		}
	}
	break;
	case e_RestoreStatus_Open:
	{
		if (g_Forge.GetForgeAlchemyCtrl())
		{
			XMsg(L"[Alchemy] Alchemy Control is opened");
			m_nRestoreStatus = e_RestoreStatus_Sel_Base;
			break;
		}

		XMsg(L"[Alchemy] Open Alchemy Control");
		g_Forge.OpenForge(e_ForgeOpenType_Alchemy);
		CAutoEngine::SleepEngine(6000);
	}
	break;
	case e_RestoreStatus_Sel_Base:
	{
		if (g_Forge.SetAlchemyBase() == FALSE || g_InvenInfo.GetGameMoney() < GD_ENCHANT_ITEM_MONEY_MIN)
		{
			XMsg(L"[Alchemy] Select base failed");
			m_nRestoreStatus = e_RestoreStatus_Close;
			g_bNoScrollToRestore = TRUE;
		}
		else
		{
			XMsg(L"[Alchemy] Selected base");
			m_nRestoreStatus = e_RestoreStatus_Sel_Material;
			CAutoEngine::SleepEngine(1500);
		}
	}
	break;
	case e_RestoreStatus_Sel_Material:
	{
		XMsg(L"[Alchemy] Confirm Restore Item");
		if(m_pUnSealedItemForScroll == NULL || g_Forge.SelectFirstAlchemyMaterial() == FALSE)
		{
			XMsg(L"[Alchemy] Select Material failed");
			m_nRestoreStatus = e_RestoreStatus_Close;
		}
		else
		{
			XMsg(L"[Alchemy] Select Material Success");
			m_nRestoreStatus = e_RestoreStatus_Craft;
			CAutoEngine::SleepEngine(1500);
		}
	}
	break;
	case e_RestoreStatus_Craft:
	{
		XMsg(L"[Alchemy] Exceute Craft");
		g_Forge.ExecuteAlchemyCraft();
		CAutoEngine::SleepEngine(3000);
		m_nRestoreStatus = e_RestoreStatus_Close;
	}
	break;
	case e_RestoreStatus_Close:
	{
		if (g_bCraftAllScroll && g_bNoScrollToRestore == FALSE)
		{
			m_nRestoreStatus = e_RestoreStatus_Check;
			break;
		}

		if (g_Forge.GetForgeAlchemyCtrl())
		{
			XMsg(L"[Alchemy] Close Alchemy Control");
			g_Forge.CloseForge();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Alchemy] Change state to Check");
			m_nRestoreStatus = e_RestoreStatus_Check;
			g_bCraftRestoreScroll = FALSE;
		}
	}
	break;
	default:
		break;
	}

	return Proc_Return;
}

BOOL DeleteJewel(const WCHAR* wszJewelType)
{
	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
		if (wcsstr(pItemInfo->szEnName, wszJewelType) != NULL)
		{
			XMsg(L"[DeleteJewel] Delete Jewel Item[%d]", pItemInfo->dwCount);
			g_InvenInfo.DropItemSend(pItemInfo->dwNo, pItemInfo->dwCount);
			CAutoEngine::SleepEngine(1000);
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL CAutoForge::DropCureAllPotionProc()
{
	if (g_SettingInfo.GetMajor()->bRecheckEquip == FALSE)
		return Proc_Continue;

	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 5000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();

	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
		if (wcsstr(pItemInfo->szKrName, L"萬能療傷藥") != NULL)
		{
			XMsg(L"[DeleteSheet] Delete Sheet Item[%d]", pItemInfo->dwCount);
			g_InvenInfo.DropItemSend(pItemInfo->dwNo, pItemInfo->dwCount);
			CAutoEngine::SleepEngine(1000);
			return Proc_Return;
		}
	}

	return Proc_Continue;
}
BOOL CAutoForge::DropEnchantSheetProc()
{
	if (g_SettingInfo.GetForge()->bDeleteEnchantSheet == FALSE)
		return Proc_Continue;

	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 5000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();

	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
		if (wcsstr(pItemInfo->szKrName, L"強化楓幣優惠券") != NULL)
		{
			XMsg(L"[DeleteSheet] Delete Sheet Item[%d]", pItemInfo->dwCount);
			g_InvenInfo.DropItemSend(pItemInfo->dwNo, pItemInfo->dwCount);
			CAutoEngine::SleepEngine(1000);
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL CAutoForge::DropItemProc()
{
	if (g_SettingInfo.GetItem()->bDeleteItems == FALSE)
		return Proc_Continue;

	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 20 * 1000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();

	XMsg(L"************** Del Item Count:%d", g_SettingInfo.GetAdditional()->nDelItemCount);
	for (int i = 0;i < g_SettingInfo.GetAdditional()->nDelItemCount; i++)
	{
		XMsg(L"Del ITem (%d) -> (%s)", i, g_SettingInfo.GetAdditional()->aryDelItemList[i]);
		PItemInfo pItemInfo = g_InvenInfo.GetItemByName(g_SettingInfo.GetAdditional()->aryDelItemList[i], TRUE);
		if (pItemInfo)
		{
			XMsg(L"Delete Set Item(%s)->(%d)", pItemInfo->szKrName, pItemInfo->dwCount);
			g_InvenInfo.DropItemSend(pItemInfo->dwNo, pItemInfo->dwCount);
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL CAutoForge::DropJewelProc()
{
	static QWORD dwPrevCheck = GetTickCount64();
	if (GetTickCount64() - dwPrevCheck < 30 * 1000)
		return Proc_Continue;
	dwPrevCheck = GetTickCount64();


	if (g_SettingInfo.GetMajor()->bDropJewelItems == FALSE)
		return Proc_Continue;

	if (g_SettingInfo.GetMajor()->bKeepRedJewel == FALSE)
	{
		if (DeleteJewel(L"Red_Jewel_") == Proc_Return)
			return Proc_Return;
	}

	if (g_SettingInfo.GetMajor()->bKeepBlueJewel == FALSE)
	{
		if (DeleteJewel(L"Blue_Jewel_") == Proc_Return)
			return Proc_Return;
	}

	if (g_SettingInfo.GetMajor()->bKeepGreenJewel == FALSE)
	{
		if (DeleteJewel(L"Green_Jewel_") == Proc_Return)
			return Proc_Return;
	}

	if (g_SettingInfo.GetMajor()->bKeepYellowJewel == FALSE)
	{
		if (DeleteJewel(L"Yellow_Jewel_") == Proc_Return)
			return Proc_Return;
	}

	if (g_SettingInfo.GetMajor()->bKeepPurpleJewel == FALSE)
	{
		if (DeleteJewel(L"Purple_Jewel_") == Proc_Return)
			return Proc_Return;
	}

	return Proc_Continue;
}

BOOL CAutoForge::EventDirectUpgradeProc()
{
	switch (m_nDirUpStatus)
	{
	case e_DirectUpgrade_Check:
	{
		static QWORD qwPrevCheckTick = 0;

		if (GetTickCount64() - qwPrevCheckTick < 60 * 1000)
			return Proc_Continue;

		if (g_Character.GetCurLevel() < 100)
			return Proc_Continue;

		if (g_InvenInfo.GetItemPopup())
		{
			XMsg(L"[DirectUpgrade] Use Item Poup");
			g_InvenInfo.ConfirmUseItem();
			m_nDirUpStatus = e_DirectUpgrade_Use;
			CAutoEngine::SleepEngine(1000);
			break;
		}

		PItemInfo pWScroll = g_InvenInfo.GetItemByNameEx(L"武器星力15星強化券[B]", TRUE);
		if (pWScroll)
		{
			PItemInfo pEWeapon = g_InvenInfo.GetSuitItemInfo(L"傑伊希恩日蝕鐘擺[B]");
			if (pEWeapon && pEWeapon->dwEnchantLevel < 10)
			{
				XMsg(L"[DirectUpgrade] Direct Upgrade Weapon");
				g_InvenInfo.OpenItemPopup(pWScroll);
				_SleepEngine(1000);
				break;
			}
		}

		PItemInfo pAScroll = g_InvenInfo.GetItemByNameEx(L"防具星力15星強化券[B]", TRUE);
		if (pAScroll)
		{
			PItemInfo pEArmor = g_InvenInfo.GetSuitItemInfo(L"伊克雷帝霓翎服[B]");
			if (pEArmor && pEArmor->dwEnchantLevel < 10)
			{
				XMsg(L"[DirectUpgrade] Direct Upgrade Armor");
				g_InvenInfo.OpenItemPopup(pAScroll);
				_SleepEngine(1000);
				break;
			}
		}

		qwPrevCheckTick = GetTickCount64();
		return Proc_Continue;
	}
	break;
	case e_DirectUpgrade_Use:
	{
		//if (IsNowTopWidget(L"DirectUpgrade(Clone)", L"ButtonPopupClose"))
		if (IsNowTopWidget(L"ItemSelectPopupForScroll(Clone)", L"Button_PopupClose"))
		{
			XMsg(L"[DirectUpgrade] Direct Upgrade Opened");
			m_nDirUpStatus = e_DirectUpgrade_Open;
			break;
		}
		else
		{
			XMsg(L"[DirectUpgrade] Direct Upgrade Open fail");
			m_nDirUpStatus = e_DirectUpgrade_Check;
		}
	}
	break;
	case e_DirectUpgrade_Open:
	{
		if (g_Quest.IsOpenCommonAlertPopup() == TRUE)
		{
			XMsg(L"Cofirm common alert popup");
			g_Quest.ClickCommonAlertConfirm();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_Forge.ConfirmLockedItem())
		{
			XMsg(L"Unlock item");
			break;
		}

		UINT_PTR qwCloseBtnPtr = 0;
		if (IsNowTopWidget(L"ForgeResultPopup(Clone)", L"Button_Confirm", FALSE, &qwCloseBtnPtr) == TRUE)
		{
			XMsg(L"Close forge result");
			CUIButtonTouch(qwCloseBtnPtr);
			m_nDirUpStatus = e_DirectUpgrade_Close;
			break;
		}

		UINT_PTR qwScroll = g_Forge.GetScrollCtrl();
		if (qwScroll)
		{
			XMsg(L"Scroll opened");
			UINT_PTR qwExecute = __QWORD(qwScroll + OFFSET_SCROLL_EXECUTEBTN);
			if (qwExecute)
				CUIButtonTouch(qwExecute);
		}

		UINT_PTR qwCtrlUpgrade = 0;
		if (IsNowTopWidget(L"ItemSelectPopupForScroll(Clone)", NULL, FALSE, NULL, &qwCtrlUpgrade))
		{
			// public class ItemSelectPopupForScroll : IControl
			UINT_PTR qwList = __QWORD(qwCtrlUpgrade + OFFSET_SCROLL_LIST);
			if (qwList)
			{
				int nCount = _CUIListNew_get_Count(qwList);
				XMsg(L"[DirectUpgrade] Direct Upgrade Target Count:%d", nCount);
				if (nCount > 0)
				{
					UINT_PTR qwListItem = _CUIListNew_get_ListItem(qwList, 0);
					if (qwListItem)
					{
						UINT_PTR qwButton = __QWORD(qwListItem + OFFSET_SCROLLPOPUP_CONFIRM); // public class ItemSelectPopupForScroll_ListItem : UIListItem
						if (qwButton)
						{
							XMsg(L"[DirectUpgrade] Select first one");
							CUIButtonTouch(qwButton);
							break;
						}
					}
				}
			}
		}
		/*
		UINT_PTR qwCtrlUpgrade = 0;
		if (IsNowTopWidget(L"DirectUpgrade(Clone)", NULL, FALSE, NULL, &qwCtrlUpgrade))
		{
			UINT_PTR qwConfirmPopup = __QWORD(qwCtrlUpgrade + 0xD0); // public DirectUpgradeSelectItem DirectUpgradeConfirm;
			if (qwConfirmPopup && GetGameCtrlActiveHierarchy(qwConfirmPopup))
			{
				UINT_PTR qwConfirmBtn = __QWORD(qwConfirmPopup + 0x38); // public CUIButton BtnConfirm; -> public class DirectUpgradeConfirm : MonoBehaviour
				if (qwConfirmBtn)
				{
					XMsg(L"[DirectUpgrade] Confirm Direct Upgrade");
					CUIButtonTouch(qwConfirmBtn);
					return Proc_Return;
				}
			}

			UINT_PTR qwResultPopup = __QWORD(qwCtrlUpgrade + 0xD8); // public DirectUpgradeResult DirectUpgradeResult;
			if (qwResultPopup && GetGameCtrlActiveHierarchy(qwResultPopup))
			{
				UINT_PTR qwConfirmBtn = __QWORD(qwResultPopup + 0x38); // public CUIButton BtnConfirm; -> public class DirectUpgradeResult : MonoBehaviour
				if (qwConfirmBtn)
				{
					XMsg(L"[DirectUpgrade] Confirm Result");
					CUIButtonTouch(qwConfirmBtn);
					return Proc_Return;
				}
			}

			UINT_PTR qwSelectPopup = __QWORD(qwCtrlUpgrade + 0xC8); // public DirectUpgradeSelectItem DirectUpgradeSelectItem;
			if (qwSelectPopup && GetGameCtrlActiveHierarchy(qwSelectPopup))
			{
				UINT_PTR qwList = __QWORD(qwSelectPopup + 0x28);
				if (qwList)
				{
					int nCount = _CUIListNew_get_Count(qwList);
					XMsg(L"[DirectUpgrade] Direct Upgrade Target Count:%d", nCount);
					if (nCount > 0)
					{
						UINT_PTR qwListItem = _CUIListNew_get_ListItem(qwList, 0);
						if (qwListItem)
						{
							UINT_PTR qwButton = __QWORD(qwListItem + 0x48); // public class DirectUpgradeListItem : UIListItem
							if (qwButton)
							{
								XMsg(L"[DirectUpgrade] Select first one");
								CUIButtonTouch(qwButton);
							}
						}
					}
				}
			}
		}
		else
		{
			XMsg(L"[DirectUpgrade] DirectUpgrade Popup closed");
			m_nDirUpStatus = e_DirectUpgrade_Close;
		}*/
	}
	break;
	case e_DirectUpgrade_Close:
	{
		if (g_Forge.IsOpenForge())
		{
			XMsg(L"[DirectUpgrade] Close Forge");
			g_Forge.CloseForge();
			break;
		}

		if (g_InvenInfo.IsOpenBag())
		{
			XMsg(L"[DirectUpgrade] Close Bag");
			g_InvenInfo.CloseBag();
			break;
		}

		m_nDirUpStatus = e_DirectUpgrade_Check;
	}
	break;
	}


	return Proc_Return;
}

BOOL CAutoForge::OnStarforceLvUpProc()
{
	static E_StarforceState s_nState = e_SFLV_None;
	static UINT_PTR s_qwHyperItem = 0;
	static QWORD s_qwPrevCheck = 0;
	static int s_nTryCnt = 0;

	switch (s_nState)
	{
	case e_SFLV_None:
	{
		if (g_SettingInfo.GetForge()->bUpgradeStarforce == FALSE || 
			g_InvenInfo.GetGameMoneyBonus() < g_SettingInfo.GetForge()->dwUpgradeStartMoney * 10000)
		{
			return Proc_Continue;
		}

		if (g_Character.GetCurLevel() < 141)
			return Proc_Continue;

		if (GetTickCount64() - s_qwPrevCheck < 60 * 1000)
			return Proc_Continue;

		if (g_Forge.IsHyperStatOpened() == FALSE)
		{
			XMsg(L"[Starforce] Open Hyper Stat");
			g_Forge.OpenHyperStat();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		s_qwHyperItem = g_Forge.GetStarforceLvUpItem();
		if (s_qwHyperItem != 0)
		{
			XMsg(L"[Starforce] Found Starforce LvUp item");
			s_nState = e_SFLV_Decide;
		}
		else
		{
			XMsg(L"[Starforce] Not Found Starforce LvUp item");
			s_nState = e_SFLV_Close;
			break;
		}
		break;
	}
	case e_SFLV_Decide:
	{
		// open popup
		if (g_Forge.IsOpenLvUpPopup() == FALSE)
		{
			XMsg(L"[Starforce] Open LvUp popup");
			g_Forge.OpenLvUpPopup(s_qwHyperItem);
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			XMsg(L"[Starforce] LvUp popup is opened");
			s_nState = e_SFLV_CheckCost;
			s_nTryCnt = 0;
		}
		break;
	}
	case e_SFLV_CheckCost:
	{
		__int64 nCost = g_Forge.GetLvUpCost();
		__int64 nMoney = g_InvenInfo.GetGameMoneyBonus();
		XMsg(L"[Starforce] LvUp cost:%lld, Money:%lld", nCost, nMoney);

		/*if (nCost <= 0)
		{
			XMsg(L"[Starforce] invalid LvUp cost, close popup");
			// close hyperstat as well
			s_nState = e_SFLV_Close;
			break;
		}*/

		// Not enough money: close popup and finish
		if (nCost > nMoney)
		{
			XMsg(L"[Starforce] Not enough cost for LvUp");
			// close hyperstat as well
			s_nState = e_SFLV_Close;
			break;
		}

		if (nMoney < g_SettingInfo.GetForge()->dwUpgradeStartMoney * 10000)
		{
			XMsg(L"[Starforce] Not enough bonus money for LvUp");
			s_nState = e_SFLV_Close;
			break;
		}

		XMsg(L"[Starforce] Confirming LvUp");

		if (s_nTryCnt >= 5)
		{
			s_nState = e_SFLV_Close;
			break;
		}

		g_Forge.ConfirmLvUpHyper();
		s_nTryCnt++;
		CAutoEngine::SleepEngine(4000);
		break;
	}
	case e_SFLV_Close:
	{
		if (g_Forge.IsOpenLvUpPopup())
		{
			XMsg(L"[Starforce] Closing LvUp popup");
			g_Forge.CloseLvUpHyper();
			CAutoEngine::SleepEngine(500);
			break;
		}

		if (g_Forge.IsHyperStatOpened())
		{
			XMsg(L"[Starforce] Closing Hyper State");
			g_Forge.CloseHyperStat();
			CAutoEngine::SleepEngine(500);
			break;
		}

		s_nState = e_SFLV_Finish;
		break;
	}
	case e_SFLV_Finish:
	{
		s_qwHyperItem = 0;
		s_nState = e_SFLV_None;
		s_qwPrevCheck = GetTickCount64();
		break;
	}
	default:
		s_nState = e_SFLV_None;
		break;
	}

	return Proc_Return;
}