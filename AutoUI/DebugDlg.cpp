// DebugDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "DebugDlg.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "SocketManager.h"
#include "AutoManager.h"
#include "afxdialogex.h"

#define MAX_HOOK_PARAM_NUM	20
#define MAX_RUN_CODE_NUM	50
// CDebugDlg dialog

IMPLEMENT_DYNAMIC(CDebugDlg, CDialogEx)

CDebugDlg::CDebugDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_DEVELOP_TEST, pParent)
{

}

CDebugDlg::~CDebugDlg()
{
}

void CDebugDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

void CDebugDlg::InitControl()
{
	CString strTemp;
	CComboBox* pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_HOOK_PARAM_COUNT);
	for (int i = 0; i <= MAX_HOOK_PARAM_NUM; i++)
	{
		strTemp.Format(_T("%d"), i);
		pComboBox->AddString(strTemp);
	}
	pComboBox->SetCurSel(0);

	pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_RUN_CODE_NO);
	for (int i = 0; i < MAX_RUN_CODE_NUM; i++)
	{
		strTemp.Format(_T("%d"), i + 1);
		pComboBox->AddString(strTemp);
	}
	pComboBox->SetCurSel(0);

	SET_CHECK(IDC_CHK_READ_REAL, TRUE);
	SET_CHECK(IDC_RDO_READ_BYTE, TRUE);
	SetDlgItemText(IDC_EDT_READ_BYTE_SIZE, _T("0x200"));
	SET_CHECK(IDC_RDO_READ_WORD, FALSE);
	SET_CHECK(IDC_RDO_READ_DWORD, FALSE);
	SET_CHECK(IDC_RDO_READ_CHAR, FALSE);
	SET_CHECK(IDC_RDO_READ_WCHAR, FALSE);

	SET_CHECK(IDC_CHK_WRITE_REAL, TRUE);

	SET_CHECK(IDC_CHK_HOOK_REAL, FALSE);
	SET_CHECK(IDC_CHK_HOOK_IGNORE, FALSE);
}

BOOL CDebugDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	InitControl();

	return TRUE;
}

BEGIN_MESSAGE_MAP(CDebugDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_READ, &CDebugDlg::OnBnClickedBtnRead)
	ON_BN_CLICKED(IDC_BTN_WRITE, &CDebugDlg::OnBnClickedBtnWrite)
	ON_BN_CLICKED(IDC_BTN_HOOK, &CDebugDlg::OnBnClickedBtnHook)
	ON_BN_CLICKED(IDC_BTN_UNHOOK, &CDebugDlg::OnBnClickedBtnUnhook)
	ON_BN_CLICKED(IDC_BTN_RUN_CODE, &CDebugDlg::OnBnClickedBtnRunCode)
	ON_EN_CHANGE(IDC_EDIT2, &CDebugDlg::OnEnChangeEdit2)
	ON_EN_CHANGE(IDC_EDIT3, &CDebugDlg::OnEnChangeEdit3)
	ON_EN_CHANGE(IDC_EDIT5, &CDebugDlg::OnEnChangeEdit5)
	ON_EN_CHANGE(IDC_EDIT6, &CDebugDlg::OnEnChangeEdit6)
	ON_EN_CHANGE(IDC_EDIT4, &CDebugDlg::OnEnChangeEdit4)
	ON_EN_CHANGE(IDC_EDIT7, &CDebugDlg::OnEnChangeEdit7)
	ON_BN_CLICKED(IDC_BTN_INJECT, &CDebugDlg::OnBnClickedBtnInject)
END_MESSAGE_MAP()


// CDebugDlg message handlers


void CDebugDlg::OnBnClickedBtnRead()
{
	ReadMemoryPacket stPacket;
	memset(&stPacket, 0, sizeof(stPacket));

	stPacket.dwLen = sizeof(stPacket);
	stPacket.nOpcode = e_UI_SO_ReadMemory;
	stPacket.nEmulNo = GetGameNo();

	CString strTemp;
	GetDlgItemText(IDC_EDT_READ_ADDRESS, strTemp);
	stPacket.qwAddress = _tcstoull(strTemp, NULL, 16);
	stPacket.bRealAddress = GET_CHECK(IDC_CHK_READ_REAL);
	stPacket.dwReadType = 0;
	if (GET_CHECK(IDC_RDO_READ_BYTE) == TRUE)
		stPacket.dwReadType = 0;
	else if (GET_CHECK(IDC_RDO_READ_WORD) == TRUE)
		stPacket.dwReadType = 1;
	else if (GET_CHECK(IDC_RDO_READ_DWORD) == TRUE)
		stPacket.dwReadType = 2;
	else if (GET_CHECK(IDC_RDO_READ_CHAR) == TRUE)
		stPacket.dwReadType = 3;
	else if (GET_CHECK(IDC_RDO_READ_WCHAR) == TRUE)
		stPacket.dwReadType = 4;
	CString strSize;
	GetDlgItemText(IDC_EDT_READ_BYTE_SIZE, strSize);
	stPacket.dwBytes = wcstoul(strSize, NULL, 16);

	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(GetGameNo());
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	pSocketManager->SendPacket((CAClientSocket*)dwSocket, &stPacket);
}


void CDebugDlg::OnBnClickedBtnWrite()
{
	WriteMemoryPacket stPacket;
	memset(&stPacket, 0, sizeof(stPacket));

	stPacket.dwLen = sizeof(stPacket);
	stPacket.nOpcode = e_UI_SO_WriteMemory;
	stPacket.nEmulNo = GetGameNo();

	CString strTemp;
	GetDlgItemText(IDC_EDT_WRITE_ADDRESS, strTemp);
	stPacket.qwAddress = _tcstoull(strTemp, NULL, 16);
	stPacket.bRealAddress = GET_CHECK(IDC_CHK_WRITE_REAL);

	GetDlgItemText(IDC_EDT_WRITE_VALUE, strTemp);
	strTemp.Replace(_T(" "), _T(""));

	stPacket.dwWriteType = 0;
	int nBytes = strTemp.GetLength();
	if (nBytes % 2 == 0)
		nBytes /= 2;
	else
		nBytes = nBytes / 2 + 1;
	stPacket.dwBytes = nBytes;

	int nStart = 0;
	int nCount = 2;
	CString strByte = _T("");
	for (int i = strTemp.GetLength() - 1; i >= 0; i -= 2)
	{
		nStart = i - 1;
		nCount = 2;
		if (nStart < 0)
		{
			nStart = 0;
			nCount = 1;
		}
		strByte = strTemp.Mid(nStart, nCount);
		stPacket.buffer[nBytes - 1] = (BYTE)_tcstol(strByte, NULL, 16);
		nBytes--;
	}

	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(GetGameNo());
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	pSocketManager->SendPacket((CAClientSocket*)dwSocket, &stPacket);
}


void CDebugDlg::OnBnClickedBtnHook()
{
	HookPacket stPacket;
	memset(&stPacket, 0, sizeof(stPacket));

	stPacket.dwLen = sizeof(stPacket);
	stPacket.nOpcode = e_UI_SO_HookFunc;
	stPacket.nEmulNo = GetGameNo();

	CString strTemp;
	GetDlgItemText(IDC_EDT_HOOK_ADDRESS, strTemp);
	stPacket.dwAddress = _tcstoull(strTemp, NULL, 16);
	stPacket.bRealAddress = GET_CHECK(IDC_CHK_HOOK_REAL);
	CComboBox* pComboBox = (CComboBox*)GetDlgItem(IDC_CBO_HOOK_PARAM_COUNT);
	stPacket.dwParamCount = pComboBox->GetCurSel();
	stPacket.dwPatchBytes = 0;
	stPacket.bIgnore = GET_CHECK(IDC_CHK_HOOK_IGNORE);
	stPacket.dwFuncType1 = 0;
	stPacket.dwFuncType2 = 0;
	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(GetGameNo());
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	pSocketManager->SendPacket((CAClientSocket*)dwSocket, &stPacket);
}


void CDebugDlg::OnBnClickedBtnUnhook()
{
	UnhookPacket stPacket;
	memset(&stPacket, 0, sizeof(stPacket));

	stPacket.dwLen = sizeof(stPacket);
	stPacket.nOpcode = e_UI_SO_UnhookFunc;
	stPacket.nEmulNo = GetGameNo();

	CString strTemp;
	GetDlgItemText(IDC_EDT_HOOK_ADDRESS, strTemp);
	stPacket.dwAddress = _tcstoull(strTemp, NULL, 16);
	stPacket.bRealAddress = GET_CHECK(IDC_CHK_HOOK_REAL);
	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(GetGameNo());
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	pSocketManager->SendPacket((CAClientSocket*)dwSocket, &stPacket);
}


void CDebugDlg::OnBnClickedBtnRunCode()
{
	RunCodePacket stPacket;
	memset(&stPacket, 0, sizeof(stPacket));

	stPacket.dwLen = sizeof(stPacket);
	stPacket.nOpcode = e_UI_SO_RunCode;
	stPacket.nEmulNo = GetGameNo();

	stPacket.dwCodeNo = GET_WND_INT(IDC_CBO_RUN_CODE_NO);

	CString strTemp;
	GetDlgItemText(IDC_EDT_RUN_PARAM_1, strTemp);
	stPacket.qwParam1 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_2, strTemp);
	stPacket.qwParam2 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_3, strTemp);
	stPacket.qwParam3 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_4, strTemp);
	stPacket.qwParam4 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_5, strTemp);
	stPacket.qwParam5 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_6, strTemp);
	stPacket.qwParam6 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_7, strTemp);
	stPacket.qwParam7 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_8, strTemp);
	stPacket.qwParam8 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_9, strTemp);
	stPacket.qwParam9 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_10, strTemp);
	stPacket.qwParam10 = _tcstoull(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDT_RUN_PARAM_11, strTemp);
	stPacket.qwFuncAddr = _tcstoull(strTemp, NULL, 16);

	
	GetDlgItemText(IDC_EDT_RUN_PARAM_STRING, strTemp);
	_tcscpy((TCHAR*)stPacket.szParam, strTemp);

	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(GetGameNo());
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	pSocketManager->SendPacket((CAClientSocket*)dwSocket, &stPacket);
}


void CDebugDlg::OnEnChangeEdit2()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT2, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDIT3, strTemp);
	DWORD dwVal2 = _tcstoul(strTemp, NULL, 16);
	strTemp.Format(_T("%X"), dwVal1 + dwVal2);
	SetDlgItemText(IDC_EDIT4, strTemp);
}


void CDebugDlg::OnEnChangeEdit3()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT2, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDIT3, strTemp);
	DWORD dwVal2 = _tcstoul(strTemp, NULL, 16);
	strTemp.Format(_T("%X"), dwVal1 + dwVal2);
	SetDlgItemText(IDC_EDIT4, strTemp);
}


void CDebugDlg::OnEnChangeEdit5()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT5, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDIT6, strTemp);
	DWORD dwVal2 = _tcstoul(strTemp, NULL, 16);
	strTemp.Format(_T("%X"), dwVal1 - dwVal2);
	SetDlgItemText(IDC_EDIT7, strTemp);
}


void CDebugDlg::OnEnChangeEdit6()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT5, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 16);
	GetDlgItemText(IDC_EDIT6, strTemp);
	DWORD dwVal2 = _tcstoul(strTemp, NULL, 16);
	strTemp.Format(_T("%X"), dwVal1 - dwVal2);
	SetDlgItemText(IDC_EDIT7, strTemp);
}


void CDebugDlg::OnEnChangeEdit4()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT4, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 16);
	strTemp.Format(_T("%d"), dwVal1);
	SetDlgItemText(IDC_EDIT8, strTemp);
}


void CDebugDlg::OnEnChangeEdit7()
{
	CString strTemp;
	GetDlgItemText(IDC_EDIT7, strTemp);
	DWORD dwVal1 = _tcstoul(strTemp, NULL, 10);
	strTemp.Format(_T("%X"), dwVal1);
	SetDlgItemText(IDC_EDIT9, strTemp);
}

void CDebugDlg::OnBnClickedBtnInject()
{
	theMainDlg->InjectAutoDLL(0);
}
