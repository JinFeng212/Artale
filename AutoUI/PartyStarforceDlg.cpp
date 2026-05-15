// MultiSettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "PartyStarforceDlg.h"
#include "afxdialogex.h"
#include "AutoUIDlg.h"

// CPartyStarforceDlg dialog

IMPLEMENT_DYNAMIC(CPartyStarforceDlg, CDialogEx)

CPartyStarforceDlg::CPartyStarforceDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PARTY_STARFORCE, pParent)
{

}

CPartyStarforceDlg::~CPartyStarforceDlg()
{
}

void CPartyStarforceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_STARFORCE_FIELD_LIST, m_ctrlStarforceFieldList);
}


BOOL CPartyStarforceDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_ctrlStarforceFieldList.InsertColumn(0, _T(""), LVCFMT_RIGHT, 40);
	m_ctrlStarforceFieldList.InsertColumn(1, _T("星級"), LVCFMT_CENTER, 60);
	m_ctrlStarforceFieldList.SetExtendedStyle(m_ctrlStarforceFieldList.GetExtendedStyle() | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES);

	PSETTING_INFO pAccountSetting = theMainDlg->GetSettingInfo();

	m_ctrlStarforceFieldList.DeleteAllItems();

	for (int i = 0; i < GD_STARFORCE_LEVEL_COUNT; i++)
	{
		CString strTemp;
		strTemp.Format(_T("%d"), g_aryStarforceField[i]);
		m_ctrlStarforceFieldList.InsertItem(i, _T(""));
		m_ctrlStarforceFieldList.SetItemText(i, 1, strTemp);
		m_ctrlStarforceFieldList.SetCheck(i, pAccountSetting->aryStarforceLvList[i]);
	}

	return TRUE;
}

BEGIN_MESSAGE_MAP(CPartyStarforceDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_SELECT_ALL, &CPartyStarforceDlg::OnBnClickedBtnSelectAll)
	ON_BN_CLICKED(IDOK, &CPartyStarforceDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CMultiSettingDlg message handlers


void CPartyStarforceDlg::OnBnClickedBtnSelectAll()
{
	static BOOL bSelectAll = FALSE;
	for (int i = 0; i < m_ctrlStarforceFieldList.GetItemCount(); i++)
		m_ctrlStarforceFieldList.SetCheck(i, !bSelectAll);
	bSelectAll = !bSelectAll;
}


void CPartyStarforceDlg::OnBnClickedOk()
{
	PSETTING_INFO pAccountSetting = theMainDlg->GetSettingInfo();
	for (int i = 0; i < GD_STARFORCE_LEVEL_COUNT; i++)
		pAccountSetting->aryStarforceLvList[i] = m_ctrlStarforceFieldList.GetCheck(i);
	::SendMessage(theMainDlg->GetSafeHwnd(), GD_WM_SAVE_UI_SETTING_NOTICE, 0, 0);

	CDialogEx::OnOK();
}
