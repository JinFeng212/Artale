#include "StdAfx.h"
#include "BpManager.h"
#include "../common/dbg.h"
#include "AutoEngine.h"
#include "func.h"
#include "../common/globalvariable.h"
#include <string>
#include "core/gstring.h"
#include "../common/addrpatch.h"
#include "core/general.h"
#include "AutoManager.h"
#include "proc/SettingInfo.h"
using namespace std;

DWORD64 g_aryCallerList[MAX_CALLER_COUNT] = { 0, };
int		g_nCallerCount = 0;

HANDLE			g_hVectorHandler = NULL;
CONTEXT			*g_pContext = NULL;
LONG WINAPI VectoredHandler(struct _EXCEPTION_POINTERS *except);
CBpManager g_BPManager;
CBpManager::CBpManager(void)
{
	m_nBPCount = 0;
	memset( m_aryBPList, 0, sizeof(m_aryBPList) );
}

CBpManager::~CBpManager(void)
{
}

BOOL CBpManager::AddBreakPoint(DWORD64 dwAddr, int nDelta, PSTExtraRegInfo pstExtraRegisterInfo, pfnBPListener pPrevListener, pfnBPListener pNextListener /*= NULL */)
{
	m_aryBPList[m_nBPCount].dwBPAddr = dwAddr;
	m_aryBPList[m_nBPCount].dwNextBPAddr = dwAddr + nDelta;
	m_aryBPList[m_nBPCount].pfnPrevListener = pPrevListener;
	m_aryBPList[m_nBPCount].pfnNextListener = pNextListener;
	m_aryBPList[m_nBPCount].nDelta = nDelta;
	if (pstExtraRegisterInfo)
	{
		memcpy(&m_aryBPList[m_nBPCount].stExtraRegisterInfo, pstExtraRegisterInfo, sizeof(STExtraRegInfo));
	}

	m_nBPCount++;
	return TRUE;
}

BOOL CBpManager::RemoveBreakPoint(DWORD64 dwAddr)
{
	for (int i = 0; i < m_nBPCount; i++)
	{
		BP_INFO* pBpInfo = &m_aryBPList[i];
		if (pBpInfo->dwBPAddr == dwAddr)
		{
			CBpManager::UnSetInt3(pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal);
			CBpManager::UnSetInt3(pBpInfo->dwNextBPAddr, &pBpInfo->byOrgNextByteVal);
			XMsg(L"Remove breakpoint address [%llX]", pBpInfo->dwBPAddr);
			for (int j = i; j < m_nBPCount - 1;j++)
			{
				m_aryBPList[j] = m_aryBPList[j + 1];
			}
			memset(&m_aryBPList[m_nBPCount - 1], 0, sizeof(BP_INFO));
			m_nBPCount--;

			return TRUE;
		}
	}
	return FALSE;
}

BOOL CBpManager::RemoveAllBreakPoint()
{
	for (int i = 0; i < m_nBPCount; i++)
	{
		BP_INFO* pBpInfo = &m_aryBPList[i];
		/*if (pBpInfo->dwBPAddr == Ida2Real_MemoryAddr(ADDR_FUNC_GAME_INTERNAL_THREAD))
			continue;*/
		CBpManager::UnSetInt3(pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal);
		CBpManager::UnSetInt3(pBpInfo->dwNextBPAddr, &pBpInfo->byOrgNextByteVal);
		XMsg(L"Remove breakpoint address [%llX]", pBpInfo->dwBPAddr);
		for (int j = i; j < m_nBPCount - 1; j++)
		{
			m_aryBPList[j] = m_aryBPList[j + 1];
		}
		memset(&m_aryBPList[m_nBPCount - 1], 0, sizeof(BP_INFO));
		m_nBPCount--;
	}

	g_nCallerCount = 0;
	memset(g_aryCallerList, 0, sizeof(g_aryCallerList));

	return TRUE;
}

void CBpManager::PrintCurrentBpList()
{
	XMsg(L"BreakPoint Address Count (%d)", m_nBPCount);
	for (int i = 0; i < m_nBPCount; i++)
	{
		BP_INFO* pBpInfo = &m_aryBPList[i];
		XMsg(L"BreakPoint (%d) => %llX(%llX)", i + 1, pBpInfo->dwBPAddr, Real2Ida_MemoryAddr(pBpInfo->dwBPAddr));
	}
}

BOOL CBpManager::SetInt3( DWORD64 dwBPAddr, BYTE* pOrgByte )
{
	//	XMsg( L"SetBP Start[0x%X]",dwBPAddr);
	if( dwBPAddr == 0 )
		return FALSE;
	DWORD dwOldProtect;
	VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, PAGE_EXECUTE_READWRITE, &dwOldProtect );
	//XMsg(L"ERROR 0x%x", GetLastError());
	if( IsBadReadPtr( (const char*)dwBPAddr, 1) || IsBadWritePtr( (void*)dwBPAddr, 1 ) )
	{
		VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
		XMsg( L"[Read]SetBP Fail(1)[0x%llX]",dwBPAddr);
		return FALSE;
	}
	BYTE byByte = *(BYTE*)dwBPAddr;
	if( byByte == 0xCC )
	{
		XMsg( L"SetBP Fail(2)[0x%llX]",dwBPAddr);
		VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
		return FALSE;
	}
	*pOrgByte = *(BYTE*)dwBPAddr;
	*(BYTE*)dwBPAddr = 0xCC;
	VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
	//XMsg( L"SetBP OK[0x%llX] %x",dwBPAddr, g_hMyProc);
	return TRUE;
}

BOOL CBpManager::UnSetInt3(DWORD64 dwBPAddr, BYTE* pOrgByte )
{
	//	XMsg( L"UnSetBP Start[0x%X]",dwBPAddr);
	if( dwBPAddr == 0 )
		return FALSE;
	DWORD dwOldProtect;
	VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, PAGE_EXECUTE_READWRITE, &dwOldProtect );
	if( IsBadReadPtr( (const char*)dwBPAddr, 1) || IsBadWritePtr( (void*)dwBPAddr, 1 ) )
	{
		VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
		XMsg( L"[Read]UnSetBP Fail[0x%llX]",dwBPAddr);
		return FALSE;
	}
	BYTE byByte = *(BYTE*)dwBPAddr;
	if( byByte != 0xCC )
	{
		VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
		XMsg( L"UnSetBP Fail[0x%llX]",dwBPAddr);
		return FALSE;
	}	
	*(BYTE*)dwBPAddr = *pOrgByte;
	VirtualProtectEx(g_hMyProc, (LPVOID)dwBPAddr, 1, dwOldProtect, &dwOldProtect );
	//	XMsg( L"UnSetBP OK[0x%X]",dwBPAddr);
	return TRUE;
}

BOOL CBpManager::StartBPHooking()
{
	g_hVectorHandler = AddVectoredExceptionHandler(1, VectoredHandler);//饶农贸府何殿废
	RaiseException( 0, 0, 0, 0 );
	return TRUE;
}

void CBpManager::StopBPHooking()
{
	RemoveVectoredExceptionHandler( g_hVectorHandler );
	for( int i = 0 ; i < g_BPManager.m_nBPCount ; i++ )
	{
		BP_INFO* pBpInfo = &g_BPManager.m_aryBPList[i];
		CBpManager::UnSetInt3( pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal );
		CBpManager::UnSetInt3( pBpInfo->dwNextBPAddr, &pBpInfo->byOrgNextByteVal );
	}
	memset(g_BPManager.m_aryBPList, 0, sizeof(g_BPManager.m_aryBPList));
	g_BPManager.m_nBPCount = 0;
}

QWORD g_qwModuleNamePtr = 0;
void OnMessageBoxWPrev(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"GetModuleFileName Prev Called,%llX, %llX", pContext->Rcx, pContext->Rdx);
	g_qwModuleNamePtr = pContext->Rdx;
}

void OnMessageBoxWCalled(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"GetModuleFileName Called,%s", (WCHAR*)g_qwModuleNamePtr);
	if (wcsstr((WCHAR*)g_qwModuleNamePtr, L"MapleSto") != NULL)
	{
		WCHAR* wszModule = wcsstr((WCHAR*)g_qwModuleNamePtr, L".exe");
		if (wszModule != NULL)
			*(wszModule - 1) = L'M';
	}
	XMsg(L"GetModuleFileName Called,%s", (WCHAR*)g_qwModuleNamePtr);
}

void OnSetActiveFuncCalled(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	//GString strTitle(pContext->Rcx);
	//GString strDec(pContext->Rdx);
	XMsg(L"####################ShowExitPopup Caller:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void OnTryPostCalled(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	//GString strTitle(pContext->Rcx);
	//GString strDec(pContext->Rdx);
	XMsg(L"######################SendNXLog Called:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	UINT_PTR qwObject = __QWORD(pContext->Rcx + 0x10);
	if (qwObject)
	{
		UINT_PTR qwVAddress = __QWORD(__QWORD(qwObject) + 0xBB8);
		XMsg(L"----------------SendNXLog :%llX,%llX", qwVAddress, Real2Ida_MemoryAddr(qwVAddress));
	}
	XMsg(L"----------------SendNXLog End");
}

void SendNXLog(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	//GString strTitle(pContext->Rcx);
	//GString strDec(pContext->Rdx);
	XMsg(L"######################SendNXLog Called:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	GString strType(pContext->Rcx);
	GString strLog(pContext->Rdx);
	XMsg(L"Type:%s, LogData:%s", strType.GetString(), strLog.GetString());
}

void OnFailMessage(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	//GString strTitle(pContext->Rcx);
	//GString strDec(pContext->Rdx);
	XMsg(L"==============OnFailMessage (%d) Caller:%llX,%llX", (DWORD)pContext->Rcx, __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void OnPartyCreateSend(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	//GString strTitle(pContext->Rcx);
	//GString strDec(pContext->Rdx);
	XMsg(L"==============PartyCreate Called:%llX", pContext->Rcx);
	ViewHexData((void*)pContext->Rcx, 0x50);
}

void OnSendNGSClientData(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"######################UnityLog Called:%llX, %llX,%llX", pContext->Rcx, __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	if (pContext->Rcx)
	{
		/*GString strLog(pContext->Rcx);
		if (strLog.GetLength() > 0 && strLog.GetLength() < MAX_PATH * 6)
			XMsg(L"LogData:%s", strLog.GetString());*/
		ViewHexData((void*)pContext->Rcx, 0x100);
	}
}

void OnThreadRun(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------Thread Run Called:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void NXLogSendAuthFlowWithResult(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------SendAuthFlow Called:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	XMsg(L"Code:%d", (DWORD)pContext->Rdx);
	ViewHexData((void*)pContext->R8, 0x100);
	XMsg(L"Error Code:%d", __DWORD(pContext->R8 + 0x10));
	GString strText(__QWORD(pContext->R8 + 0x18));
	GString strDetail(__QWORD(pContext->R8 + 0x20));
	XMsg(L"Text:%s", strText.GetString());
	XMsg(L"Detail:%s", strDetail.GetString());
}

void LiveDebugLog(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------LiveDebugLog:%llX, %llX,%llX", pContext->Rcx, __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	/*if (!IsBadReadPtr((void*)pContext->Rcx, 0x30))
		ViewHexData((void*)pContext->Rcx, 0x30);*/
		
	if (pContext->Rcx)
	{
		GString strLog(pContext->Rcx);
		if(strLog.GetLength() < MAX_PATH * 6)
			XMsg(L"LOG:%s", strLog.GetString());
	}
}

void OnSNKickExecute(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------SNKickExecute:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void onGetDebugEnabled(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	WCHAR wszLog[MAX_PATH];
	wsprintf(wszLog, L"------------------NullRefrenceException:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	OutputDebugString(wszLog);
	//pContext->Rax = 1;
}

void OnGetDeviceDomainNamePrev(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------OnGetDeviceDomainName:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void OnGetDeviceDomainName(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	GString strName(pContext->Rax);
	XMsg(L"ComputerName:%s", strName.GetString());
}

void OnTryPost(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------OnTryPost:%llX, %llX,%llX", pContext->Rdx, __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
	DWORD dwCode = __DWORD(pContext->Rdx + 8);
	//XMsg(L"Code:%d,%X", dwCode, dwCode);
	UINT_PTR qwStr = CallParam1Func(Ida2Real_MemoryAddr(0x5A98280), dwCode);
	if (qwStr)
	{
		GString strCode(qwStr);
		XMsg(L"Code:%d,Name:%s", dwCode, strCode.GetString());
	}
}

void OnGetDataPath(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	GString strPath(pContext->Rax);
	XMsg(L"=======OnGetDataPath:%s", strPath.GetString());
}

void OnGetCommandLine(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"=======GetCommandLine:%s", (WCHAR*)pContext->Rax);
}

WCHAR* wszFileName1 = NULL;
void OnGetModuleFileNameW(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"=======GetModuleFileNameW Called");
	wszFileName1 = (WCHAR*)pContext->Rdx;
}
void OnGetModuleFileNameW2(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"=======GetModuleFileNameW:%s", wszFileName1);
	if (wcsstr(wszFileName1, L"MapleSt") != NULL)
	{
		WCHAR* wszName = wcsstr(wszFileName1, L".exe");
		if (wszName != NULL)
		{
			*(wszName - 4) = L'o';
			*(wszName - 3) = L'r';
			*(wszName - 2) = L'y';
			*(wszName - 1) = L'M';
		}
	}
	XMsg(L"=======Changed:%s", wszFileName1);
}

void Onget_UITexture(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"------------------Onget_UITexture:%llX,%llX", __DWORD64(pContext->Rsp), __DWORD64(pContext->Rsp) - g_qwAddrGameAsseblyBase);
}

void OnMoveWindowCalled(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"====MoveWindow:%llX(%llX),(%d,%d,%d,%d)", pContext->Rcx, (QWORD)g_AutoManager.m_hGameMainWnd, pContext->Rdx, pContext->R8, pContext->R9, __QWORD(pContext->Rsp + 0x28));
	if (pContext->Rcx == (QWORD)g_AutoManager.m_hGameMainWnd && g_bAutoSortWindow)
	{
		int screenWidth = ::GetSystemMetrics(SM_CXSCREEN);
		int screenHeight = ::GetSystemMetrics(SM_CYSCREEN);

		int nEleWidth = screenWidth / g_SettingInfo.GetShared()->dwSortWndCnt;
		int nEleHeight = nEleWidth * 9 / 16;

		XMsg(L"DeviceNo:%d Screen(%d,%d) Element(%d,%d)", g_nMyDeviceID, screenWidth, screenHeight, nEleWidth, nEleHeight);
		int nXPos = (g_nMyDeviceID % g_SettingInfo.GetShared()->dwSortWndCnt) * nEleWidth;
		int nYPos = (g_nMyDeviceID / g_SettingInfo.GetShared()->dwSortWndCnt) * nEleHeight;

		pContext->Rdx = nXPos;
		pContext->R8 = nYPos;
		pContext->R9 = nEleWidth;
		__QWORD(pContext->Rsp + 0x28) = nEleHeight;
	}
}

void OnUseSkill(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	XMsg(L"====SkillUsed:%llX %llX %llX %llX %llX %llX %llX %llX %llX %llX", 
		pContext->Rcx, pContext->Rdx, pContext->R8, pContext->R9, __QWORD(pContext->Rsp + 0x28)
		, __QWORD(pContext->Rsp + 0x30)
		, __QWORD(pContext->Rsp + 0x38)
		, __QWORD(pContext->Rsp + 0x40)
		, __QWORD(pContext->Rsp + 0x48)
		, __QWORD(pContext->Rsp + 0x50));

}


void CBpManager::RegisterHookFunctions()
{
	StopBPHooking();

	XMsg(L"RegisterHookFunctions");
	AddBreakPoint(g_qwAddrGameAsseblyBase + 0x601D3D0, -1, NULL, OnUseSkill);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x7295830, -1, NULL, OnSendNGSClientData); // 7E18B70
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x73CFC10, -1, NULL, OnThreadRun);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x7B6BEB0, -1, NULL, NXLogSendAuthFlowWithResult);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x495BF90, -1, NULL, OnTryPost);

	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0xC7B7B0, -1, NULL, OnFailMessage);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x53D8770, -1, NULL, OnSNKickExecute);
	//AddBreakPoint((UINT_PTR)GetCommandLine, -1, NULL, NULL, OnGetCommandLine);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0x18BB4F0, -1, NULL, Onget_UITexture);
	//AddBreakPoint((UINT_PTR)GetModuleFileNameW, -1, NULL, OnGetModuleFileNameW, OnGetModuleFileNameW2);
	//AddBreakPoint(g_qwAddrGameAsseblyBase + 0xE9A970, -1, NULL, LiveDebugLog);
	//AddBreakPoint((UINT_PTR)MoveWindow, -1, NULL, OnMoveWindowCalled);
	//AddBreakPoint(Ida2Real_MemoryAddr(0x73953B0), -1, NULL, OnGetDeviceDomainNamePrev, OnGetDeviceDomainName);
	
	//AddBreakPoint(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_CREATE_SEND), (int)-1, NULL, OnPartyCreateSend);  //-1
	/*
#if !_ANALYZE_MODE
	AddBreakPoint((DWORD64)GetModuleFileNameW, (int)-1, NULL, OnMessageBoxWPrev, OnMessageBoxWCalled);  //-1

	g_qwAddrGameAsseblyBase = (UINT_PTR)GetModuleHandle(L"GameAssembly.dll");
	AddBreakPoint(g_qwAddrGameAsseblyBase + 0xC7C8A0, -1, NULL, OnSetActiveFuncCalled);
	
#endif*/
	XMsg(L"RegisterHookFunctions completed");
}

LONG WINAPI VectoredHandler(struct _EXCEPTION_POINTERS *except)
{
	int ExceptionCode;	
	static DWORD m_pd3dxFont = NULL;
	static DWORD m_pDrawText = NULL;
	static BOOL bDrawTextHook = FALSE;

	ExceptionCode = except->ExceptionRecord->ExceptionCode;
	g_pContext = except->ContextRecord;

	if ( ExceptionCode == 0 )
	{		
		XMsg(L"================================< Software Breakpoint Ready >================================");
		for( int i = 0 ; i < g_BPManager.m_nBPCount ; i++ )
		{
			BP_INFO* pBpInfo = &g_BPManager.m_aryBPList[i];
			CBpManager::SetInt3( pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal );
		}
		return -1;
	}

	if ( ExceptionCode != EXCEPTION_SINGLE_STEP && ExceptionCode != EXCEPTION_BREAKPOINT )
		return 0;

	if ( *(BYTE *)g_pContext->Rip != 0xCC) 
	{		
		return 0;
	}
	for( int i = 0 ; i < g_BPManager.m_nBPCount ; i++ )
	{
		BP_INFO* pBpInfo = &g_BPManager.m_aryBPList[i];
		if( g_pContext->Rip == pBpInfo->dwBPAddr )
		{
			CBpManager::UnSetInt3( pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal );
			if (pBpInfo->nDelta < 0)
				pBpInfo->dwNextBPAddr = *(DWORD64*)(g_pContext->Rsp);
			else
				pBpInfo->dwNextBPAddr = pBpInfo->dwBPAddr + pBpInfo->nDelta;

			if( pBpInfo->pfnPrevListener )
				pBpInfo->pfnPrevListener( g_pContext, &pBpInfo->stExtraRegisterInfo);

			if(pBpInfo->nDelta) //if length = 0, just hook once.
				CBpManager::SetInt3( pBpInfo->dwNextBPAddr, &pBpInfo->byOrgNextByteVal );
			
			return -1;
		}

		if( g_pContext->Rip == pBpInfo->dwNextBPAddr )
		{
			CBpManager::UnSetInt3( pBpInfo->dwNextBPAddr, &pBpInfo->byOrgNextByteVal );
			if( pBpInfo->pfnNextListener )
				pBpInfo->pfnNextListener( g_pContext, &pBpInfo->stExtraRegisterInfo);
			CBpManager::SetInt3( pBpInfo->dwBPAddr, &pBpInfo->byOrgByteVal );			
			return -1;
		}
	}

	
	return 0;
}

void CBpManager::OnHookedFuncCalled(CONTEXT *pContext, PSTExtraRegInfo pstExtraRegisterInfo)
{
	BOOL bPrint = TRUE;
	if (pstExtraRegisterInfo && pstExtraRegisterInfo->bUnprintSameCaller)
	{
		bPrint = FALSE;

		do
		{
			DWORD64 qwCaller = __DWORD64(pContext->Rsp);
			if (g_nCallerCount >= MAX_CALLER_COUNT)
			{
				break;
			}

			BOOL bExist = FALSE;
			for (int i = 0; i < g_nCallerCount; i++)
			{
				if (g_aryCallerList[i] == qwCaller)
				{
					bExist = TRUE;
					break;
				}
			}

			if (bExist)
				break;

			g_aryCallerList[g_nCallerCount] = qwCaller;
			g_nCallerCount++;
			bPrint = TRUE;

		} while (FALSE);
	}

	DWORD64 _RAX, _RBX, _RCX, _RDX, _RSI, _RDI, _RIP, _RSP, _RBP, _RFL;
	DWORD64 _R8, _R9, _R10, _R11, _R12, _R13, _R14, _R15, _Arg5, _Arg6, _Arg7, _Arg8, _Arg9, _Arg10, _Arg11, _Arg12, _Arg13;
	M128A _XMM0;
	float _fXMM0;
	DWORD64 _qwXMM0_l, _qwXMM0_h;

	_RAX = pContext->Rax;
	_RBX = pContext->Rbx;
	_RCX = pContext->Rcx;
	_RDX = pContext->Rdx;
	_RSI = pContext->Rsi;
	_RDI = pContext->Rdi;
	_RIP = pContext->Rip;
	_RSP = pContext->Rsp;
	_RBP = pContext->Rbp;
	_RFL = pContext->EFlags;

	_R8 = pContext->R8;
	_R9 = pContext->R9;
	_R10 = pContext->R10;
	_R11 = pContext->R11;
	_R12 = pContext->R12;
	_R13 = pContext->R13;
	_R14 = pContext->R14;
	_R15 = pContext->R15;

	_Arg5 = __DWORD64(_RSP + 0x28);
	_Arg6 = __DWORD64(_RSP + 0x30);
	_Arg7 = __DWORD64(_RSP + 0x38);
	_Arg8 = __DWORD64(_RSP + 0x40);
	_Arg9 = __DWORD64(_RSP + 0x48);
	_Arg10 = __DWORD64(_RSP + 0x50);
	_Arg11 = __DWORD64(_RSP + 0x58);
	_Arg12 = __DWORD64(_RSP + 0x60);
	_Arg13 = __DWORD64(_RSP + 0x68);
	_XMM0 = pContext->Xmm6;
	_qwXMM0_h = _XMM0.High;
	_qwXMM0_l = _XMM0.Low;
	_fXMM0 = *(float*)&_qwXMM0_l;

	if (bPrint)
	{
		DWORD64 qwExeRVARip = 0;
		DWORD64 qwEfeRVARip = 0;
		if (pContext->Rip > g_qwMapleAddress)
			qwExeRVARip = Real2Ida_MemoryAddr(pContext->Rip);
		if (pContext->Rip > g_qwAddrGameAsseblyBase)
			qwEfeRVARip = EFEngine_Address_VA2RVA(pContext->Rip);

		DWORD64 qwExeRVACaller = 0;
		DWORD64 qwEfeRVACaller = 0;
		if (__DWORD64(pContext->Rsp) > g_qwMapleAddress)
			qwExeRVACaller = Real2Ida_MemoryAddr(__DWORD64(pContext->Rsp));
		if (__DWORD64(pContext->Rsp) > g_qwAddrGameAsseblyBase)
			qwEfeRVACaller = EFEngine_Address_VA2RVA(__DWORD64(pContext->Rsp));

	/*	if (qwExeRVARip == 0x2404F60)
		{
			if (qwExeRVACaller == 0x1A22FCF || qwExeRVACaller == 0xD92266 || qwExeRVACaller == 0x25B92AF || qwExeRVACaller == 0x25B82E0 || qwExeRVACaller == 0x1D04459 || qwExeRVACaller == 0x121F01F
				|| qwExeRVACaller == 0x2219EE3 || qwExeRVACaller == 0x1488052 || qwExeRVACaller == 0x145AB72 || qwExeRVACaller == 0x1C26F04 || qwExeRVACaller == 0x1C25FDD || qwExeRVACaller == 0x1C26F4B
				|| qwExeRVACaller == 0x1C25FF6 || qwExeRVACaller == 0x1252321 || qwExeRVACaller == 0x155B016 || qwExeRVACaller == 0x155AF28	|| qwExeRVACaller == 0xFCA3B5 || qwExeRVACaller == 0xFC9EF5
				|| qwExeRVACaller == 0x162194E || qwExeRVACaller == 0x22AFE5C || qwExeRVACaller == 0x15537D6 || qwExeRVACaller == 0x15387D0 || qwExeRVACaller == 0x1553C65 || qwExeRVACaller == 0x146EE51)
			{
				return;
			}
		}*/

		XMsg(L"Hooked function called, RIP: <%llX>(%llX)(%llX), Caller: <%llX>(%llX)(%llX)", pContext->Rip, qwExeRVARip, qwEfeRVARip, __DWORD64(pContext->Rsp), qwExeRVACaller, qwEfeRVACaller);

		XMsg(L"RAX = 0x%016llX RBX = 0x%016llX RCX = 0x%016llX RDX = 0x%016llX RSI = 0x%016llX \n [LEGEND<E>]\
			   RDI = 0x%016llX RIP = 0x%016llX RSP = 0x%016llX RBP = 0x%016llX RFL = 0x%016llX \n [LEGEND<E>]\
			   R8  = 0x%016llX R9  = 0x%016llX R10 = 0x%016llX R11 = 0x%016llX \n [LEGEND<E>]\
			   R12 = 0x%016llX R13 = 0x%016llX R14 = 0x%016llX R15 = 0x%016llX"
			, _RAX, _RBX, _RCX, _RDX, _RSI, _RDI, _RIP, _RSP, _RBP, _RFL
			, _R8, _R9, _R10, _R11, _R12, _R13, _R14, _R15);
		XMsg(L"arg=[1][0x%016llX], [2][0x%016llX], [3][0x%016llX], [4][0x%016llX], [5][0x%016llX], [6][0x%016llX], [7][0x%016llX], [8][0x%016llX], [9][0x%016llX], [10][0x%016llX], [11][0x%016llX], [12][0x%016llX], [13][0x%016llX]",
			_RCX
			, _RDX
			, _R8
			, _R9
			, _Arg5
			, _Arg6
			, _Arg7
			, _Arg8
			, _Arg9
			, _Arg10
			, _Arg11
			, _Arg12
			, _Arg13
		);
		XMsg(L"XMM0 = [0x%016llX %016llX], float = %f",
			_qwXMM0_h, _qwXMM0_l, _fXMM0
		);

		if (qwExeRVARip == 0x15D685F)
		{
			ViewHexData((char*)_RDX, 0x200);
		}
	}

	/*
	if (!IsBadReadPtr((void*)_RCX, 8))
	{
		ViewHexData((char*)_RCX, 0x200);
	}

	if (!IsBadReadPtr((void*)_RDX, 8))
	{
		ViewHexData((char*)_RDX, 0x200);
	}
	*/

	if (pstExtraRegisterInfo)
	{
		BOOL bReadValueWhenHooked = (BOOL)pstExtraRegisterInfo->bReadValueWhenHooked;
		if (bReadValueWhenHooked)
		{
			DWORD dwReadRegIdxWhenHooked = pstExtraRegisterInfo->dwReadRegIdxWhenHooked;
			DWORD dwSignWhenHooked = pstExtraRegisterInfo->dwSignWhenHooked;
			DWORD dwHexValueWhenHooked = pstExtraRegisterInfo->dwOffsetValueToReadWhenHooked;

			E_REGISTER_TYPE eRegType = (E_REGISTER_TYPE)dwReadRegIdxWhenHooked;
			E_SIGN_TYPE eSignType = (E_SIGN_TYPE)dwSignWhenHooked;
			DWORD64 qwRegValue = 0;
			wstring strRegToRead, strSignToRead;
			switch (eRegType)
			{
			case e_Reg_RAX: qwRegValue = pContext->Rax; strRegToRead = L"RAX";	break;
			case e_Reg_RBX: qwRegValue = pContext->Rbx; strRegToRead = L"RBX";	break;
			case e_Reg_RCX: qwRegValue = pContext->Rcx; strRegToRead = L"RCX";	break;
			case e_Reg_RDX: qwRegValue = pContext->Rdx; strRegToRead = L"RDX";	break;
			case e_Reg_RSI: qwRegValue = pContext->Rsi; strRegToRead = L"RSI";	break;
			case e_Reg_RDI: qwRegValue = pContext->Rdi; strRegToRead = L"RDI";	break;
			case e_Reg_RIP: qwRegValue = pContext->Rip; strRegToRead = L"RIP";	break;
			case e_Reg_RSP: qwRegValue = pContext->Rsp; strRegToRead = L"RSP";	break;
			case e_Reg_RBP: qwRegValue = pContext->Rbp; strRegToRead = L"RBP";	break;
			case e_Reg_RFL: qwRegValue = pContext->EFlags; strRegToRead = L"RFL";	break;
			case e_Reg_R8: qwRegValue = pContext->R8; strRegToRead = L"R8";	break;
			case e_Reg_R9: qwRegValue = pContext->R9; strRegToRead = L"R9";	break;
			case e_Reg_R10: qwRegValue = pContext->R10; strRegToRead = L"R10";	break;
			case e_Reg_R11: qwRegValue = pContext->R11; strRegToRead = L"R11";	break;
			case e_Reg_R12: qwRegValue = pContext->R12; strRegToRead = L"R12";	break;
			case e_Reg_R13: qwRegValue = pContext->R13; strRegToRead = L"R13";	break;
			case e_Reg_R14: qwRegValue = pContext->R14; strRegToRead = L"R14";	break;
			case e_Reg_R15: qwRegValue = pContext->R15; strRegToRead = L"R15";	break;
			case e_Reg_Arg5: qwRegValue = __DWORD64(_RSP + 0x28); strRegToRead = L"Arg5";	break;
			case e_Reg_Arg6: qwRegValue = __DWORD64(_RSP + 0x30); strRegToRead = L"Arg6";	break;
			}

			switch (eSignType)
			{
			case e_Sign_Plus: strSignToRead = L"+"; break;
			case e_Sign_Minus: strSignToRead = L"-"; break;
			}

			DWORD64 qwRegOffsetValue = 0;
			DWORD64 qwVAValue = 0;
			DWORD64 qwRVAValue = 0;
			if (qwRegValue)
			{
				if (eSignType == e_Sign_Plus)
					qwRegOffsetValue = qwRegValue + dwHexValueWhenHooked;
				else
					qwRegOffsetValue = qwRegValue - dwHexValueWhenHooked;


				if (qwRegOffsetValue && !IsBadReadPtr((void*)qwRegOffsetValue, 8))
				{
					qwVAValue = __DWORD64(qwRegOffsetValue);
					qwRVAValue = 0;
					if (qwVAValue > g_qwMapleAddress)
						qwRVAValue = Real2Ida_MemoryAddr(qwVAValue);

				}
			}
			if (bPrint)
			{
				XMsg(L"(Read) %s:0x%llX      __DWORD64(%s %s 0x%X): VA(%llX) RVA(%llX)",
					strRegToRead.c_str(), qwRegValue,
					strRegToRead.c_str(), strSignToRead.c_str(), dwHexValueWhenHooked, qwVAValue, qwRVAValue);
			}


			if (pstExtraRegisterInfo->bWriteValueWhenHooked)
			{
				switch (pstExtraRegisterInfo->dwWriteUnitWhenHooked)
				{
				case e_DVT_BIT:
				{
					qwVAValue = qwVAValue / 2 * 2 + pstExtraRegisterInfo->qwHexValueToWriteWhenHooked % 2;
				}
				break;
				case e_DVT_BYTE:
				{
					qwVAValue = qwVAValue / 0x100 * 0x100 + pstExtraRegisterInfo->qwHexValueToWriteWhenHooked % 0x100;
				}
				break;
				case e_DVT_WORD:
				{
					qwVAValue = qwVAValue / 0x10000 * 0x10000 + pstExtraRegisterInfo->qwHexValueToWriteWhenHooked % 0x10000;
				}
				break;
				case e_DVT_DWORD:
				{
					qwVAValue = qwVAValue / 0x100000000 * 0x100000000 + pstExtraRegisterInfo->qwHexValueToWriteWhenHooked % 0x100000000;
				}
				break;
				case e_DVT_DWORD64:
				{
					qwVAValue = pstExtraRegisterInfo->qwHexValueToWriteWhenHooked;
				}
				break;
				default:
					break;
				}
				if (pstExtraRegisterInfo->bWriteToOffset)
				{
					if (qwRegOffsetValue && !IsBadReadPtr((void*)qwRegOffsetValue, 8))
					{
						if (bPrint)
						{
							XMsg(L"(Write) %s:0x%llX      __DWORD64(%s %s 0x%X): (%llX)",
								strRegToRead.c_str(), qwRegValue,
								strRegToRead.c_str(), strSignToRead.c_str(), dwHexValueWhenHooked, qwVAValue);
						}

						__DWORD64(qwRegOffsetValue) = qwVAValue;
					}
				}
				else
				{
					if (bPrint)
					{
						XMsg(L"(Write) %s:0x%llX      %s:(%llX)",
							strRegToRead.c_str(), qwRegValue,
							strRegToRead.c_str(), qwVAValue);
					}

					switch (eRegType)
					{
					case e_Reg_RAX: pContext->Rax = qwVAValue; break;
					case e_Reg_RBX: pContext->Rbx = qwVAValue; break;
					case e_Reg_RCX: pContext->Rcx = qwVAValue; break;
					case e_Reg_RDX: pContext->Rdx = qwVAValue; break;
					case e_Reg_RSI: pContext->Rsi = qwVAValue; break;
					case e_Reg_RDI: pContext->Rdi = qwVAValue; break;
					case e_Reg_RIP: pContext->Rip = qwVAValue; break;
					case e_Reg_RSP: pContext->Rsp = qwVAValue; break;
					case e_Reg_RBP: pContext->Rbp = qwVAValue; break;
					case e_Reg_RFL: pContext->EFlags = (DWORD)qwVAValue; break;
					case e_Reg_R8: pContext->R8 = qwVAValue; break;
					case e_Reg_R9: pContext->R9 = qwVAValue; break;
					case e_Reg_R10: pContext->R10 = qwVAValue; break;
					case e_Reg_R11: pContext->R11 = qwVAValue; break;
					case e_Reg_R12: pContext->R12 = qwVAValue; break;
					case e_Reg_R13: pContext->R13 = qwVAValue; break;
					case e_Reg_R14: pContext->R14 = qwVAValue; break;
					case e_Reg_R15: pContext->R15 = qwVAValue; break;
					case e_Reg_Arg5: __DWORD64(_RSP + 0x28) = qwVAValue; break;
					case e_Reg_Arg6: __DWORD64(_RSP + 0x30) = qwVAValue; break;
					}
				}
			}
		}
	}
}

CBpManager* GetBpManager()
{
	return &g_BPManager;
}
