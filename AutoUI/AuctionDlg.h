#pragma once
#include "afxcmn.h"

// CAuctionDlg dialog

class CAuctionDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CAuctionDlg)

public:
	CAuctionDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAuctionDlg();

// Dialog Data
	enum { IDD = IDD_AUCTION_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

private:
	void InitControls();
	void UpdateUI();

	CComboBox m_ctrlAuctionBuyableCountCombo;
public:
	void SaveSetting(PAutoSetting pAutoSetting);
	void LoadSetting(PAutoSetting pAutoSetting);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedChkUseAuction();
	afx_msg void OnBnClickedRdoIsSeller();
	afx_msg void OnBnClickedRdoIsBuyer();
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg void OnBnClickedChkBuyEquipForSell();
	afx_msg void OnBnClickedChkStopAuctionByLimit();
	afx_msg void OnBnClickedChkRegistBuyedItem();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
