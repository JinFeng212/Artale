#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CHuntDlg dialog

class CSkillDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CSkillDlg)

public:
	CSkillDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CSkillDlg();

// Dialog Data
	enum { IDD = IDD_SKILL_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void InitVariables();

public:
	void SaveSetting(AutoSetting* pAutoSetting, AutoSetting* pOrgSetting = NULL);
	void LoadSetting(AutoSetting* pAutoSetting);
	void LoadAllSkill();
	void ReloadSkillInfo();

private:
	TCHAR	m_arySkillNames[GD_ATTACK_EX_SKILL_COUNT][MEDIUM_STRING_LEN];
	TCHAR	m_aryBuffExNames[GD_BUFF_EX_SKILL_COUNT][MEDIUM_STRING_LEN];
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	//afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
