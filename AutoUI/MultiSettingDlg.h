#pragma once
#include "afxcmn.h"


// CMultiSettingDlg dialog

class CMultiSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMultiSettingDlg)

public:
	CMultiSettingDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMultiSettingDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MULTI_SETTING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ctrlAccountNoList;
	afx_msg void OnBnClickedBtnSelectAll();
	afx_msg void OnBnClickedOk();
};
