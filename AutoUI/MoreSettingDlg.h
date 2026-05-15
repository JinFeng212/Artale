#pragma once


// CMoreSettingDlg dialog

class CMoreSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMoreSettingDlg)

public:
	CMoreSettingDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CMoreSettingDlg();

	void LoadMoreSetting();
	void SaveMoreSetting();
	// Dialog Data
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_MORE_SETTING };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	afx_msg void OnBnClickedChkUseEmulSetting();
	afx_msg void OnCbnSelchangeCboEmulCpu();
	afx_msg void OnCbnSelchangeCboEmulRam();
	afx_msg void OnBnClickedChkBridgeMode();
	afx_msg void OnBnClickedChkUseAuctionGlobal();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
private:
	CComboBox		m_cboEmulCpu;
	CComboBox		m_cboEmulRam;
	CIPAddressCtrl	m_ctrlMyGlobalAddress;
	CComboBox m_ctrlSortWndCnt;
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
