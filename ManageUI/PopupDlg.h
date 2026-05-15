#pragma once

#include "../common/Wave.h"
#include "afxwin.h"
#include "../CommonUI/CGridListCtrlEx/EasyListCtrl.h"
#include "resource.h"

// CPopupDlg dialog

class CPopupDlg : public CDialogEx
{
public:
	CPopupDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPopupDlg();

// Dialog Data
	enum { IDD = IDD_ACCOUNT_DATA };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	virtual void OnOK() {};
	virtual void OnCancel() {};
	afx_msg void OnDestroy();

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();

private:
	CEasyListCtrl	m_lstCharSlotInfo;
	int				m_nGameNo;
public:
	afx_msg void OnBnClickedCancel();
	afx_msg void OnLvnItemchangedLstCharcslotData(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
public:
	int	GetCurGameNo() { return m_nGameNo; }
	void SetCurGameNo(int nGameNo) { m_nGameNo = nGameNo; }
	void RefreshData(int nGameNo);
	afx_msg void OnBnClickedButton1();
};
