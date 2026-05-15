#pragma once
#include "afxwin.h"
#include "../CommonUI/ColorListBox.h"

// CScheduleDlg dialog

class CScheduleDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CScheduleDlg)

public:
	CScheduleDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CScheduleDlg();

// Dialog Data
	enum { IDD = IDD_SCHEDULE_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnAdd2();
	afx_msg void OnBnClickedBtnDelete2();
	afx_msg void OnBnClickedBtnMoveUp2();
	afx_msg void OnBnClickedBtnMoveDown2();
	afx_msg void OnDblclkLstTotalHuntMode2();
	afx_msg void OnDblclkLstHuntMode2();
	afx_msg void OnBnClickedBtnAdd1();
	afx_msg void OnBnClickedBtnDelete1();
	afx_msg void OnBnClickedBtnMoveUp1();
	afx_msg void OnBnClickedBtnMoveDown1();
	afx_msg void OnDblclkLstTotalHuntMode1();
	afx_msg void OnDblclkLstHuntMode1();
	afx_msg void OnBnClickedBtnAdd0();
	afx_msg void OnBnClickedBtnDelete0();
	afx_msg void OnBnClickedBtnMoveUp0();
	afx_msg void OnBnClickedBtnMoveDown0();
	afx_msg void OnDblclkLstTotalHuntMode0();
	afx_msg void OnDblclkLstHuntMode0();
	afx_msg void OnBnClickedBtnSaveThisAll();

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();

public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadScheduleSetting(AutoSetting* pAutoSetting);

public:
	CColorListBox m_lstTotalMode2;
	CColorListBox m_lstHuntMode2;
	CColorListBox m_lstTotalMode1;
	CColorListBox m_lstHuntMode1;
	CComboBox m_cboThresholdLevel1;
	CDateTimeCtrl m_ctrlDailyInitTime;
	CColorListBox m_lstTotalMode0;
	CColorListBox m_lstHuntMode0;
	CComboBox m_cboThresholdLevel0;
};
