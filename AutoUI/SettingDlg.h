#pragma once
#include "afxwin.h"
#include "afxcmn.h"

class CMajorDlg;
class CDungeonDlg;
class CPartyDlg;
class CHuntDlg;
class CWorldHuntDlg;
class CItemDlg;
class CScheduleDlg;
class CAuctionDlg;
class CForgeDlg;
class CDebugDlg;
class CSkillDlg;
class CShopBuyDlg;

// CSettingDlg dialog

class CSettingDlg : public CDialog
{
	DECLARE_DYNAMIC(CSettingDlg)

public:
	CSettingDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CSettingDlg();

// Dialog Data
	enum { IDD = IDD_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnStart();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnBnClickedBtnSave();
	afx_msg void OnBnClickedBtnSaveAll();
	afx_msg void OnBnClickedBtnLoad();
	afx_msg void OnTcnSelchangeTabSetting(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCbnSelchangeCboFileName();
	afx_msg void OnBnClickedBtnPrevEmul();
	afx_msg void OnBnClickedBtnNextEmul();

	LRESULT OnResetGameSetting(WPARAM w, LPARAM l);
	LRESULT OnUpateUI(WPARAM w, LPARAM l);
	LRESULT OnReloadInvenInfo(WPARAM w, LPARAM l);
	LRESULT OnReloadSkillInfo(WPARAM w, LPARAM l);

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void ReleaseControls();
	void ResetSetting();
	void RefreshSettingNames();

	void SaveSetting(const TCHAR* szFileName);
	void LoadSetting(const TCHAR* szFileName);
	void UpdateUI();
private:
	CMajorDlg*		m_pMajorDlg;
	CDungeonDlg*	m_pDungeonDlg;
	//CPartyDlg*		m_pPartyDlg;
	CHuntDlg*		m_pHuntDlg;
	CWorldHuntDlg*	m_pWorldHuntDlg;
	CItemDlg*		m_pItemDlg;
	CScheduleDlg*	m_pScheduleDlg;
	CAuctionDlg*	m_pAuctionDlg;
	CForgeDlg*		m_pForgeDlg;
	CDebugDlg*		m_pDebugDlg;
	CSkillDlg*		m_pSkillDlg;
	CShopBuyDlg*		m_pShopBuyDlg;

	CComboBox		m_cboFileName;
	CTabCtrl		m_tabSetting;

	CWnd*			m_aryPageWnds[GD_SETTING_PAGE_COUNT];
	CWnd*			m_pCurShowWnd;
	int				m_nCurGameNo;
public:
	void SaveThisSettingToAll(int nSettingIdx);
	void ApplySaveAllSetting(int nSettingIdx);
	CForgeDlg* GetForgeDlg() { return m_pForgeDlg; }
};
