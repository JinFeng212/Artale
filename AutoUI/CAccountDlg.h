#pragma once
#include "afxdialogex.h"
#include "../CommonUI/CGridListCtrlEx/EasyListCtrl.h"


// CAccountDlg dialog

class CAccountDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAccountDlg)

public:
	CAccountDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CAccountDlg();
	void UpdateMode();
protected:
	virtual BOOL OnInitDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_ACCOUNT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEasyListCtrl m_ctrlMultiAccountList;
	afx_msg void OnLvnItemchangedLstMultiAccount(NMHDR* pNMHDR, LRESULT* pResult);
	int GetGameNo() { return m_nGameNo; }
	void SetGameNo(int nGameNo) { m_nGameNo = nGameNo; }
private:
	int m_nGameNo;
public:
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedOk();
	afx_msg LRESULT OnAccountChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBtnSaveAll();
	afx_msg void OnNMRClickLstMultiAccount(NMHDR* pNMHDR, LRESULT* pResult);
protected:
	virtual afx_msg void OnOpenLauncher();
	virtual afx_msg void OnSaveAccountInfo();
	virtual afx_msg void OnDelAccountInfo();
	afx_msg LRESULT OnKickIdle(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedRdoNoUseRotate();
	afx_msg void OnBnClickedRdoOfflineRotate();
	afx_msg void OnBnClickedRdoOnlineRotate();
};
