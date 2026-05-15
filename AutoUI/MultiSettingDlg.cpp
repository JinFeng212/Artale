// MultiSettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "MultiSettingDlg.h"
#include "afxdialogex.h"
#include "AutoUIDlg.h"

// CMultiSettingDlg dialog

IMPLEMENT_DYNAMIC(CMultiSettingDlg, CDialogEx)

CMultiSettingDlg::CMultiSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_MULTI_SETTING, pParent)
{

}

CMultiSettingDlg::~CMultiSettingDlg()
{
}

void CMultiSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_ACCOUNT_NO_LIST, m_ctrlAccountNoList);
}


BOOL CMultiSettingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_ctrlAccountNoList.InsertColumn(0, _T(""), LVCFMT_RIGHT, 40);
	m_ctrlAccountNoList.InsertColumn(1, _T("编号"), LVCFMT_CENTER, 60);
	m_ctrlAccountNoList.SetExtendedStyle(m_ctrlAccountNoList.GetExtendedStyle() | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES);

	PSETTING_INFO pAccountSetting = theMainDlg->GetSettingInfo();

	m_ctrlAccountNoList.DeleteAllItems();

	int nAccountCounts = pAccountSetting->nAccountCount;
	for (int i = 0; i < nAccountCounts; i++)
	{
		CString strTemp;
		strTemp.Format(_T("%d"), i + 1);
		m_ctrlAccountNoList.InsertItem(i, _T(""));
		m_ctrlAccountNoList.SetItemText(i, 1, strTemp);
		m_ctrlAccountNoList.SetCheck(i, TRUE);
	}

	return TRUE;
}

BEGIN_MESSAGE_MAP(CMultiSettingDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_SELECT_ALL, &CMultiSettingDlg::OnBnClickedBtnSelectAll)
	ON_BN_CLICKED(IDOK, &CMultiSettingDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CMultiSettingDlg message handlers


void CMultiSettingDlg::OnBnClickedBtnSelectAll()
{
	static BOOL bSelectAll = FALSE;
	for (int i = 0; i < m_ctrlAccountNoList.GetItemCount(); i++)
		m_ctrlAccountNoList.SetCheck(i, !bSelectAll);
	bSelectAll = !bSelectAll;
}


void CMultiSettingDlg::OnBnClickedOk()
{
	for (int i = 0; i < theMainDlg->GetSettingInfo()->nAccountCount; i++)
		theMainDlg->m_arySaveAllSetting[i] = m_ctrlAccountNoList.GetCheck(i);

	CDialogEx::OnOK();
}
