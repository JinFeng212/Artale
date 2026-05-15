// EmulInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ManageUI.h"
#include "ManageUIDlg.h"
#include "EmulInfoDlg.h"
#include "PopupDlg.h"
#include "afxdialogex.h"
#include "../common/dbg.h"


#define CHARSLOT_COL_NO					1
#define CHARSLOT_COL_CHAR_NAME			2
#define CHARSLOT_COL_LEVEL				3
#define CHARSLOT_COL_JOBTYPE			4
#define CHARSLOT_COL_BATTLEPOINT		5
#define CHARSLOT_COL_STAR_POINT			6
#define CHARSLOT_COL_ADVENTURE_POINT	7
#define CHARSLOT_COL_MONEY				8
#define CHARSLOT_COL_RED_MONEY			9
#define CHARSLOT_COL_PET_EXPIRE			10
#define CHARSLOT_COL_INVENTORY			11
#define CHARSLOT_COL_STATUS				12

CPopupDlg::CPopupDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ACCOUNT_DATA, pParent)
{
	m_nGameNo = -1;
}

CPopupDlg::~CPopupDlg()
{
}

void CPopupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_CHARCSLOT_DATA, m_lstCharSlotInfo);
}


BEGIN_MESSAGE_MAP(CPopupDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDCANCEL, &CPopupDlg::OnBnClickedCancel)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LST_CHARCSLOT_DATA, &CPopupDlg::OnLvnItemchangedLstCharcslotData)
	ON_WM_KILLFOCUS()
	ON_BN_CLICKED(IDC_BUTTON1, &CPopupDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


// CEmulInfoDlg message handlers


BOOL CPopupDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CPopupDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here
}


void CPopupDlg::InitControls()
{
	DWORD dwStyle = m_lstCharSlotInfo.GetStyle();
	m_lstCharSlotInfo.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	m_lstCharSlotInfo.InsertHiddenLabelColumn();
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_NO, _T("角色號"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_CHAR_NAME, _T("角色名"), LVCFMT_LEFT, 100);
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_LEVEL, _T("等級"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_JOBTYPE, _T("職業"), LVCFMT_LEFT, 100);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_BATTLEPOINT, _T("戰鬥力"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_ADVENTURE_POINT, _T("冒險點數"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumn(CHARSLOT_COL_STAR_POINT, _T("星力"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_MONEY, _T("黃幣"), LVCFMT_LEFT, 150);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_RED_MONEY, _T("紅幣"), LVCFMT_LEFT, 150);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_PET_EXPIRE, _T("存倉黃幣"), LVCFMT_LEFT, 150);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_INVENTORY, _T("背包"), LVCFMT_LEFT, 60);
	m_lstCharSlotInfo.InsertColumnTrait(CHARSLOT_COL_STATUS, _T("狀態"), LVCFMT_LEFT, 120);
}

void CPopupDlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnCancel();
}

void CPopupDlg::OnLvnItemchangedLstCharcslotData(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CPopupDlg::OnKillFocus(CWnd* pNewWnd)
{
	CDialogEx::OnKillFocus(pNewWnd);

	// TODO: Add your message handler code here
}

void CPopupDlg::RefreshData(int nGameNo)
{
	m_lstCharSlotInfo.DeleteAllItems();
	CEmulInfoDlg* pEmulDlg = theMainDlg->GetEmulInfoDlg();

	WCHAR wszGameAccount[MEDIUM_STRING_LEN] = { 0, };
	PAccountData pAccountData = NULL; // pEmulDlg->GetAccountData(nGameNo);
	if (pAccountData == NULL)
	{
		XMsg(L"Account data is empty");
		return;
	}

	for (int i = 0; i < MAX_CHARAC_SLOT_COUNT_PAGE; i++)
	{
		m_lstCharSlotInfo.InsertItem(i, _T(""));
		CString strTemp;
		strTemp.Format(_T("%d"), i + 1);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_NO, strTemp);
		PEmulInfo pEmulInfo = &pAccountData->arySlotData[i];
		if (pEmulInfo->nLevel == 0)
			continue;
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_CHAR_NAME, pEmulInfo->szCharName);
		strTemp.Format(_T("%d"), pEmulInfo->nLevel);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_LEVEL, strTemp);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_JOBTYPE, pEmulDlg->GetJobString(pEmulInfo->nJob));
		strTemp.Format(_T("%d"), pEmulInfo->nBattlePoint);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_BATTLEPOINT, strTemp);
		strTemp.Format(_T("%d"), pEmulInfo->nStarForce);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_STAR_POINT, strTemp);
		strTemp.Format(_T("%d"), pEmulInfo->nAdventurePoint);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_ADVENTURE_POINT, strTemp);
		strTemp = theMainDlg->GetNumberFormatString(pEmulInfo->nMoney);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_MONEY, strTemp);
		strTemp = theMainDlg->GetNumberFormatString(pEmulInfo->nRedMoney);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_RED_MONEY, strTemp);
		strTemp = theMainDlg->GetNumberFormatString(pEmulInfo->nStorageGold);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_PET_EXPIRE, strTemp);
		strTemp.Format(_T("%d"), pEmulInfo->nInvenEmptySlot);
		m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_INVENTORY, strTemp);
		if(i == pAccountData->nActiveCharcNo - 1)
			m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_STATUS, _T("挂機中"));
		else
			m_lstCharSlotInfo.SetItemText(i, CHARSLOT_COL_STATUS, pEmulInfo->szCurStatus);

		if (!wszGameAccount[0] && pEmulInfo->wszAccountName[0])
			wcscpy_s(wszGameAccount, MEDIUM_STRING_LEN, pEmulInfo->wszAccountName);
	}
	if (wszGameAccount[0])
		SetDlgItemText(IDC_STATIC_ACCOUNT, wszGameAccount);
}
void CPopupDlg::OnBnClickedButton1()
{
	RefreshData(m_nGameNo);
}
