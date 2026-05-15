#include "stdafx.h"
#include "NTProcessInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CString NT_GetProcessCommandLine(DWORD pid)
{
	CString sCmdLine = _T("");
	
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
	if (hProcess != NULL)
	{
		// determine if 64 or 32-bit processor
		SYSTEM_INFO si;
		GetNativeSystemInfo(&si);

		// determine if this process is running on WOW64
		BOOL bWow64Process;
		IsWow64Process(GetCurrentProcess(), &bWow64Process);

		// use WinDbg "dt ntdll!_PEB" command and search for ProcessParameters offset to find the truth out
		DWORD ProcessParametersOffset = si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? 0x20 : 0x10;
		DWORD CommandLineOffset = si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? 0x70 : 0x40;

		// read basic info to get ProcessParameters address, we only need the beginning of PEB
		DWORD pebSize = ProcessParametersOffset + 8;
		PBYTE peb = (PBYTE)malloc(pebSize);
		ZeroMemory(peb, pebSize);

		// read basic info to get CommandLine address, we only need the beginning of ProcessParameters
		DWORD ppSize = CommandLineOffset + 16;
		PBYTE pp = (PBYTE)malloc(ppSize);
		ZeroMemory(pp, ppSize);

		PWSTR pCmdLine = NULL;
		DWORD dwStatus = 0;
		if (bWow64Process == TRUE)
		{
			// we're running as a 32-bit process in a 64-bit OS
			PROCESS_BASIC_INFORMATION_WOW64 pbi;
			ZeroMemory(&pbi, sizeof(pbi));

			// get process information from 64-bit world
			_NtQueryInformationProcess query = (_NtQueryInformationProcess)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtWow64QueryInformationProcess64");
			dwStatus = query(hProcess, 0, &pbi, sizeof(pbi), NULL);
			if (dwStatus == 0)
			{
				// read PEB from 64-bit address space
				_NtWow64ReadVirtualMemory64 read = (_NtWow64ReadVirtualMemory64)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtWow64ReadVirtualMemory64");
				dwStatus = read(hProcess, pbi.PebBaseAddress, peb, pebSize, NULL);
				if (dwStatus == 0)
				{
					// read ProcessParameters from 64-bit address space
					PBYTE* parameters = (PBYTE*)*(LPVOID*)(peb + ProcessParametersOffset); // address in remote process adress space
					dwStatus = read(hProcess, parameters, pp, ppSize, NULL);
					if (dwStatus == 0)
					{
						// read CommandLine
						UNICODE_STRING_WOW64* pCommandLine = (UNICODE_STRING_WOW64*)(pp + CommandLineOffset);
						pCmdLine = (PWSTR)malloc(pCommandLine->MaximumLength);
						dwStatus = read(hProcess, pCommandLine->Buffer, pCmdLine, pCommandLine->MaximumLength, NULL);
						if (dwStatus == 0)
						{
							sCmdLine = pCmdLine;
						}
						free(pCmdLine);
					}
				}
			}
		}
		else
		{
			// we're running as a 32-bit process in a 32-bit OS, or as a 64-bit process in a 64-bit OS
			PROCESS_BASIC_INFORMATION pbi;
			ZeroMemory(&pbi, sizeof(pbi));

			// get process information
			_NtQueryInformationProcess query = (_NtQueryInformationProcess)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");
			dwStatus = query(hProcess, 0, &pbi, sizeof(pbi), NULL);
			if (dwStatus == 0)
			{
				// read PEB
				if (ReadProcessMemory(hProcess, pbi.PebBaseAddress, peb, pebSize, NULL) == TRUE)
				{
					// read ProcessParameters
					PBYTE* parameters = (PBYTE*)*(LPVOID*)(peb + ProcessParametersOffset); // address in remote process adress space
					if (ReadProcessMemory(hProcess, parameters, pp, ppSize, NULL) == TRUE)
					{
						// read CommandLine
						UNICODE_STRING* pCommandLine = (UNICODE_STRING*)(pp + CommandLineOffset);
						pCmdLine = (PWSTR)malloc(pCommandLine->MaximumLength);
						if (ReadProcessMemory(hProcess, pCommandLine->Buffer, pCmdLine, pCommandLine->MaximumLength, NULL) == TRUE)
						{
							sCmdLine = pCmdLine;
						}
						free(pCmdLine);
					}
				}
			}
		}

		CloseHandle(hProcess);
	}

	return sCmdLine;
}

CString NT_GetProcessCommandLine(HANDLE hProcess)
{
	CString sCmdLine = _T("");

	// determine if 64 or 32-bit processor
	SYSTEM_INFO si;
	GetNativeSystemInfo(&si);

	// determine if this process is running on WOW64
	BOOL bWow64Process;
	IsWow64Process(GetCurrentProcess(), &bWow64Process);

	// use WinDbg "dt ntdll!_PEB" command and search for ProcessParameters offset to find the truth out
	DWORD ProcessParametersOffset = si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? 0x20 : 0x10;
	DWORD CommandLineOffset = si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? 0x70 : 0x40;

	// read basic info to get ProcessParameters address, we only need the beginning of PEB
	DWORD pebSize = ProcessParametersOffset + 8;
	PBYTE peb = (PBYTE)malloc(pebSize);
	ZeroMemory(peb, pebSize);

	// read basic info to get CommandLine address, we only need the beginning of ProcessParameters
	DWORD ppSize = CommandLineOffset + 16;
	PBYTE pp = (PBYTE)malloc(ppSize);
	ZeroMemory(pp, ppSize);

	PWSTR pCmdLine = NULL;
	DWORD dwStatus = 0;
	if (bWow64Process == TRUE)
	{
		// we're running as a 32-bit process in a 64-bit OS
		PROCESS_BASIC_INFORMATION_WOW64 pbi;
		ZeroMemory(&pbi, sizeof(pbi));

		// get process information from 64-bit world
		_NtQueryInformationProcess query = (_NtQueryInformationProcess)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtWow64QueryInformationProcess64");
		dwStatus = query(hProcess, 0, &pbi, sizeof(pbi), NULL);
		if (dwStatus == 0)
		{
			// read PEB from 64-bit address space
			_NtWow64ReadVirtualMemory64 read = (_NtWow64ReadVirtualMemory64)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtWow64ReadVirtualMemory64");
			dwStatus = read(hProcess, pbi.PebBaseAddress, peb, pebSize, NULL);
			if (dwStatus == 0)
			{
				// read ProcessParameters from 64-bit address space
				PBYTE* parameters = (PBYTE*)*(LPVOID*)(peb + ProcessParametersOffset); // address in remote process adress space
				dwStatus = read(hProcess, parameters, pp, ppSize, NULL);
				if (dwStatus == 0)
				{
					// read CommandLine
					UNICODE_STRING_WOW64* pCommandLine = (UNICODE_STRING_WOW64*)(pp + CommandLineOffset);
					pCmdLine = (PWSTR)malloc(pCommandLine->MaximumLength);
					dwStatus = read(hProcess, pCommandLine->Buffer, pCmdLine, pCommandLine->MaximumLength, NULL);
					if (dwStatus == 0)
					{
						sCmdLine = pCmdLine;
					}
					free(pCmdLine);
				}
			}
		}
	}
	else
	{
		// we're running as a 32-bit process in a 32-bit OS, or as a 64-bit process in a 64-bit OS
		PROCESS_BASIC_INFORMATION pbi;
		ZeroMemory(&pbi, sizeof(pbi));

		// get process information
		_NtQueryInformationProcess query = (_NtQueryInformationProcess)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");
		dwStatus = query(hProcess, 0, &pbi, sizeof(pbi), NULL);
		if (dwStatus == 0)
		{
			// read PEB
			if (ReadProcessMemory(hProcess, pbi.PebBaseAddress, peb, pebSize, NULL) == TRUE)
			{
				// read ProcessParameters
				PBYTE* parameters = (PBYTE*)*(LPVOID*)(peb + ProcessParametersOffset); // address in remote process adress space
				if (ReadProcessMemory(hProcess, parameters, pp, ppSize, NULL) == TRUE)
				{
					// read CommandLine
					UNICODE_STRING* pCommandLine = (UNICODE_STRING*)(pp + CommandLineOffset);
					pCmdLine = (PWSTR)malloc(pCommandLine->MaximumLength);
					if (ReadProcessMemory(hProcess, pCommandLine->Buffer, pCmdLine, pCommandLine->MaximumLength, NULL) == TRUE)
					{
						sCmdLine = pCmdLine;
					}
					free(pCmdLine);
				}
			}
		}
	}

	return sCmdLine;
}
