#pragma once
#include "../../common/define.h"
#include <vector>

typedef struct _stSellItemInfo
{
	QWORD dwNo;
	DWORD dwCount;
} SellItemInfo, *PSellItemInfo;

class CInven
{
public:
	CInven();
	~CInven();

public:
	void OpenBag();
	void SelectTab(DWORD dwNo);
	UINT_PTR FieldGetBagRenewal();
	BOOL IsOpenBag();
	void CloseBag();
	UINT_PTR GetInvenInfo();
	int GetInvenSize();
	int GetInvenMaxSize();
	int GetInvenNumerableItemCount();
	int GetSuitItemCount();
	QWORD GetGameMoney();
	QWORD GetGameMoneyNormal();
	QWORD GetGameMoneyBonus();
	QWORD GetGoldLeaf();
	QWORD GetCash();
	UINT_PTR GetInvenFlyweight();

	UINT_PTR GetItemBase(UINT_PTR dwItemInfo);
	BOOL GetItemExpired(UINT_PTR dwItemInfo);
	QWORD GetBaseItemNo(UINT_PTR dwItemBase);
	int GetItemStackCount(UINT_PTR dwItemValue);
	UINT_PTR GetItemFlyweight(UINT_PTR dwItemBase);
	UINT_PTR GetItemEquipment(UINT_PTR dwItemValue);
	PItemInfo GetInvenFashionSubWeapon(BOOL bIsEpic);

	UINT_PTR UsePotion(QWORD dwItemNo);
	void UsePotion(WCHAR* szItemName);
	DWORD GetBestPotionStrategyID(BOOL bMpPotion = FALSE);
	UINT_PTR UseBuffItem(QWORD dwItemNo);

	DWORD GetItemType(UINT_PTR dwItem);
	static void GetEquipTypeName(UINT_PTR dwFlyweight, WCHAR* szEnType, WCHAR* szKrType);
	static void GetItemName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName);
	static BOOL GetEquipItemType(UINT_PTR dwEquip, UINT_PTR dwFlyweight, WCHAR* szItemType);

	static int GetEquipGrade(UINT_PTR dwFlyweight);
	//static E_Equip_Grade GetItemGrade(DWORD dwItemPtr);

	BOOL GetItemPetInfo(UINT_PTR dwFlyweight, BOOL& bIsSuperPet, UINT_PTR& dwBinaryFlyweight, BOOL& bAutoHp, BOOL& bAutoMp);
	DWORD GetItemJobType(UINT_PTR dwItem, DWORD& dwJobSetType);
	DWORD RefreshBag(BOOL bPrint);
	int GetItemCount();
	ItemInfo* GetItemInfo(int dwIndex);
	ItemInfo* GetItemInfoByItemNo(QWORD dwItemNo);
	PItemInfo GetItemInfoByPtr(UINT_PTR dwPtr);
	PItemInfo GetSuitItemInfoByPtr(UINT_PTR dwPtr);
	PItemInfo GetItemByNameEx(WCHAR* wszKeyword, BOOL bCnName = FALSE);
	PItemInfo GetItemByName(WCHAR* wszKeyword, BOOL bCnName = FALSE);
	PItemInfo GetSealedEquipment();
	UINT_PTR GetItemPopup();
	void ConfirmUseItem();
	void OpenItemPopup(PItemInfo pItem);
	int GetItemLevelInfo(UINT_PTR qwItem, int& nEnchantLv);
	int GetItemTermDay(UINT_PTR qwItem);
	BOOL IsRemainDateValid(PItemInfo pItemInfo);
	int GetNormalAbrasiveCount();
	void AddSellItem(UINT_PTR dwItemPtr);
	PItemInfo GetNormalAbrasiveItemInfo(int& nStartIdx);
	BOOL IsEqualPotionLevel(ItemInfo* pItemInfo, int nLevel);
	int GetHpPotionCount(int nLevel);
	int GetMpPotionCount(int nLevel);
	int GetReturnSheetCount();

	//DWORD SellItems(SellItemInfo* arySellItemInfo, DWORD dwCount);
	//DWORD DisassembleItems(QWORD* aryItemNo, DWORD dwCount);
	void EquipItem(WCHAR* szItemName);
	void EquipItem(QWORD qwItemNo, BOOL bUnequip = FALSE);

	UINT_PTR GetSuitInfo();
	void RefreshSuit(BOOL bPrint);

	void ShowDisassemble();
	DWORD IsShowDisassemble();
	void DisassembleAll();
	DWORD GetDisassembleCount();
	void ConfirmDisassemble();
	BOOL IsOpenCheckUniqueItem();
	void CloseCheckUniqueItem();
	void ConfirmDisassembleResult();

	void ShowSellItemDialog();
	UINT_PTR GetSellItemPopup();
	void ClickSellButton();
	DWORD GetSellItemCount();
	int GetSellItemAllStackCount();
	void ClickConfirmSellButton();

	void ClickCancelSellButton();
	UINT_PTR GetSellItemWarningPopup();
	UINT_PTR GetSellItemInfoPopup();
	void ConfirmSellItemWarningPopup();
	void CancelSellWarningPopup();
	UINT_PTR GetQuickEquipManager();
	BOOL IsQuickEquipManagerOpen();
	QWORD GetQuickEquipItemNo();
	void QuickEquip();
	BOOL QuickEquipConfrim();
	BOOL QuickEquipClose();

	BOOL IsExistDirectMoveStone();
	void ReturnVillage();

	BOOL IsExistChargeAutoPlayTime();
	void UseChargeAutoPlayTime();

	void UseDirectMoveStone();

	DWORD GetMiniTicketCount();
	DWORD GetEvolvingCoinCount();
	DWORD GetReviveItemCount1();
	DWORD GetReviveItemCount2();

	//DWORD GetPotionBtnHandle(int nPotionIdx);
	//DWORD GetQuickSlotItemTree();
	
	QWORD GetItemNo(const WCHAR* szItemName, BOOL bExceptCoupon = FALSE);

	PItemInfo GetItemInfoByWName(const WCHAR* szItemName, BOOL bExceptCoupon = FALSE);
	PItemInfo GetBagItemInfoMaxGrade(const WCHAR* szItemName);
	PItemInfo GetBagItemInfoMaxGrade(WCHAR* szItemName);
	PItemInfo GetSuitItemInfo(const WCHAR* szItemName);
	PItemInfo GetQuestRewardBoxInfo(BOOL& bIsJobSelectBox);
	UINT_PTR GetItemPopupBoxInfoChoicePopupField();
	UINT_PTR GetItemPopupBoxInfoChoicePopupControl();
	PItemInfo GetMultipleRandomBox();
	BOOL QA_UseMultipleRandomBoxSend(PItemInfo pItemInfo);
	void IncreaseMaxChoiceItem();
	BOOL IsAvailableScrollMaterial(PItemInfo pItemInfo);
	int GetClassChoiceBoxIndex();
	PItemInfo IsInvenUniqueItemExist();
	void CheckChoiceBoxItem(int dwIndex);
	void ClickUseChoiceBox();
	void CloseChoiceBoxResult();

	QWORD GetQuestRewardRandomBox();
	void OpenQuestRewardRandomBox(QWORD dwItemNo);
	BOOL IsOpenRandomBoxResultPopup();
	BOOL CloseRandomBoxResultPopup();

	void OpenBoxPackage(PItemInfo pItemInfo);
	BOOL IsOpenBoxInfoSuccessPopup();
	BOOL CloseBoxInfoSuccessPopup();

	void UseExpandBagTicket(QWORD dwItemNo, int nCount);
	void UseExpandStorageTicket(QWORD dwItemNo);
	UINT_PTR GetStorageFlyweight();
	BOOL IsOpenStorage();
	void OpenStorage();
	void CloseStorage();

	BOOL IsExistNormalWeaponRankupStone();
	BOOL IsExistRareWeaponRankupStone();
	BOOL IsExistNormalArmorRankupStone();
	BOOL IsExistRareArmorRankupStone();

	PItemInfo GetAnyAbrasiveItemInfo();
	ItemInfo* GetWeaponAbrasiveItemInfo(std::vector<QWORD>* pList = NULL, PItemInfo pTargetItem = NULL);
	ItemInfo* GetArmorAbrasiveItemInfo(std::vector<QWORD>* pList = NULL, PItemInfo pTargetItem = NULL);

	ItemInfo* GetLevelupWeaponItemInfo();
	ItemInfo* GetRankupWeaponItemInfo();
	ItemInfo* GetLevelupArmorItemInfo();
	PItemInfo GetEquipedItemInfo(WCHAR* wszEquipTypeEnName);
	BOOL IsEquipAvailableItem(UINT_PTR dwPtr);
	PItemInfo GetBestInvenWeaponInfo();
	PItemInfo GetBestInvenEquipInfo(WCHAR* wszEquipType);
	PItemInfo GetBestInvenEnchantInfo(WCHAR* wszEquipType);
	PItemInfo GetVehicleInfo();
	PItemInfo GetMapleSuperWeaponItem();
	ItemInfo* GetRankupArmorItemInfo();

	BOOL IsExistLevelupItem();

	PItemInfo GetEnchantableItemInfo();
	BOOL IsTradeItem(ItemInfo* pItemInfo);
	QWORD GetTradeItemNo(PItemInfo pItemInfo = NULL);
	PItemInfo GetMesoExchangeTicket();
	PItemInfo GetMesoDiscountTicket();
	void UseMesoTicketItem(QWORD qwItemNo);
	void UseTicketSend(QWORD qwItemNo);
	void DropItemSend(QWORD qwItemNo, int nCount);
	PItemInfo GetPetBoxPackageInfo();
	PItemInfo GetBoxAutojobRandomBox();
	PItemInfo GetBoxPackageInfo();
	PItemInfo GetAdventureBoxInfo();
	PItemInfo GetAdventureAutoJobRandomBox();
	PItemInfo GetBagMaxLevelEquip(E_Equip_Grade nGrade, BOOL bWeapon, BOOL bCheckEquipable = FALSE);

	void ValuateItem(QWORD dwItemNo);
	PItemInfo GetValuateEquip();

	BOOL IsMapleSuperEquip(QWORD dwItemNo);
	BOOL IsMapleSuperEquip(PItemInfo pItemInfo);

	void UnlockItem(QWORD qwItemNo);
	PItemInfo GetM4UBoxItemInfo();

	void UseRestoreScroll(PItemInfo pItemInfo);
private:
	ItemInfo	m_aryBagInfo[MAX_ITEM_COUNT];
	int		m_dwBagCount;
	ItemInfo	m_arySuitInfo[MAX_ITEM_COUNT];
	int		m_dwSuitCount;

	BOOL		m_bInitSellFlag;
	BOOL		m_bInitDisassembleFlag;
};

extern CInven g_InvenInfo;