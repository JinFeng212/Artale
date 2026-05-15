#pragma once
#include "../../common/define.h"

typedef struct _stShopItemInfo
{
	DWORD dwCard;
	DWORD dwItemIndex;
	DWORD dwPrice;
	DWORD dwLevel;
	DWORD dwProductListIndex;
	DWORD dwType;			// 내가 정의한것 0:HP, 1:MP, 2:기타
	WCHAR szItemEnName[MEDIUM_STRING_LEN];
	WCHAR szItemKrName[MEDIUM_STRING_LEN];
	UINT_PTR dwFlyweight;
	int nBuyedCnt;
	int nMaxBuyCnt;
} ShopItemInfo, *PShopItemInfo;

class CShop
{
public:
	CShop();
	~CShop();

public:
	UINT_PTR GetStoreControl();
	void OpenShop(int nStoreIdx = 0);
	void CloseShop();
	BOOL IsOpenShop();
	UINT_PTR SelectMainTab(int nMainIndex);
	int GetSelectedSubTab();
	int GetMainTabIndex(const WCHAR* szSearchTabName);
	UINT_PTR GetCurMainTabHandle(int nMainIndex);
	void SelectSubTab(int nMainIndex, int nSubIndex);
	void SelectPotionMainTab();
	void SelectPotionSubTab(int nSubIndex);
	void SelectGameMainTab();
	void SelectGameEaseSubTab();
	int GetShopItemCount();
	void InitShopItem();
	void RefreshProductList(BOOL bPrint = FALSE);
	void RefreshGoaldleafProduct(BOOL bPrint);
	PShopItemInfo GetShopItemInfo(WCHAR* wszItemName);
	void AddShopItem(UINT_PTR dwProductListFly, int nType);
	void PrintProductListInfo();
	void BuyPotionItem(WCHAR* szItemName, DWORD dwCount);
	void BuyHpPotionItem(DWORD dwLevel, DWORD dwCount);
	void BuyMpPotionItem(DWORD dwLevel, DWORD dwCount);
	void BuyReturnSheet(DWORD dwCount);
	BOOL GetStoreFlyweight(UINT_PTR& dwCatalog, UINT_PTR& dwStorFlyweight);

	BOOL IsFreeTreasureBoxTime();
	BOOL IsOpenGachaFailPopup();
	void ConfirmGachaFailPopup();
	BOOL IsNewTreasureBoxBuyed();
	BOOL IsGachaConfirmPopupVisible();
	UINT_PTR GetEquipTreasureBoxFreeTime();
	UINT_PTR GetArmorTreasureBoxFreeTime();
	UINT_PTR GetAccTreasureBoxFreeTime();

	BOOL IsOpenFreeTreasureBoxResult();
	void CloseFreeTreasureBoxResult();
	void SelectGachaIndex(int nIndex);
	void OpenTenTimeNormalBox();
	void GetFreeTreasureBox();

	void OpenTenTimeAdvancedBox();
	BOOL IsOpenTreasureBox();
	BOOL IsOpenCompleteTreasureBox();
	void OpenTreasureBoxDialog();

	void ConfirmGachaPopup();
	void CancelGachaConfirmPopup();
	void OpenCashShop();
	void InsertMiniTicketCard();
	void ClickBtnAllBuy();
	void ClickPrepareConfirm();
	void ClickBuy();
	void ClickBuyConfirm();
	void ClickSuccessConfirm();




	UINT_PTR GetSellAutoSettingPopup();
	void OpenSellAutoSettingPopup();
	UINT_PTR GetDisassemSettingPopup();
	void OpenDisassemSettingPopup();
private:
	int	m_dwShopItemCount;
	ShopItemInfo	m_aryShopItemInfo[MAX_SHOP_ITEM_COUNT];
};

extern CShop g_ShopInfo;