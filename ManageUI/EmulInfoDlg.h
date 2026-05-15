#pragma once

#include "../common/Wave.h"
#include "afxwin.h"
#include "../CommonUI/CGridListCtrlEx/EasyListCtrl.h"

#define GD_COLUMN_ID_BASE			0x2026
#define EMUL_COL_NO					1
#define EMUL_COL_COM_NAME			2
#define EMUL_COL_SUB_NO				3
#define EMUL_COL_CARD				4
#define EMUL_COL_REGION				5
#define EMUL_COL_SERVER				6
#define EMUL_COL_CHAR_NAME			7
#define EMUL_COL_CHAR_SLOT_NO		8
#define EMUL_COL_LEVEL				9
#define EMUL_COL_JOBTYPE			10
#define EMUL_COL_BATTLEPOINT		11
#define EMUL_COL_STAR_POINT			12
#define EMUL_COL_GREEN_STAR_POINT	13
#define EMUL_COL_ADVENTURE_POINT	14
#define EMUL_COL_MONEY				15
#define EMUL_COL_RED_MONEY			16
#define EMUL_COL_STOARGE_GOLD		17
#define EMUL_COL_STOARGE_RED_GOLD	18
#define EMUL_COL_SUB_MOENY			19
#define EMUL_COL_SUB_RED_MOENY		20
#define EMUL_COL_EARN_MONEY			21
#define EMUL_COL_EARN_ALLMONEY		22
#define EMUL_COL_EARN_TOTAL_MONEY		23
#define EMUL_COL_EARN_TOTAL_REDMONEY	24
#define EMUL_COL_INVENTORY			25
#define EMUL_COL_PARTY				26
#define EMUL_COL_CHANNEL			27
#define EMUL_COL_RUN_TIME			28
#define EMUL_COL_CUR_POSITION		29
#define EMUL_COL_EXPIRE_DATE		30
#define EMUL_COL_BLOCK_TIME			31


//#define EMUL_COL_MONEY2				14
//#define EMUL_COL_MONEY3				15
//#define EMUL_COL_MONEY4				16
//#define EMUL_COL_MONEY5				17
//#define EMUL_COL_MONEY6				18

class CClientInfo;
class CEmulatorInfo;
class CPopupDlg;

// CEmulInfoDlg dialog

class CEmulInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CEmulInfoDlg)

public:
	CEmulInfoDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEmulInfoDlg();

// Dialog Data
	enum { IDD = IDD_EMUL_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	virtual void OnOK() {};
	virtual void OnCancel() {};
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void AdjustControls();
	void SetListItemInfo(int nListIndex, CEmulatorInfo* pEmulator);
	int GetCorrectColumnNo(int nColumnNo);
	void CheckIdleEmulator(DWORD dwIdleTime);
	void OutputAlarm(CEmulatorInfo* pEmulator);

public:
	void ResortDataColumn(BOOL bRemoveFirst = FALSE);
	void StartMonitor();
	void StopMonitor();
	void Setting2UI();
	void UI2Setting();
	void UpdateAccountInfo();
	void UpdateClientInfo(CClientInfo* pClientInfo);
	void DeleteListItemInfo(CEmulatorInfo* pEmulator);
	void UpdateNumber();
	void RefreshListItemInfo();
	CEmulatorInfo* GetEmulatorInfoOnline(WCHAR* wszPCName, int nGameNo, int nSubNo, int nCharNo);
private:
	CEasyListCtrl	m_lstEmulatorInfo;
	CEdit		m_edtIdleTime;
	CStatic		m_lblIdleTime;
	CButton		m_chkAlarm;

	BOOL		m_bInitControls;

	CWave		m_AlarmSound;
	CPopupDlg* m_pPopupDlg;
	BOOL		m_bUseFoldOnOff;

	CMapStringToString myMap;
public:
	afx_msg void OnBnClickedBtnRecoverPet();
	void OpenPopupDlg(int nGameNo);
	afx_msg void OnBnClickedBtnResort();
	CString GetJobString(DWORD dwJob);
//	afx_msg void OnHdnItemdblclickLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMDblclkLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMClickLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedBtnToggleAutoTradeOff();
	CBitmapButton m_ctrBtnFoldOff;
	CBitmapButton m_ctrlBtnFoldOn;
	afx_msg void OnBnClickedBtnToggleAutoTradeOn();
	void SetFoldOnOff(BOOL bUse);
	afx_msg void OnBnClickedBtnColumnSetting();
	afx_msg void OnColumnMenuChanged(UINT uMenuID);
	afx_msg void OnBnClickedChkPauseUpdate();
	afx_msg void OnBnClickedDeleteBlocked();
	afx_msg void OnBnClickedBtnResetAll();
};
