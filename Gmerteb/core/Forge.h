#pragma once
#include "../../common/define.h"
#include "Inven.h"

enum E_ForgeOpenType
{
	e_ForgeOpenType_LevelUp = 0,
	e_ForgeOpenType_GrowUp = 1,
	e_ForgeOpenType_Compose = 2,
	e_ForgeOpenType_Enchant = 3,
	e_ForgeOpenType_ChangeOption = 4,
	e_ForgeOpenType_Transcendence = 5,
	e_ForgeOpenType_EmblemUpgrade = 6,
	e_ForgeOpenType_EmblemDisassemble = 7,
	e_ForgeOpenType_TransMission = 8,
	e_ForgeOpenType_AddOption = 9,
	e_ForgeOpenType_Alchemy = 16,
};

class CForge
{
public:
	CForge();
	~CForge();

public:
	BOOL IsOpenForge();
	void OpenForge(E_ForgeOpenType nOpenType);
	void CloseForge();

	void RegistBaseItem(UINT_PTR dwItemPtr);
	void EnchantCaptureBase(UINT_PTR dwItemPtr);
	BOOL IsLevelupAvailableItem(UINT_PTR dwItemPtr);
	BOOL IsLevelupAvailable(PItemInfo pItemInfo);
	BOOL IsComposeAvailableItem(UINT_PTR dwItemPtr);
	void ComposeItemSend(QWORD qwBaseItemNo, QWORD qwMaterialItemNo);
	BOOL RegistMaterialItem(UINT_PTR dwItemPtr, DWORD dwCount);
	BOOL IsAbrasiveCountPopupOpened();
	UINT_PTR GetForgeLevelupCtrl();
	void IncreaseMaxAbrasive();
	void ConfirmAbrasiveCountPopup();
	UINT_PTR GetLevelupBaseItem();
	void LevelupExecute(UINT_PTR dwItemPtr);
	BOOL IsOpenLevelupResult();
	void CloseLevelupResult();

	void RankingUp(QWORD dwItemNo);

	void Enhance(QWORD dwItemNo);

public:
	UINT_PTR GetForgePopupField();
	UINT_PTR GetForgePopupControl();
	UINT_PTR GetEnchantCtrl();
	UINT_PTR GetScrollCtrl();
	BOOL IsEnchantableState();
	void StopMiniGame();
	BOOL IsUpgradeMiniGamePopupVisible();
	BOOL IsUpgradeResultPopupVisible();
	void EnchantSelectedItem();
	UINT_PTR GetEnchantSelectedItem();
	void SetEnchantSelectedItem(UINT_PTR dwItemPtr);
	void CloseUpgradeResultPopup();
	BOOL IsAvailableEnchantItem(UINT_PTR dwItemPtr);
	UINT_PTR GetRegistBase();
	BOOL IsMesoDiscountChecked();
	BOOL IsMesoDiscountAvailable();
	UINT_PTR ReleaseLevelupBaseItem();
	BOOL IsNeedOpenWarningPopup();
	BOOL AcceptAskScrollPopup();
	PItemInfo GetDirectUpgradeSheet(PItemInfo& pEquipInfo);
	void UpgradeItemWithDirectSheet(QWORD qwDirectSheetNo, QWORD qwTargetItemNo);
	BOOL IsOpenDirectUpgradePopup();
	void OpenDirectUpgradePopup(UINT_PTR dwItemPtr);
	void SetDirectUpgradeTargetItem(UINT_PTR dwItemPtr);
	void ConfirmDirectUpgrade();
	BOOL IsLevelupMaxLevel();
	BOOL IsLevelupBtnEnabled();
	int GetLevelupRequireMeso();

	UINT_PTR GetForgeAlchemy();
	UINT_PTR GetForgeAlchemyCtrl();
	BOOL ConfirmAlchemyPopup();
	BOOL SelectFirstSealedItem();
	UINT_PTR GetFirstSealedItem();
	void CloseCommonItemUse();
	
	BOOL SetAlchemyBase();
	BOOL SelectFirstAlchemyMaterial();
	BOOL ConfirmLockedItem();
	void ExecuteAlchemyCraft();
	BOOL SetUseStarCatch(BOOL bSet);
	UINT_PTR GetCommonItemUsePopupCtrl();
	UINT_PTR GetCommonItemUsePopup();

	UINT_PTR GetMesoSaleScrollPopup();
	void UseMesoSaleScroll();
	void CheckDoNotShowAgain();
	void DirectUpgradeItem(QWORD qwScrollID, QWORD qwTargetItemID);
	UINT_PTR GetStarforceLvUpItem();
	void OpenLvUpPopup(UINT_PTR qwHyperItem);
	BOOL IsOpenLvUpPopup();
	__int64 GetLvUpCost();
	void ConfirmLvUpHyper();
	void CloseLvUpHyper();
	void OpenHyperStat();
	BOOL IsHyperStatOpened();
	void CloseHyperStat();
	BOOL SelectForgeItemSlot(QWORD qwItemID);
	UINT_PTR GetComposeBaseItem();
	UINT_PTR GetComposeMaterialItem();
	BOOL ComposeItemExecute();
	BOOL CloseComposeResult();
};

extern CForge g_Forge;