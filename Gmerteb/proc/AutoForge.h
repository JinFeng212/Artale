#pragma once

#include "../../common/define.h"
#include <vector>

enum E_ForgeStatus
{
	e_LevelupStatus_None,
	e_LevelupStatus_Decide,
	e_LevelupStatus_Open,
	e_LevelupStatus_RegistBase,
	e_LevelupStatus_RegistMaterial,
	e_LevelupStatus_SetAvrasiveConfirm,
	e_LevelupStatus_Levelup,
	e_LevelupStatus_Growup,
	e_LevelupStatus_LevelupResult,
	e_LevelupStatus_Close,
};

enum E_EnchantStatus
{
	EECS_None,
	EECS_Decide,
	EECS_Open,
	EECS_RegistBase,
	EECS_MesoDiscount,
	EECS_Enchant,
	EECS_CheckCouponDiscount,
	EECS_CloseCouponDiscount,
	EECS_StopMiniGame,
	EECS_CloseResult,
	EECS_OpenDirectUpgradePopup,
	EECS_SetTargetEquip,
	EECS_ConfirmUpgrade,
	EECS_Finish
};

enum E_ComposeStatus
{
	e_ComposeStatus_None,
	e_ComposeStatus_Unequip,
	e_ComposeStatus_Open,
	e_ComposeStatus_SelBase,
	e_ComposeStatus_SelMaterial,
	e_ComposeStatus_Compose,
	e_ComposeStatus_Close,
};

enum E_DirectUgrade_Status
{
	e_DirectUpgrade_Check,
	e_DirectUpgrade_Use,
	e_DirectUpgrade_Open,
	e_DirectUpgrade_Close
};


enum E_StarforceState
{
	e_SFLV_None = 0,
	e_SFLV_Decide,
	e_SFLV_CheckCost,
	e_SFLV_Confirm,
	e_SFLV_Close,
	e_SFLV_Finish
};

enum E_RestoreStatus
{
	e_RestoreStatus_Check,
	e_RestoreStatus_Open,
	e_RestoreStatus_Sel_Base,
	e_RestoreStatus_Sel_Material,
	e_RestoreStatus_Craft,
	e_RestoreStatus_Close,
};

enum E_RepairEquipStatus
{
	e_RepairEquip_Check,
	e_RepairEquip_Open,
	e_RepairEquip_Select,
	e_RepairEquip_Confirm,
	e_RepairEquip_Close,
};

class CAutoForge
{
public:
	CAutoForge();
	~CAutoForge();

public:
	BOOL IsSunBeltCompleted(BOOL bOnlyLevelup = FALSE);
	BOOL IsMuspellGloveCompleted(BOOL bOnlyLevelup = FALSE);
	BOOL IsWeaponCompleted(BOOL bOnlyLevelup = FALSE);
	BOOL OnProc();

	BOOL OnEquipItemProc();
	BOOL OnEquipBetterEquipProc();
	BOOL OnQuickSkillProc();

	BOOL CheckNormalBoxToOpen();
	BOOL OnOpenNormalBoxProc();

	void InitLevelupStatus();
	BOOL CheckItemToLevelup();
	BOOL OnLevelupProc();

	void InitEnchantStatus();
	BOOL CheckItemToEnchant(BOOL bRecheck = FALSE);
	BOOL IsAllItemLevelupCompleted();
	BOOL OnEnchantProc();

	BOOL CheckItemToRankup();
	BOOL OnRankupProc();

	BOOL CheckItemToCompose();
	BOOL OnComposeProc();
	BOOL IsComposingItem();
	BOOL IsDoingLevelUp();
	void InitComposeStatus();

	BOOL OnEquipValuateProc();
	int GetPotionBuyNeedMoney();
	BOOL IsDoingEnchant();
	BOOL IsEnchantableState();
	BOOL IsWeaponStartable();
	PItemInfo GetEnchantableEquip(int& nEnchantCost);

	BOOL OnRecheckEquipProc();

	void StartRestoreProc();
	BOOL IsNeedScrollMaterial();
	BOOL OnRestoreEquipProc();
	BOOL OnRepairEquipProc();
	BOOL DropJewelProc();
	BOOL EventDirectUpgradeProc();
	BOOL OnStarforceLvUpProc();
	BOOL DropEnchantSheetProc();
	BOOL DropItemProc();
	BOOL DropCureAllPotionProc();

private:
	QWORD			m_dwLastLevelupTime;
	E_ForgeStatus	m_nLevelupStatus;
	E_EnchantStatus m_nEnchantStatus;
	ItemInfo*		m_pLevelupEquipInfo;
	QWORD			m_pMaterialItemUID;
	int				m_nMaterialCount;
	E_TREASURE_STATUS		m_nOpenBoxStatus;

	PItemInfo		m_pEnchantEquipInfo;
	BOOL			m_bWeaponMode;
	int				m_nEnchantLevel;

	PItemInfo		m_pRankupEquipInfo;
	PItemInfo		m_pComposeBaseItem;
	PItemInfo		m_pComposeMaterialItem;
	QWORD			m_qwComposeBaseItemNo;
	QWORD			m_qwComposeMaterialItemNo;
	E_ComposeStatus	m_nComposeStatus;

	BOOL			m_bEnchantedItem;
	BOOL			m_bStopEnchantItem;

	QWORD			m_dwWeaponComposeTime;
	DWORD			m_dwComposeWeaponJob;

	PItemInfo		m_pDirectUpgradeSheet;
	PItemInfo		m_pTargetEquipItem;
	
	std::vector<QWORD> m_aryMaterialList;

	E_RestoreStatus m_nRestoreStatus;
	E_RepairEquipStatus m_nRepairStatus;

	PItemInfo		m_pUnSealedItemForScroll;
	E_DirectUgrade_Status m_nDirUpStatus;
};

extern CAutoForge g_AutoForge;