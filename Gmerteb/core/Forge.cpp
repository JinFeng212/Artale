#include "stdafx.h"
#include "Forge.h"
#include "general.h"
#include "core.h"
#include "../data/data.h"

CForge g_Forge;

CForge::CForge()
{
}

CForge::~CForge()
{
}

BOOL CForge::IsOpenForge()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwForgePopupCtrl = GetForgePopupControl();
	if (dwForgePopupCtrl != 0)
	{
		bOpen = TRUE;
	}

	return bOpen;
}

UINT_PTR CForge::GetForgeLevelupCtrl()
{
	UINT_PTR dwLevelupControl = 0;

	UINT_PTR dwForgeField = GetForgePopupField();
	if (dwForgeField != 0)
	{
		UINT_PTR dwLevelUp = __QWORD(dwForgeField + OFFSET_FORGEPOPUP_LEVELUP);
		if (dwLevelUp != 0)
			dwLevelupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LEVEL_UP_GET_CONTROL), dwLevelUp);
	}

	return dwLevelupControl;
}

void CForge::OpenForge(E_ForgeOpenType nOpenType)
{
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_FORGE_OPEN), nOpenType, 0, 0, 0);
}

UINT_PTR GetEnchantHandle()
{
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_FORGE_GET_STRATGE), 3, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_FORGE_STRATEGY_ENCHANT)));
}

void CForge::CloseForge()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FORGE_CLOSE));
}

void CForge::RegistBaseItem(UINT_PTR dwItemPtr)
{
	if (dwItemPtr != 0)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FORGE_REGIST_BASE_ITEM), dwItemPtr);
	}
}

void CForge::EnchantCaptureBase(UINT_PTR dwItemPtr)
{
	UINT_PTR dwEnchant = GetEnchantHandle();
	if (dwEnchant)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_CAPTURE_BASE), dwEnchant, dwItemPtr);
	}
}

BOOL CForge::IsLevelupAvailableItem(UINT_PTR dwItemPtr)
{
	BOOL bRegistable = FALSE;

#if 0
	DWORD dwForgeField = GetForgePopupField();
	if (dwForgeField != 0)
	{
		DWORD dwAStrategy = __DWORD(dwForgeField + OFFSET_FORGEPOPUP_LEVELUP);	// public class ForgePopup : AObjectControl
		if (dwAStrategy != 0)
		{
			bRegistable = CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_LEVEL_UP_IS_AVAILABLE_ITEM), dwAStrategy, dwItemPtr, 1, 0, 1);
		}
	}
#else
	bRegistable = TRUE;
#endif

	return bRegistable;
}

BOOL CForge::IsLevelupAvailable(PItemInfo pItemInfo)
{
	BOOL bAvailable = TRUE;
	if (wcsstr(pItemInfo->szEnName, (WCHAR*)L"Cash_Cap_") != NULL && wcsstr(pItemInfo->szEnName, (WCHAR*)L"_Zakum_Helmet") != NULL)
		bAvailable = FALSE;
	return bAvailable;
}

BOOL CForge::IsComposeAvailableItem(UINT_PTR dwPtr)
{
	BOOL bAvailableItem = FALSE;
	UINT_PTR dwEquip = g_InvenInfo.GetItemEquipment(dwPtr);
	DWORD dwIsLocked = 0;
	if (dwEquip)
	{
		dwIsLocked = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_IS_LOCKED), dwEquip);
		if (dwIsLocked >= 1) return FALSE;
	}
	else
		return FALSE;

	bAvailableItem = (BOOL)(CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMPOSE_IS_AVAILABLE_ITEM), dwIsLocked, dwPtr, 0, 1) & 0xFF);

	return bAvailableItem;
}

/*
BOOL CForge::RegistComposeMaterialItem(DWORD dwItemPtr)
{
	BOOL bRegist = FALSE;

	DWORD dwForgeField = GetForgePopupField();
	if (dwForgeField != 0)
	{
		DWORD dwAStrategy = __DWORD(dwForgeField + OFFSET_FORGEPOPUP_COMPOSE);
		if (dwAStrategy != 0)
		{
			bRegist = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMPOSE_CAPTURE_MATERIAL), dwAStrategy, dwItemPtr);
		}
	}

	return bRegist;
}*/

void CForge::ComposeItemSend(QWORD qwBaseItemNo, QWORD qwMaterialItemNo)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMPOSE_SEND), qwBaseItemNo, qwMaterialItemNo);
}

BOOL CForge::RegistMaterialItem(UINT_PTR dwItemPtr, DWORD dwCount)
{
	BOOL bRegist = FALSE;

	UINT_PTR dwForgeField = GetForgePopupField();
	if (dwForgeField != 0)
	{
		UINT_PTR dwAStrategy = __QWORD(dwForgeField + OFFSET_FORGEPOPUP_LEVELUP);	// public class ForgePopup : AObjectControl
		if (dwAStrategy != 0)
		{
			bRegist = (BOOL)(CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_LEVEL_UP_CAPTURE_MATERIAL), dwAStrategy, dwItemPtr, 0, 0) & 0xFF);
		}
	}

	return bRegist;
}

BOOL CForge::IsAbrasiveCountPopupOpened()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwLevelUpCtrl = GetForgeLevelupCtrl();
	if (dwLevelUpCtrl)
	{
		UINT_PTR dwAbrasiveCountPopup = __QWORD(dwLevelUpCtrl + OFFSET_ABASIVE_COUNT_POPUP);
		if (dwAbrasiveCountPopup)
			bOpen = GetGameCtrlActiveHierarchy(dwAbrasiveCountPopup);
	}

	return bOpen;
}

void CForge::IncreaseMaxAbrasive()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ABRASIVE_INCREASE_MAX_ONUP));
}

void CForge::ConfirmAbrasiveCountPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ABRASIVE_POPUP_CONFIRM));
}

UINT_PTR CForge::GetLevelupBaseItem()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LEVEL_UP_GET_BASE_ITEM));
}

void CForge::LevelupExecute(UINT_PTR dwItemPtr)
{
#if 0
	UINT_PTR dwForgeField = GetForgePopupField();
	if (dwForgeField != 0)
	{
		UINT_PTR dwAStrategy = __QWORD(dwForgeField + OFFSET_FORGEPOPUP_LEVELUP);	// public class ForgePopup : AObjectControl
		if (dwAStrategy != 0)
		{
			CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_LEVEL_UP_EXECUTE), dwAStrategy, 1, 0);
		}
	}
#else
	UINT_PTR dwLevelupCtrl = GetForgeLevelupCtrl();
	if (dwLevelupCtrl)
	{
		// Level-up execute button is at offset 0x140 from the level-up control
		UINT_PTR dwBtn = __QWORD(dwLevelupCtrl + OFFSET_LEVELUP_EXECUTE);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
#endif
}

BOOL CForge::IsOpenLevelupResult()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwLevelupControl = GetForgeLevelupCtrl();
	if (dwLevelupControl != 0)
	{
		UINT_PTR dwResultPopup = __QWORD(dwLevelupControl + OFFSET_FORGERESULT_POPUP);	// public class LevelUp : IControl
		if (dwResultPopup != 0)
		{
			bOpen = GetGameCtrlActiveHierarchy(dwResultPopup);
		}
	}

	return bOpen;
}

void CForge::CloseLevelupResult()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_LEVEL_UP_RESULT));
}

void CForge::RankingUp(QWORD dwItemNo)
{
	if (dwItemNo != 0)
	{
		CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_GROW_UP_SEND), dwItemNo, 0, 0, 0);
	}
}

void CForge::Enhance(QWORD dwItemNo)
{
	/*if (dwItemNo != 0)
	{
		Func_Ret_D_Param_QDDDDDDDDDDDDDDD fnUpgradeSend = (Func_Ret_D_Param_QDDDDDDDDDDDDDDD)Ida2Real_MemoryAddr(ADDR_FUNC_UPGRADE_ITEM_SEND);
		fnUpgradeSend(dwItemNo, 1, 0, 0, 0, 0x874, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	}*/
}

UINT_PTR CForge::GetForgePopupField()
{
	return __Field(ADDR_FUNC_FIELD_GET_FORGE_POPUP);
}

UINT_PTR CForge::GetForgePopupControl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwForgeField = GetForgePopupField();
	if (dwForgeField)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FORGEPOPUP_GET_CONTROL), dwForgeField);
	return dwCtrl;
}

void CForge::StopMiniGame()
{
	BYTE aryParam[64] = { 0, };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STOP_ENCHANT_MINIGAME_ON_UP), (UINT_PTR)aryParam);	// StopEnchantMiniGame_OnUp_m339415463
}

UINT_PTR CForge::GetEnchantCtrl()
{
	UINT_PTR dwEnchantCtrl = 0;
	UINT_PTR dwForgePopup = g_Forge.GetForgePopupField();
	if (dwForgePopup)
	{
		UINT_PTR dwEnchant = __QWORD(dwForgePopup + OFFSET_FORGEPOPUP_ENCHANT);	// public class ForgePopup : AObjectControl, Enchant
		if (dwEnchant)
			dwEnchantCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_GET_CONTROL), dwEnchant);	// Enchant_get_Control_m700735410
	}
	return dwEnchantCtrl;
}

UINT_PTR CForge::GetScrollCtrl()
{
	UINT_PTR dwEnchantCtrl = 0;
	UINT_PTR dwForgePopup = g_Forge.GetForgePopupField();
	if (dwForgePopup)
	{
		UINT_PTR dwEnchant = __QWORD(dwForgePopup + OFFSET_FORGEPOPUP_SCROLL);
		if (dwEnchant)
			dwEnchantCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SCROLL_GET_CONTROL), dwEnchant);
	}
	return dwEnchantCtrl;
}

BOOL CForge::IsEnchantableState()
{
	BOOL bEnchantable = FALSE;
	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwEnchantBtn = __QWORD(dwEnchantCtrl + OFFSET_ENCHANT_BUTTON);
		if (dwEnchantBtn)
			bEnchantable = CUIButton_Is_Active(dwEnchantBtn);
	}
	return bEnchantable;
}

BOOL CForge::IsUpgradeMiniGamePopupVisible()
{
	BOOL bVisible = FALSE;

	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwResultPopup = __QWORD(dwEnchantCtrl + OFFSET_UPGRADE_MINIGAME_POPUP);
		if (dwResultPopup)
		{
			UINT_PTR dwGameObject = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwResultPopup, 0);
			if (dwGameObject)
			{
				bVisible = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_ACTIVE_IN_HIERARCHY), dwGameObject) & 0xFF);
			}
		}
	}

	return bVisible;
}

BOOL CForge::IsUpgradeResultPopupVisible()
{
	BOOL bVisible = FALSE;

	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwResultPopup = __QWORD(dwEnchantCtrl + OFFSET_UPGRADE_RESULT_POPUP);	// public class Enchant : IControl, UpgradeResultPopup
		if (dwResultPopup)
		{
			UINT_PTR dwGameObject = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwResultPopup, 0);
			if (dwGameObject)
			{
				bVisible = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_ACTIVE_IN_HIERARCHY), dwGameObject) & 0xFF);
			}
		}
	}
	return bVisible;
}

void CForge::EnchantSelectedItem()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_ENCHANT_ASK));
}

UINT_PTR CForge::GetEnchantSelectedItem()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_GET_SELECTED_ITEM));
}

void CForge::SetEnchantSelectedItem(UINT_PTR dwItemPtr)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_SET_SELECTED_ITEM), dwItemPtr);
}

void CForge::CloseUpgradeResultPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_UPGRADE_RESULT_POPUP));
}

BOOL CForge::IsAvailableEnchantItem(UINT_PTR dwItemPtr)
{
	return (BOOL)(CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_IS_AVAILABLE_ENCHANT_ITEM), 0, dwItemPtr) & 0xFF);
}

UINT_PTR CForge::GetRegistBase()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BASEITEM));
}

UINT_PTR CForge::ReleaseLevelupBaseItem()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_RELEASE_LEVELUP_BASE_ITEM));
}

BOOL CForge::IsNeedOpenWarningPopup()
{
	BOOL bIsNeed = FALSE;
	UINT_PTR dwEnchant = GetEnchantHandle();
	if(dwEnchant)
		bIsNeed = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_NEED_WARNING_POPUP), dwEnchant) & 0xFF);

	return bIsNeed;
}

BOOL CForge::AcceptAskScrollPopup()
{
	return (BOOL)(CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ENCHANT_CLOSE_ACCEPT_ASK_SCROLLPOPUP)) & 0xFF);
}

PItemInfo CForge::GetDirectUpgradeSheet(PItemInfo& pEquipInfo)
{
	PItemInfo pSheetInfo = NULL;
	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
		if (pItemInfo)
		{
			if (wcsstr(pItemInfo->szEnName, (WCHAR*)L"Goldapple_DirectUpgradeLevel") != NULL)
			{
				XMsg(L"[DirectUpgradeSheet] Direct Upgrade Sheet found!");
				pSheetInfo = pItemInfo;
				break;
			}
		}
	}

	if (pSheetInfo)
	{
		int nStarLevel = 100;
		PItemInfo pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_WEAPON_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAP_EQUIP_NAME);
		if (pSuitItemInfo == NULL)
			pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_HAT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_GLOVES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CLOTHES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_PANTS_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOULDER_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_SHOES_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_BELT_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}

		pSuitItemInfo = g_InvenInfo.GetEquipedItemInfo((WCHAR*)GD_STR_CAPE_EQUIP_NAME);
		if (pSuitItemInfo && pSuitItemInfo->dwGrade >= e_Equip_Epic && pSuitItemInfo->bSealed == FALSE && (int)pSuitItemInfo->dwEnchantLevel < nStarLevel && pSuitItemInfo->dwEnchantLevel < pSuitItemInfo->dwEnchantMaxLevel)
		{
			pEquipInfo = pSuitItemInfo;
			nStarLevel = pSuitItemInfo->dwEnchantLevel;
		}
	}

	return pSheetInfo;
}

void CForge::UpgradeItemWithDirectSheet(QWORD qwDirectSheetNo, QWORD qwTargetItemNo)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_USE_DIRECT_UPGRADE_SEND), qwDirectSheetNo, qwTargetItemNo);
}

BOOL CForge::IsOpenDirectUpgradePopup()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_DIRECT_UPGRADE_POPUP);
}

void CForge::OpenDirectUpgradePopup(UINT_PTR dwItemPtr)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_DIRECT_UPGRADE_POPUP), dwItemPtr);
}

void CForge::SetDirectUpgradeTargetItem(UINT_PTR dwItemPtr)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DIRECT_POPUP_SET_TARGET_ITEM), dwItemPtr);
}

void CForge::ConfirmDirectUpgrade()
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DIRECT_UPGRADE_CONFIRM), 0, 0);
}

BOOL CForge::IsLevelupMaxLevel()
{
	BOOL bRet = TRUE;

	UINT_PTR dwCtrl = GetForgeLevelupCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwExperience = __QWORD(dwCtrl + OFFSET_LEVELUP_STATUS + 8);
		if (dwExperience)
		{
			UINT_PTR dwStatus = __QWORD(dwExperience + 0x28);
			WCHAR wszStatus[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwStatus, wszStatus);
			XMsg(L"Material Status:[%s]", wszStatus);
			if (wcscmp(wszStatus, L"100.00%") == 0)
				return TRUE;
		}
		UINT_PTR dwLevelStatus = __QWORD(dwCtrl + OFFSET_LEVELUP_STATUS);
		if (dwLevelStatus)
		{
			WCHAR wszLevelupStatus[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwLevelStatus, wszLevelupStatus);
			XMsg(L"LevelStatus:[%s]", wszLevelupStatus);
			if (wszLevelupStatus[0])
			{
				int nCurLevel = 0, nMaxLevel = 0;
				wscanf(wszLevelupStatus, "Lv.%d / %d", &nCurLevel, &nMaxLevel);
				XMsg(L"Level Status:%d/%d", nCurLevel, nMaxLevel);
				if (nCurLevel > 0 && nMaxLevel > 0 && nCurLevel < nMaxLevel)
					bRet = FALSE;
			}
		}
	}

	return bRet;
}

BOOL CForge::IsLevelupBtnEnabled()
{
	BOOL bEnabled = FALSE;

	UINT_PTR dwCtrl = GetForgeLevelupCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_LEVELUP_EXECUTE);
		if (dwBtn)
			bEnabled = CUIButton_Is_Active(dwBtn);
	}

	return bEnabled;
}

int CForge::GetLevelupRequireMeso()
{
	int nRet = 0;

	UINT_PTR dwCtrl = GetForgeLevelupCtrl();
	if (dwCtrl)
		nRet = (int)__QWORD(dwCtrl + OFFSET_LEVELUP_MESO);

	return nRet;
}

BOOL CForge::IsMesoDiscountAvailable()
{
	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwSale = __QWORD(dwEnchantCtrl + OFFSET_ENCHANT_SALE);
		if (dwSale)
		{
			UINT_PTR dwSaleCnt = __QWORD(dwSale + OFFSET_ENCHANT_SALE_DISCOUNT);
			WCHAR wszSaleSheetCnt[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwSaleCnt, wszSaleSheetCnt);
			int nCnt = wcstoul(wszSaleSheetCnt, NULL, 10);
			if (nCnt > 0)
				return TRUE;
		}
	}

	return FALSE;
}

BOOL CForge::IsMesoDiscountChecked()
{
	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwSale = __QWORD(dwEnchantCtrl + OFFSET_ENCHANT_SALE);
		if (dwSale)
		{
			UINT_PTR dwButton = __QWORD(dwSale + OFFSET_ENCHANT_SALE_DISCOUNT - 0x10);
			if (dwButton)
			{
				if (CUIButton_Is_Active(dwButton))
					return TRUE;
				else
					CUIButtonTouch(dwButton);
			}
		}
	}

	return FALSE;
}

///////////////////////// Alchemy /////////////////////////

UINT_PTR CForge::GetForgeAlchemy()
{
	UINT_PTR dwAlchemy = 0;
	UINT_PTR dwForgePopup = GetForgePopupField();
	if (dwForgePopup)
		dwAlchemy = __QWORD(dwForgePopup + OFFSET_FORGE_ALCHEMY);

	return dwAlchemy;
}

UINT_PTR CForge::GetForgeAlchemyCtrl()
{
	UINT_PTR dwAlchemyCtrl = 0;

	UINT_PTR dwAlchemy = GetForgeAlchemy();
	if (dwAlchemy != 0)
		dwAlchemyCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ALCHEMY_GET_CONTROL), dwAlchemy);

	return dwAlchemyCtrl;
}

UINT_PTR CForge::GetFirstSealedItem()
{
	UINT_PTR dwItem = 0;
	UINT_PTR dwAlchemy = GetCommonItemUsePopup();
	if (dwAlchemy)
	{
		UINT_PTR dwItemList = __QWORD(dwAlchemy + OFFSET_SEL_ITEMLIST);
		if (dwItemList)
		{
			int nCount = List_Get_Count(dwItemList);
			if (nCount == 0)
				return 0;
			dwItem = List_Get_Item(dwItemList, 0);
		}
	}

	return dwItem;
}

BOOL CForge::SelectFirstSealedItem()
{
	UINT_PTR dwItem = GetFirstSealedItem();
	if (dwItem)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ALCHEMY_SELECT_ITEM), dwItem);
		return TRUE;
	}

	return FALSE;
}

BOOL CForge::ConfirmAlchemyPopup()
{
	UINT_PTR dwAlchemyCtrl = GetCommonItemUsePopupCtrl();
	DEBUG_PRINT(dwAlchemyCtrl);
	if (dwAlchemyCtrl)
	{
		UINT_PTR dwConfirmPopup = __QWORD(dwAlchemyCtrl + OFFSET_CIUC_CONFIRM);
		DEBUG_PRINT(dwConfirmPopup);
		if (dwConfirmPopup)
		{
			UINT_PTR dwConfirmBtn = __QWORD(dwConfirmPopup + OFFSET_ITEMUSE_CONFIRMBTN);
			DEBUG_PRINT(dwConfirmBtn);
			if (dwConfirmBtn)
			{
				BOOL bActive = CUIButton_Is_Active(dwConfirmBtn);
				XMsg(L"Active:%d", bActive);
				if (bActive)
				{
					CUIButtonTouch(dwConfirmBtn);
					return TRUE;
				}
			}
		}
	}

	return FALSE;
}

void CForge::CloseCommonItemUse()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_COMMONITEMUSE), 0);
}

BOOL CForge::SetAlchemyBase()
{
	UINT_PTR dwSortedList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEMLIST_GETLIST), 0);
	if (dwSortedList)
	{
		UINT_PTR dwList = __QWORD(dwSortedList + 0x10);
		if (dwList)
		{
			int nCount = List_Get_Count(dwList);
			if (nCount > 0)
			{
				UINT_PTR dwItem = List_Get_Item(dwList, 0);
				if (dwItem)
				{
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FORGE_REGIST_BASE_ITEM), dwItem);
					return TRUE;
				}
			}
		}
	}

	return FALSE;
}

BOOL CForge::SelectFirstAlchemyMaterial()
{
	UINT_PTR dwCtrl = g_Forge.GetForgePopupControl();
	if (dwCtrl)
	{
		int nItemIdx = 0;
		do
		{
			UINT_PTR dwForgeItemSlot = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_FORGE_ITEMSLOT), dwCtrl, nItemIdx);
			if (dwForgeItemSlot == 0)
				break;
			UINT_PTR qwItemSlot = __QWORD(dwForgeItemSlot + OFFSET_FORGEITEM_SLOT);
			if (qwItemSlot != 0)
			{
				UINT_PTR qwItem = __QWORD(qwItemSlot + OFFSET_UIITEMSLOT_FEATURE);
				if (qwItem == 0)
					break;
				PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByPtr(qwItem);
				if (pItemInfo && g_InvenInfo.IsAvailableScrollMaterial(pItemInfo))
				{
					CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_FORGE_ITEMSLOT), dwForgeItemSlot, nItemIdx);
					return TRUE;
				}
			}
			/*int nEnchantLv = 0;
			int nLevel = g_InvenInfo.GetItemLevelInfo(qwItem, nEnchantLv);
			XMsg(L"Index:%d, Level:%d, EnchantLv:%d", nItemIdx, nLevel, nEnchantLv);
			if (nLevel == 1 && nEnchantLv == 0)
			{
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_FORGE_ITEMSLOT), dwForgeItemSlot, nItemIdx);
				return TRUE;
			}*/
			nItemIdx++;
		} while (TRUE);
	}

	return FALSE;
}

void CForge::ExecuteAlchemyCraft()
{
	UINT_PTR dwCtrl = g_Forge.GetForgeAlchemyCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwButton = __QWORD(dwCtrl + OFFSET_ALCHEMY_EXCEUTE);
		if (dwButton)
			CUIButtonTouch(dwButton);
	}
}

BOOL CForge::ConfirmLockedItem()
{
	UINT_PTR dwEquipLockSet = __Field(ADDR_FUNC_GET_EQUIP_LOCK_POPUP);
	if (dwEquipLockSet)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EQUIPLOCK_CTRL), dwEquipLockSet);
		if (dwCtrl)
		{
			UINT_PTR dwButton = __QWORD(dwCtrl + OFFSET_EQUIPLOCK_CONFIRM);
			if (dwButton && GetGameCtrlActiveHierarchy(dwButton))
			{
				CUIButtonTouch(dwButton);
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOL CForge::SetUseStarCatch(BOOL bSet)
{
	UINT_PTR dwEnchantCtrl = GetEnchantCtrl();
	if (dwEnchantCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwEnchantCtrl + OFFSET_STAR_CATCH);
		if (dwBtn)
		{
			BOOL bActive = CUIButton_Is_Active(dwBtn);
			if (bActive == bSet)
				return TRUE;
			CUIButtonTouch(dwBtn);
		}
	}

	return FALSE;
}


UINT_PTR CForge::GetCommonItemUsePopup()
{
	return __Field(ADDR_FUNC_GET_COMMON_ITEMUSE_POPUP);
}

UINT_PTR CForge::GetCommonItemUsePopupCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwCommonItemUse = __Field(ADDR_FUNC_GET_COMMON_ITEMUSE_POPUP);
	if (dwCommonItemUse)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMMON_ITEMUSE_GET_CONTROL), dwCommonItemUse);

	return dwCtrl;
}

UINT_PTR CForge::GetMesoSaleScrollPopup()
{
	UINT_PTR dwCtrl = 0;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_RECOMMEND_MESOSALE_OBJECT));
	UINT_PTR dwDD = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_RECOMMEND_MESOSALE_OBJECT));
	if (dwDD)
	{
		UINT_PTR dwObj = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwDD);
		if (dwObj)
		{
			dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MESOSALE_CTRL), dwObj);
		}
	}

	return dwCtrl;
}

void CForge::UseMesoSaleScroll()
{
	UINT_PTR dwCtrl = GetMesoSaleScrollPopup();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_BTN_MESOSALE);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}

void CForge::CheckDoNotShowAgain()
{
	UINT_PTR dwCtrl = GetMesoSaleScrollPopup();
	if (dwCtrl)
	{
		UINT_PTR dwCheckBox = __QWORD(dwCtrl + OFFSET_DONOT_SHOWAGIAN);
		if (dwCheckBox)
		{
			UINT_PTR dwBtn = __QWORD(dwCheckBox + 0x20); // public class CUICheckBox : MonoBehaviour // NeedMakeOffset
			if (dwBtn)
				CUIButtonTouch(dwBtn);
		}
	}
}

void CForge::DirectUpgradeItem(QWORD qwScrollID, QWORD qwTargetItemID)
{
	CallParam2Func(Ida2Real_MemoryAddr(0x5478100), qwScrollID, qwTargetItemID); // 5463 ver
}

UINT_PTR CForge::GetStarforceLvUpItem()
{
	UINT_PTR qwHyperListItem = 0;
	UINT_PTR qwHyperStat = __Field(ADDR_FUNC_GET_HYPERSTATE_FIELD);
	if (qwHyperStat)
	{
		UINT_PTR qwHyperCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_HYPERSTAE_CTRL), qwHyperStat);
		if (qwHyperCtrl)
		{
			UINT_PTR qwFlex = __QWORD(qwHyperCtrl + OFFSET_SKILLLIST_FLEX);
			if (qwFlex)
			{
				int nCount = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUILIST_BASE_GET_COUNT), qwFlex);
				for (int i = 0; i < nCount; i++)
				{
					UINT_PTR qwValue = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUILISTBASE_GET_ITEM), qwFlex, i);
					if (qwValue)
					{
						UINT_PTR qwHyperItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMPONENT_ITEM), qwValue, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_COMPONENT_OBJECT)));
						if (qwHyperItem == 0) continue;
						UINT_PTR qwText = __QWORD(qwHyperItem + OFFSET_HYPERSKILL_NAME);
						if (qwText)
						{
							WCHAR wszText[MEDIUM_STRING_LEN] = { 0, };
							_CUIText_GetText(qwText, wszText);
							XMsg(L"Text:%s", wszText);
							if (wcsstr(wszText, L"星力增加") != NULL)
							//if (wcsstr(wszText, L"物理傷害") != NULL)
							{
								qwHyperListItem = qwHyperItem;
								break;
							}
						}
					}
				}
			}
		}
	}

	return qwHyperListItem;
}

void CForge::OpenLvUpPopup(UINT_PTR qwHyperItem)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_STAR_LVUP_POPUP), qwHyperItem);
}

BOOL CForge::IsOpenLvUpPopup()
{
	return IsNowTopWidget(L"LvUpPopup_Global(Clone)", L"Btn_Cancel");
}

__int64 CForge::GetLvUpCost()
{
	__int64 nCost = 0;
	UINT_PTR qwCtrl = 0;
	if (IsNowTopWidget(L"LvUpPopup_Global(Clone)", L"Btn_Cancel", FALSE, NULL, &qwCtrl))
	{
		nCost = __QWORD(qwCtrl + OFFSET_LVUPCURRENT_MESO);
	}

	return nCost;
}

void CForge::ConfirmLvUpHyper()
{
	UINT_PTR qwCtrl = 0;
	if (IsNowTopWidget(L"LvUpPopup_Global(Clone)", L"Btn_Cancel", FALSE, NULL, &qwCtrl))
	{
		UINT_PTR qwConfirmBtn = __QWORD(qwCtrl + OFFSET_LVUP_CONFIRM);
		if (qwConfirmBtn)
			CUIButtonTouch(qwConfirmBtn);
	}
}

void CForge::CloseLvUpHyper()
{
	UINT_PTR qwClose = 0;
	if (IsNowTopWidget(L"LvUpPopup_Global(Clone)", L"Btn_Cancel", FALSE, &qwClose))
	{
		CUIButtonTouch(qwClose);
	}
}

void CForge::OpenHyperStat()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_HYPER_STAT_POPUP), 0);
}

BOOL CForge::IsHyperStatOpened()
{
	return IsNowTopWidget(L"HyperStat(Clone)", L"CloseButton");
}

void CForge::CloseHyperStat()
{
	UINT_PTR qwClose = 0;
	if (IsNowTopWidget(L"HyperStat(Clone)", L"CloseButton", FALSE, &qwClose))
		CUIButtonTouch(qwClose);
}

BOOL CForge::SelectForgeItemSlot(QWORD qwItemID)
{
	UINT_PTR dwCtrl = g_Forge.GetForgePopupControl();
	if (dwCtrl)
	{
		int nItemIdx = 0;
		do
		{
			UINT_PTR dwForgeItemSlot = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_FORGE_ITEMSLOT), dwCtrl, nItemIdx);
			if (dwForgeItemSlot == 0)
				break;
			UINT_PTR qwItemSlot = __QWORD(dwForgeItemSlot + OFFSET_FORGEITEM_SLOT);
			if (qwItemSlot != 0)
			{
				UINT_PTR qwItem = __QWORD(qwItemSlot + OFFSET_UIITEMSLOT_FEATURE);
				if (qwItem == 0)
					break;
				PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByPtr(qwItem);
				if (pItemInfo == NULL) continue;
				if (pItemInfo->dwNo != qwItemID) continue;
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_FORGE_ITEMSLOT), dwForgeItemSlot, nItemIdx);
				return TRUE;
			}
			nItemIdx++;
		} while (TRUE);
	}

	return FALSE;
}

UINT_PTR CForge::GetComposeBaseItem()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMPOSE_BASE_ITEM));
}

UINT_PTR CForge::GetComposeMaterialItem()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMPOSE_MAT_ITEM));
}

BOOL CForge::ComposeItemExecute()
{
	UINT_PTR dwForgePopup = GetForgePopupField();
	if (dwForgePopup)
	{
		UINT_PTR dwCompose = __QWORD(dwForgePopup + OFFSET_FORGE_COMPOSE);
		if (dwCompose)
		{
			UINT_PTR qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMPOSE_CTRL), dwCompose);
			if (qwCtrl)
			{
				UINT_PTR qwExecuteBtn = __QWORD(qwCtrl + OFFSET_COMPOSE_EXECUTEBTN);
				if (qwExecuteBtn && CUIButton_Is_Active(qwExecuteBtn))
				{
					CUIButtonTouch(qwExecuteBtn);
					return TRUE;
				}
			}
		}
	}

	return FALSE;
}

BOOL CForge::CloseComposeResult()
{
	UINT_PTR dwForgePopup = GetForgePopupField();
	if (dwForgePopup)
	{
		UINT_PTR dwCompose = __QWORD(dwForgePopup + OFFSET_FORGE_COMPOSE);
		if (dwCompose)
		{
			UINT_PTR qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMPOSE_CTRL), dwCompose);
			if (qwCtrl)
			{
				UINT_PTR qwResultPopup = __QWORD(qwCtrl + OFFSET_RESULTPOPUP_COMPOSE);
				if (qwResultPopup)
				{
					UINT_PTR qwConfirmBtn = __QWORD(qwResultPopup + OFFSET_COMPOSE_RES_CONFIRM);
					if (qwConfirmBtn)
					{
						CUIButtonTouch(qwConfirmBtn);
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}