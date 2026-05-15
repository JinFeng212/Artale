#pragma once
#include "afxcmn.h"

class CClientInfo;
class CEmulatorInfo;

// CPcInfoDlg dialog

class CPcInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPcInfoDlg)

public:
	CPcInfoDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPcInfoDlg();

// Dialog Data
	enum { IDD = IDD_PC_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	virtual void OnOK() {};
	virtual void OnCancel() {};
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	DECLARE_MESSAGE_MAP()

private:
	void InitControls();
	void AdjustControls();
	void RefreshClientInfo();
	void SetListItemInfo(int nListIndex, CClientInfo* pClientInfo);

public:
	void UpdateClientInfo(CClientInfo* pClientInfo);
	void DeleteClientInfo(CClientInfo* pClientInfo);
	void UpdateNumber();
	void StopPCList();
private:
	CListCtrl m_lstPCInfo;
	BOOL	m_bInitControls;
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
