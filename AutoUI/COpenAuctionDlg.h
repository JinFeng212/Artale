#pragma once


// COpenAuctionDlg

class COpenAuctionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(COpenAuctionDlg)

private:
	int m_nDlgType;
public:
	COpenAuctionDlg(CWnd* pParent = nullptr, int nDlgType = 0);
	virtual ~COpenAuctionDlg();
	virtual BOOL OnInitDialog();

// 
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIG_MULTI_AUCTION };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLvnItemchangedLitOpenAuctionList(NMHDR* pNMHDR, LRESULT* pResult);
	CListCtrl m_ctrlOpenAuctionList;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedChkCheckAll();
};
