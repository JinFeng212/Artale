//******************************************************************************/
//*  Program : ApiCaller.h
//*  Purpose : API 호출을 capsule 하여 정적분석을 어렵게 한다.
//*				Good Luck!!!
//*  Compile : Microsoft Visual C++ 2008										
//*  Version : 01.00.00															
//* -----------------------------------------------------------------------------
//*	Change History																
//*	Rev		Date			Reason												
//*	Rev.01	2016-02-24		New				PGH
//*	
//*																				
//*																				
//******************************************************************************/

#pragma once

#include <Winhttp.h>

typedef LONG NTSTATUS;


//.*==================================== define ===================================================
//.		API 함수의 프로토타입을 정의한다.		
//.
typedef HMODULE		(WINAPI* pGetModuleHandle)		(LPCTSTR lpModuleName);
typedef FARPROC		(WINAPI* pGetProcAddress)		(HMODULE hModule,LPCSTR lpProcName);
typedef HANDLE		(WINAPI* pCreateThread)			(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress,LPVOID lpParameter, DWORD dwCreationFlags,LPDWORD lpThreadId);
typedef NTSTATUS	(WINAPI* TNtSetInformationThread)(HANDLE, UINT, PVOID, ULONG);
typedef BOOL		(WINAPI* pGetFileSizeEx)		(HANDLE hFile,PLARGE_INTEGER lpFileSize);
typedef HANDLE		(WINAPI* pFindFirstFileW)		(LPCTSTR lpFileName,LPWIN32_FIND_DATA lpFindFileData);
typedef BOOL		(WINAPI* pFindNextFileW)		(HANDLE hFindFile, LPWIN32_FIND_DATA lpFindFileData);
typedef BOOL		(WINAPI* pFindClose)			(HANDLE hFindFile);
typedef BOOL		(WINAPI* pIsWindow)				(HWND hWnd);
typedef BOOL		(WINAPI* pPostMessageW)			(HWND hWnd,UINT Msg,WPARAM wParam,LPARAM lParam);
typedef LRESULT		(WINAPI* pSendMessageW)			(HWND hWnd, UINT Msg, WPARAM wParam,LPARAM lParam);
typedef DWORD		(WINAPI* pGetTickCount)			();
typedef HANDLE		(WINAPI* pGetCurrentThread)		();
typedef HWND		(WINAPI* pFindWindowW)			(LPCWSTR lpClassName,LPCWSTR lpWindowName);
typedef BOOL		(WINAPI* pCloseHandle)			(HANDLE hObject);
typedef HANDLE      (WINAPI* pCreateFileW)(		__in     LPCWSTR lpFileName,
												__in     DWORD dwDesiredAccess,
												__in     DWORD dwShareMode,
												__in_opt LPSECURITY_ATTRIBUTES lpSecurityAttributes,
												__in     DWORD dwCreationDisposition,
												__in     DWORD dwFlagsAndAttributes,
												__in_opt HANDLE hTemplateFile
											);

typedef DWORD		(WINAPI* pSetFilePointer)(
											__in        HANDLE hFile,
											__in        LONG lDistanceToMove,
											__inout_opt PLONG lpDistanceToMoveHigh,
											__in        DWORD dwMoveMethod
											);

typedef BOOL		(WINAPI* pWriteFile)(
											__in        HANDLE hFile,
											LPCVOID lpBuffer,
											__in        DWORD nNumberOfBytesToWrite,
											__out_opt   LPDWORD lpNumberOfBytesWritten,
											__inout_opt LPOVERLAPPED lpOverlapped
										);

typedef DWORD		(WINAPI* pGetLogicalDrives)();
typedef UINT		(WINAPI* pGetDriveTypeW)(LPCWSTR lpRootPathName);

typedef int			(WINAPI* pGetWindowTextW)(__in HWND hWnd, LPWSTR lpString,int nMaxCount);
typedef HINTERNET   (WINAPI* pWinHttpOpen)(__in_opt LPCWSTR pszAgentW,__in DWORD dwAccessType,__in_opt LPCWSTR pszProxyW,__in_opt LPCWSTR pszProxyBypassW,__in DWORD dwFlags);
typedef BOOL 		(WINAPI* pWinHttpCrackUrl)(__in_ecount(dwUrlLength) LPCWSTR pwszUrl,__in DWORD dwUrlLength,__in DWORD dwFlags,__inout LPURL_COMPONENTS lpUrlComponents);

typedef HINTERNET  (WINAPI* pWinHttpConnect)(IN HINTERNET hSession,IN LPCWSTR pswzServerName,IN INTERNET_PORT nServerPort,IN DWORD dwReserved);
typedef HINTERNET	(WINAPI* pWinHttpOpenRequest)(IN HINTERNET hConnect,IN LPCWSTR pwszVerb,IN LPCWSTR pwszObjectName,IN LPCWSTR pwszVersion,IN LPCWSTR pwszReferrer OPTIONAL,
											 IN LPCWSTR FAR * ppwszAcceptTypes OPTIONAL,IN DWORD dwFlags);
typedef BOOL	(WINAPI*	pWinHttpSendRequest)(IN HINTERNET hRequest,IN LPCWSTR pwszHeaders OPTIONAL,IN DWORD dwHeadersLength,IN LPVOID lpOptional OPTIONAL,
											 IN DWORD dwOptionalLength,IN DWORD dwTotalLength,IN DWORD_PTR dwContext);
typedef BOOL	(WINAPI*  pWinHttpReceiveResponse)(IN HINTERNET hRequest,IN LPVOID lpReserved);
typedef BOOL	(WINAPI*  pWinHttpCloseHandle)( IN HINTERNET hInternet );




class CApiCaller
{
public:
	CApiCaller(void);
	~CApiCaller(void);

public:
	virtual HMODULE MyGetModuleHandle( LPCTSTR lpModuleName);
	virtual FARPROC MyGetProcAddress(HMODULE hModule,LPCSTR lpProcName );

	//////////////////////////////////////////////////////////////////////////
	virtual HANDLE		CreateThread(LPSECURITY_ATTRIBUTES ,SIZE_T ,LPTHREAD_START_ROUTINE ,LPVOID ,DWORD ,LPDWORD );
	virtual NTSTATUS	NtSetInformationThread(HANDLE, UINT, PVOID, ULONG);
	virtual BOOL		GetFileSizeEx(HANDLE hFile,PLARGE_INTEGER lpFileSize);
	virtual HANDLE		FindFirstFile(LPCTSTR lpFileName,LPWIN32_FIND_DATA lpFindFileData);
	virtual BOOL		FindNextFile(HANDLE hFindFile, LPWIN32_FIND_DATA lpFindFileData);
	virtual BOOL		FindClose(HANDLE hFindFile);
	virtual BOOL		IsWindow(HWND hWnd);
	virtual BOOL		PostMessageW(HWND hWnd,UINT Msg,WPARAM wParam,LPARAM lParam);
	virtual LRESULT		SendMessageW(HWND hWnd, UINT Msg, WPARAM wParam,LPARAM lParam);
	virtual DWORD		GetTickCount();
	virtual HANDLE		GetCurrentThread();
	virtual HWND		FindWindowW(LPCWSTR lpClassName,LPCWSTR lpWindowName);
	virtual BOOL		CloseHandle(HANDLE hObject);
	virtual HANDLE      CreateFileW(LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes,
							DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes,HANDLE hTemplateFile );
	virtual DWORD		SetFilePointer(HANDLE hFile,LONG lDistanceToMove,PLONG lpDistanceToMoveHigh,DWORD dwMoveMethod);
	virtual BOOL		WriteFile(HANDLE hFile, LPCVOID lpBuffer,DWORD nNumberOfBytesToWrite,LPDWORD lpNumberOfBytesWritten,LPOVERLAPPED lpOverlapped);
	virtual DWORD		GetLogicalDrives();
	virtual UINT		GetDriveTypeW(LPCWSTR lpRootPathName);
	virtual int			GetWindowTextW(HWND hWnd, LPWSTR lpString,int nMaxCount);


	virtual HINTERNET   WinHttpOpen(LPCWSTR pszAgentW,DWORD dwAccessType,LPCWSTR pszProxyW,LPCWSTR pszProxyBypassW,DWORD dwFlags);
	virtual BOOL 		WinHttpCrackUrl(
									__in_ecount(dwUrlLength) LPCWSTR pwszUrl,
									__in DWORD dwUrlLength,
									__in DWORD dwFlags,
									__inout LPURL_COMPONENTS lpUrlComponents
								);
	virtual HINTERNET  WinHttpConnect(
									IN HINTERNET hSession,
									IN LPCWSTR pswzServerName,
									IN INTERNET_PORT nServerPort,
									IN DWORD dwReserved
								);
	virtual HINTERNET	WinHttpOpenRequest(
									IN HINTERNET hConnect,
									IN LPCWSTR pwszVerb,
									IN LPCWSTR pwszObjectName,
									IN LPCWSTR pwszVersion,
									IN LPCWSTR pwszReferrer OPTIONAL,
									IN LPCWSTR FAR * ppwszAcceptTypes OPTIONAL,
									IN DWORD dwFlags
								);
	virtual BOOL		WinHttpSendRequest(
									IN HINTERNET hRequest,
									IN LPCWSTR pwszHeaders OPTIONAL,
									IN DWORD dwHeadersLength,
									IN LPVOID lpOptional OPTIONAL,
									IN DWORD dwOptionalLength,
									IN DWORD dwTotalLength,
									IN DWORD_PTR dwContext
								);
	virtual BOOL		WinHttpReceiveResponse(	IN HINTERNET hRequest,IN LPVOID lpReserved);
	virtual BOOL		WinHttpCloseHandle( IN HINTERNET hInternet );

	

private:
	pGetModuleHandle			m_pGetModuleHandle;
	pGetProcAddress				m_pGetProcAddress;

	pCreateThread				m_pCreateThread;
	TNtSetInformationThread		m_pNtSetInformationThread;
	pGetFileSizeEx				m_pGetFileSizeEx;
	pFindFirstFileW				m_pFindFirstFileW;
	pFindNextFileW				m_pFindNextFileW;
	pFindClose					m_pFindClose;
	pIsWindow					m_pIsWindow;
	pPostMessageW				m_pPostMessageW;
	pSendMessageW				m_pSendMessageW;
	pGetTickCount				m_pGetTickCount;
	pGetCurrentThread			m_pGetCurrentThread;
	pFindWindowW				m_pFindWindowW;
	pCloseHandle				m_pCloseHandle;
	pCreateFileW				m_pCreateFileW;
	pSetFilePointer				m_pSetFilePointer;
	pWriteFile					m_pWriteFile;
	pGetLogicalDrives			m_pGetLogicalDrives;
	pGetDriveTypeW				m_pGetDriveTypeW;
	pGetWindowTextW				m_pGetWindowTextW;

	pWinHttpOpen				m_pWinHttpOpen;
	pWinHttpCrackUrl			m_pWinHttpCrackUrl;
	pWinHttpConnect				m_pWinHttpConnect;
	pWinHttpOpenRequest			m_pWinHttpOpenRequest;
	pWinHttpSendRequest			m_pWinHttpSendRequest;
	pWinHttpReceiveResponse		m_pWinHttpReceiveResponse;
	pWinHttpCloseHandle			m_pWinHttpCloseHandle;

};

extern CApiCaller&		GetAPICaller();

//.EOF
