#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CHuntDlg dialog

class CHuntDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CHuntDlg)

public:
	CHuntDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHuntDlg();

// Dialog Data
	enum { IDD = IDD_HUNT_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedRdoUseGameAuto();
	afx_msg void OnBnClickedRdoUseMyAuto();
	afx_msg void OnBnClickedRdoUseMixAuto();
	afx_msg void OnChangeEdtAccessDistance();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void InitVariables();
	void UpdateAutoHuntUI();

public:
	void SaveSetting(AutoSetting* pAutoSetting, AutoSetting* pOrgSetting = NULL);
	void LoadSetting(AutoSetting* pAutoSetting);
	void LoadAllBuff();
	void ReloadSkillInfo();

private:
	CComboBox m_cboBuff0;
	CComboBox m_cboBuff1;
	CComboBox m_cboBuff2;
	CComboBox m_cboBuff3;
	CComboBox m_cboBuff4;
	CComboBox m_cboBuff5;
	CComboBox m_cboBuff6;
	CComboBox m_cboBuff7;
	CComboBox m_cboBuff8;
	CComboBox m_cboSkill0;
	CComboBox m_cboSkill1;
	CComboBox m_cboSkill2;
	CComboBox m_cboSkill3;
	CComboBox m_cboSkill4;
	CComboBox m_cboSkill5;
	CComboBox m_cboSkill6;
	CSliderCtrl m_sdrAccessDistance;
	CComboBox m_cboGameAutoLevel;

	TCHAR	m_aryBuffNames[GD_BUFF_SKILL_COUNT][MEDIUM_STRING_LEN];
	TCHAR	m_arySkillNames[GD_ATTACK_SKILL_COUNT][MEDIUM_STRING_LEN];
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg void OnBnClickedChkUseEquipedSkill();
	afx_msg void OnBnClickedRdoUseGameautoAfterSelf();
	CComboBox m_ctrlGameHuntConvertLevel;
	afx_msg void OnBnClickedRdoUseToggleHunt();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
