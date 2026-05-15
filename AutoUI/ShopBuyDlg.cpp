// ShopBuyDlg.cpp : implementation file
//

#include "stdafx.h"
#include "afxdialogex.h"
#include "ShopBuyDlg.h"


// CShopBuyDlg dialog

IMPLEMENT_DYNAMIC(CShopBuyDlg, CDialogEx)

CShopBuyDlg::CShopBuyDlg(CWnd* pParent /*=nullptr*/)
	: CChildPageDlg(IDD_SHOP_BUY, pParent)
{

}

void AddSheetString(CComboBox* pCombo)
{
	pCombo->AddString(_T("1"));
	pCombo->AddString(_T("MAX"));
	pCombo->SetCurSel(0);
}

void CShopBuyDlg::InitControls()
{
	CComboBox* pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_BUY_DAILYDG_CNT);
	AddSheetString(pComboBox);
	pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_BUY_MINIDG_CNT);
	AddSheetString(pComboBox);
	pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_BUY_PYRAMID_CNT);
	AddSheetString(pComboBox);
	pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_BUY_MULUNG_CNT);
	AddSheetString(pComboBox);
	pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_BUY_EVOLVING_CNT);
	AddSheetString(pComboBox);
}

BOOL CShopBuyDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();

	return TRUE;
}

CShopBuyDlg::~CShopBuyDlg()
{
}

void CShopBuyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

void CShopBuyDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	ShopSetting* pShopSetting = &pAutoSetting->stShopSetting;
	memset(pShopSetting, 0, sizeof(ShopSetting));

	pShopSetting->bBuyDailyDGSheet = GET_CHECK(IDC_CHK_BUY_DAILYDG_SHEET);
	pShopSetting->bBuyMiniDGSheet = GET_CHECK(IDC_CHK_BUY_MINI_SHEET);
	pShopSetting->bBuyPyramidSheet = GET_CHECK(IDC_CHK_BUY_PYRAMID_SHEET);
	pShopSetting->bBuyMulungSheet = GET_CHECK(IDC_CHK_BUY_MULUNG_SHEET);
	pShopSetting->bBuyEvolvingSheet = GET_CHECK(IDC_CHK_BUY_EVOLVING_SHEET);

	pShopSetting->nBuyDailyDGCount = ((CComboBox*)GetDlgItem(IDC_CBO_BUY_DAILYDG_CNT))->GetCurSel();
	pShopSetting->nBuyMiniCount = ((CComboBox*)GetDlgItem(IDC_CBO_BUY_MINIDG_CNT))->GetCurSel();
	pShopSetting->nBuyPyramidCount = ((CComboBox*)GetDlgItem(IDC_CBO_BUY_PYRAMID_CNT))->GetCurSel();
	pShopSetting->nBuyMulungCount = ((CComboBox*)GetDlgItem(IDC_CBO_BUY_MULUNG_CNT))->GetCurSel();
	pShopSetting->nEvolvingCount = ((CComboBox*)GetDlgItem(IDC_CBO_BUY_EVOLVING_CNT))->GetCurSel();


	pShopSetting->bNoBuyAfterAuction = GET_CHECK(IDC_CHK_NO_BUY_AFTER_AUCTION);
	pShopSetting->bBuyPyramidForRepair = GET_CHECK(IDC_CHK_BUY_PYRAMID_FORREPAIR);
}

void CShopBuyDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	ShopSetting* pShopSetting = &pAutoSetting->stShopSetting;

	SET_CHECK(IDC_CHK_BUY_DAILYDG_SHEET, pShopSetting->bBuyDailyDGSheet);
	SET_CHECK(IDC_CHK_BUY_MINI_SHEET, pShopSetting->bBuyMiniDGSheet);
	SET_CHECK(IDC_CHK_BUY_PYRAMID_SHEET, pShopSetting->bBuyPyramidSheet);
	SET_CHECK(IDC_CHK_BUY_MULUNG_SHEET, pShopSetting->bBuyMulungSheet);
	SET_CHECK(IDC_CHK_BUY_EVOLVING_SHEET, pShopSetting->bBuyEvolvingSheet);

	((CComboBox*)GetDlgItem(IDC_CBO_BUY_DAILYDG_CNT))->SetCurSel(pShopSetting->nBuyDailyDGCount);
	((CComboBox*)GetDlgItem(IDC_CBO_BUY_MINIDG_CNT))->SetCurSel(pShopSetting->nBuyMiniCount);
	((CComboBox*)GetDlgItem(IDC_CBO_BUY_PYRAMID_CNT))->SetCurSel(pShopSetting->nBuyPyramidCount);
	((CComboBox*)GetDlgItem(IDC_CBO_BUY_MULUNG_CNT))->SetCurSel(pShopSetting->nBuyMulungCount);
	((CComboBox*)GetDlgItem(IDC_CBO_BUY_EVOLVING_CNT))->SetCurSel(pShopSetting->nEvolvingCount);

	SET_CHECK(IDC_CHK_NO_BUY_AFTER_AUCTION, pShopSetting->bNoBuyAfterAuction);
	SET_CHECK(IDC_CHK_BUY_PYRAMID_FORREPAIR, pShopSetting->bBuyPyramidForRepair);
}

BEGIN_MESSAGE_MAP(CShopBuyDlg, CDialogEx)
END_MESSAGE_MAP()


// CShopBuyDlg message handlers
