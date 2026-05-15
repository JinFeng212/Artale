// COpenAuctionDlg.cpp: 구현 파일
//
#include "stdafx.h"
#include "AutoUI.h"
#include "COpenAuctionDlg.h"
#include "AutoUIDlg.h"
#include "AutoManager.h"
#include "SocketManager.h"
#include "afxdialogex.h"


// COpenAuctionDlg

IMPLEMENT_DYNAMIC(COpenAuctionDlg, CDialogEx)

COpenAuctionDlg::COpenAuctionDlg(CWnd* pParent /*=nullptr*/, int nDlgType /*=0*/)
	: CDialogEx(IDD_DIG_MULTI_AUCTION, pParent)
{
	m_nDlgType = nDlgType;
}

COpenAuctionDlg::~COpenAuctionDlg()
{
}

BOOL COpenAuctionDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_ctrlOpenAuctionList.InsertColumn(0, _T("打開"), LVCFMT_CENTER, 50);
	m_ctrlOpenAuctionList.InsertColumn(1, _T("遊戲號"), LVCFMT_CENTER, 80);
	m_ctrlOpenAuctionList.SetExtendedStyle(m_ctrlOpenAuctionList.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);

	CString strTemp;
	for (int i = 0; i < theMainDlg->GetSettingInfo()->nAccountCount; i++)
	{
		m_ctrlOpenAuctionList.InsertItem(i, _T(""));
		strTemp.Format(_T("%d"), i + 1);
		m_ctrlOpenAuctionList.SetItemText(i, 1, strTemp);
	}

	if (m_nDlgType == 0)
	{
		SetWindowText(_T("打開交易所"));
		SHOW_WND(IDC_CHK_CRAFT_ALL, FALSE);
	}
	else if (m_nDlgType == 1)
	{
		SetWindowText(_T("製作修復卷"));
		SHOW_WND(IDC_CHK_CRAFT_ALL, TRUE);
	}
	return TRUE;
}

void COpenAuctionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIT_OPEN_AUCTION_LIST, m_ctrlOpenAuctionList);
}


BEGIN_MESSAGE_MAP(COpenAuctionDlg, CDialogEx)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIT_OPEN_AUCTION_LIST, &COpenAuctionDlg::OnLvnItemchangedLitOpenAuctionList)
	ON_BN_CLICKED(IDOK, &COpenAuctionDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHK_CHECK_ALL, &COpenAuctionDlg::OnBnClickedChkCheckAll)
END_MESSAGE_MAP()


// COpenAuctionDlg


void COpenAuctionDlg::OnLvnItemchangedLitOpenAuctionList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO:
	*pResult = 0;
}


void COpenAuctionDlg::OnBnClickedOk()
{
	// TODO:
	for (int i = 0; i < m_ctrlOpenAuctionList.GetItemCount(); i++)
	{
		CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
		if(m_ctrlOpenAuctionList.GetCheck(i) == FALSE) continue;
		PCLIENT_INFO pClientInfo = pAutoManager->GetClientInfo(i);
		if (pAutoManager->IsAliveClient(i))
		{
			if(m_nDlgType == 0)
				theMainDlg->GetSocketManager()->SendEventPacket((CAClientSocket*)pClientInfo->dwClientSocket, i, e_UI_SO_OpenAuction_StopAuto);
			else if (m_nDlgType == 1)
			{
				theMainDlg->GetSocketManager()->SendEventPacket((CAClientSocket*)pClientInfo->dwClientSocket, i, e_UI_SO_Craft_Restore_Scroll, GET_CHECK(IDC_CHK_CRAFT_ALL));
			}
		}
	}

	CDialogEx::OnOK();
}


void COpenAuctionDlg::OnBnClickedChkCheckAll()
{
	BOOL bChecked = GET_CHECK(IDC_CHK_CHECK_ALL);
	for (int i = 0; i < m_ctrlOpenAuctionList.GetItemCount(); i++)
		m_ctrlOpenAuctionList.SetCheck(i, bChecked);
}
