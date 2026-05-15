#pragma once
#include "afxcmn.h"


// CWorldHuntDlg dialog

class CWorldHuntDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CWorldHuntDlg)

public:
	CWorldHuntDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CWorldHuntDlg();

// Dialog Data
	enum { IDD = IDD_WORLD_HUNT_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedRdoNohuntWithParty();
	afx_msg void OnBnClickedRdoSettingParty();
	afx_msg void OnBnClickedRdoRandomParty();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	DECLARE_MESSAGE_MAP()
private:
	void InitControls();

public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);

private:
	CEasyListCtrl m_lstWorldMap;
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg void OnBnClickedChkStarForce();
	afx_msg void OnBnClickedChkEnterBestStarforce();
	afx_msg void OnBnClickedRdoStarforceParty();
	afx_msg void OnBnClickedRdoEmualterParty();
};
