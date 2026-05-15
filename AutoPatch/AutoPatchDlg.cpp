
// AutoPatchDlg.cpp : implementation file
//

#include "stdafx.h"
#include "addr_patch.h"
#include "AutoPatch.h"
#include "AutoPatchDlg.h"
#include "afxdialogex.h"
#include "../common/SF_StrConv.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#pragma warning(disable : 4996)

// CAutoPatchDlg dialog

CAutoPatchDlg::CAutoPatchDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_AUTOPATCH_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAutoPatchDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS_DUMP, m_ctrlProgressDump);
}

BEGIN_MESSAGE_MAP(CAutoPatchDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADDRESS_BROWSER, &CAutoPatchDlg::OnBnClickedBtnAddressBrowser)
	ON_BN_CLICKED(IDC_BTN_PATCH, &CAutoPatchDlg::OnBnClickedBtnPatch)
	ON_BN_CLICKED(IDCANCEL, &CAutoPatchDlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BTN_PATTERN_BROWSER, &CAutoPatchDlg::OnBnClickedBtnPatternBrowser)
	ON_BN_CLICKED(IDC_RDO_KOREAN_TYPE, &CAutoPatchDlg::OnBnClickedRdoKoreanType)
	ON_BN_CLICKED(IDC_RDO_GLOBAL_TYPE, &CAutoPatchDlg::OnBnClickedRdoGlobalType)
	ON_BN_CLICKED(IDC_RDO_CPU_X86, &CAutoPatchDlg::OnBnClickedRdoCpuX86)
	ON_BN_CLICKED(IDC_RDO_CPU_ARM, &CAutoPatchDlg::OnBnClickedRdoCpuArm)
	ON_BN_CLICKED(IDC_BTN_ADDRESS_BROWSER_NEW, &CAutoPatchDlg::OnBnClickedBtnAddressBrowserNew)
	ON_BN_CLICKED(IDC_BTN_IL2CPP_FILE_BROWSE, &CAutoPatchDlg::OnBnClickedBtnIl2cppFileBrowse)
	ON_BN_CLICKED(IDC_BTN_IL2CPP_PATCH, &CAutoPatchDlg::OnBnClickedBtnIl2cppPatch)
	ON_BN_CLICKED(IDC_BTN_IL2CPP_FILE_BROWSE2, &CAutoPatchDlg::OnBnClickedBtnIl2cppFileBrowse2)
	ON_BN_CLICKED(IDC_BTN_PATCH_OFFSET, &CAutoPatchDlg::OnBnClickedBtnPatchOffset)
END_MESSAGE_MAP()


// CAutoPatchDlg message handlers

BOOL CAutoPatchDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	InitControls();
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CAutoPatchDlg::OnBnClickedBtnAddressBrowser()
{
	CString strFileName = _T("");
	CFileDialog dlgFile(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, _T("C# Files (*.cs)|*.cs||"));

	if (dlgFile.DoModal() == IDOK)
	{
		strFileName = dlgFile.GetPathName();
		SetDlgItemText(IDC_EDT_ADDRESS_FILE, strFileName);
	}
}


void CAutoPatchDlg::OnBnClickedBtnPatternBrowser()
{
	CString strFileName = _T("");
	CFileDialog dlgFile(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, _T("Header Files (*.h)|*.h||"));

	if (dlgFile.DoModal() == IDOK)
	{
		strFileName = dlgFile.GetPathName();
		SetDlgItemText(IDC_EDT_PATTERN_FILE, strFileName);
	}
}

void FilterDotString(CString& strLine)
{
	int nLength = strLine.GetLength();
	int nPos = strLine.ReverseFind(L'.');
	while(nPos > -1)
	{
		while (nPos > -1)
		{
			if (strLine.GetAt(nPos) == L' ' || strLine.GetAt(nPos) == L',' || strLine.GetAt(nPos) == L'<' || strLine.GetAt(nPos) == L'>' || strLine.GetAt(nPos) == L'(')
				break;
			strLine.Delete(nPos, 1);
			nPos--;
		}
		nPos = strLine.ReverseFind(L'.');
	}

	
	nPos = strLine.ReverseFind(L'=');
	while (nPos > -1)
	{
		while (nPos < strLine.GetLength())
		{
			if (strLine.GetAt(nPos) == L')' || strLine.GetAt(nPos) == L',')
				break;
			strLine.Delete(nPos, 1);
		}
		nPos = strLine.ReverseFind(L'=');
	}
}

void FilterParameter(CString &strLine)
{
	int nBeginPos = strLine.Find(_T("("));
	CString strDst = strLine.Mid(0, nBeginPos + 1);
	CString strSub = 0;
	CString strSrc = strLine.Mid(nBeginPos + 1);
	int nIdx = 0;
	BOOL bAdded = FALSE;
	if (nBeginPos > -1)
	{
		while (FALSE != AfxExtractSubString(strSub, strSrc, nIdx++, ','))
		{
			int nCommaPos = strSub.ReverseFind(L'.');
			if (nCommaPos > -1)
			{
				strDst.Append(strSub.Mid(nCommaPos + 1));
			}
			else
			{
				strDst.Append(strSub);
			}
			strDst.Append(_T(","));
			bAdded = TRUE;
		}
	}
	if (bAdded)
		strDst = strDst.Mid(0, strDst.GetLength() - 1);
	strLine = strDst;
}

CString CAutoPatchDlg::GetFuncAddressFromNewDump(CString strNameSpace, CString strClassName, CString strFuncName, BOOL bAllowNameSpaceNull/*=FALSE*/)
{
	static CString strPrevLineCode = _T("");
	CString strAddress, strNameSpace2, strClassName2;
	if (!strNameSpace.IsEmpty() && !strClassName.IsEmpty() && !strFuncName.IsEmpty())
	{
		CString strLineDumpCode = _T("");

		if (bAllowNameSpaceNull || (!bAllowNameSpaceNull &&  strNameSpace.Compare(_T("// Namespace: ")) != 0))
		{
			int nNewIdx = 0;

			while (nNewIdx < m_aryNewDumpContent.GetCount())
			{
				strLineDumpCode = m_aryNewDumpContent.GetAt(nNewIdx);
				if (strLineDumpCode.Find(_T("// Namespace:")) > -1)
					strNameSpace2 = strLineDumpCode;
				if (strLineDumpCode.Find(_T(" class ")) > -1 || strLineDumpCode.Find(_T(" struct ")) > -1)
				{
					int nPos = strLineDumpCode.Find(_T("// TypeDefIndex:"));
					if (nPos > -1)
					{
						strClassName2 = strLineDumpCode.Mid(0, nPos);
					}
				}

				if (CompareNoSpaceString(strNameSpace, strNameSpace2) == 0 && CompareNoSpaceString(strClassName, strClassName2) == 0)
				{
					//strLineDumpCode.Remove(' ');
					/*strFuncName.Replace(_T("(optional "), _T("("));
					strFuncName.Replace(_T(", optional "), _T(", "));*/
					strFuncName.Remove(' ');
					
					CString strLineCode = strLineDumpCode;
					/*FilterDotString(strLineCode);*/
					strLineCode.Remove(' ');

					int nAddrPos = strLineCode.Find(strFuncName);
					if (nAddrPos > -1)
					{
						/*int nStartPos = strLineDumpCode.Find(_T("0x"));
						if (nStartPos > 0)
						{
							strAddress = strLineDumpCode.Mid(nStartPos);
						}*/
						int nStartPos = strPrevLineCode.Find(_T("//RVA:0x"));
						if (nStartPos > -1)
						{
							int nEndPos = strPrevLineCode.Find(_T("Offset:0x"));
							strAddress = strPrevLineCode.Mid(nStartPos + 6, nEndPos - nStartPos - 6);
						}
						break;
					}
				}

				nNewIdx++;
				strPrevLineCode = strLineDumpCode;
				strPrevLineCode.Remove(' ');
			}
		}
	}

	return strAddress;
}

CString CAutoPatchDlg::GetOffsetFromPattern(CString strKey, CString strClass, CString strNSpace)
{
	CString strOffset;

	int nOrgIdx = 0;
	CString strLineDumpCode;
	CString strNameSpace;
	CString strClassName;
	CString strFuncName;

	BOOL bFound = FALSE;
	while (nOrgIdx < m_aryNewDumpContent.GetCount())
	{
		strLineDumpCode = m_aryNewDumpContent.GetAt(nOrgIdx);
		if (strLineDumpCode.Find(_T("// Namespace:")) > -1)
		{
			strNameSpace = strLineDumpCode;
			strNameSpace.Remove(_T('\n'));
		}
		if (strLineDumpCode.Find(_T(" class ")) > -1 || strLineDumpCode.Find(_T(" struct ")) > -1)
		{
			int nPos = strLineDumpCode.Find(_T(" // TypeDefIndex:"));
			if (nPos > -1)
			{
				strClassName = strLineDumpCode.Mid(0, nPos);
			}
		}

		int nAddrPos = strLineDumpCode.Find(strKey);
		if (nAddrPos > -1)
		{
			if ((strNSpace.IsEmpty() || strNameSpace.Compare(strNSpace) == 0) &&
				(strClass.IsEmpty() || strClassName.Find(strClass) > -1))
			{
				int nStartPos = strLineDumpCode.Find(_T("// "));
				if (nStartPos > -1)
				{
					nStartPos += 3;
					strOffset = strLineDumpCode.Mid(nStartPos, strLineDumpCode.GetLength() - nStartPos);
				}
				bFound = TRUE;
				break;
			}
		}
		nOrgIdx++;
	}

	return strOffset;
}

CString CAutoPatchDlg::GetAddressFromPattern(CString strAddrString, BOOL bAllowNamespace, CString strkey)
{
	CString strAddress;
	CString strAddrIndex = _T("// RVA: ");
	strAddrIndex.Append(strAddrString);

	int nOrgIdx = 0;
	CString strLineDumpCode;
	CString strNameSpace;
	CString strClassName;
	CString strFuncName;

	BOOL bFound = FALSE;
	while (nOrgIdx < m_aryOrgDumpContent.GetCount())
	{
		strLineDumpCode = m_aryOrgDumpContent.GetAt(nOrgIdx);
		if (strLineDumpCode.Find(_T("// Namespace:")) > -1)
			strNameSpace = strLineDumpCode;
		if (strLineDumpCode.Find(_T(" class ")) > -1 || strLineDumpCode.Find(_T(" struct ")) > -1)
		{
			int nPos = strLineDumpCode.Find(_T("// TypeDefIndex:"));
			if (nPos > -1)
			{
				strClassName = strLineDumpCode.Mid(0, nPos);
			}
		}
			
		int nAddrPos = strLineDumpCode.Find(strAddrIndex);
		if (nAddrPos > -1)
		{
			CString strFunc = m_aryOrgDumpContent.GetAt(nOrgIdx + 1);
			if (strkey.IsEmpty() == FALSE && strFunc.Find(strkey) == -1)
			{
				nOrgIdx++;
				continue;
			}
			strFuncName = strFunc;
			strFuncName.Remove('\t');
			bFound = TRUE;
			break;
		}
		nOrgIdx++;
	}

	if(bFound == TRUE)
		strAddress = GetFuncAddressFromNewDump(strNameSpace, strClassName, strFuncName, bAllowNamespace);

	return strAddress;
}

void CAutoPatchDlg::ReadNewDumpFile()
{
	if (m_aryNewDumpContent.GetCount() > 0)
		return;

	CString strDumpFileNameNew = _T("");
	GetDlgItemText(IDC_EDT_ADDRESS_FILE_NEW, strDumpFileNameNew);
	CStdioFile file3(strDumpFileNameNew, CFile::modeRead | CFile::typeText);

	if (strDumpFileNameNew.IsEmpty() == FALSE)
	{
		CString strItem;
		while (file3.ReadString(strItem) == TRUE)
		{
			m_aryNewDumpContent.Add(strItem);
		}
		file3.Close();
	}
}

int CAutoPatchDlg::CompareNoSpaceString(CString strString1, CString strString2)
{
	strString1.Remove(' ');
	strString2.Remove(' ');
	return strString1.Compare(strString2);
}

UINT CAutoPatchDlg::PatchDumpAddress(void* pParam)
{
	CAutoPatchDlg* pThis = (CAutoPatchDlg*)pParam;
	pThis->GetDlgItem(IDC_BTN_PATCH)->EnableWindow(FALSE);
	pThis->GetDlgItem(IDC_BTN_IL2CPP_PATCH)->EnableWindow(FALSE);

	DWORD dwPatchStarTime = GetTickCount();

	CStringArray aryPattern, aryNewPattern;
	CString strDumpFileName = _T("");
	CString strPatternFileName = _T("");

	pThis->GetDlgItemText(IDC_EDT_ADDRESS_FILE, strDumpFileName);
	pThis->GetDlgItemText(IDC_EDT_PATTERN_FILE, strPatternFileName);

	pThis->m_aryOrgDumpContent.RemoveAll();
	pThis->m_aryNewDumpContent.RemoveAll();
	aryPattern.RemoveAll();

	if (strDumpFileName.IsEmpty() == FALSE && strPatternFileName.IsEmpty() == FALSE)
	{
		CString strItem;
		CStdioFile file1(strDumpFileName, CFile::modeRead | CFile::typeText);

		while (file1.ReadString(strItem) == TRUE)
		{
			pThis->m_aryOrgDumpContent.Add(strItem);
		}
		file1.Close();


		CStdioFile file2(strPatternFileName, CFile::modeRead | CFile::typeText);

		while (file2.ReadString(strItem) == TRUE)
		{
			aryPattern.Add(strItem);
		}
		file2.Close();
	}
	pThis->ReadNewDumpFile();

	pThis->m_ctrlProgressDump.SetRange(0, aryPattern.GetSize());

	aryNewPattern.RemoveAll();

	CString strAddress;
	for (int idxPattern = 0; idxPattern < aryPattern.GetCount(); idxPattern++)
	{
		CString strLinePattern = aryPattern.GetAt(idxPattern);
		if (pThis->IsFuncAddressPattern(strLinePattern) == TRUE)
		{
			CString strAddrString = pThis->GetAddressString(strLinePattern);
			CString strKey = pThis->GetKeyString(strLinePattern);

			if (strAddrString.IsEmpty() == FALSE)
			{
				int nFPos = strLinePattern.Find(_T("_NONAME"));
				if(nFPos > -1)
					strAddress = pThis->GetAddressFromPattern(strAddrString, TRUE, strKey);
				else
					strAddress = pThis->GetAddressFromPattern(strAddrString, FALSE, strKey);

				if (!strAddress.IsEmpty())
				{
					pThis->ChangeValue(strLinePattern, strAddress);
					aryNewPattern.Add(strLinePattern);
				}
			}
		}
		else
		{
			if (strLinePattern.Find(_T("#define ")) == -1)
				aryNewPattern.Add(strLinePattern);
		}
		pThis->m_ctrlProgressDump.SetPos(idxPattern);
		CString strStatus;
		strStatus.Format(_T("%d%%"), (100 * idxPattern) / aryPattern.GetCount());
		pThis->SetDlgItemText(IDC_STATIC_STATUS_DUMP, strStatus);
	}

	TCHAR szAppPath[MAX_PATH] = { 0, };
	GetModuleFileName(NULL, szAppPath, MAX_PATH);
	TCHAR* pTemp = _tcsrchr(szAppPath, _T('\\'));
	if (pTemp != NULL)
		*pTemp = 0;

	CString strNewFile = szAppPath;
	strNewFile += _T("\\");
	if (pThis->IsDlgButtonChecked(IDC_RDO_CPU_ARM))
		strNewFile += _T("addrpatch_arm.h");
	else
		strNewFile += _T("addrpatch_x86.h");
	CStdioFile file(strNewFile, CFile::modeCreate | CFile::modeWrite | CFile::typeText);

	for (int i = 0; i < aryNewPattern.GetCount(); i++)
	{
		CString strLine = aryNewPattern.GetAt(i);
		file.WriteString(strLine);
		file.WriteString(_T("\n"));
	}
	file.Close();
	pThis->SetDlgItemText(IDC_STATIC_STATUS_DUMP, _T("100%"));

	int nSecond = (GetTickCount() - dwPatchStarTime) / 1000;
	CString strTime;
	strTime.Format(_T("Patch Finished, Time elapsed: %d second"), nSecond);
	AfxMessageBox(strTime);
	pThis->GetDlgItem(IDC_BTN_PATCH)->EnableWindow(TRUE);
	pThis->GetDlgItem(IDC_BTN_IL2CPP_PATCH)->EnableWindow(TRUE);

	return 0L;
}

void CAutoPatchDlg::OnBnClickedBtnPatch()
{
	/*CString strLine = L"public static EDA.DICT<QuestDialog.AngelicBusterQuestStatus, ASDF> CheckDressUpBuffBeforeQuest(Task.BinaryFlyweight taskFlyweight, BOOL value = FALSE)";
	FilterDotString(strLine);
	return;*/

	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)PatchDumpAddress, this, 0, NULL);
}


void CAutoPatchDlg::OnBnClickedCancel()
{
	CDialogEx::OnCancel();
}

void CAutoPatchDlg::InitControls()
{
	CButton* pRadioButton = NULL;
	pRadioButton = (CButton*)GetDlgItem(IDC_RDO_KOREAN_TYPE);
	pRadioButton->SetCheck(TRUE);

	pRadioButton = (CButton*)GetDlgItem(IDC_RDO_GLOBAL_TYPE);
	pRadioButton->SetCheck(FALSE);

	CheckDlgButton(IDC_RDO_CPU_ARM, TRUE);
	CheckDlgButton(IDC_RDO_CPU_X86, FALSE);

	CheckDlgButton(IDC_RDO_GLOBAL_TYPE, TRUE);
	CheckDlgButton(IDC_RDO_KOREAN_TYPE, FALSE);

	SetDlgItemText(IDC_EDT_ADDRESS_FILE, _T("D:\\Verion\\Doom\\PatchData\\org.cs"));
	SetDlgItemText(IDC_EDT_ADDRESS_FILE_NEW, _T("D:\\Verion\\Doom\\PatchData\\new.cs"));
	SetDlgItemText(IDC_EDT_PATTERN_FILE, _T("D:\\Verion\\Doom\\PatchData\\addrpatch.h"));
	SetDlgItemText(IDC_EDT_IL2CPP_SO_FILE, _T("D:\\Verion\\Doom\\PatchData\\script.json"));
	SetDlgItemText(IDC_EDT_IL2CPP_SO_FILE2, _T("D:\\Verion\\Doom\\PatchData\\scriptnew.json"));
	SetDlgItemText(IDC_EDT_OFFSET_FILE, _T("D:\\Verion\\Doom\\PatchData\\addroffset.h"));
}

CString CAutoPatchDlg::GetAddressString(CString strLine, BOOL IsDecimal/*=FALSE*/)
{
	CString strAddress = _T("");
	int nPos = strLine.Find(_T("0x"));
	if (nPos > -1)
	{
		int nEndPos = strLine.Find(_T("\t"), nPos);
		if (nEndPos > -1)
		{
			strAddress = strLine.Mid(nPos, nEndPos - nPos);
		}
	}
	DWORD dwAddress = wcstoul(strAddress.GetBuffer(), NULL, 16);
	if (dwAddress > 0)
	{
		if(IsDecimal)
			strAddress.Format(_T("%d"), dwAddress);
		else
			strAddress.Format(_T("0x%X"), dwAddress);
	}

	return strAddress;
}

CString CAutoPatchDlg::GetOffsetString(CString strLine, CString& strClass, CString& strNameSpace)
{
	CString strKey;
	CString strAddress = _T("");
	int nPos = strLine.Find(_T("// "));
	if (nPos > -1)
	{
		strAddress = strLine.Mid(nPos + 3, strLine.GetLength() - nPos - 3);
	}

	nPos = strAddress.Find(_T("->"));
	if (nPos > -1)
	{
		strKey = strAddress.Left(nPos - 1);
		strClass = strAddress.Mid(nPos + 3, strAddress.GetLength() - nPos - 3);
		int nPos = strClass.Find(_T("->"));
		if (nPos > -1)
		{
			strNameSpace = strClass.Mid(nPos + 3, strClass.GetLength() - nPos - 3);
			strClass = strClass.Left(nPos - 1);
		}
	}
	else
		strKey = strAddress;

	return strKey;
}

CString CAutoPatchDlg::GetKeyString(CString strLine)
{
	CString strKey;
	int nPos = strLine.Find(_T("_#Key#_"));
	if (nPos > -1)
	{
		strKey = strLine.Mid(nPos + 8);
	}

	return strKey;
}

BOOL CAutoPatchDlg::IsOffsetAddressPattern(CString strLine)
{
	BOOL bPattern = FALSE;
	CString strPrefix = _T("");
	if (strLine.GetLength() > 15)
	{
		strPrefix = strLine.Left(15);
	}

	if (strPrefix.Compare(_T("#define OFFSET_")) == 0)
		bPattern = TRUE;
	return bPattern;
}

BOOL CAutoPatchDlg::IsFuncAddressPattern(CString strLine)
{
	BOOL bPattern = FALSE;
	CString strPrefix = _T("");
	if (strLine.GetLength() > 15)
	{
		strPrefix = strLine.Left(12);
	}

	CString strGlobalMark = strLine.Mid(12, 8);

	if (strPrefix.Compare(_T("#define ADDR")) == 0 && strGlobalMark.Compare(_T("_GLOBAL_")) != 0)
		bPattern = TRUE;
	return bPattern;
}

BOOL CAutoPatchDlg::IsGlobalAddressPattern(CString strLine)
{
	BOOL bPattern = FALSE;
	CString strPrefix = _T("");
	if (strLine.GetLength() > 15)
	{
		strPrefix = strLine.Left(12);
	}

	CString strGlobalMark = strLine.Mid(12, 8);

	if (strPrefix.Compare(_T("#define ADDR")) == 0 && strGlobalMark.Compare(_T("_GLOBAL_")) == 0)
		bPattern = TRUE;
	return bPattern;
}

BOOL CAutoPatchDlg::ChangeValue(CString& strLine, CString strValue)
{
	BOOL bChange = FALSE;

	int nPos = strLine.Find(_T("0x"));
	if (nPos != -1)
	{
		int nEndPos = strLine.Find(_T("\t"), nPos);
		CString strOldValue = strLine.Mid(nPos, nEndPos - nPos);
		strLine.Replace(strOldValue, strValue);
		bChange = TRUE;
	}

	return bChange;
}

BOOL CAutoPatchDlg::ChangeValue2(CString& strLine, CString strValue, CString strNameSpace)
{
	BOOL bChange = FALSE;
	if (IsFuncAddressPattern(strLine) == TRUE)
	{
		int nPos = strLine.Find(_T("0x"));
		if (nPos != -1)
		{
			int nEndPos = strLine.Find(_T("\t"), nPos);
			CString strOldValue = strLine.Mid(nPos, nEndPos - nPos);
			strLine.Replace(strOldValue, strValue);
			strLine.Append(_T(" "));
			strNameSpace.Replace(_T("// Namespace: "), _T(""));
			if (strNameSpace.IsEmpty())
				strNameSpace = _T("____NO_NAMESPACE____");
			strLine.Append(strNameSpace);
			bChange = TRUE;
		}
	}
	return bChange;
}

CString CAutoPatchDlg::GetAddress(CString strLine, CString strPattern)
{
	CString strAddress = _T("");
	int nPos = strLine.Find(_T("\t"));
	if (nPos != -1)
	{
		CString strLinePattern = strLine.Left(nPos);
		if (strLinePattern == strPattern)
		{
			nPos = strLine.Find(_T("\t0"));
			if (nPos != -1)
			{
				strAddress = strLine.Mid(nPos + 1, 8);
			}
		}
	}
	return strAddress;
}

void CAutoPatchDlg::OnBnClickedRdoKoreanType()
{
	CheckDlgButton(IDC_RDO_GLOBAL_TYPE, FALSE);
	CheckDlgButton(IDC_RDO_KOREAN_TYPE, TRUE);
}


void CAutoPatchDlg::OnBnClickedRdoGlobalType()
{
	CheckDlgButton(IDC_RDO_GLOBAL_TYPE, TRUE);
	CheckDlgButton(IDC_RDO_KOREAN_TYPE, FALSE);
}

void CAutoPatchDlg::OnBnClickedRdoCpuX86()
{
	CheckDlgButton(IDC_RDO_CPU_X86, TRUE);
	CheckDlgButton(IDC_RDO_CPU_ARM, FALSE);
}

void CAutoPatchDlg::OnBnClickedRdoCpuArm()
{
	CheckDlgButton(IDC_RDO_CPU_X86, FALSE);
	CheckDlgButton(IDC_RDO_CPU_ARM, TRUE);
}


void CAutoPatchDlg::OnBnClickedBtnAddressBrowserNew()
{
	CString strFileName = _T("");
	CFileDialog dlgFile(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, _T("C# files (*.cs)|*.cs||"));

	if (dlgFile.DoModal() == IDOK)
	{
		strFileName = dlgFile.GetPathName();
		SetDlgItemText(IDC_EDT_ADDRESS_FILE_NEW, strFileName);
	}
}

BYTE* CAutoPatchDlg::ReadSoFile(int &nSize)
{
	CString strSoFilePath;
	GetDlgItemText(IDC_EDT_IL2CPP_SO_FILE, strSoFilePath);
	if (strSoFilePath.IsEmpty())
	{
		AfxMessageBox(_T("So file path is incorrect!"));
		return NULL;
	}

	FILE*	dumpFile = NULL;
	_tfopen_s(&dumpFile, strSoFilePath, _T("r+b"));
	if (!dumpFile)
	{
		AfxMessageBox(_T("So파일을 읽을수 없습니다"), MB_ICONERROR);
		return NULL;
	}
	// 덤프파일크기얻기
	fseek(dumpFile, 0, SEEK_END);
	INT	nDumpFileSize = (INT)ftell(dumpFile);
	nSize = nDumpFileSize;

	BYTE*	pSharedLibRaw = new BYTE[nDumpFileSize];
	fseek(dumpFile, 0, SEEK_SET);
	fread(pSharedLibRaw, nDumpFileSize, 1, dumpFile);
	fclose(dumpFile);

	return pSharedLibRaw;
}

void CAutoPatchDlg::OnBnClickedBtnIl2cppFileBrowse()
{
	CString strFileName = _T("");
	CFileDialog dlgFile(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, _T("*.json|*.json||"));

	if (dlgFile.DoModal() == IDOK)
	{
		strFileName = dlgFile.GetPathName();
		SetDlgItemText(IDC_EDT_IL2CPP_SO_FILE, strFileName);
	}
}

DWORD CalcFuncAddress(CString strFuncAddress, DWORD dwFuncOffset, BYTE* pSharedLibRaw, int nRawSize, int nFuncExtraOffset)
{
	DWORD dwFuncAddress = _tcstoul(strFuncAddress.GetBuffer(), NULL, 16);
	if (dwFuncAddress == 0)
		return 0;
	if (nRawSize < (int)dwFuncAddress)
		return 0;
	dwFuncAddress += dwFuncOffset;

	DWORD dwData = 0;
	if(!IsBadReadPtr((void*)(pSharedLibRaw + dwFuncAddress), 4))
		dwData = __DWORD(pSharedLibRaw + dwFuncAddress);
	if (dwData == 0)
		return 0;
	DWORD bPositive = dwData & 0x800000;
	dwData &= 0xFFFFFF;
	dwData = dwData << 2;
	DWORD dwResAddress = dwData + dwFuncAddress + 8;
	if (bPositive)
		dwResAddress -= 0x4000000;
	return dwResAddress + nFuncExtraOffset;
}

DWORD CalcGlobalAddress(CString strFuncAddress, DWORD dwFuncOffset, DWORD dwGlobalBaseOffset, BYTE* pSharedLibRaw, int nRawSize, DWORD dwAdditionalOffset, TCHAR* tszComment)
{
	DWORD dwFuncAddress = _tcstoul(strFuncAddress.GetBuffer(), NULL, 16);
	if (dwFuncAddress == 0)
		return 0;
	if (nRawSize < (int)dwFuncAddress)
		return 0;
	dwFuncAddress += dwFuncOffset;

	DWORD dwData = 0;
	if((int)dwFuncAddress < nRawSize)
		dwData = __WORD(pSharedLibRaw + dwFuncAddress);
	if (dwData == 0)
		return 0;
	dwData &= 0xFFF;
	dwData += dwFuncAddress + 8;
	if ((int)dwData > nRawSize)
		return 0;
	if (!IsBadReadPtr((void*)(pSharedLibRaw + dwData), 4))
		dwData = __DWORD(pSharedLibRaw + dwData) + dwFuncAddress + dwGlobalBaseOffset;
	else
		return 0;

	if (_tcscmp(tszComment, _T("BYTEVALUE")) == 0)
		return dwData;

	if ((int)dwData > nRawSize)
		return 0;

	if (!IsBadReadPtr((void*)(pSharedLibRaw + dwData), 4))
		dwData = __DWORD(pSharedLibRaw + dwData/* - 0x1000*/);
	else
		return 0;
	if(((int)dwAdditionalOffset > 0 && dwAdditionalOffset < 0x1000) || ((int)dwAdditionalOffset < 0 && dwAdditionalOffset > 0xFFFFE000))
		dwData += dwAdditionalOffset;
	return dwData;
}

CString GetNameSymbolFromAddress(char* pOrgBuffer, char* pNewBuffer, CString strAddress)
{
	CString strNameSymbol;
	CString strValue;
	strValue.Format(_T(": %s,"), strAddress.GetBuffer());
	char szValue[MAX_PATH] = { 0, };
	SF_WCharToMultiByte(szValue, strValue.GetBuffer());
	char* szFind = strstr(pOrgBuffer, szValue);

	char szResult[64] = { 0, };
	char szRet[MAX_PATH] = { 0, };
	if (szFind != NULL)
	{
		char* szStart = strstr(szFind, "Name");
		if (szStart != NULL)
		{
			char* szEnd = strstr(szStart, ",\n");
			if (szEnd != NULL)
			{
				memcpy(szRet, szStart, szEnd - szStart + 1);
				char* szFind2 = strstr(pNewBuffer, szRet);
				if (szFind2 != NULL)
				{
					char* szAddrStart = NULL;
					for (szAddrStart = szFind2; *szAddrStart != ':'; szAddrStart--);
					if (szAddrStart != NULL)
					{
						szAddrStart += 2;
						char* szAddrEnd = strstr(szAddrStart, ",");
						memcpy(szResult, szAddrStart, szAddrEnd - szAddrStart);
					}
				}
			}
		}
	}
	DWORD dwValue = strtoul(szResult, NULL, 10);
	strNameSymbol.Format(_T("0x%X"), dwValue);

	return strNameSymbol;
}

UINT CAutoPatchDlg::PatchSoFileAddress(void* pParam)
{
	CAutoPatchDlg* pThis = (CAutoPatchDlg*)pParam;

	CStringArray aryPattern, aryNewPattern;
	CString strPatternFileName = _T(""), strOrgJson, strNewJson;
	CString strItem;

	pThis->GetDlgItemText(IDC_EDT_PATTERN_FILE, strPatternFileName);
	pThis->GetDlgItemText(IDC_EDT_IL2CPP_SO_FILE, strOrgJson);
	pThis->GetDlgItemText(IDC_EDT_IL2CPP_SO_FILE2, strNewJson);

	char* pOrgBuffer = NULL;
	FILE* pFile = NULL;
	_wfopen_s(&pFile, strOrgJson.GetBuffer(), L"r");
	if (pFile)
	{
		fseek(pFile, 0, SEEK_END);
		size_t size = ftell(pFile);

		pOrgBuffer = new char[size];
		memset(pOrgBuffer, 0, size);

		rewind(pFile);
		fread(pOrgBuffer, sizeof(char), size, pFile);
		fclose(pFile);

	}
	FILE* pFile2 = NULL;
	_wfopen_s(&pFile2, strNewJson.GetBuffer(), L"r");
	char* pNewBuffer = NULL;
	if (pFile2)
	{
		fseek(pFile2, 0, SEEK_END);
		size_t size = ftell(pFile2);

		pNewBuffer = new char[size];
		memset(pNewBuffer, 0, size);

		rewind(pFile2);
		fread(pNewBuffer, sizeof(char), size, pFile2);
		fclose(pFile2);
	}

	aryPattern.RemoveAll();

	if (strPatternFileName.IsEmpty() == FALSE)
	{
		CStdioFile file2(strPatternFileName, CFile::modeRead | CFile::typeText);
		while (file2.ReadString(strItem) == TRUE)
		{
			aryPattern.Add(strItem);
		}
		file2.Close();
	}

	for (int idxPattern = 0; idxPattern < aryPattern.GetCount(); idxPattern++)
	{
		CString strLinePattern = aryPattern.GetAt(idxPattern);
		if (pThis->IsGlobalAddressPattern(strLinePattern) == TRUE)
		{
			CString strAddrString = pThis->GetAddressString(strLinePattern, TRUE);

			if (strAddrString.IsEmpty() == FALSE)
			{
				CString	strAddress = GetNameSymbolFromAddress(pOrgBuffer, pNewBuffer, strAddrString);

				if (!strAddress.IsEmpty())
				{
					pThis->ChangeValue(strLinePattern, strAddress);
					aryNewPattern.Add(strLinePattern);
				}
			}
		}
		else
		{
			if (strLinePattern.Find(_T("#define ")) == -1)
				aryNewPattern.Add(strLinePattern);
		}
	}

	delete[] pOrgBuffer;
	delete[] pNewBuffer;

	TCHAR szAppPath[MAX_PATH] = { 0, };
	GetModuleFileName(NULL, szAppPath, MAX_PATH);
	TCHAR* pTemp = _tcsrchr(szAppPath, _T('\\'));
	if (pTemp != NULL)
		*pTemp = 0;
	CString strNewFile = szAppPath;
	strNewFile += _T("\\");
	strNewFile += _T("addrpatch_arm_lib.h");

	FILE* saveFile = NULL;
	_tfopen_s(&saveFile, strNewFile, _T("w+b"));

	char szLine[MAX_PATH] = { 0, };

	char	szReturn[2] = { 0x0D, 0x0A };
	for (int i = 0;i < aryNewPattern.GetSize(); i++)
	{
		memset(szLine, 0, sizeof(szLine));
		CString strLine = aryNewPattern.GetAt(i);
		SF_WCharToMultiByte(szLine, strLine.GetBuffer());
		fwrite(szLine, strlen(szLine), 1, saveFile);
		fwrite(szReturn, 2, 1, saveFile);
	}
	fclose(saveFile);
	AfxMessageBox(_T("Patch Global Address Finished"));

	return 0L;
}

void CAutoPatchDlg::OnBnClickedBtnIl2cppPatch()
{
	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)PatchSoFileAddress, this, 0, NULL);
}

void CAutoPatchDlg::OnBnClickedBtnIl2cppFileBrowse2()
{
	CString strFileName = _T("");
	CFileDialog dlgFile(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, _T("*.json|*.json||"));

	if (dlgFile.DoModal() == IDOK)
	{
		strFileName = dlgFile.GetPathName();
		SetDlgItemText(IDC_EDT_IL2CPP_SO_FILE2, strFileName);
	}
}

void CAutoPatchDlg::OnBnClickedBtnPatchOffset()
{
	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)PatchDumpOffset, this, 0, NULL);
}

UINT CAutoPatchDlg::PatchDumpOffset(void* pParam)
{
	CAutoPatchDlg* pThis = (CAutoPatchDlg*)pParam;
	pThis->GetDlgItem(IDC_BTN_PATCH)->EnableWindow(FALSE);
	pThis->GetDlgItem(IDC_BTN_IL2CPP_PATCH)->EnableWindow(FALSE);
	pThis->GetDlgItem(IDC_BTN_PATCH_OFFSET)->EnableWindow(FALSE);
	
	DWORD dwPatchStarTime = GetTickCount();

	CStringArray aryPattern, aryNewPattern;
	CString strDumpFileName = _T("");
	CString strPatternFileName = _T("");

	pThis->GetDlgItemText(IDC_EDT_ADDRESS_FILE, strDumpFileName);
	pThis->GetDlgItemText(IDC_EDT_OFFSET_FILE, strPatternFileName);

	if (pThis->m_aryNewDumpContent.GetCount() == 0)
	{
		pThis->m_aryNewDumpContent.RemoveAll();
	}
	aryPattern.RemoveAll();

	CString strItem;

	if (strPatternFileName.IsEmpty() == FALSE)
	{
		CStdioFile file2(strPatternFileName, CFile::modeRead | CFile::typeText);
		while (file2.ReadString(strItem) == TRUE)
		{
			aryPattern.Add(strItem);
		}
		file2.Close();
	}

	pThis->ReadNewDumpFile();

	pThis->m_ctrlProgressDump.SetRange(0, aryPattern.GetSize());

	aryNewPattern.RemoveAll();

	CString strOffset;
	for (int idxPattern = 0; idxPattern < aryPattern.GetCount(); idxPattern++)
	{
		CString strLinePattern = aryPattern.GetAt(idxPattern);
		if (pThis->IsOffsetAddressPattern(strLinePattern) == TRUE)
		{
			CString strClass, strNameSpace;
			CString strKey = pThis->GetOffsetString(strLinePattern, strClass, strNameSpace);

			if (strKey.IsEmpty() == FALSE)
			{
				/*int nFPos = strLinePattern.Find(_T("_NONAME"));
				if (nFPos > -1)
					strAddress = pThis->GetAddressFromPattern(strAddrString, TRUE, strKey);
				else
					strAddress = pThis->GetAddressFromPattern(strAddrString, FALSE, strKey);*/
				strOffset = pThis->GetOffsetFromPattern(strKey, strClass, strNameSpace);

				if (!strOffset.IsEmpty())
				{
					pThis->ChangeValue(strLinePattern, strOffset);
					aryNewPattern.Add(strLinePattern);
				}
			}
		}
		else
		{
			if (strLinePattern.Find(_T("#define ")) == -1)
				aryNewPattern.Add(strLinePattern);
		}
		pThis->m_ctrlProgressDump.SetPos(idxPattern);
		CString strStatus;
		strStatus.Format(_T("%d%%"), (100 * idxPattern) / aryPattern.GetCount());
		pThis->SetDlgItemText(IDC_STATIC_STATUS_DUMP, strStatus);
	}

	TCHAR szAppPath[MAX_PATH] = { 0, };
	GetModuleFileName(NULL, szAppPath, MAX_PATH);
	TCHAR* pTemp = _tcsrchr(szAppPath, _T('\\'));
	if (pTemp != NULL)
		*pTemp = 0;

	CString strNewFile = szAppPath;
	strNewFile += _T("\\");
	strNewFile += _T("addroffset_Patched.h");
	CStdioFile file(strNewFile, CFile::modeCreate | CFile::modeWrite | CFile::typeText);

	for (int i = 0; i < aryNewPattern.GetCount(); i++)
	{
		CString strLine = aryNewPattern.GetAt(i);
		file.WriteString(strLine);
		file.WriteString(_T("\n"));
	}
	file.Close();
	pThis->SetDlgItemText(IDC_STATIC_STATUS_DUMP, _T("100%"));

	int nSecond = (GetTickCount() - dwPatchStarTime) / 1000;
	CString strTime;
	strTime.Format(_T("Patch Finished, Time elapsed: %d second"), nSecond);
	AfxMessageBox(strTime);
	pThis->GetDlgItem(IDC_BTN_PATCH)->EnableWindow(TRUE);
	pThis->GetDlgItem(IDC_BTN_IL2CPP_PATCH)->EnableWindow(TRUE);

	return 0L;
}