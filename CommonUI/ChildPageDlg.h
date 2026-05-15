#pragma once


// CChildPageDlg dialog

class CChildPageDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChildPageDlg)

public:
	CChildPageDlg(UINT nIDTemplate, CWnd* pParentWnd);   // standard constructor
	virtual ~CChildPageDlg();

	int GetGameNo();
	void SetGameNo(int nGameNo);
// Dialog Data
protected:
	int m_nGameNo;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnOK();
	virtual void OnCancel();

	DECLARE_MESSAGE_MAP()

};
