
// ManageUIDlg.h : header file
//

#pragma once
#include "afxcmn.h"
#include "afxwin.h"

#define GD_MANAGER_VERSION	L"2.43"

class CMServerSocket;
class CMClientSocket;
class CClientInfo;
class CEmulatorInfo;
class CEmulInfoDlg;
class CPcInfoDlg;

typedef struct _stManagerSetting
{
	int		nIdleTime;
	BOOL	bAlarm;
	int		nUnit;
	BYTE	aryIsColumnHidden[32];
} ManagerSetting, *PManagerSetting;

// CManageUIDlg dialog
class CManageUIDlg : public CDialogEx
{
// Construction
public:
	CManageUIDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MANAGEUI_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	virtual void OnOK() {}
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBnClickedBtnStartStop();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeTabContainer(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSelchangeCboMoneyUnit();

	LRESULT OnAccept(WPARAM w, LPARAM l);
	LRESULT OnConnect(WPARAM w, LPARAM l);
	LRESULT OnDisconnect(WPARAM w, LPARAM l);
	LRESULT OnReceive(WPARAM w, LPARAM l);

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void AdjustControls();
	void SwitchChildWindow(int nIndex);
	void CleanSocket();
	void CleanClients();
	void CleanPCGameData();
	CClientInfo* GetClientInfo(CMClientSocket* pClientSocket);

	BOOL LoadSetting();
	BOOL SaveSetting();

public:
	vector<CClientInfo*>* GetClientInfoArray();
	vector<PCGameData*>* GetPCGameInfoArray();
	__int64 GetTotalMoney(WCHAR* wszComName, BOOL bRedMoney = FALSE);
	float GetAverageLevel(WCHAR* wszComName);
	__int64 GetProductionMoney(WCHAR* wszComName, BOOL bRedMoney = FALSE);
	ManagerSetting* GetSetting();
	CString GetNumberFormatString(CString strText);
	CString GetNumberFormatString(__int64 number);
	CEmulInfoDlg* GetEmulInfoDlg() { return m_pEmulInfoDlg; }

	PCGameData* GetAccountData(WCHAR* wszPCName);
	PCGameData* AddAccountData(WCHAR* wszPCName);
	void SetAccountData(MInfoPacket* pPacket);
	int GetComputerCount() { return m_nComputerCnt; }
private:
	CTabCtrl	m_tabContainer;
	CButton		m_btnStartStop;
	CButton		m_btnCancel;
	CStatic		m_lblMoneyUnit;
	CComboBox	m_cboMoneyUnit;
	BOOL		m_bInitControls;

	CMServerSocket*			m_pServerSocket;
	vector<CClientInfo*>	m_aryClientInfo;

	ManagerSetting	m_stSetting;

	CEmulInfoDlg*	m_pEmulInfoDlg;
	CPcInfoDlg*		m_pPcInfoDlg;
	CWnd*			m_pCurShowWnd;

	int				m_nComputerCnt;
	vector<PCGameData*>		m_aryPCGameInfo;

public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	void DeleteBlockedData();
	void LoadPCData();
	void SavePCData(WCHAR* wszPCName);
	afx_msg void OnColumnMenuChanged(UINT uMenuID);
};
