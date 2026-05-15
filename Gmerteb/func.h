#pragma once
#include "../common/define.h"

DWORD64 Ida2Real_MemoryAddr(DWORD64 qwOrgAddress);
DWORD64 Real2Ida_MemoryAddr(DWORD64 qwOrgAddress);

DWORD64 EFEngine_Address_RVA2VA(DWORD64 qwOrgAddress);
DWORD64 EFEngine_Address_VA2RVA(DWORD64 qwOrgAddress);
int		ReadFromFile(const WCHAR* filename, char* buffer, int len);
E_JobBranch_Type GetJobBranchType(E_JobType nJobType);
BOOL IsPartyAutoPlayAvailable();
DWORD GetPotionItemLevel(WCHAR* szItemName);
BOOL IsNoHuntState();
BOOL IsToPartyAutoPlay();