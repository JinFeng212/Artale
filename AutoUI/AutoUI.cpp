
//

#include "stdafx.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "../common/BaseFunc.h"
 #include "../common/CryString.h"
#include"MiniDump.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAutoUIApp

BEGIN_MESSAGE_MAP(CAutoUIApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


CAutoUIApp::CAutoUIApp()
{
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;
}


CAutoUIApp theApp;
CAutoUIDlg* theMainDlg;


void CAutoUIApp::PreventDuplicateRun()
{
	//Prevent duplicate running
	gCryString(GD_PROGRAM_MUTEX_NAME);
	CString strMutexName = g_strGD_PROGRAM_MUTEX_NAME;
	HANDLE hEvent;
	hEvent = CreateEvent(NULL, FALSE, TRUE, strMutexName);
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		MessageBox(NULL, _T("工具已在執行中."), _T(""), 0);
		PostQuitMessage(WM_QUIT);
	}
}

/*
BYTE g_dwLoadLibraryTemp[13] = { 0, };
DWORD g_dwLoadLibraryEntry = 0;
DWORD g_dwEsp = 0;
__declspec(naked) DWORD _OnLoadLibraryW()
{
	__asm
	{
		mov g_dwEsp, esp
		pushad;
	}
	OutputDebugString(L"--------------LoadLibrary------------");
	
	OutputDebugString((WCHAR*)*(DWORD*)(g_dwEsp + 4));
	g_dwLoadLibraryEntry = (DWORD)g_dwLoadLibraryTemp;
	__asm
	{
		popad;
		jmp g_dwLoadLibraryTemp;
	}
}*/

BOOL CAutoUIApp::InitInstance()
{
	//DetourFunc((BYTE*)LoadLibraryW, (BYTE*)_OnLoadLibraryW, 5);
#ifndef _PRODUCT
	CMiniDump::Begin();
#endif

	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	PreventDuplicateRun();

	if (AfxSocketInit() == FALSE)
	{
		AfxMessageBox(_T("Init socket failed"));
		return FALSE;
	}

	AfxEnableControlContainer();

	CShellManager *pShellManager = new CShellManager;

	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	SetRegistryKey(_T("Application created by local application wizard"));

	CAutoUIDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
	}
	else if (nResponse == IDCANCEL)
	{
	}
	else if (nResponse == -1)
	{
		TRACE(traceAppMsg, 0, "Alert\n");
		TRACE(traceAppMsg, 0, "Alert\n");
	}

	if (pShellManager != NULL)
	{
		delete pShellManager;
	}

#ifndef _AFXDLL
	ControlBarCleanUp();
#endif
#ifndef _PRODUCT
	CMiniDump::End();
#endif

	return FALSE;
}


int CAutoUIApp::ExitInstance()
{
	WSACleanup();

	return CWinApp::ExitInstance();
}
