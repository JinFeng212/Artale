#pragma once
#include "afxcmn.h"
#include "resource.h"


// CShopBuyDlg dialog

class CShopBuyDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CShopBuyDlg)

public:
	CShopBuyDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CShopBuyDlg();

// Dialog Data
	enum { IDD = IDD_SHOP_BUY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	void SaveSetting(AutoSetting* pAutoSetting);
	void LoadSetting(AutoSetting* pAutoSetting);
	void InitControls();
};
