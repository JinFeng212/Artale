#pragma once
#include "afxcmn.h"


// CMultiSettingDlg dialog

class CPartyStarforceDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPartyStarforceDlg)

public:
	CPartyStarforceDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPartyStarforceDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PARTY_STARFORCE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ctrlStarforceFieldList;
	afx_msg void OnBnClickedBtnSelectAll();
	afx_msg void OnBnClickedOk();
};
