// CAccountDlg.cpp : implementation file
//

#include "stdafx.h"
#include "afxdialogex.h"
#include "CAccountDlg.h"
#include "AutoManager.h"
#include "resource.h"
#include "../CommonUI/CGridListCtrlEx/CGridColumnTraitEdit.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "MultiSettingDlg.h"


// CAccountDlg dialog

IMPLEMENT_DYNAMIC(CAccountDlg, CDialogEx)

CAccountDlg::CAccountDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_ACCOUNT, pParent)
{
	m_nGameNo = -1;
}

CAccountDlg::~CAccountDlg()
{
}

void CAccountDlg::UpdateMode()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	SET_CHECK(IDC_RDO_NO_USE_ROTATE, pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode == 0);
	SET_CHECK(IDC_RDO_OFFLINE_ROTATE, pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode == 1);
	SET_CHECK(IDC_RDO_ONLINE_ROTATE, pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode == 2);
}

BOOL CAccountDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CString strText;
	strText.Format(_T("%d - 論賬號"), m_nGameNo + 1);
	SetWindowText(strText);

	DWORD dwStyle = m_ctrlMultiAccountList.GetStyle();
	m_ctrlMultiAccountList.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);
	m_ctrlMultiAccountList.InsertColumn(0, _T(""), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(1, _T("No"), LVCFMT_CENTER, 40);
	CGridColumnTraitEdit* pEdit1 = new CGridColumnTraitEdit;
	m_ctrlMultiAccountList.InsertColumnTrait(2, _T("賬號"), LVCFMT_CENTER, 200, -1, pEdit1);
	CGridColumnTraitEdit* pEdit2 = new CGridColumnTraitEdit;
	m_ctrlMultiAccountList.InsertColumnTrait(3, _T("密碼"), LVCFMT_CENTER, 200, -1, pEdit2);
	m_ctrlMultiAccountList.InsertColumn(4, _T("1"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(5, _T("2"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(6, _T("3"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(7, _T("4"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(8, _T("5"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(9, _T("6"), LVCFMT_CENTER, 30);
	m_ctrlMultiAccountList.InsertColumn(10, _T("狀態"), LVCFMT_CENTER, 120);

	m_ctrlMultiAccountList.InsertItem(0, _T(""));
	strText.Format(_T("%d-1"), m_nGameNo + 1);
	m_ctrlMultiAccountList.SetItemText(0, 1, strText);

	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	m_ctrlMultiAccountList.SetItemText(0, 2, pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGameAccount);
	m_ctrlMultiAccountList.SetItemText(0, 3, pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGamePwd);
	m_ctrlMultiAccountList.SetCheck(0, TRUE);
	m_ctrlMultiAccountList.SetItemData(0, theMainDlg->GetAutoManager()->IsAccountCookieExist(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGameAccount));

	for (int i = 0; i < pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateCount; i++)
	{
		int nIdx = m_ctrlMultiAccountList.InsertItem(i + 1, _T(""));
		CString strNo;
		strNo.Format(_T("%d-%d"), m_nGameNo + 1, nIdx + 1);
		m_ctrlMultiAccountList.SetCheck(nIdx, pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i].bUse);
		m_ctrlMultiAccountList.SetItemText(nIdx, 1, strNo);
		m_ctrlMultiAccountList.SetItemText(nIdx, 2, pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i].wszGameAccount);
		m_ctrlMultiAccountList.SetItemText(nIdx, 3, pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i].wszGamePwd);
		m_ctrlMultiAccountList.SetItemData(nIdx, theMainDlg->GetAutoManager()->IsAccountCookieExist(pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i].wszGameAccount));
	}

	UpdateMode();

	SetTimer(ID_TIMER_UPDATE_ACCOUNT, 3000, NULL);
	return TRUE;
}

void CAccountDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_MULTI_ACCOUNT, m_ctrlMultiAccountList);
}



LRESULT CAccountDlg::OnAccountChanged(WPARAM wParam, LPARAM lParam)
{
	CEasyListCtrl* pSrc = NULL;
	if (wParam != IDC_LST_MULTI_ACCOUNT) return 0L;
	pSrc = &m_ctrlMultiAccountList;

	LV_DISPINFO dispinfo;
	memcpy(&dispinfo, (void*)lParam, sizeof(dispinfo));
	int nRow = dispinfo.item.iItem;
	int nCol = dispinfo.item.iSubItem;

	CString strName = dispinfo.item.pszText;
	m_ctrlMultiAccountList.SetItemText(nRow, nCol, strName);

	CString strAccount = m_ctrlMultiAccountList.GetItemText(nRow, 2);
	m_ctrlMultiAccountList.SetItemData(nRow, theMainDlg->GetAutoManager()->IsAccountCookieExist(strAccount.GetBuffer()));

	return 0L;
}

BEGIN_MESSAGE_MAP(CAccountDlg, CDialogEx)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LST_MULTI_ACCOUNT, &CAccountDlg::OnLvnItemchangedLstMultiAccount)
	ON_BN_CLICKED(IDC_BTN_ADD, &CAccountDlg::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DEL, &CAccountDlg::OnBnClickedBtnDel)
	ON_BN_CLICKED(IDOK, &CAccountDlg::OnBnClickedOk)
	ON_MESSAGE(UM_GRID_VALUE_CHANGED, &CAccountDlg::OnAccountChanged)
	ON_BN_CLICKED(IDC_BTN_SAVE_ALL, &CAccountDlg::OnBnClickedBtnSaveAll)
	ON_NOTIFY(NM_RCLICK, IDC_LST_MULTI_ACCOUNT, &CAccountDlg::OnNMRClickLstMultiAccount)

	ON_COMMAND(ID_ROTATE_DEL_ACCOUNT, &CAccountDlg::OnDelAccountInfo)

	ON_MESSAGE(WM_KICKIDLE, OnKickIdle)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_RDO_NO_USE_ROTATE, &CAccountDlg::OnBnClickedRdoNoUseRotate)
	ON_BN_CLICKED(IDC_RDO_OFFLINE_ROTATE, &CAccountDlg::OnBnClickedRdoOfflineRotate)
	ON_BN_CLICKED(IDC_RDO_ONLINE_ROTATE, &CAccountDlg::OnBnClickedRdoOnlineRotate)
END_MESSAGE_MAP()

void CAccountDlg::OnOpenLauncher()
{
	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)CAutoUIDlg::LuanchLauncherThread, NULL, 0, NULL);
}

void CAccountDlg::OnSaveAccountInfo()
{
	if (theMainDlg->GetAutoManager()->TerminateProcessByName(_T("MapleStoryM.exe"), TRUE) == FALSE)
	{
		MessageBox(_T("游戲未啓動"));
		return;
	}
	POSITION pos = m_ctrlMultiAccountList.GetFirstSelectedItemPosition();
	int nItem = m_ctrlMultiAccountList.GetNextSelectedItem(pos);
	int nPosition = (int)nItem;

	CString strAccount = m_ctrlMultiAccountList.GetItemText(nPosition, 2);
	if (theMainDlg->CopyAccountInfo(strAccount.GetBuffer(), TRUE))
		m_ctrlMultiAccountList.SetItemData(nPosition, theMainDlg->GetAutoManager()->IsAccountCookieExist(strAccount.GetBuffer()));
	else
	{
		MessageBox(_T("保存賬號失敗"));
		return;
	}

	theMainDlg->GetAutoManager()->TerminateProcessByName(_T("MapleStoryM.exe"));
	theMainDlg->GetAutoManager()->TerminateProcessByName(_T("nexon_client.exe"));
}

void CAccountDlg::OnDelAccountInfo()
{
	TCHAR wszConfPath[MAX_PATH] = { 0, };
	HRESULT result = SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_CURRENT, wszConfPath);
	wcscat(wszConfPath, _T("\\NexonLauncher\\WebCache\\"));

	POSITION pos = m_ctrlMultiAccountList.GetFirstSelectedItemPosition();
	TCHAR tszAccountPath[MAX_PATH] = { 0, };
	while (pos != NULL)
	{
		int nItem = m_ctrlMultiAccountList.GetNextSelectedItem(pos);
		CString strAccount = m_ctrlMultiAccountList.GetItemText(nItem, 2);
		wsprintf(tszAccountPath, _T("%s%s"), wszConfPath, strAccount.GetBuffer());
		if (PathFileExists(tszAccountPath))
			DeleteDirectory(tszAccountPath);
		m_ctrlMultiAccountList.SetItemData(nItem, theMainDlg->GetAutoManager()->IsAccountCookieExist(strAccount.GetBuffer()));
	}
	
}

void CAccountDlg::OnLvnItemchangedLstMultiAccount(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CAccountDlg::OnBnClickedBtnAdd()
{
	if (m_ctrlMultiAccountList.GetItemCount() >= MAX_ROTATE_COUNT_LIMIT)
		return;
	int nIdx = m_ctrlMultiAccountList.InsertItem(m_ctrlMultiAccountList.GetItemCount(), _T(""));
	CString strNo;
	strNo.Format(_T("%d-%d"), m_nGameNo + 1, nIdx + 1);
	m_ctrlMultiAccountList.SetItemText(nIdx, 1, strNo);
}

void CAccountDlg::OnBnClickedBtnDel()
{
	POSITION pos = m_ctrlMultiAccountList.GetFirstSelectedItemPosition();
	while (pos != NULL)
	{
		int nItem = m_ctrlMultiAccountList.GetNextSelectedItem(pos);
		m_ctrlMultiAccountList.DeleteItem(nItem);
		for (int i = 0; i < m_ctrlMultiAccountList.GetItemCount(); i++)
		{
			CString strNo;
			strNo.Format(_T("%d-%d"), m_nGameNo + 1, i + 1);
			m_ctrlMultiAccountList.SetItemText(i, 1, strNo);
		}
	}
}

void CAccountDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	int nCount = m_ctrlMultiAccountList.GetItemCount();
	if (nCount > 0)
	{
		CString strAcc = m_ctrlMultiAccountList.GetItemText(0, 2);
		CString strPwd = m_ctrlMultiAccountList.GetItemText(0, 3);
		memset(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGameAccount, 0, sizeof(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGameAccount));
		memset(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGamePwd, 0, sizeof(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGamePwd));
		wcscpy(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGameAccount, strAcc.GetBuffer());
		wcscpy(pSettingInfo->aryAccountInfoEx[m_nGameNo].wszGamePwd, strPwd.GetBuffer());
	}

	memset(&pSettingInfo->aryRoAccountInfo[m_nGameNo], 0, sizeof(pSettingInfo->aryRoAccountInfo[m_nGameNo]));
	for (int i = 1; i < nCount; i++)
	{
		CString strAcc = m_ctrlMultiAccountList.GetItemText(i, 2);
		CString strPwd = m_ctrlMultiAccountList.GetItemText(i, 3);
		pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i - 1].bUse = m_ctrlMultiAccountList.GetCheck(i);
		wcscpy(pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i - 1].wszGameAccount, strAcc.GetBuffer());
		wcscpy(pSettingInfo->aryRoAccountInfo[m_nGameNo].aryGameAccount[i - 1].wszGamePwd, strPwd.GetBuffer());
		pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateCount++;
	}

	pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 0;
	if (GET_CHECK(IDC_RDO_NO_USE_ROTATE))
		pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 0;
	else if(GET_CHECK(IDC_RDO_OFFLINE_ROTATE))
		pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 1;
	else if (GET_CHECK(IDC_RDO_ONLINE_ROTATE))
		pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 2;

	theMainDlg->SaveUISetting();



	CDialogEx::OnOK();
}

void CAccountDlg::OnBnClickedBtnSaveAll()
{
}

void CAccountDlg::OnNMRClickLstMultiAccount(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

	CPoint ptCurPos;
	::GetCursorPos(&ptCurPos);
	m_ctrlMultiAccountList.ScreenToClient(&ptCurPos);

	if (m_ctrlMultiAccountList.HitTest(ptCurPos) != -1)
	{
		::GetCursorPos(&ptCurPos);
		CMenu mnFunc;
		mnFunc.LoadMenu(IDR_MN_ROTATE);
		CMenu* pEmulMenu = mnFunc.GetSubMenu(0);
		pEmulMenu->TrackPopupMenu(TPM_LEFTALIGN, ptCurPos.x, ptCurPos.y, this/*::AfxGetMainWnd()*/);
	}

	*pResult = 0;
}

LRESULT CAccountDlg::OnKickIdle(WPARAM wParam, LPARAM lParam)
{
	CWnd::UpdateDialogControls(this, TRUE);
	return LRESULT();
}

void CAccountDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	switch (nIDEvent)
	{
	case ID_TIMER_UPDATE_ACCOUNT:
	{
		if (m_nGameNo > -1)
		{
			PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
			if (pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode == 0)
				break;
			GameSaveData stSaveData;
			
			if (GetSavedDailyData(m_nGameNo, &stSaveData))
			{
				for (int i = 0; i < m_ctrlMultiAccountList.GetItemCount(); i++)
				{
					CString strText = m_ctrlMultiAccountList.GetItemText(i, 2);
					PRotAccData pData = GetRotAccData(&stSaveData, strText.GetBuffer());
					if (pData == NULL) continue;
					if (pData->bEndAccount)
					{
						m_ctrlMultiAccountList.SetItemText(i, 10, _T("【跑完】"));
					}
					else if(pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode == 1 && pData->qwAutoExpireTime > 0)
					{
						CString stRemainTime;
						CString strText;
						QWORD qwValue = pData->qwAutoExpireTime - GetTickCount64();
						if (qwValue > 0)
						{
							int nMinute = qwValue / (1000 * 60);
							int nHour = nMinute / 60;
							nMinute %= 60;
							if (nHour > 0)
								stRemainTime.Format(_T("%d小时"), nHour);
							if (nMinute > 0)
								strText.Format(_T(" %d分鐘"), nMinute);
							stRemainTime.Append(strText);
							m_ctrlMultiAccountList.SetItemText(i, 10, stRemainTime);
						}
					}

					if (theMainDlg->GetAutoManager()->IsAliveClient(m_nGameNo))
					{
						int nAliveAccountNo = stSaveData.nCurOnlineAccIdx;
						if (nAliveAccountNo > -1)
						{
							m_ctrlMultiAccountList.SetItemText(nAliveAccountNo, 10, _T("在綫挂機"));
						}
					}

					if (pData->bEndAccount == FALSE && pData->aryEndAutoPlay[pData->nLastConCharacIdx] == FALSE)
						m_ctrlMultiAccountList.SetItemText(i, pData->nLastConCharacIdx + 4, _T("挂"));

					if (pData->aryEndAutoPlay[0])
						m_ctrlMultiAccountList.SetItemText(i, 4, _T("完"));
					if (pData->aryEndAutoPlay[1])
						m_ctrlMultiAccountList.SetItemText(i, 5, _T("完"));
					if (pData->aryEndAutoPlay[2])
						m_ctrlMultiAccountList.SetItemText(i, 6, _T("完"));
					if (pData->aryEndAutoPlay[3])
						m_ctrlMultiAccountList.SetItemText(i, 7, _T("完"));
					if (pData->aryEndAutoPlay[4])
						m_ctrlMultiAccountList.SetItemText(i, 8, _T("完"));
					if (pData->aryEndAutoPlay[5])
						m_ctrlMultiAccountList.SetItemText(i, 9, _T("完"));
				}
			}
		}
	}
	break;
	}

	CDialogEx::OnTimer(nIDEvent);
}

void CAccountDlg::OnBnClickedRdoNoUseRotate()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 0;
	UpdateMode();
}

void CAccountDlg::OnBnClickedRdoOfflineRotate()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 1;
	UpdateMode();
}

void CAccountDlg::OnBnClickedRdoOnlineRotate()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();
	pSettingInfo->aryRoAccountInfo[m_nGameNo].nRotateMode = 2;
	UpdateMode();
}
