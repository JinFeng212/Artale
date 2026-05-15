#include "stdafx.h"
#include "func.h"
#include "../common/globalvariable.h"
#include "../common/define.h"

DWORD64 Ida2Real_MemoryAddr(DWORD64 qwOrgAddress)
{
	if (g_qwAddrGameAsseblyBase == 0 || qwOrgAddress == 0)
		return 0;
	return g_qwAddrGameAsseblyBase + qwOrgAddress;
}

DWORD64 Real2Ida_MemoryAddr(DWORD64 qwOrgAddress)
{
	if (g_qwAddrGameAsseblyBase == 0 || qwOrgAddress == 0)
		return 0;
	return qwOrgAddress - g_qwAddrGameAsseblyBase;
}

DWORD64 EFEngine_Address_RVA2VA(DWORD64 qwOrgAddress)
{
	if (g_qwAddrGameAsseblyBase == 0 || qwOrgAddress == 0)
		return 0;
	return qwOrgAddress + g_qwAddrGameAsseblyBase; return DWORD64();
}

DWORD64 EFEngine_Address_VA2RVA(DWORD64 qwOrgAddress)
{
	if (g_qwAddrGameAsseblyBase == 0 || qwOrgAddress == 0)
		return 0;
	return qwOrgAddress - g_qwAddrGameAsseblyBase; return DWORD64();
}

int ReadFromFile(const WCHAR* filename, char* buffer, int len)
{
	FILE* f = _wfopen(filename, L"rb");
	if (NULL == f)
	{
		XMsg(L"Open Fail[%s]", strerror(errno));
		return 0;
	}

	size_t fileSize = fread(buffer, 1, len, f);
	fclose(f);
	return (int)fileSize;
}

E_JobBranch_Type GetJobBranchType(E_JobType nJobType)
{
	E_JobBranch_Type nBranchType = e_JobBranch_Warrior;
	if (nJobType == e_JobType_DawnWarrior ||
		nJobType == e_JobType_Aran ||
		nJobType == e_JobType_DarkKnight ||
		nJobType == e_JobType_Hero ||
		nJobType == e_JobType_Paladin ||
		nJobType == e_JobType_DemonSlayer ||
		nJobType == e_JobType_DemonAvenger ||
		nJobType == e_JobType_Blaster ||
		nJobType == e_JobType_Hayato ||
		nJobType == e_JobType_Erel ||
		nJobType == e_JobType_Kaiser ||
		nJobType == e_JobType_None)
		nBranchType = e_JobBranch_Warrior;
	else if (nJobType == e_JobType_WindArcher ||
		nJobType == e_JobType_BowMaster ||
		nJobType == e_JobType_Marksman ||
		nJobType == e_JobType_WildHunter ||
		nJobType == e_JobType_Mercedes ||
		nJobType == e_JobType_Lel ||
		nJobType == e_JobType_Kain ||
		nJobType == e_JobType_PathFinder)
		nBranchType = e_JobBranch_Archer;
	else if (nJobType == e_JobType_NightWalker ||
		nJobType == e_JobType_NightLord ||
		nJobType == e_JobType_Shadower ||
		nJobType == e_JobType_Phantom ||
		nJobType == e_JobType_Xenon ||
		nJobType == e_JobType_Hoyoung ||
		nJobType == e_JobType_DualBlade)
		nBranchType = e_JobBranch_Thief;
	else if (nJobType == e_JobType_BlazeWizard ||
		nJobType == e_JobType_Evan ||
		nJobType == e_JobType_Luminous ||
		nJobType == e_JobType_Bishop ||
		nJobType == e_JobType_ArchMage ||
		nJobType == e_JobType_ArchMage_Fire ||
		nJobType == e_JobType_BattleMage ||
		nJobType == e_JobType_Kinesis ||
		nJobType == e_JobType_SiaAstelle ||
		nJobType == e_JobType_Kanna ||
		nJobType == e_JobType_Lynn)
		nBranchType = e_JobBranch_Magician;
	else if (nJobType == e_JobType_ThunderBreaker ||
		nJobType == e_JobType_buccaneer ||
		nJobType == e_JobType_EunWol ||
		nJobType == e_JobType_Mechanic ||
		nJobType == e_JobType_AngelicBuster ||
		nJobType == e_JobType_Cannoneer ||
		nJobType == e_JobType_Corsair ||
		nJobType == e_JobType_Ark)
		nBranchType = e_JobBranch_Pirate;
	return nBranchType;
}

BOOL IsToPartyAutoPlay()
{
	BOOL bExist = FALSE;
	for (int i = 0; i < g_nPartyAutoplayGameCount; i++)
	{
		if (g_aryPartyAutoKeepGames[i] == g_nMyDeviceID)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL IsPartyAutoPlayAvailable()
{
	if (g_bUsePartyAutoPlay == FALSE)
		return TRUE;

	if (g_nHuntStatus != e_HuntStatus_World && g_nHuntStatus != e_HuntStatus_StarForce)
		return TRUE;
	if (g_nPartyAutoplayGameCount == 0)
		return TRUE;

	return IsToPartyAutoPlay();
}

DWORD GetPotionItemLevel(WCHAR* szItemName)
{
	DWORD dwLevel = 0;
	// POTION_HP_%d, POTION_MP_%d
	WCHAR* szPotion = wcsstr(szItemName, L"Potion_HP_");
	if (szPotion == NULL)
		szPotion = wcsstr(szItemName, L"Potion_MP_");
	if (szPotion)
	{
		szPotion += wcslen(L"Potion_HP_");
		dwLevel = (DWORD)wcstoul(szPotion, NULL, 10);
	}
	//XMsg(L"[BuyPotion] PotionLevel:[%s] => [%d]", szItemNameAnsi, dwLevel);

	return dwLevel;
}

BOOL IsNoHuntState()
{
	return (g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce) && g_bWorldHuntNoSkill;
}