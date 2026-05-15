// PcInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ManageUI.h"
#include "ManageUIDlg.h"
#include "PcInfoDlg.h"
#include "afxdialogex.h"
#include "ClientInfo.h"
#include "EmulatorInfo.h"

// CPcInfoDlg dialog

IMPLEMENT_DYNAMIC(CPcInfoDlg, CDialogEx)

CPcInfoDlg::CPcInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PC_DIALOG, pParent)
{

}

CPcInfoDlg::~CPcInfoDlg()
{
}

void CPcInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_PC_INFO, m_lstPCInfo);
}


BEGIN_MESSAGE_MAP(CPcInfoDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CPcInfoDlg message handlers

#define LD_UPDATE_PCDATA_TIMER_ID		0x9898
#define LD_UPDATE_PCDATA_INTERVAL		4000

BOOL CPcInfoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();
	AdjustControls();
	m_bInitControls = TRUE;

	SetTimer(LD_UPDATE_PCDATA_TIMER_ID, LD_UPDATE_PCDATA_INTERVAL, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CPcInfoDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here
}

void CPcInfoDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (m_bInitControls == TRUE)
		AdjustControls();
}

void CPcInfoDlg::InitControls()
{
	DWORD dwStyle = m_lstPCInfo.GetStyle();
	m_lstPCInfo.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	m_lstPCInfo.InsertColumn(0, _T("PC"), LVCFMT_CENTER, 200);
	m_lstPCInfo.InsertColumn(1, _T("窗口數"), LVCFMT_CENTER, 100);
	m_lstPCInfo.InsertColumn(2, _T("掛機中"), LVCFMT_CENTER, 100);
	m_lstPCInfo.InsertColumn(3, _T("平均等級"), LVCFMT_CENTER, 100);
	m_lstPCInfo.InsertColumn(4, _T("黃幣縂計"), LVCFMT_CENTER, 120);
	m_lstPCInfo.InsertColumn(5, _T("紅幣縂計"), LVCFMT_CENTER, 120);
	m_lstPCInfo.InsertColumn(6, _T("今日黃幣產出"), LVCFMT_CENTER, 120);
	m_lstPCInfo.InsertColumn(7, _T("今日縂產出"), LVCFMT_CENTER, 120);
	m_lstPCInfo.InsertColumn(8, _T("CPU"), LVCFMT_CENTER, 350);
	m_lstPCInfo.InsertColumn(9, _T("内存"), LVCFMT_CENTER, 200);
	m_lstPCInfo.InsertColumn(10, _T("显卡"), LVCFMT_CENTER, 350);
	m_lstPCInfo.InsertColumn(11, _T("显存"), LVCFMT_CENTER, 200);
}

void CPcInfoDlg::AdjustControls()
{
	int x, y, width, height;
	CRect rcWindow;

	GetClientRect(rcWindow);

	x = 5;	y = 5;
	width = rcWindow.Width() - 10;	height = rcWindow.Height() - 10;
	m_lstPCInfo.MoveWindow(x, y, width, height);

	int nMinWidth = rcWindow.Width() / 20;
	m_lstPCInfo.SetColumnWidth(0, nMinWidth * 2);
	m_lstPCInfo.SetColumnWidth(1, nMinWidth * 1);
	m_lstPCInfo.SetColumnWidth(2, nMinWidth * 1);
	m_lstPCInfo.SetColumnWidth(3, nMinWidth * 1);
	m_lstPCInfo.SetColumnWidth(4, nMinWidth * 1.2);
	m_lstPCInfo.SetColumnWidth(5, nMinWidth * 1.2);
	m_lstPCInfo.SetColumnWidth(6, nMinWidth * 1.2);
	m_lstPCInfo.SetColumnWidth(7, nMinWidth * 1.2);
	m_lstPCInfo.SetColumnWidth(8, nMinWidth * 3.2);
	m_lstPCInfo.SetColumnWidth(9, nMinWidth * 1.8);
	m_lstPCInfo.SetColumnWidth(10, nMinWidth * 3.2);
	m_lstPCInfo.SetColumnWidth(11, nMinWidth * 1.8);
}

void CPcInfoDlg::RefreshClientInfo()
{
	vector<PCGameData*>* aryPCInfo = theMainDlg->GetPCGameInfoArray();

	for (vector<PCGameData*>::iterator itor = aryPCInfo->begin(); itor != aryPCInfo->end(); itor++)
	{
		PCGameData* pGameData = *itor;
		BOOL bExist = FALSE;
		for (int i = 0; i < m_lstPCInfo.GetItemCount(); i++)
		{
			CString strText = m_lstPCInfo.GetItemText(i, 0);
			if (strText.Compare(pGameData->wszPCName) == 0)
			{
				bExist = TRUE;
				break;
			}
		}
		if (bExist)
			continue;
		int nIdx = m_lstPCInfo.InsertItem(m_lstPCInfo.GetItemCount(), _T(""));
		m_lstPCInfo.SetItemText(nIdx, 0, pGameData->wszPCName);
		m_lstPCInfo.SetItemText(nIdx, 1, _T("0"));
		m_lstPCInfo.SetItemText(nIdx, 2, _T("0"));
		CString sItem;
		sItem.Format(_T("%.2f"), theMainDlg->GetAverageLevel(pGameData->wszPCName));
		m_lstPCInfo.SetItemText(nIdx, 3, sItem);

		sItem = theMainDlg->GetNumberFormatString(theMainDlg->GetTotalMoney(pGameData->wszPCName));
		m_lstPCInfo.SetItemText(nIdx, 4, sItem);
		sItem = theMainDlg->GetNumberFormatString(theMainDlg->GetTotalMoney(pGameData->wszPCName, TRUE));
		m_lstPCInfo.SetItemText(nIdx, 5, sItem);
		sItem = theMainDlg->GetNumberFormatString(theMainDlg->GetProductionMoney(pGameData->wszPCName));
		m_lstPCInfo.SetItemText(nIdx, 6, sItem);
		sItem = theMainDlg->GetNumberFormatString(theMainDlg->GetProductionMoney(pGameData->wszPCName, TRUE));
		m_lstPCInfo.SetItemText(nIdx, 7, sItem);
	}
}

void CPcInfoDlg::SetListItemInfo(int nListIndex, CClientInfo* pClientInfo)
{
	CString sItem;
	m_lstPCInfo.SetItemText(nListIndex, 0, pClientInfo->GetComName());
	sItem.Format(_T("%d"), pClientInfo->GetEmulatorCount());
	m_lstPCInfo.SetItemText(nListIndex, 1, sItem);
	sItem.Format(_T("%d"), pClientInfo->GetHunttingCount());
	m_lstPCInfo.SetItemText(nListIndex, 2, sItem);
	sItem.Format(_T("%.2lf"), theMainDlg->GetAverageLevel(pClientInfo->GetComName().GetBuffer()));
	m_lstPCInfo.SetItemText(nListIndex, 3, sItem);
	sItem = theMainDlg->GetNumberFormatString(pClientInfo->GetSumMoney());
	m_lstPCInfo.SetItemText(nListIndex, 4, sItem);
	sItem = theMainDlg->GetNumberFormatString(pClientInfo->GetSumMoney(TRUE));
	m_lstPCInfo.SetItemText(nListIndex, 5, sItem);
	sItem = theMainDlg->GetNumberFormatString(pClientInfo->GetGoldProduction());
	m_lstPCInfo.SetItemText(nListIndex, 6, sItem);
	sItem = theMainDlg->GetNumberFormatString(pClientInfo->GetGoldProduction(TRUE));
	m_lstPCInfo.SetItemText(nListIndex, 7, sItem);
	sItem.Format(_T("%s : %.2lf%%"), pClientInfo->GetCpuName(), (float)pClientInfo->GetCpuUsage());
	m_lstPCInfo.SetItemText(nListIndex, 8, sItem);
	sItem.Format(_T("%.2lf%%"), pClientInfo->GetMemoryPercent());
	m_lstPCInfo.SetItemText(nListIndex, 9, sItem);
	sItem.Format(_T("%s : %d%%"), pClientInfo->GetGpuName(), pClientInfo->GetGpuUsage());
	m_lstPCInfo.SetItemText(nListIndex, 10, sItem);
	sItem.Format(_T("%.2lf%%"), pClientInfo->GetGpuMemoryPercent());
	m_lstPCInfo.SetItemText(nListIndex, 11, sItem);
	m_lstPCInfo.SetItemData(nListIndex, (DWORD_PTR)pClientInfo);
}

void CPcInfoDlg::UpdateClientInfo(CClientInfo* pClientInfo)
{
	BOOL bExist = FALSE;
	int nListCount = m_lstPCInfo.GetItemCount();

	if (pClientInfo != NULL)
	{
		for (int i = 0; i < nListCount; i++)
		{
			/*CClientInfo* pListInfo = (CClientInfo*)m_lstPCInfo.GetItemData(i);
			if (pListInfo == pClientInfo)*/
			CString strComName = m_lstPCInfo.GetItemText(i, 0);
			if(strComName.Compare(pClientInfo->GetComName()) == 0)
			{
				SetListItemInfo(i, pClientInfo);
				bExist = TRUE;
				break;
			}
		}

		if (bExist == FALSE)
		{
			m_lstPCInfo.InsertItem(nListCount, _T(""));
			SetListItemInfo(nListCount, pClientInfo);
		}
	}

	CString strLinkedCom;
	strLinkedCom.Format(_T("在線電腦數量: %d"), m_lstPCInfo.GetItemCount());
	theMainDlg->SetDlgItemText(IDC_STATIC_LINKED_COM_CNT, strLinkedCom);
}

void CPcInfoDlg::DeleteClientInfo(CClientInfo* pClientInfo)
{
	int nListCount = m_lstPCInfo.GetItemCount();
	for (int i = 0; i < nListCount; i++)
	{
		CClientInfo* pListInfo = (CClientInfo*)m_lstPCInfo.GetItemData(i);
		if (pListInfo == pClientInfo)
		{
			m_lstPCInfo.DeleteItem(i);
			break;
		}
	}
}

void CPcInfoDlg::UpdateNumber()
{
	CString sItem = _T("");
	int nListCount = m_lstPCInfo.GetItemCount();
	for (int i = 0; i < nListCount; i++)
	{
		sItem = m_lstPCInfo.GetItemText(i, 4);
		m_lstPCInfo.SetItemText(i, 4, theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstPCInfo.GetItemText(i, 5);
		m_lstPCInfo.SetItemText(i, 5, theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstPCInfo.GetItemText(i, 6);
		m_lstPCInfo.SetItemText(i, 6, theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstPCInfo.GetItemText(i, 7);
		m_lstPCInfo.SetItemText(i, 7, theMainDlg->GetNumberFormatString(sItem));
	}
}

void CPcInfoDlg::StopPCList()
{
	m_lstPCInfo.DeleteAllItems();
	UpdateClientInfo(NULL);
}

void CPcInfoDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	switch (nIDEvent)
	{
	case LD_UPDATE_PCDATA_TIMER_ID:
	{
		RefreshClientInfo();
		break;
	}
	}

	CDialogEx::OnTimer(nIDEvent);
}
