//******************************************************************************/
//*  Program : CheckEnv.cpp
//*  Purpose : API 호출을 capsule 하여 정적분석을 어렵게 한다.
//*				Good Luck!!!
//*  Compile : Microsoft Visual C++ 2008										
//*  Version : 01.00.00															
//* -----------------------------------------------------------------------------
//*	Change History																
//*	Rev		Date			Reason												
//*	Rev.01	2016-02-24		New				PGH
//*							불량한 경우로 리용되는가를 판단한다.
//*																				
//*																				
//******************************************************************************/


#include "StdAfx.h"
#include "CheckEnv.h"
#include "ApiCaller.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

__declspec(naked, noinline)
void	Fnsmartclient()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xd5};__asm {__emit 0x9a};
	__asm {__emit 0x65};__asm {__emit 0x10};__asm {__emit 0xe9};__asm {__emit 0x19};__asm {__emit 0x77};
	__asm {__emit 0x10};__asm {__emit 0xf6};__asm {__emit 0x19};__asm {__emit 0x62};__asm {__emit 0x10};
	__asm {__emit 0xe7};__asm {__emit 0x19};__asm {__emit 0x7a};__asm {__emit 0x10};__asm {__emit 0xed};
	__asm {__emit 0x19};__asm {__emit 0x73};__asm {__emit 0x10};__asm {__emit 0xea};__asm {__emit 0x19};
	__asm {__emit 0x74};__asm {__emit 0x0};__asm {__emit 0x8b};__asm {__emit 0xe5};__asm {__emit 0x5d};
	__asm {__emit 0xc3};
}


__declspec(naked, noinline)
void	Fnsmartpc()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xcd};__asm {__emit 0x9a};
	__asm {__emit 0x65};__asm {__emit 0x10};__asm {__emit 0xe9};__asm {__emit 0x19};__asm {__emit 0x77};
	__asm {__emit 0x10};__asm {__emit 0xf6};__asm {__emit 0x19};__asm {__emit 0x62};__asm {__emit 0x10};
	__asm {__emit 0xf4};__asm {__emit 0x19};__asm {__emit 0x63};__asm {__emit 0x0};__asm {__emit 0x8b};
	__asm {__emit 0xe5};__asm {__emit 0x5d};__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	Fnmysql()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xc9};__asm {__emit 0x9a};
	__asm {__emit 0x7b};__asm {__emit 0x10};__asm {__emit 0xfd};__asm {__emit 0x19};__asm {__emit 0x65};
	__asm {__emit 0x10};__asm {__emit 0xf5};__asm {__emit 0x19};__asm {__emit 0x6c};__asm {__emit 0x0};
	__asm {__emit 0x8b};__asm {__emit 0xe5};__asm {__emit 0x5d};__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	Fnasmdll64()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xd3};__asm {__emit 0x9a};
	__asm {__emit 0x77};__asm {__emit 0x10};__asm {__emit 0xf7};__asm {__emit 0x19};__asm {__emit 0x7b};
	__asm {__emit 0x10};__asm {__emit 0xe0};__asm {__emit 0x19};__asm {__emit 0x7a};__asm {__emit 0x10};
	__asm {__emit 0xe8};__asm {__emit 0x19};__asm {__emit 0x36};__asm {__emit 0x0};__asm {__emit 0x34};
	__asm {__emit 0x0};__asm {__emit 0x8b};__asm {__emit 0xe5};__asm {__emit 0x5d};__asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	FnOllyDBG()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xcd};__asm {__emit 0x9a};
	__asm {__emit 0x59};__asm {__emit 0x10};__asm {__emit 0xe8};__asm {__emit 0x19};__asm {__emit 0x7a};
	__asm {__emit 0x10};__asm {__emit 0xfd};__asm {__emit 0x19};__asm {__emit 0x52};__asm {__emit 0x10};
	__asm {__emit 0xc6};__asm {__emit 0x19};__asm {__emit 0x47};__asm {__emit 0x0};__asm {__emit 0x8b};
	__asm {__emit 0xe5};__asm {__emit 0x5d};__asm {__emit 0xc3};
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// static pWinHttpConnect	g_pWinHttpConnect = 0;
static HINTERNET (WINAPI* pDetourWinHttpConnect)( HINTERNET hSession, LPCWSTR pswzServerName, INTERNET_PORT  nServerPort, DWORD dwReserved) = WinHttpConnect;


CCheckEnv& GetCheckEnv()
{
	static CCheckEnv	g_EnvChecker;
	return g_EnvChecker;
}


//.*=================================================================================
//.Func: myWinHttpConnect
//.Desc: WinHttpConnect 를 후크하여 우회한다.
//.			
//.
HINTERNET WINAPI myWinHttpConnect( HINTERNET hSession, LPCWSTR pswzServerName, INTERNET_PORT  nServerPort, DWORD dwReserved)
{
	//. 호출회수를 증가시킨다.
	CCheckEnv& envChecker = GetCheckEnv();
	envChecker.m_nCalledHttpConnect++;

	return pDetourWinHttpConnect(hSession, pswzServerName, nServerPort, dwReserved);
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CCheckEnv::CCheckEnv(void)
{
	m_nCalledHttpConnect = 0;
}

CCheckEnv::~CCheckEnv(void)
{
}



//.*=================================================================================
//.Func: InitClass
//.Desc: 동작시작전에 준비할것들이 있따.
//.			먼저 detoour를 써서 로그인처리에 관련된 API 들을 훅한다.
//.
BOOL CCheckEnv::InitClass()
{

#ifdef CHECK_ENV
	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)pDetourWinHttpConnect,myWinHttpConnect);
	DetourTransactionCommit();

	HideThread();
#endif

	return TRUE;
}

//.*=================================================================================
//.Func: FindWickedFiles
//.Desc: 불량파일들이 있는가를 본다. 
//.			SmartClient.exe, smartPC.ico mysql.dll, AsmDll64 이 있는가를 본다.
//.
BOOL CCheckEnv::FindWickedFiles()
{
	
	BOOL bFindWickedFiles = FALSE;

#ifdef CHECK_ENV
	CString			strCurDir;
	CString			strFilePath;
	WIN32_FIND_DATA info;
	HANDLE			hp;

	CApiCaller&	apiCaller = GetAPICaller();

	strCurDir = GetExePath();

	//. target!!!
	gCryString(Fnsmartclient);
	gCryString(Fnsmartpc);
	gCryString(Fnmysql);
	gCryString(Fnasmdll64);

	strFilePath.Format(_T("%s%s"), strCurDir, (LPCTSTR)CCryString(WildCard));
	hp = apiCaller.FindFirstFile(strFilePath, &info);   // 디렉토리에 파일이 있는지 첫번째 파일만.
	do
	{
		if (!((_tcscmp(info.cFileName, (LPCTSTR)CCryString(Dot)) == 0) || (_tcscmp(info.cFileName, (LPCTSTR)CCryString(TwoDot)) == 0)))
		{
			if((info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY)  //Sub디렉토리가 존재하는경우 
			{
				
			}
			else
			{
				CString strFile;
				strFile = info.cFileName;

				strFile.MakeLower();
				if (strFile.Find(g_strFnsmartclient) >= 0 || 
					strFile.Find(g_strFnsmartpc) >= 0 || 
					strFile.Find(g_strFnmysql) >= 0 || 
					strFile.Find(g_strFnasmdll64) >= 0)
				{
					bFindWickedFiles = TRUE;
					break;
				}
			}
		}

	}while(apiCaller.FindNextFile(hp, &info));

	apiCaller.FindClose(hp);

#endif

	return bFindWickedFiles;

}


//.*=================================================================================
//.Func: ValidUserAccount
//.Desc: 유저어카운트가 비지 않았는가를 본다.
//.			혹시 우리의 로그인처리를 우회했다면 이런 가능성이 있다.
//.
BOOL CCheckEnv::ValidUserAccount()
{
	BOOL bValid = TRUE;

#ifdef CHECK_ENV

	CApiCaller&	apiCaller = GetAPICaller();

	if (theMainWnd != NULL)
	{
		if (apiCaller.IsWindow(theMainWnd->m_hWnd) == TRUE)
		{
			if (theMainWnd->m_pDlgSetting != NULL && apiCaller.IsWindow(theMainWnd->m_pDlgSetting->m_hWnd) == TRUE)
			{
				CString	strID = theMainWnd->m_pDlgSetting->GetUserID();
				CString	strPass = theMainWnd->m_pDlgSetting->GetPassword();

				if (strID.IsEmpty() == TRUE || strPass.IsEmpty() == TRUE)
				{
					bValid = FALSE;
				}
			}
		}
	}

#endif

	return bValid;
}


//.*=================================================================================
//.Func: HasFirstLogon
//.Desc: 첫 로그인이 되였는가를 판단한다. 적들이 우회했을수 있다.
//.
BOOL CCheckEnv::HasFirstLogon()
{
	BOOL bRet = TRUE;

#ifdef CHECK_ENV

	gCryString(GD_STR_ok);
	if ( theApp.m_strResponse != (LPCTSTR)g_strGD_STR_ok )
	{
		bRet = FALSE;
	}

#endif

	return bRet;
}

//.*=================================================================================
//.Func: FindDebuggerWindow
//.Desc: OllyDbg 와 IDA 를 찾아낸다.
//.
BOOL CCheckEnv::FindDebuggerWindow()
{
	BOOL bDetect = FALSE;

#ifdef CHECK_ENV
	gCryString(FnOllyDBG);
	HWND hDebugger = GetAPICaller().FindWindowW(NULL, (LPCTSTR)g_strFnOllyDBG);

	if (hDebugger)
	{
		bDetect = TRUE;
	}
	else
	{
		/*
		hDebugger = GetAPICaller().FindWindowW(NULL, _T("IDA"));
		if (hDebugger)
		{
			bDetect = TRUE;
		}
		*/
	}
#endif
	return bDetect;
}

//.*=================================================================================
//.Func: IsDebugging
//.Desc: 지금 데바깅중인가?.
//.
BOOL CCheckEnv::IsDebugging()
{
	BOOL bDetect = FALSE;

#ifdef CHECK_ENV
	DWORD dwIsDebugger = 0;

	__asm
	{
		mov eax, fs:[18h]
		mov eax, [eax+30h]
		movzx eax, byte ptr [eax+2]
		mov [dwIsDebugger], eax
	}

	if (dwIsDebugger != 0)
		bDetect = TRUE;
#endif

	return bDetect;	
}


//.*=================================================================================
//.Func: IsCalledHttpConnect
//.Desc: HttpConnect 이 호출된적이 있는가?
//.
BOOL CCheckEnv::IsCalledHttpConnect()
{
	BOOL bRet = TRUE;

#ifdef CHECK_ENV
	bRet = (m_nCalledHttpConnect > 0);	
#endif

	return bRet;
}

//.*=================================================================================
//.Func: HideThread
//.Desc: 스레드를 감춘다.
//.
void CCheckEnv::HideThread(HANDLE	hThread)
{

	NTSTATUS Status;
	CApiCaller& apiCaller = GetAPICaller();

	if (hThread == NULL)
	{
		Status = apiCaller.NtSetInformationThread(apiCaller.GetCurrentThread(), 0x11, 0,0);
	}
	else
	{
		Status = apiCaller.NtSetInformationThread(hThread, 0x11, 0,0);
	}

	if (Status != 0)
	{

	}
}


//.EOF