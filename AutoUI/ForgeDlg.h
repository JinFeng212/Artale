#pragma once


// CForgeDlg dialog

class CForgeDlg : public CChildPageDlg
{
	DECLARE_DYNAMIC(CForgeDlg)

public:
	CForgeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CForgeDlg();

// Dialog Data
	enum { IDD = IDD_FORGE_PAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	void InitControls();
	void UpdateUI();
	void SaveSetting(PAutoSetting pAutoSetting);
	void LoadSetting(PAutoSetting pAutoSetting);
	void DisplayCharacterNo(QWORD qwCharacterNo);
private:
	CComboBox m_cboClothesEnchantLevel;
	CComboBox m_cboCapEnchantLevel;
	CComboBox m_cboShoesEnchantLevel;
	CComboBox m_cboShoulderEnchantLevel;
	CComboBox m_cboLongcoatEnchantLevel;
	CComboBox m_cboSubWeaponEnchantLevel;
public:
	afx_msg void OnBnClickedBtnSaveThisAll();
	afx_msg void OnBnClickedRdoForgeEpicClothes();
	afx_msg void OnBnClickedRdoForgeUniqueClothes();
	afx_msg void OnBnClickedRdoForgeEpicCap();
	afx_msg void OnBnClickedRdoForgeUniqueCap();
	afx_msg void OnBnClickedRdoForgeEpicShoes();
	afx_msg void OnBnClickedRdoForgeUniqueShoes();
	afx_msg void OnBnClickedRdoForgeEpicShoulder();
	afx_msg void OnBnClickedRdoForgeUniqueShoulder();
	afx_msg void OnBnClickedRdoForgeEpicLongcoat();
	afx_msg void OnBnClickedRdoForgeUniqueLongcoat();
	afx_msg void OnBnClickedRdoForgeEpicSubweapon();
	afx_msg void OnBnClickedRdoForgeUniqueSubweapon();
	afx_msg void OnBnClickedChkOpenForgeBeltBox();
	afx_msg void OnBnClickedChkOpenForgeGloveBox();
	afx_msg void OnBnClickedChkForgeWeapon();
	afx_msg void OnBnClickedChkForgeExtraEquip();
	afx_msg void OnBnClickedChkForgeClothes();
	afx_msg void OnBnClickedChkForgeCap();
	afx_msg void OnBnClickedChkForgeShoes();
	afx_msg void OnBnClickedChkForgeShoulder();
	afx_msg void OnBnClickedChkForgeLongcoat();
	afx_msg void OnBnClickedChkForgeSubweapon();
	afx_msg void OnBnClickedChkEnchantClothes();
	afx_msg void OnBnClickedChkEnchantCap();
	afx_msg void OnBnClickedChkEnchantShoes();
	afx_msg void OnBnClickedChkEnchantShoulder();
	afx_msg void OnBnClickedChkEnchantLongcoat();
	afx_msg void OnBnClickedChkEnchantSubweapon();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedRdoForgeRareClothes();
	afx_msg void OnBnClickedRdoForgeRareCap();
	afx_msg void OnBnClickedRdoForgeRareShoes();
	afx_msg void OnBnClickedRdoForgeRareShoulder();
	afx_msg void OnBnClickedRdoForgeRareLongcoat();
	afx_msg void OnBnClickedRdoForgeRareSubweapon();
	afx_msg void OnBnClickedChkEnchantCheckMoney();
	afx_msg void OnBnClickedChkComposeEpicWeapon();
	afx_msg void OnBnClickedBtnCharacterNo();
	afx_msg void OnBnClickedBtnSendPartyRequest();
};
