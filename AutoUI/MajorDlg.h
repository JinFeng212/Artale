#pragma once
#include "afxwin.h"


// CMajorDlg dialog

class CMajorDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CMajorDlg)

public:
	CMajorDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMajorDlg();

// Dialog Data
	enum { IDD = IDD_MAJOR_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeCboContinent();

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void RefreshServerList();

public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);
	void RefreshTeleportHuntMode();

private:
	CComboBox m_cboContinent;
	CComboBox m_cboServer;
	CComboBox m_cboCharacter;
	CComboBox m_cboChannel1;
	CComboBox m_cboChannel2;
	CComboBox m_cboChannel3;
	CComboBox m_cboCharacterJob;
	CComboBox m_cboRestRewardType;
	CBrush* m_brushRed;

	int m_nServer;
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg void OnBnClickedChkUseTeleportHunt();
	afx_msg void OnBnClickedRdoTeleportOnlyUpdown();
	afx_msg void OnBnClickedRdoTeleportAlltime();
	CComboBox m_ctrlCharacterChangeRange;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	CComboBox m_ctrlMailCharacNo;
	CComboBox m_ctrlPetPotionPer;
	afx_msg void OnCbnSelchangeCboPetPotionPer();
};
