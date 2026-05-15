
// AutoPatchDlg.h : header file
//

#pragma once
#include "afxcmn.h"


// CAutoPatchDlg dialog
class CAutoPatchDlg : public CDialogEx
{
// Construction
public:
	CAutoPatchDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_AUTOPATCH_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnAddressBrowser();
	afx_msg void OnBnClickedBtnAddressBrowserNew();
	afx_msg void OnBnClickedBtnPatternBrowser();
	afx_msg void OnBnClickedBtnPatch();
	afx_msg void OnBnClickedCancel();
	DECLARE_MESSAGE_MAP()

private:
	void InitControls();

	CString GetAddressString(CString strLine, BOOL IsDecimal = FALSE);
	CString GetOffsetString(CString strLine, CString& strClass, CString& strNameSpace);
	CString GetKeyString(CString strLine);
	BOOL IsOffsetAddressPattern(CString strLine);
	BOOL IsFuncAddressPattern(CString strLine);
	BOOL IsGlobalAddressPattern(CString strLine);
	BOOL ChangeValue(CString& strLine, CString strValue);
	CString GetAddressFromPattern(CString strAddrString, BOOL bAllowNamespace, CString strkey);

	BOOL ChangeValue2(CString& strLine, CString strValue, CString strNameSpace);
	CString GetAddress(CString strLine, CString strPattern);
public:
	afx_msg void OnBnClickedRdoKoreanType();
	afx_msg void OnBnClickedRdoGlobalType();
	afx_msg void OnBnClickedRdoCpuX86();
	afx_msg void OnBnClickedRdoCpuArm();
	CString GetFuncAddressFromNewDump(CString strNameSpace, CString strClassName, CString strFuncName, BOOL bAllowNameSpaceNull = FALSE);
	CString GetOffsetFromPattern(CString strKey, CString strClass, CString strNameSpace);
	void ReadNewDumpFile();
	int	CompareNoSpaceString(CString strString1, CString strString2);
	static UINT PatchDumpAddress(void* pParam);
	BYTE* ReadSoFile(int &nSize);
public:
	afx_msg void OnBnClickedBtnIl2cppFileBrowse();
	static UINT PatchSoFileAddress(void* pParam);
	static UINT PatchDumpOffset(void* pParam);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedBtnIl2cppPatch();
	CProgressCtrl m_ctrlProgressDump;
	CProgressCtrl m_ctrlProgressSoFile;
	CStringArray m_aryOrgDumpContent, m_aryNewDumpContent;
	afx_msg void OnBnClickedBtnIl2cppFileBrowse2();
	afx_msg void OnBnClickedBtnPatchOffset();
};
