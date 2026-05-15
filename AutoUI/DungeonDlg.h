#pragma once
#include "afxwin.h"


// CDungeonDlg dialog

class CDungeonDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CDungeonDlg)

public:
	CDungeonDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDungeonDlg();

// Dialog Data
	enum { IDD = IDD_DUNGEON_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();

public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);

	void LoadStealSkills(CComboBox *pComboCtrl, int nLevel);
private:
	CComboBox m_cboDailyWeekend;
	CComboBox m_cboDailyDifficulty;
	CComboBox m_cboPyramidDifficulty;
	CComboBox m_cboEliteDifficulty;
	CComboBox m_cboZakumDifficulty;
	CComboBox m_cboPinkDifficulty;
	CComboBox m_cboHorntailDifficulty;
	CComboBox m_cboFemalDifficulty;
	CComboBox m_cboMonsterTime;
	CComboBox m_cboMiniTime;

	TCHAR	m_aryStealNames[4][MEDIUM_STRING_LEN];
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	CComboBox m_ctrlStealSkillLv1;
	CComboBox m_ctrlStealSkillLv30;
	CComboBox m_ctrlStealSkillLv60;
	CComboBox m_ctrlStealSkillLv100;
	afx_msg void OnDtnDatetimechangeEliiteDungeonStartTime12(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDtnDatetimechangeEliiteDungeonStartTime20(NMHDR *pNMHDR, LRESULT *pResult);
};
