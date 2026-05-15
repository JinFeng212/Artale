#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CPartyDlg dialog

class CPartyDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CPartyDlg)

public:
	CPartyDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPartyDlg();

// Dialog Data
	enum { IDD = IDD_PARTY_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnAddMember();
	afx_msg void OnBnClickedBtnDeleteMember();
	afx_msg void OnBnClickedRdoJoinParty();
	afx_msg void OnBnClickedRdoCreateParty();

	DECLARE_MESSAGE_MAP()

	void AddPartyMember(WCHAR* wszName, BOOL bLeader);
	void DeletePartyMember(WCHAR* wszName);
	void RefreshPartyMemberInfo();

private:
	void InitControls();

	int m_nPartyMemberCnt;
	PartyMemInfo m_aryPartyMemberInfo[MAX_PARTY_USER_COUNT];
public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);

public:
	CListCtrl m_ctrlPartyMemberList;
	afx_msg void OnItemchangedLstPartyMember(NMHDR *pNMHDR, LRESULT *pResult);
};
