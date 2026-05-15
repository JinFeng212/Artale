#pragma once
#include "../../common/define.h"
#include "../core/Auction.h"

enum E_SellerStatus
{
	e_SellerStatus_Decide,
	e_SellerStatus_Request,
	e_SellerStatus_GetInfo,
	e_SellerStatus_CancelDeal,
	e_SellerStatus_RecvMoney,
	e_SellerStatus_OpenAuction,
	e_SellerStatus_Regist,
	e_SellerStatus_Send,
	e_SellerStatus_BuyTreasureBox,
	e_SellerStatus_CloseTreasureBox,
	e_SellerStatus_BuyEquip,
	e_SellerStatus_Close,
	e_SellerStatus_CloseFunctionPopup,
};

enum E_BuyerStatus
{
	e_BuyerStatus_Init,
	e_BuyerStatus_Decide,
	e_BuyerStatus_Open,
	e_BuyerStatus_SetFilter,
	e_BuyerStatus_SelectMainCategory,
	e_BuyerStatus_SelectSubCategory,
	e_BuyerStatus_ApplyFilter,
	e_BuyerStatus_GetSummaryInfo,
	e_BuyerStatus_SelectSummaryItem,
	e_BuyerStatus_GetDetailInfo,

	e_BuyerStatus_GetMainCategory,
	e_BuyerStatus_GetSubCategory,
	e_BuyerStatus_SelCategory,
	e_BuyerStatus_Search,
	e_BuyerStatus_GetSummary,
	e_BuyerStatus_ShowDetail,
	e_BuyerStatus_GetDetail,
	e_BuyerStatus_FindDetail,
	e_BuyerStatus_Buy,
	// Sell buyed item
	e_BuyerStatus_SellDecide,
	e_BuyerStatus_Request,
	e_BuyerStatus_GetInfo,
	e_BuyerStatus_CancelDeal,
	e_BuyerStatus_RecvMoney,
	e_BuyerStatus_Regist,

	e_BuyerStatus_CloseCancelPopup,
	e_BuyerStatus_ClosePopup,
	e_BuyerStatus_Close,

	e_ByerStatus_RefreshSummary,
};

enum E_AuctionCheckType
{
	e_Check_Unique_Weapon,
	e_Check_Unique_Armor,
	//e_Check_Epic_SubWeapon,
	e_AuctionCheckType_Num
};

enum E_TradeItemType
{
	e_TradeItemType_Equip = 0,
	e_TradeItemType_Accessory,
	e_TradeItemType_Coordinate,
	e_TradeItemType_Consum,
	e_TradeItemType_Collabo,
};

class CAutoAuction
{
public:
	CAutoAuction();
	~CAutoAuction();

public:
	void InitStatus();
	BOOL IsAuctionBuyable();
	BOOL OnProc();
	BOOL OnSellerProc();
	BOOL IsBuyerRegist();
	BOOL OnBuyerProc();
	BOOL IsSellerNotBuying();
	BOOL OnSellerBuyProc();
	void GetEquipEnType(WCHAR* szEquipType);
	BOOL IsSeller();

private:
	BOOL IsUseAuction();
	BOOL IsBuyer();
	E_TradeItemType GetTradeItemType(RegistSellItem* pBuyItem);

private:
	E_SellerStatus	m_nSellerStatus;
	E_SellerStatus	m_nNextSellerStatus;
	BOOL			m_bSellerFirst;
	QWORD			m_dwSellerRefreshTime;
	E_BuyerStatus	m_nBuyerStatus;
	E_BuyerStatus	m_nNextBuyerStatus;
	RegistSellItem*	m_pBuyItem;
	SummaryInfo*	m_pSummary;
	AuctionItem*	m_pBuyerAuctionItem;
	QWORD			m_dwBuyerRefreshTime;

	DWORD			m_dwLastItemDecliningPrice;
	QWORD			m_qwLastBuyedItemNo;

	E_AuctionCheckType	m_nAuctionCheckType;
	int				m_nSubCategoryCount;
	int				m_nCurSubCategoryIdx;
	SummaryInfo		m_stPrevFirstSummaryInfo;

	int				m_nDetailStartIndex;
	PAutoTradeInfo	m_pAutoTradeInfo;
};

extern CAutoAuction g_AutoAuction;

