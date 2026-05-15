// ItemDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "ItemDlg.h"
#include "afxdialogex.h"
#include "SettingDlg.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"
#include "SocketManager.h"
#include "AutoManager.h"

// CItemDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CItemDlg, CDialogEx)

CItemDlg::CItemDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_ITEM_PAGE, pParent)
{

}

CItemDlg::~CItemDlg()
{
}

void CItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_ALL_ITEM_NAMES, m_lstAllItemNames);
	DDX_Control(pDX, IDC_LST_USE_ITEM_NAMES, m_lstUseItemNames);
	DDX_Control(pDX, IDC_LST_DEL_INVEN_LIST, m_lstDelInvenList);
	DDX_Control(pDX, IDC_LST_DEL_ITEM_LIST, m_lstDelItemList);
}


BEGIN_MESSAGE_MAP(CItemDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADD, &CItemDlg::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CItemDlg::OnBnClickedBtnDelete)
	ON_NOTIFY(NM_DBLCLK, IDC_LST_ALL_ITEM_NAMES, &CItemDlg::OnDblclkLstAllItemNames)
	ON_NOTIFY(NM_DBLCLK, IDC_LST_USE_ITEM_NAMES, &CItemDlg::OnDblclkLstUseItemNames)
	ON_BN_CLICKED(IDC_BTN_ADD_ALL, &CItemDlg::OnBnClickedBtnAddAll)
	ON_BN_CLICKED(IDC_BTN_DELETE_ALL, &CItemDlg::OnBnClickedBtnDeleteAll)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CItemDlg::OnBnClickedBtnSaveThisAll)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_ADD_BUFF_ITEM, &CItemDlg::OnBnClickedBtnAddBuffItem)
	ON_NOTIFY(NM_CLICK, IDC_LST_USE_ITEM_NAMES, &CItemDlg::OnNMClickLstUseItemNames)
	ON_BN_CLICKED(IDC_BTN_REFRESH_INVEN, &CItemDlg::OnBnClickedBtnRefreshInven)
	ON_BN_CLICKED(IDC_BTN_ADD_DEL_ITEM, &CItemDlg::OnBnClickedBtnAddDelItem)
	ON_BN_CLICKED(IDC_BTN_DEL_DEL_ITEM, &CItemDlg::OnBnClickedBtnDelDelItem)
	ON_LBN_SELCHANGE(IDC_LST_DEL_INVEN_LIST, &CItemDlg::OnLbnSelchangeLstDelInvenList)
//	ON_LBN_SELCHANGE(IDC_LST_DEL_ITEM_LIST, &CItemDlg::OnLbnSelchangeLstDelItemList)
	ON_BN_CLICKED(IDC_BTN_ADD_DEL_ITEM_NAME, &CItemDlg::OnBnClickedBtnAddDelItemName)
	ON_LBN_DBLCLK(IDC_LST_DEL_ITEM_LIST, &CItemDlg::OnLbnDblclkLstDelItemList)
	ON_LBN_SELCHANGE(IDC_LST_DEL_ITEM_LIST, &CItemDlg::OnLbnSelchangeLstDelItemList)
	ON_LBN_DBLCLK(IDC_LST_DEL_INVEN_LIST, &CItemDlg::OnLbnDblclkLstDelInvenList)
END_MESSAGE_MAP()


// CItemDlg message handlers


BOOL CItemDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	::SetWindowTheme(GetDlgItem(IDC_CHK_AUTO_EQUIP_PET_BUFF)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_NOT_CHECK_PET_BUFF)->GetSafeHwnd(), L"", L"");

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CItemDlg::AddItemToUseList(CString strItemName)
{
	BOOL bAdded = FALSE;
	int nCount = m_lstUseItemNames.GetItemCount();

	if (strItemName.IsEmpty() == FALSE)
	{
		BOOL bExist = FALSE;
		for (int i = 0; i < m_lstUseItemNames.GetItemCount(); i++)
		{
			CString strUseName = m_lstUseItemNames.GetItemText(i, 0);
			if (strUseName == strItemName)
			{
				bExist = TRUE;
				break;
			}
		}
		if (bExist == FALSE)
		{
			m_lstUseItemNames.InsertItem(nCount, strItemName);
			bAdded = TRUE;
		}
	}

	return bAdded;
}

void CItemDlg::OnBnClickedBtnAdd()
{
	int nSelIndex = m_lstAllItemNames.GetSelectionMark();
	if (nSelIndex != -1)
	{
		CString strName;
		strName = m_lstAllItemNames.GetItemText(nSelIndex, 0);
		AddItemToUseList(strName);
	}
}

void CItemDlg::OnBnClickedBtnDelete()
{
	int nSelIndex = m_lstUseItemNames.GetSelectionMark();
	if (nSelIndex != -1)
	{
		m_lstUseItemNames.DeleteItem(nSelIndex);
	}
}


void CItemDlg::OnDblclkLstAllItemNames(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnBnClickedBtnAdd();
	*pResult = 0;
}


void CItemDlg::OnDblclkLstUseItemNames(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnBnClickedBtnDelete();
	*pResult = 0;
}

void CItemDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	ItemSetting* pItemSetting = &pAutoSetting->stItemSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;
	memset(pItemSetting, 0, sizeof(ItemSetting));

	pItemSetting->dwBuffItemCount = m_lstUseItemNames.GetItemCount();
	CString strItem;
	for (DWORD dwIndex = 0; dwIndex < pItemSetting->dwBuffItemCount; dwIndex++)
	{
		strItem	= m_lstUseItemNames.GetItemText(dwIndex, 0);
		_tcscpy(pItemSetting->aryBuffItemNames[dwIndex], strItem);
	}
	pItemSetting->bAutoEquipPetAndBuff = GET_CHECK(IDC_CHK_AUTO_EQUIP_PET_BUFF);
	pItemSetting->bNoEquipPetBuff = GET_CHECK(IDC_CHK_NOT_CHECK_PET_BUFF);
	pItemSetting->bDeleteItems = GET_CHECK(IDC_CHK_AUTO_DEL_ITEMS);
	int nCount = m_lstDelItemList.GetCount();
	if (nCount > MAX_SKILL_COUNT)
		nCount = MAX_SKILL_COUNT;
	pAdditionalSetting->nDelItemCount = nCount;
	memset(pAdditionalSetting->aryDelItemList, 0, sizeof(pAdditionalSetting->aryDelItemList));
	for (int dwIndex = 0; dwIndex < nCount; dwIndex++)
	{
		m_lstDelItemList.GetText(dwIndex, strItem);
		_tcscpy_s(pAdditionalSetting->aryDelItemList[dwIndex], SHORT_STRING_LEN, strItem);
	}
}

void CItemDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	ItemSetting* pItemSetting = &pAutoSetting->stItemSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;

	m_lstUseItemNames.DeleteAllItems();
	for (DWORD dwIndex = 0; dwIndex < pItemSetting->dwBuffItemCount; dwIndex++)
	{
		if (dwIndex >= MAX_BUFF_ITEM_COUNT - 1) break;
		m_lstUseItemNames.InsertItem(dwIndex, pItemSetting->aryBuffItemNames[dwIndex]);
	}
	SET_CHECK(IDC_CHK_AUTO_EQUIP_PET_BUFF, pItemSetting->bAutoEquipPetAndBuff);
	SET_CHECK(IDC_CHK_NOT_CHECK_PET_BUFF, pItemSetting->bNoEquipPetBuff);
	SET_CHECK(IDC_CHK_AUTO_DEL_ITEMS, pItemSetting->bDeleteItems);
	m_lstDelItemList.ResetContent();
	for (DWORD dwIndex = 0; dwIndex < pAdditionalSetting->nDelItemCount; dwIndex++)
	{
		m_lstDelItemList.AddString(pAdditionalSetting->aryDelItemList[dwIndex]);
	}
}

void CItemDlg::InitControls()
{
	DWORD dwStyle = m_lstAllItemNames.GetStyle();
	m_lstAllItemNames.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_lstAllItemNames.InsertColumn(0, _T("名稱"), LVCFMT_LEFT, 300);

	dwStyle = m_lstUseItemNames.GetStyle();
	m_lstUseItemNames.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_lstUseItemNames.InsertColumn(0, _T("名稱"), LVCFMT_LEFT, 300);

	for (int i = 0; i < MAX_BUFF_ITEM_COUNT; i++)
	{
		if (g_aryBuffItemNames[i][0] == 0)
			break;
		m_lstAllItemNames.InsertItem(i, g_aryBuffItemNames[i]);
	}
}



void CItemDlg::OnBnClickedBtnAddAll()
{
	CString strName;
	for (int i = 0; i < m_lstAllItemNames.GetItemCount(); i++)
	{
		strName = m_lstAllItemNames.GetItemText(i, 0);
		AddItemToUseList(strName);
	}
}

void CItemDlg::OnBnClickedBtnDeleteAll()
{
	m_lstUseItemNames.DeleteAllItems();
}


void CItemDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Item);
}


HBRUSH CItemDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor)
	{
	case CTLCOLOR_BTN:
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() == IDC_CHK_AUTO_EQUIP_PET_BUFF || pWnd->GetDlgCtrlID() == IDC_CHK_NOT_CHECK_PET_BUFF)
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


void CItemDlg::OnBnClickedBtnAddBuffItem()
{
	CString strName;
	GetDlgItemText(IDC_EDT_BUFFITEM_NAME, strName);
	AddItemToUseList(strName);
}


void CItemDlg::OnNMClickLstUseItemNames(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	CListCtrl* pListCtrl = (CListCtrl*)GetDlgItem(IDC_LST_USE_ITEM_NAMES);
	int nSelIndex = pListCtrl->GetSelectionMark();

	CString strName;
	if (nSelIndex != -1)
	{
		strName = pListCtrl->GetItemText(nSelIndex, 0);
		SetDlgItemText(IDC_EDT_BUFFITEM_NAME, strName);
	}

	*pResult = 0;
}

void CItemDlg::OnBnClickedBtnRefreshInven()
{
	int nGameNo = GetGameNo();
	XMsg(L"Init Inven Info:%d", nGameNo);
	theMainDlg->GetAutoManager()->InitItemInfo(nGameNo);
	CAClientSocket* pClientSocket = (CAClientSocket*)theMainDlg->GetAutoManager()->GetSocket(nGameNo);
	if(pClientSocket)
		theMainDlg->GetSocketManager()->SendEventPacket(pClientSocket, nGameNo, e_UI_SO_Request_Inven);
}

void CItemDlg::ReloadItemInfo()
{
	CStringArray strList;
	m_lstDelInvenList.ResetContent();
	int nCount = theMainDlg->GetAutoManager()->GetItemCount(GetGameNo());
	for (int i = 0;i < nCount; i++)
	{
		PItemInfo pItemInfo = theMainDlg->GetAutoManager()->GetItemInfo(GetGameNo(), i);
		if (pItemInfo)
		{
			BOOL bFound = FALSE;
			for (int i = 0;i < strList.GetCount(); i++)
			{
				if (strList.GetAt(i).Compare(pItemInfo->szKrName) == 0)
				{
					bFound = TRUE;
					break;
				}
			}
			if (bFound == FALSE)
			{
				m_lstDelInvenList.AddString(pItemInfo->szKrName);
				strList.Add(pItemInfo->szKrName);
			}
		}
	}
}

void CItemDlg::OnBnClickedBtnAddDelItem()
{
	int nSelIndex = m_lstDelInvenList.GetCurSel();
	if (nSelIndex != LB_ERR)
	{
		CString strName;
		m_lstDelInvenList.GetText(nSelIndex, strName);
		AddItemToDelList(strName);
	}
}

void CItemDlg::OnBnClickedBtnDelDelItem()
{
	int nSelIndex = m_lstDelItemList.GetCurSel();
	if (nSelIndex != LB_ERR)
	{
		m_lstDelItemList.DeleteString(nSelIndex);
	}
}

void CItemDlg::OnLbnSelchangeLstDelInvenList()
{
	// TODO: Add your control notification handler code here
}

//void CItemDlg::OnLbnSelchangeLstDelItemList()
//{
	// TODO: Add your control notification handler code here
//}

void CItemDlg::OnBnClickedBtnAddDelItemName()
{
	CString strName;
	GetDlgItemText(IDC_EDT_DELITEM_NAME, strName);
	AddItemToDelList(strName);
}

BOOL CItemDlg::AddItemToDelList(CString strItemName)
{
	BOOL bAdded = FALSE;
	int nCount = m_lstDelItemList.GetCount();

	if (strItemName.IsEmpty() == FALSE)
	{
		BOOL bExist = FALSE;
		for (int i = 0; i < nCount; i++)
		{
			CString strUseName;
			m_lstDelItemList.GetText(i, strUseName);
			if (strUseName == strItemName)
			{
				bExist = TRUE;
				break;
			}
		}
		if (bExist == FALSE)
		{
			m_lstDelItemList.AddString(strItemName);
			bAdded = TRUE;
		}
	}

	return bAdded;
}
void CItemDlg::OnLbnDblclkLstDelItemList()
{
	OnBnClickedBtnDelDelItem();
}

void CItemDlg::OnLbnSelchangeLstDelItemList()
{
	int nSelIndex = m_lstDelItemList.GetCurSel();
	if (nSelIndex != LB_ERR)
	{
		CString strItem;
		m_lstDelItemList.GetText(nSelIndex, strItem);
		SetDlgItemText(IDC_EDT_DELITEM_NAME, strItem);
	}
}

void CItemDlg::OnLbnDblclkLstDelInvenList()
{
	int nSelIndex = m_lstDelInvenList.GetCurSel();
	if (nSelIndex != LB_ERR)
	{
		CString strName;
		m_lstDelInvenList.GetText(nSelIndex, strName);
		AddItemToDelList(strName);
	}
}
