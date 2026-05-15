#pragma once
#include "../../common/define.h"

#define LD_MAIN_CATEGORY_MAX_COUNT	5
#define LD_SUB_CATEGORY_MAX_COUNT	1000
#define LD_SUMMARY_MAX_COUNT		50
#define LD_DETAIL_MAX_COUNT			1000

enum E_AUCTION_ITEM_STATUS
{
	e_Auction_Item_None = 0,
	e_Auction_Item_Registered = 1,
	e_Auction_Item_SoldOut = 2,
	e_Auction_Item_Expire = 3,
	e_Auction_Item_Cancel = 4,
	e_Auction_Item_Deleting = 5
};

enum E_Auction_Main_Tab
{
	e_Auction_Tab_Buy = 1,
	e_Auction_Tab_Sell = 2
};

typedef struct _stMainCategoryInfo
{
	UINT_PTR qwValue;
	UINT_PTR qwFlyweight;
	DWORD dwCode;
	DWORD dwOrder;
	WCHAR szCodeName[MEDIUM_STRING_LEN];
} MainCategoryInfo, *PMainCategoryInfo;

typedef struct _stAutoTradeInfo
{
	int nGameNo;
	UINT_PTR qwGameMoney;
	UINT_PTR qwItemNo;
}AutoTradeInfo, *PAutoTradeInfo;

typedef struct _stSubCategoryInfo
{
	int			nFirstOrder;
	WCHAR	szFirst[MEDIUM_STRING_LEN];
	int			nSecondOrder;
	WCHAR	szSecond[MEDIUM_STRING_LEN];
	int			nThirdOrder;
	WCHAR	szThird[MEDIUM_STRING_LEN];
} SubCategoryInfo, *PSubCategoryInfo;

typedef struct _stSummaryInfo
{
	UINT_PTR dwPtr;
	UINT_PTR dwFlyweight;
	DWORD dwIndex;
	DWORD dwGrade;
	DWORD dwLevel;
	UINT_PTR dwMinPrice;
	UINT_PTR dwMaxPrice;
	DWORD dwCeilingPrice;
	DWORD dwDecliningPrice;
	WCHAR szEnName[MEDIUM_STRING_LEN];
	WCHAR szKrName[MEDIUM_STRING_LEN];
} SummaryInfo, *PSummaryInfo;


class CAuction
{
public:
	CAuction();
	~CAuction();

public:
	BOOL IsOpenAuction();
	void OpenAuction();
	void CloseAuction();

	void SelectTab(int nIndex);

	int GetSelectedTab();

	UINT_PTR GetMainCategoryFlyweight(const WCHAR* szCode);
	UINT_PTR GetMainCategoryFlyweight(int nIndex);
	BOOL GetEquipSubCategoryOrder(DWORD dwItemJob, const WCHAR* szSecond, int nGrade, int& nFirst, int& nSecond, int& nThird);
	BOOL GetAccessorySubCategoryOrder(const WCHAR* szFirst, int nGrade, int& nFirst, int& nSecond);

	int RefreshSellItemSummary(BOOL bPrint);
	BOOL IsIncludePrice(UINT_PTR dwMinPrice, UINT_PTR dwMaxPrice, UINT_PTR dwPrice);
	SummaryInfo* GetSummaryInfo(const WCHAR* szItemName, DWORD dwGrade, UINT_PTR dwPrice);
	int GetSummaryCount(){return m_nSummaryCount; };
	void InitSummaryInfo();
	SummaryInfo* GetSummaryInfo(int nIdx);

	void InitSellItemDetail();
	BOOL GetSellItemDetail(BOOL bPrint);
	AuctionItem* GetBuyItemDetail(RegistSellItem* pBuyerItem);
	AuctionItem* GetBuyItemDetail(UINT_PTR dwBuyItemPriceLimit);

	void PurchaseItem(AuctionItem* pAuctionItem);

	BOOL IsOpenBuyCompletePopup();
	BOOL IsOpenAuctionNoticePopup();
	void CloseAuctionNoticePopup();
	void CloseBuyCompletePopup();

public:
	void RegistrationSalseItem(UINT_PTR dwItemNo, int nCount, UINT_PTR dwPrice);
	UINT_PTR GetSellRegistFunctionPopup();
	void OpenSellRegistPopup(UINT_PTR dwFlyweight, UINT_PTR dwItemPtr);
	void CloseAuctionFunctionPopup();
	BOOL IsOpenAuctionRegistPopup();
	void CloseAuctionRegistPopup();
	void AuctionPopupAllClose();
	int GetTradeSellItemCount();
	int GetTradeSellItemSpaceSize();
	void SearchRegistItems();
	UINT_PTR GetUserAuction();
	int  GetRegistItemDetail(BOOL bPrint);
	void ReceiveMoney(AuctionItem* pAuctionItem);
	void CancelDeal(AuctionItem* pAuctionItem, int nIdx);
	AuctionItem* FindRecvMoneyItem();
	AuctionItem* FindCancelDealItem();
	int GetAutoTradeItemCount();
	int GetGameNoToBuy(UINT_PTR qwItemNo);
	void AddAutoTradeItemInfo(int nGameNo, UINT_PTR qwGameMoney);
	void RemoveAutoTradeInfo(UINT_PTR qwItemNo);
	void PrintAutoTradeItemInfo();
	PAutoTradeInfo GetUnregisteredTradeInfo();
	BOOL FillRegistSellItems(RegistSellInfo* pRegistSellInfo);
	int GetAuctionTodayBuyCountLimit();
	void ResetAuctionTodayBuyCount();
	int GetAuctionTodayBuyCount();
	
	// 2020-07-02 Auction massive Patch
	void SelectMainCategory(E_Auction_MainCategory nMainCategory);
	void SelectSubCategory(WCHAR* szSubCategoryName);
	UINT_PTR GetAuctionBuyCategory();
	BOOL ShowOnlyExistItems(BOOL bShowOnlyExist);
	void MoveNextSummaryPage(int nStartIdx);
	void MoveNextDetailPage(int nStartIdx);
	int GetSellItemSummaryCount();
	void RefreshSellItemDetailInfo(BOOL bPrint = FALSE);
	void OpenFilterPopup();
	UINT_PTR GetFieldFilterPopup();
	void SetAuctionPriceFilter(UINT_PTR qwStartPrice, UINT_PTR qwEndPrice);
	void SetGradeFilter(E_Equip_Grade nGrade);
	void ApplyNewFilter();
	int	GetSellItemDetailCount();
	PAuctionItem	GetSellItemDetailInfo(int nIdx);
	PAuctionItem	GetCheapestDeatilInfo();
	PAuctionItem GetDetailItemByItemID(UINT_PTR qwItemID);
	PSummaryInfo GetSellItemSummaryInfo(int nIdx) { return &m_arySummaryInfo[nIdx]; }
	int GetSellItemSummaryIdx(PRegistSellItem pBuyItem);
	void SelectSellItemSummaryItem(DWORD dwCode);
	BOOL IsWeaponEquip(WCHAR* szEquipEnName);
	BOOL IsArmorEquip(WCHAR* szEquipEnName);
	BOOL GetTradePermit();
public:
	BOOL IsExpireItem(AuctionItem* pAuctionItem);
	UINT_PTR GetRegisteredSellItemInfo(int nIdx);
	BOOL IsWithdrawItem(PAuctionItem pAuctionItem, int &nItemIdx);
	BOOL IsRegistSuccess(UINT_PTR dwCreateTime);
	UINT_PTR GetAuctionRenewalControl();

	int	GetSubCategoryCount() { return m_nSubCategoryCount; };
	SubCategoryInfo* GetSubCategoryInfo(int nIdx) { return &m_arySubCategoryInfo[nIdx]; };
private:
	UINT_PTR GetAuctionRenewalField();
	void AuctionItemInfo(UINT_PTR dwAuctionItem, AuctionItem* pAuctionItem);

private:
	MainCategoryInfo m_aryMainCategoryInfo[LD_MAIN_CATEGORY_MAX_COUNT];
	int m_nMainCategoryCount;
	SubCategoryInfo m_arySubCategoryInfo[LD_SUB_CATEGORY_MAX_COUNT];
	int m_nSubCategoryCount;
	SummaryInfo m_arySummaryInfo[LD_SUMMARY_MAX_COUNT];
	int	m_nSummaryCount;
	AuctionItem m_arySellItemInfo[LD_DETAIL_MAX_COUNT];
	int m_nSellDetailCount;
	AuctionItem m_aryRegistItemInfo[MAX_AUCTION_REGIST_COUNT];
	int m_nRegistDetailCount;

	int m_nAutoTradeItemCount;
	AutoTradeInfo m_aryAutoTradeItemList[3];
};

extern CAuction g_Auction;