// AuctionDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "AuctionDlg.h"
#include "afxdialogex.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"

// CAuctionDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CAuctionDlg, CDialog)

CAuctionDlg::CAuctionDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_AUCTION_PAGE, pParent)
{

}

CAuctionDlg::~CAuctionDlg()
{
}

void CAuctionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_AUCTION_BUYABLE_COUNT, m_ctrlAuctionBuyableCountCombo);
}

void CAuctionDlg::InitControls()
{
	SET_CHECK(IDC_CHK_USE_AUCTION, FALSE);
	SET_CHECK(IDC_RDO_IS_SELLER, TRUE);
	SET_CHECK(IDC_RDO_IS_BUYER, FALSE);

	CString strTemp;
	for (int i = 0; i < MAX_AUCTION_BUY_COUNT; i++)
	{
		strTemp.Format(_T("%d"), i + 1);
		m_ctrlAuctionBuyableCountCombo.AddString(strTemp);
	}
	m_ctrlAuctionBuyableCountCombo.SetCurSel(0);

	UpdateUI();
}

BOOL CAuctionDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_AUCTION)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_STOP_AUCTION_BY_LIMIT)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_RDO_IS_SELLER)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_BUY_EQUIP_FOR_SELL)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_RDO_IS_BUYER)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_REGIST_BUYED_ITEM)->GetSafeHwnd(), L"", L"");

	InitControls();

	return TRUE;
}

void CAuctionDlg::UpdateUI()
{
/*
	BOOL bUseTrade = GET_CHECK(IDC_CHK_USE_AUCTION);
	if (bUseTrade == TRUE)
	{
		ENABLE_WINDOW(IDC_RDO_IS_SELLER, TRUE);
		ENABLE_WINDOW(IDC_RDO_IS_BUYER, TRUE);*/

		BOOL bSeller = GET_CHECK(IDC_RDO_IS_SELLER);
		ENABLE_WINDOW(IDC_EDT_GOODS_MIN_PRICE, bSeller);
		ENABLE_WINDOW(IDC_EDT_GOODS_MAX_PRICE, bSeller);
		ENABLE_WINDOW(IDC_EDT_LIMIT_MONEY, !bSeller);
		ENABLE_WINDOW(IDC_CHK_BUY_EQUIP_FOR_SELL, bSeller);
		ENABLE_WINDOW(IDC_EDT_BUY_STRANGER_MIN, bSeller);
		BOOL bBuyWhenNone = GET_CHECK(IDC_CHK_BUY_EQUIP_FOR_SELL);
		if (bBuyWhenNone && bSeller)
			ENABLE_WINDOW(IDC_EDT_BUY_STRANGER_MIN, TRUE);
		else
			ENABLE_WINDOW(IDC_EDT_BUY_STRANGER_MIN, FALSE);

		ENABLE_WINDOW(IDC_CHK_STOP_AUCTION_BY_LIMIT, TRUE);
		ENABLE_WINDOW(IDC_CBO_AUCTION_BUYABLE_COUNT, TRUE);

		ENABLE_WINDOW(IDC_CHK_REGIST_BUYED_ITEM, !bSeller);
		if (GET_CHECK(IDC_CHK_REGIST_BUYED_ITEM) && bSeller == FALSE)
		{
			ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MIN, TRUE);
			ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MAX, TRUE);
		}
		else
		{
			ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MIN, FALSE);
			ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MAX, FALSE);
		}/*
	}
	else
	{
		ENABLE_WINDOW(IDC_RDO_IS_SELLER, FALSE);
		ENABLE_WINDOW(IDC_RDO_IS_BUYER, FALSE);
		ENABLE_WINDOW(IDC_EDT_GOODS_MIN_PRICE, FALSE);
		ENABLE_WINDOW(IDC_EDT_GOODS_MAX_PRICE, FALSE);
		ENABLE_WINDOW(IDC_EDT_LIMIT_MONEY, FALSE);
		ENABLE_WINDOW(IDC_CHK_BUY_EQUIP_FOR_SELL, FALSE);
		ENABLE_WINDOW(IDC_EDT_BUY_STRANGER_MIN, FALSE);
		ENABLE_WINDOW(IDC_CHK_STOP_AUCTION_BY_LIMIT, FALSE);
		ENABLE_WINDOW(IDC_CBO_AUCTION_BUYABLE_COUNT, FALSE);

		ENABLE_WINDOW(IDC_CHK_REGIST_BUYED_ITEM, FALSE);
		ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MIN, FALSE);
		ENABLE_WINDOW(IDC_EDT_BUYED_ITEM_REGIST_MAX, FALSE);
	}*/

	if(GET_CHECK(IDC_CHK_STOP_AUCTION_BY_LIMIT))
		ENABLE_WINDOW(IDC_CBO_AUCTION_BUYABLE_COUNT, TRUE);
	else
		ENABLE_WINDOW(IDC_CBO_AUCTION_BUYABLE_COUNT, FALSE);
}

BEGIN_MESSAGE_MAP(CAuctionDlg, CDialog)
	ON_BN_CLICKED(IDC_CHK_USE_AUCTION, &CAuctionDlg::OnBnClickedChkUseAuction)
	ON_BN_CLICKED(IDC_RDO_IS_SELLER, &CAuctionDlg::OnBnClickedRdoIsSeller)
	ON_BN_CLICKED(IDC_RDO_IS_BUYER, &CAuctionDlg::OnBnClickedRdoIsBuyer)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CAuctionDlg::OnBnClickedBtnSaveThisAll)
	ON_BN_CLICKED(IDC_CHK_BUY_EQUIP_FOR_SELL, &CAuctionDlg::OnBnClickedChkBuyEquipForSell)
	ON_BN_CLICKED(IDC_CHK_STOP_AUCTION_BY_LIMIT, &CAuctionDlg::OnBnClickedChkStopAuctionByLimit)
	ON_BN_CLICKED(IDC_CHK_REGIST_BUYED_ITEM, &CAuctionDlg::OnBnClickedChkRegistBuyedItem)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CAuctionDlg message handlers


void CAuctionDlg::SaveSetting(PAutoSetting pAutoSetting)
{
	AuctionSetting* pAuctionSetting = &pAutoSetting->stAuctionSetting;
	memset(pAuctionSetting, 0, sizeof(AuctionSetting));

	pAuctionSetting->bUse = GET_CHECK(IDC_CHK_USE_AUCTION);
	BOOL bSeller = GET_CHECK(IDC_RDO_IS_SELLER);
	if (bSeller == TRUE)
		pAuctionSetting->bActionType = 0;
	else
		pAuctionSetting->bActionType = 1;

	CString sItem;
	GetDlgItemText(IDC_EDT_GOODS_MIN_PRICE, sItem);
	sItem.Remove(_T(','));
	pAuctionSetting->dwGoodsMinPrice = _tcstoull(sItem, NULL, 10);
/*
#if !DEBUG_MODE
	if (pAuctionSetting->dwGoodsMinPrice < AUCTION_TRADE_MINI_COST)
		pAuctionSetting->dwGoodsMinPrice = AUCTION_TRADE_MINI_COST;
#endif // DEBUG_MODE*/

	GetDlgItemText(IDC_EDT_GOODS_MAX_PRICE, sItem);
	sItem.Remove(_T(','));
	pAuctionSetting->dwGoodsMaxPrice = _tcstoull(sItem, NULL, 10);
/*
#if !DEBUG_MODE
	if (pAuctionSetting->dwGoodsMaxPrice < AUCTION_TRADE_MINI_COST)
		pAuctionSetting->dwGoodsMaxPrice = AUCTION_TRADE_MINI_COST;
#endif*/
	if (pAuctionSetting->dwGoodsMinPrice > pAuctionSetting->dwGoodsMaxPrice)
	{
		QWORD dwTemp = pAuctionSetting->dwGoodsMinPrice;
		pAuctionSetting->dwGoodsMaxPrice = pAuctionSetting->dwGoodsMinPrice;
		pAuctionSetting->dwGoodsMinPrice = dwTemp;
	}

	GetDlgItemText(IDC_EDT_LIMIT_MONEY, sItem);
	sItem.Remove(_T(','));
	pAuctionSetting->dwLimitMoney = _tcstoull(sItem, NULL, 10);
/*
#if !DEBUG_MODE
	if (pAuctionSetting->dwLimitMoney < AUCTION_TRADE_MINI_COST)
		pAuctionSetting->dwLimitMoney = AUCTION_TRADE_MINI_COST;
#endif*/

	pAuctionSetting->bBuyEquipWhenHaveNone = GET_CHECK(IDC_CHK_BUY_EQUIP_FOR_SELL);
	GetDlgItemText(IDC_EDT_BUY_STRANGER_MIN, sItem);
	sItem.Remove(_T(','));
	pAuctionSetting->dwBuyForSellMinPrice = _tcstoull(sItem, NULL, 10);
	pAuctionSetting->bStopAuctionByLimit = GET_CHECK(IDC_CHK_STOP_AUCTION_BY_LIMIT);
	pAuctionSetting->dwBuyCountLimit = m_ctrlAuctionBuyableCountCombo.GetCurSel() + 1;

	pAuctionSetting->bRegistBuyedItemFixedPrice = GET_CHECK(IDC_CHK_REGIST_BUYED_ITEM);
	pAuctionSetting->dwBuyedItemRegistMinPrice = GetDlgItemInt(IDC_EDT_BUYED_ITEM_REGIST_MIN);
	pAuctionSetting->dwBuyedItemRegistMaxPrice = GetDlgItemInt(IDC_EDT_BUYED_ITEM_REGIST_MAX);
}

void CAuctionDlg::LoadSetting(PAutoSetting pAutoSetting)
{
	AuctionSetting* pAuctionSetting = &pAutoSetting->stAuctionSetting;

	SET_CHECK(IDC_CHK_USE_AUCTION, pAuctionSetting->bUse);
	if (pAuctionSetting->bActionType == 0)
	{
		SET_CHECK(IDC_RDO_IS_SELLER, TRUE);
		SET_CHECK(IDC_RDO_IS_BUYER, FALSE);
	}
	else if (pAuctionSetting->bActionType == 1)
	{
		SET_CHECK(IDC_RDO_IS_SELLER, FALSE);
		SET_CHECK(IDC_RDO_IS_BUYER, TRUE);
	}

	CString sItem, strCommanString;
	sItem.Format(_T("%llu"), pAuctionSetting->dwGoodsMinPrice);
	ConvertDataToString(sItem, strCommanString);
	SetDlgItemText(IDC_EDT_GOODS_MIN_PRICE, strCommanString);
	sItem.Format(_T("%llu"), pAuctionSetting->dwGoodsMaxPrice);
	ConvertDataToString(sItem, strCommanString);
	SetDlgItemText(IDC_EDT_GOODS_MAX_PRICE, strCommanString);
	sItem.Format(_T("%llu"), pAuctionSetting->dwLimitMoney);
	ConvertDataToString(sItem, strCommanString);
	SetDlgItemText(IDC_EDT_LIMIT_MONEY, strCommanString);

	SET_CHECK(IDC_CHK_BUY_EQUIP_FOR_SELL, pAuctionSetting->bBuyEquipWhenHaveNone);
	
	sItem.Format(_T("%llu"), pAuctionSetting->dwBuyForSellMinPrice);
	ConvertDataToString(sItem, strCommanString);
	SetDlgItemText(IDC_EDT_BUY_STRANGER_MIN, strCommanString);

	SET_CHECK(IDC_CHK_STOP_AUCTION_BY_LIMIT, pAuctionSetting->bStopAuctionByLimit);
	if (pAuctionSetting->dwBuyCountLimit < 1 || pAuctionSetting->dwBuyCountLimit > MAX_AUCTION_BUY_COUNT)
		pAuctionSetting->dwBuyCountLimit = 1;
	m_ctrlAuctionBuyableCountCombo.SetCurSel(pAuctionSetting->dwBuyCountLimit - 1);

	SET_CHECK(IDC_CHK_REGIST_BUYED_ITEM, pAuctionSetting->bRegistBuyedItemFixedPrice);
	SetDlgItemInt(IDC_EDT_BUYED_ITEM_REGIST_MIN, pAuctionSetting->dwBuyedItemRegistMinPrice);
	SetDlgItemInt(IDC_EDT_BUYED_ITEM_REGIST_MAX, pAuctionSetting->dwBuyedItemRegistMaxPrice);

	UpdateUI();
}

void CAuctionDlg::OnBnClickedChkUseAuction()
{
	UpdateUI();
}

void CAuctionDlg::OnBnClickedRdoIsSeller()
{
	SET_CHECK(IDC_RDO_IS_SELLER, TRUE);
	SET_CHECK(IDC_RDO_IS_BUYER, FALSE);
	UpdateUI();
}

void CAuctionDlg::OnBnClickedRdoIsBuyer()
{
	SET_CHECK(IDC_RDO_IS_SELLER, FALSE);
	SET_CHECK(IDC_RDO_IS_BUYER, TRUE);
	UpdateUI();
}

void CAuctionDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Auction);
}


void CAuctionDlg::OnBnClickedChkBuyEquipForSell()
{
	UpdateUI();
}


void CAuctionDlg::OnBnClickedChkStopAuctionByLimit()
{
	UpdateUI();
}


void CAuctionDlg::OnBnClickedChkRegistBuyedItem()
{
	UpdateUI();
}


HBRUSH CAuctionDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor)
	{
	case CTLCOLOR_BTN:
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() == IDC_CHK_USE_AUCTION ||
			pWnd->GetDlgCtrlID() == IDC_CHK_STOP_AUCTION_BY_LIMIT ||
			pWnd->GetDlgCtrlID() == IDC_RDO_IS_SELLER ||
			pWnd->GetDlgCtrlID() == IDC_CHK_BUY_EQUIP_FOR_SELL ||
			pWnd->GetDlgCtrlID() == IDC_RDO_IS_BUYER ||
			pWnd->GetDlgCtrlID() == IDC_CHK_REGIST_BUYED_ITEM ||
			pWnd->GetDlgCtrlID() == IDC_STATIC1 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC2 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC3 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC4 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC5 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC6 ||
			pWnd->GetDlgCtrlID() == IDC_STATIC7)
		{
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(RGB(255, 0, 0));
			//hbr = (HBRUSH)::GetStockObject(NULL_BRUSH);
		}
		break;
	}
	}

	return hbr;
}
