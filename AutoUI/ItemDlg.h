#pragma once
#include "afxcmn.h"


// CItemDlg dialog

class CItemDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CItemDlg)

public:
	CItemDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CItemDlg();

// Dialog Data
	enum { IDD = IDD_ITEM_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnAddAll();
	afx_msg void OnBnClickedBtnDelete();
	afx_msg void OnBnClickedBtnDeleteAll();
	afx_msg void OnDblclkLstAllItemNames(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDblclkLstUseItemNames(NMHDR *pNMHDR, LRESULT *pResult);

	DECLARE_MESSAGE_MAP()

public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);

	BOOL AddItemToUseList(CString strItemName);
private:
	void InitControls();

private:
	CListCtrl m_lstAllItemNames;
	CListCtrl m_lstUseItemNames;
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedBtnAddBuffItem();
	afx_msg void OnNMClickLstUseItemNames(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedBtnRefreshInven();
	void ReloadItemInfo();
	afx_msg void OnBnClickedBtnAddDelItem();
	afx_msg void OnBnClickedBtnDelDelItem();
	CListBox m_lstDelInvenList;
	afx_msg void OnLbnSelchangeLstDelInvenList();
	CListBox m_lstDelItemList;
//	afx_msg void OnLbnSelchangeLstDelItemList();
	afx_msg void OnBnClickedBtnAddDelItemName();
	BOOL AddItemToDelList(CString strItemName);
	afx_msg void OnLbnDblclkLstDelItemList();
	afx_msg void OnLbnSelchangeLstDelItemList();
	afx_msg void OnLbnDblclkLstDelInvenList();
};
