#include "stdafx.h"
#include "../../common/globalvariable.h"
#include "../../common/struct.h"
#include "SettingInfo.h"
#include "../core/Character.h"
#include "../core/core.h"
#include "../ComUIManager.h"
#include "../AutoEngine.h"

#define SHARED_PATH_MOMO	"/mnt/shared/Misc"
#define SHARED_PATH_NOX		"/mnt/shared/Other"

CSettingInfo g_SettingInfo;

CSettingInfo::CSettingInfo()
{
	m_bReadSetting = e_ReadSetting_Shared;
	memset(&m_stAutoSetting, 0, sizeof(m_stAutoSetting));
	memset(&m_stSharedSetting, 0, sizeof(m_stSharedSetting));
	memset(m_wszSettingName, 0, sizeof(m_wszSettingName));
	memset(&m_stSaveData, 0, sizeof(m_stSaveData));
}

CSettingInfo::~CSettingInfo()
{
}

AutoSetting* CSettingInfo::GetAutoSetting()
{
	return &m_stAutoSetting;
}

MajorSetting* CSettingInfo::GetMajor()
{
	return &m_stAutoSetting.stMajorSetting;
}

DungeonSetting* CSettingInfo::GetDungeon()
{
	return &m_stAutoSetting.stDungeonSetting;
}

StarForceSetting* CSettingInfo::GetStarForce()
{
	return &m_stAutoSetting.stStarForceSetting;
}

PartySetting* CSettingInfo::GetParty()
{
	return &m_stAutoSetting.stPartySetting;
}

HuntSetting* CSettingInfo::GetHunt()
{
	return &m_stAutoSetting.stHuntSetting;
}

WorldHuntSetting* CSettingInfo::GetWorldHunt()
{
	return &m_stAutoSetting.stWorldHuntSetting;
}

ItemSetting* CSettingInfo::GetItem()
{
	return &m_stAutoSetting.stItemSetting;
}

ScheduleSetting* CSettingInfo::GetSchedule()
{
	return &m_stAutoSetting.stScheduleSetting;
}

AdditionalSetting* CSettingInfo::GetAdditional()
{
	return &m_stAutoSetting.stAdditionalSetting;
}

ShopSetting* CSettingInfo::GetShop()
{
	return &m_stAutoSetting.stShopSetting;
}

WORD* CSettingInfo::GetLevelSchedule(DWORD dwLevel, DWORD& dwCount)
{
	DWORD dwAreaCount = m_stAutoSetting.stScheduleSetting.dwHuntAreaCount2;
	WORD* pAreaArray = m_stAutoSetting.stScheduleSetting.aryHuntArea2;

	if ((int)dwLevel > (int)m_stAutoSetting.stScheduleSetting.dwThresholdLevel1)
	{
		//XMsg(L"GetLevelSchedule--1-(%d)", m_stAutoSetting.stScheduleSetting.dwHuntAreaCount2);
		dwAreaCount = m_stAutoSetting.stScheduleSetting.dwHuntAreaCount2;
		pAreaArray = m_stAutoSetting.stScheduleSetting.aryHuntArea2;
	}
	else if ((int)dwLevel > (int)m_stAutoSetting.stScheduleSetting.dwThresholdLevel0)
	{
		//XMsg(L"GetLevelSchedule--2-(%d)", m_stAutoSetting.stScheduleSetting.dwHuntAreaCount1);
		dwAreaCount = m_stAutoSetting.stScheduleSetting.dwHuntAreaCount1;
		pAreaArray = m_stAutoSetting.stScheduleSetting.aryHuntArea1;
	}
	else
	{
		//XMsg(L"GetLevelSchedule--3-(%d)", m_stAutoSetting.stScheduleSetting.dwHuntAreaCount0);
		dwAreaCount = m_stAutoSetting.stScheduleSetting.dwHuntAreaCount0;
		pAreaArray = m_stAutoSetting.stScheduleSetting.aryHuntArea0;
	}

	dwCount = dwAreaCount;
	return pAreaArray;
}

AuctionSetting* CSettingInfo::GetAuction()
{
	return &m_stAutoSetting.stAuctionSetting;
}

ForgeSetting* CSettingInfo::GetForge()
{
	return &m_stAutoSetting.stForgeSetting;
}

BOOL CSettingInfo::IsExistSchedule(E_HuntArea nHuntArea)
{
	BOOL bExist = FALSE;

	DWORD dwLevel = g_Character.GetCurLevel();
	DWORD dwAreaCount = 0;
	WORD* pAreaArray = NULL;

	pAreaArray = GetLevelSchedule(dwLevel, dwAreaCount);

	for (DWORD dwIndex = 0; dwIndex < dwAreaCount; dwIndex++)
	{
		if (pAreaArray[dwIndex] == (DWORD)nHuntArea)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CSettingInfo::OnSettingInfoProc()
{
	BOOL bRead = FALSE;
	if (m_bReadSetting == e_ReadSetting_Shared)
	{
		if (ReadSetting() == TRUE)
		{
			bRead = TRUE;
		}
	}
	m_bReadSetting = e_ReadSetting_None;

	if (m_stAutoSetting.stForgeSetting.dwClothesForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwClothesForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwClothesForgeStartGrade = e_Equip_Unique;
	if (m_stAutoSetting.stForgeSetting.dwCapForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwCapForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwCapForgeStartGrade = e_Equip_Unique;
	if (m_stAutoSetting.stForgeSetting.dwShoesForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwShoesForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwShoesForgeStartGrade = e_Equip_Unique;
	if (m_stAutoSetting.stForgeSetting.dwShoulderForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwShoulderForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwShoulderForgeStartGrade = e_Equip_Unique;
	if (m_stAutoSetting.stForgeSetting.dwLongcoatForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwLongcoatForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwLongcoatForgeStartGrade = e_Equip_Unique;
	if (m_stAutoSetting.stForgeSetting.dwSubWeaponForgeStartGrade < e_Equip_Rare || m_stAutoSetting.stForgeSetting.dwSubWeaponForgeStartGrade > e_Equip_Unique)
		m_stAutoSetting.stForgeSetting.dwSubWeaponForgeStartGrade = e_Equip_Unique;

	return bRead;
}

void CSettingInfo::SetReadSettingInfo(E_ReadSetting_Type nType)
{
	m_bReadSetting = nType;
}

void CSettingInfo::SetRegistSellInfo(RegistSellInfo* pRegistSellInfo)
{
	if (pRegistSellInfo != NULL)
	{
		DWORD dwEmulNo = pRegistSellInfo->dwEmulNo;
		memcpy(&m_aryRegistSell[dwEmulNo], pRegistSellInfo, sizeof(RegistSellInfo));
	}
}

int CSettingInfo::GetRegistSellItemCount()
{
	int nCount = 0;
	for (int i = 0; i < MAX_DEVICE_NO; i++)
	{
		nCount += m_aryRegistSell[i].dwCount;
	}
	return nCount;
}

RegistSellItem* CSettingInfo::GetRegistSellItem(int nIndex)
{
	int nArrayIndex = 0;
	RegistSellItem* pItem = NULL;
	for (int i = 0; i < MAX_DEVICE_NO; i++)
	{
		for (int j = 0; j < (int)m_aryRegistSell[i].dwCount; j++)
		{
			if (nArrayIndex == nIndex)
			{
				pItem = &m_aryRegistSell[i].aryItems[j];
				break;
			}
			nArrayIndex++;
		}

		if (pItem != NULL)
			break;
	}
	return pItem;
}

BOOL CSettingInfo::ReadPushSetting()
{
	BOOL bRead = FALSE;
	/*
	XMsg(L"[Setting] Read push setting");
	int nReadSize = 0;
	char szFileName[MAX_STRING_LEN];

	memset(szFileName, 0, sizeof(szFileName));
	sprintf(szFileName, "%s/%s", GD_STR_AUTO_WORK_PATH, GD_STR_ENGINE_SETTING_FILE_NAME);
	XMsg(L"Setting File Path = %s", szFileName);

	memset(&m_stAutoSetting, 0, sizeof(m_stAutoSetting));
	nReadSize = ReadFromFile(szFileName, (char*)&m_stAutoSetting, sizeof(m_stAutoSetting));
	if (nReadSize == 0)
	{
		_SendLog(L"【讀取配置失敗】");
		return FALSE;
	}

	XMsg(L"-------------------------- Read New Setting(Pushed) --------------------------");
	XMsg(L"[MajorSetting] Continent: %d, Server: %d, Character: %d, Job: %d", 
		m_stAutoSetting.stMajorSetting.dwContinent, 
		m_stAutoSetting.stMajorSetting.dwServer, 
		m_stAutoSetting.stMajorSetting.dwCharacter, 
		m_stAutoSetting.stMajorSetting.dwCharacterJob);
	XMsg(L"[HuntSetting] Hp Potion Count: %d, Mp Potion Count: %d",
		m_stAutoSetting.stHuntSetting.dwHpPotionCount,
		m_stAutoSetting.stHuntSetting.dwMpPotionCount);
	XMsg(L"[DungeonSetting] Elite Level: %d, Pyramid Count:%d", m_stAutoSetting.stDungeonSetting.dwEliteLevel, m_stAutoSetting.stDungeonSetting.dwPyramidPerson);
	XMsg(L"[ScheduleSetting] bAutoChangeChracter2:%d, Level:%d, bAutoChangeChracter:%d, Level:%d", m_stAutoSetting.stScheduleSetting.bAutoChangeCharacter2, m_stAutoSetting.stScheduleSetting.dwThresholdLevel0, m_stAutoSetting.stScheduleSetting.bAutoChangeCharacter, m_stAutoSetting.stScheduleSetting.dwThresholdLevel1);
	XMsg(L"[ForgeSetting] Clothes forge grade:%d", m_stAutoSetting.stForgeSetting.dwClothesForgeStartGrade);

	if (nReadSize == sizeof(m_stAutoSetting))
	{
		bRead = TRUE;
	}*/

	return bRead;
}

BOOL CSettingInfo::ReadSetting()
{
	BOOL bRead = FALSE;

	int nReadSize = 0;
	

	WCHAR wszSharedPath[MAX_PATH] = { 0, };
	wcscpy_s(wszSharedPath, MAX_PATH, m_wszSettingName);
	WCHAR* wszEnd = wcsstr(wszSharedPath, L"\\setting\\");
	if (wszEnd != NULL)
		*(wszEnd + 1) = L'\0';
	wcscat(wszSharedPath, _T("setting.ini"));
	XMsg(L"Shared Setting File Path = %s", wszSharedPath);
	nReadSize = ReadFromFile(wszSharedPath, (char*)&m_stSharedSetting, sizeof(m_stSharedSetting));
	if (nReadSize == 0)
		return FALSE;
	XMsg("[SharedSetting] Account0: %s", m_stSharedSetting.aryAccountInfo[0].szAccount);

	XMsg(L"Setting File Path = %s", m_wszSettingName);
	memset(&m_stAutoSetting, 0, sizeof(m_stAutoSetting));
	nReadSize = ReadFromFile(m_wszSettingName, (char*)&m_stAutoSetting, sizeof(m_stAutoSetting));
	if (nReadSize == 0)
		return FALSE;

	if (m_stAutoSetting.stAdditionalSetting.dwStorageStartMoney >= 100)
		m_stAutoSetting.stAdditionalSetting.dwStorageStartMoney += rand() % 200 - 100;
	if (m_stAutoSetting.stAdditionalSetting.dwStorageMoneyRemain >= 100)
		m_stAutoSetting.stAdditionalSetting.dwStorageMoneyRemain += rand() % 200 - 100;
	if (m_stAutoSetting.stAdditionalSetting.dwStorageStartBonus >= 100)
		m_stAutoSetting.stAdditionalSetting.dwStorageStartBonus += rand() % 200 - 100;
	if (m_stAutoSetting.stAdditionalSetting.dwStorageBonusRemain >= 100)
		m_stAutoSetting.stAdditionalSetting.dwStorageBonusRemain += rand() % 200 - 100;

	g_bUseAuctionGlobal = m_stSharedSetting.bUseAuctionGlobal;
	g_bReorganizeParty = m_stSharedSetting.bPartyReorgnize;
	g_dwReorganizePartyInterval = m_stSharedSetting.dwPartyReorgnizeInterval;
	g_dwChangeChannelDelayTime = m_stSharedSetting.dwChangeChannelDelayTime;
	g_bUseMaxDungeonTicket = m_stSharedSetting.bUseAssetLocalDownload;

	g_bChangeSellItemSetting = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 1);
	g_bSellItemIncludeUniqEquip = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 4);
	g_bSellItemIncludeEpicEquip = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 8);
	g_bSellItemIncludeAccessory = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 16);
	g_bSellItemIncludeMisc = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 32);
	g_bChangeOptionRootSetting = (BOOL)(m_stSharedSetting.dwChangeSellItemSetting & 2);

	g_bWatchManaChange = m_stSharedSetting.bPingError;

	g_bValuateSuitItem = m_stSharedSetting.bValuateSuitItem;
	g_bExitNoRestExpParty = m_stSharedSetting.bUseAutoPartyMode;
	g_nFirstFixedChannelNo = m_stSharedSetting.aryChannelFirstNo[g_nMyDeviceID];
	g_nSecondFixedChannelNo = m_stSharedSetting.aryChannelSecondNo[g_nMyDeviceID];
	g_bFixChannel = m_stSharedSetting.bFixAutoChannel;
	g_bAutoMountPotion = m_stSharedSetting.bAutoMountPotion;
	g_bAutoUseMesoTicket = m_stSharedSetting.bAutoUseMesoTicket;
	g_bAutoUseAbrasiveBox = m_stSharedSetting.bAutoUseAbrasiveBox;
	g_bAutoUsePetBox = m_stSharedSetting.bAutoUsePetBox;
	g_bAutoUseInvenExpand = m_stSharedSetting.bAutoUseInvenExpand;
	g_bAutoUseStoreExpand = m_stSharedSetting.bAutoUseStoreExpand;
	g_bNoUseAllItem = m_stSharedSetting.bNoUseAllItem;
	g_bRestartByPartyWait = m_stSharedSetting.bRestartByPartyWait;
	g_dwPartyWaitLimit = m_stSharedSetting.dwPartyWaitLimit;
	g_bUseAbrasiveAtOnce = m_stSharedSetting.bUseAbrasiveAtOnce;
	g_bOptimizeFPS = m_stSharedSetting.bOptimizeFPS;
	g_dwOptmizeFPSValue = m_stSharedSetting.dwOptimizeFPSValue;
	if (g_dwOptmizeFPSValue <= 0 || g_dwOptmizeFPSValue > 60)
		g_dwOptmizeFPSValue = 10;
	g_bPartyOpenMapMode = m_stSharedSetting.bPartyOpenMapMode;
	g_bUsePartyStarforce = m_stSharedSetting.bUsePartyStarforce;
	memcpy(g_aryStarforceLevelSetting, m_stSharedSetting.aryStarforceLvList, sizeof(g_aryStarforceLevelSetting));
	g_bUsePartyAutoPlay = m_stSharedSetting.bUsePartyAutoPlay;
	g_bUsePartyPassword = m_stSharedSetting.bUsePartyPassword;
	strcpy(g_szPartyPassword, m_stSharedSetting.szPartyPassword);
	g_bEmulPlusFailDirectJoin = m_stSharedSetting.bEmulPlusFailDirectJoin;
	g_dwEmulPlusFailCountBeforeJoin = m_stSharedSetting.dwEmulPlusJoinFailCount;
	g_nLoginDelaySeconds = m_stSharedSetting.nLoginDelaySeconds;
	g_bUseKeepEmul = m_stSharedSetting.bUseKeepRunEmul;
	g_bExportNPTokenMode = FALSE;

	XMsg(L"[MajorSetting] Continent: %d, Server: %d, Character: %d, Job: %d",
		m_stAutoSetting.stMajorSetting.dwContinent,
		m_stAutoSetting.stMajorSetting.dwServer,
		m_stAutoSetting.stMajorSetting.dwCharacter,
		m_stAutoSetting.stMajorSetting.dwCharacterJob);
	XMsg(L"[MajorSetting] StealSkill Level:%d, Ignore CoolTime:%d", m_stAutoSetting.stMajorSetting.dwStealSkillLevel, m_stAutoSetting.stMajorSetting.bIgnoreSkillCoolTime);
	XMsg(L"OpenBox:%d", m_stAutoSetting.stMajorSetting.bOpenChoiceBox);

	//if (nReadSize == sizeof(m_stAutoSetting))
	{
		XMsg(L"Setted Server no:<%d>", m_stAutoSetting.stMajorSetting.dwServer);
		bRead = TRUE;
	}

	g_nResetDailyTick = g_SettingInfo.GetAdditional()->nDailyInitTime;

	LoadGameData();
	g_nUseRotateMode = g_SettingInfo.GetShared()->aryRoAccountInfo[g_nMyDeviceID].nRotateMode;
	XMsg(L"Use Rotate Mode:%d", g_nUseRotateMode);
	memset(g_wszCurAccountName, 0, sizeof(g_wszCurAccountName));
	if (g_nUseRotateMode == 0 || m_stSaveData.nCurOnlineAccIdx == 0)
		wcscpy(g_wszCurAccountName, m_stSharedSetting.aryAccountInfoEx[g_nMyDeviceID].wszGameAccount);
	else
		wcscpy(g_wszCurAccountName, m_stSharedSetting.aryRoAccountInfo[g_nMyDeviceID].aryGameAccount[m_stSaveData.nCurOnlineAccIdx - 1].wszGameAccount);
	XMsg(L"CurLogined Game Account:%s/%d", g_wszCurAccountName, m_stSaveData.nCurOnlineAccIdx);

	return bRead;
}

DWORD CSettingInfo::GetServerNoToEnter()
{
	DWORD dwServerNo = 0;
	//XMsg(L"ServerToEnter1:%d(%d)", g_SettingInfo.GetMajor()->dwServer, g_SettingInfo.GetMajor()->dwContinent);

	if (g_SettingInfo.GetMajor()->dwContinent == e_ContinentType_Europe)
		dwServerNo = 3;
	else if (g_SettingInfo.GetMajor()->dwContinent == e_ContinentType_Asia1)
	{
		if (g_SettingInfo.GetMajor()->dwServer == 0 || g_SettingInfo.GetMajor()->dwServer == 6)
			dwServerNo = 8;
		else if (g_SettingInfo.GetMajor()->dwServer == 2 || g_SettingInfo.GetMajor()->dwServer == 5)
			dwServerNo = 9;
		else
		{
			dwServerNo = g_SettingInfo.GetMajor()->dwServer;
			//XMsg(L"ServerToEnter2:%d", dwServerNo);
		}
	}
	else if (g_SettingInfo.GetMajor()->dwContinent == e_ContinentType_America)
	{
		dwServerNo = g_SettingInfo.GetMajor()->dwServer;
		if (dwServerNo != 3 && dwServerNo != 6)
			dwServerNo = 3;
	}
	else
		dwServerNo = g_SettingInfo.GetMajor()->dwServer;

	//XMsg(L"ServerToEnter3:%d", dwServerNo);
	dwServerNo = dwServerNo + 1;
	//XMsg(L"ServerToEnter4:%d", dwServerNo);

	return dwServerNo;
}

void CSettingInfo::SetSettingPath(WCHAR* wszPath)
{
	wcscpy_s(m_wszSettingName, MAX_PATH, wszPath);
}

int CSettingInfo::GetCurPotionLevel(int nCharacLevel, BOOL bIsMp)
{
	int nPotionLevel = 1;
	PAdditionalSetting pSetting = &m_stAutoSetting.stAdditionalSetting;
	if (bIsMp == FALSE)
	{
		if (nCharacLevel <= pSetting->dwHPPotionStepLevel1)
			nPotionLevel = pSetting->dwHPPotionStep1;
		else if (nCharacLevel <= pSetting->dwHPPotionStepLevel2)
			nPotionLevel = pSetting->dwHPPotionStep2;
		else if (nCharacLevel <= pSetting->dwHPPotionStepLevel3)
			nPotionLevel = pSetting->dwHPPotionStep3;
		else
			nPotionLevel = pSetting->dwHPPotionStep4;
	}
	else
	{
		if (nCharacLevel <= pSetting->dwMPPotionStepLevel1)
			nPotionLevel = pSetting->dwMPPotionStep1;
		else if (nCharacLevel <= pSetting->dwMPPotionStepLevel2)
			nPotionLevel = pSetting->dwMPPotionStep2;
		else if (nCharacLevel <= pSetting->dwMPPotionStepLevel3)
			nPotionLevel = pSetting->dwMPPotionStep3;
		else
			nPotionLevel = pSetting->dwMPPotionStep4;
	}

	return nPotionLevel;
}

int CSettingInfo::GetCurLevelMapIndex(int dwCurLevel)
{
	int dwMaxLevel = 0;
	for (DWORD dwIndex = 0; dwIndex < GetWorldHunt()->dwHuntMapCount; dwIndex++)
	{
		PHuntMapInfo pHuntMapInfo = NULL;
		if (dwIndex < MAX_WORLD_MAP_COUNT)
			pHuntMapInfo = &GetWorldHunt()->aryHuntMapInfo[dwIndex];
		else
			pHuntMapInfo = &GetAdditional()->aryHuntMapExInfo[dwIndex - MAX_WORLD_MAP_COUNT];

		if (pHuntMapInfo->dwHuntLevel <= dwCurLevel)
		{
			if (pHuntMapInfo->dwHuntLevel > dwMaxLevel)
			{
				dwMaxLevel = pHuntMapInfo->dwHuntLevel;
			}
		}
	}

	return dwMaxLevel;
}

BOOL CSettingInfo::GetSaveGameDataPath(WCHAR* wszSaveFilePath)
{
	if (m_wszSettingName[0])
	{
		wcscpy_s(wszSaveFilePath, MAX_PATH, m_wszSettingName);
		WCHAR* wszEnd = wcsrchr(wszSaveFilePath, L'\\');
		if (wszEnd)
		{
			*wszEnd = L'\0';
			wcscat(wszSaveFilePath, L"\\_mpche_.sav");
			return TRUE;
		}
	}

	return FALSE;
}
void CSettingInfo::SaveGameData(BOOL bReset/*=FALSE*/, BOOL bResetDaily/*=FALSE*/)
{
	int nDate = 0, nHour = 0, nMin = 0;
	nDate = GetLocalTimeInfo(nHour, nMin);
	XMsg(L"SaveGameData:%d - %d:%d", nDate, nHour, nMin);

	WCHAR wszSaveFilePath[MAX_PATH] = { 0, };
	if (GetSaveGameDataPath(wszSaveFilePath) == FALSE)
		return;

	if (bReset)
	{
		XMsg(L"********Reset GameData********(%d)", bResetDaily);
		if (bResetDaily)
		{
			memset(&m_stSaveData.stAutoHuntData, 0, sizeof(m_stSaveData.stAutoHuntData));
#if 0
			//m_stSaveData.nCurOnlineAccIdx = 0;
			m_stSaveData.nSavedRotateCount = 0;
			memset(m_stSaveData.aryRotateData, 0, sizeof(m_stSaveData.aryRotateData));
#else
			for (int i = 0; i < MAX_ROTATE_COUNT; i++)
			{
				m_stSaveData.aryRotateData[i].bEndAccount = FALSE;
				m_stSaveData.aryRotateData[i].nLastConCharacIdx = 0;
				memset(m_stSaveData.aryRotateData[i].aryEndAutoPlay, 0, sizeof(m_stSaveData.aryRotateData[i].aryEndAutoPlay));
			}
#endif
		}
		else
			memset(&m_stSaveData, 0, sizeof(m_stSaveData));
	}

	m_stSaveData.stLastSaveTick.nDate = nDate;
	m_stSaveData.stLastSaveTick.nHour = nHour;
	m_stSaveData.stLastSaveTick.nMinute = nMin;

	memset(m_stSaveData.szGameAccount, 0, sizeof(m_stSaveData.szGameAccount));
	wcscpy(m_stSaveData.szGameAccount, m_stSharedSetting.aryAccountInfoEx[g_nMyDeviceID].wszGameAccount);

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszSaveFilePath, L"wb");
	if (pFile != NULL)
	{
		fwrite(&m_stSaveData, sizeof(m_stSaveData), 1, pFile);
		fclose(pFile);
	}
}

void CSettingInfo::CheckResetData(BOOL bRegualr/*=FALSE*/)
{
	int nHour = 0, nMin = 0;
	int nDate = GetLocalTimeInfo(nHour, nMin);
	int nCurTick = nHour * 60 + nMin;
	int nSavedTick = m_stSaveData.stLastSaveTick.nHour * 60 + m_stSaveData.stLastSaveTick.nMinute;

	BOOL bReset = FALSE;
	if (nSavedTick < g_nResetDailyTick && (nCurTick >= g_nResetDailyTick || nDate != m_stSaveData.stLastSaveTick.nDate))
		bReset = TRUE;
	if (nSavedTick >= g_nResetDailyTick && ((nCurTick >= g_nResetDailyTick && nDate != m_stSaveData.stLastSaveTick.nDate) || (nCurTick < g_nResetDailyTick && abs(nDate - m_stSaveData.stLastSaveTick.nDate) >= 2)))
		bReset = TRUE;

	if(bReset)
	{
		_SendLog(L"【重置數據(%d|%d|%d|%d|%d)】", nSavedTick, nCurTick, g_nResetDailyTick, m_stSaveData.stLastSaveTick.nDate, nDate);
		SaveGameData(TRUE, TRUE);
	}
}

void CSettingInfo::LoadGameData()
{
	WCHAR wszSaveFilePath[MAX_PATH] = { 0, };
	if (GetSaveGameDataPath(wszSaveFilePath) == FALSE)
		return;

	FILE* pFile = NULL;
	_wfopen_s(&pFile, wszSaveFilePath, L"rb");
	if (pFile != NULL)
	{
		fread(&m_stSaveData, sizeof(m_stSaveData), 1, pFile);
		fclose(pFile);
	}

	XMsg(L"==========LoadGameData, characCount:%d", m_stSaveData.stAutoHuntData.nCharacterCount);
	CheckResetData(FALSE);

	if (wcscmp(m_stSharedSetting.aryAccountInfoEx[g_nMyDeviceID].wszGameAccount, m_stSaveData.szGameAccount) != 0)
	{
		XMsg(L"Loading Data-> Reset【%s】【%s】", m_stSharedSetting.aryAccountInfoEx[g_nMyDeviceID].wszGameAccount, m_stSaveData.szGameAccount);
		SaveGameData(TRUE);
	}
}

BOOL CSettingInfo::IsGameOverCharacter(WCHAR* wszName)
{
	LoadGameData();
	for (int i = 0;i < m_stSaveData.stAutoHuntData.nCharacterCount; i++)
	{
		if (wcscmp(m_stSaveData.stAutoHuntData.aryGameOverCharac[i], wszName) == 0)
			return TRUE;
	}

	return FALSE;
}

void CSettingInfo::AddGameOverCharacter(WCHAR* wszName)
{
	BOOL bExist = FALSE;
	for (int i = 0;i < m_stSaveData.stAutoHuntData.nCharacterCount; i++)
	{
		if (wcscmp(m_stSaveData.stAutoHuntData.aryGameOverCharac[i], wszName) == 0)
		{
			bExist = TRUE;
			break;
		}
	}

	if (bExist == FALSE)
	{
		if (m_stSaveData.stAutoHuntData.nCharacterCount >= MAX_CHARACTER_SLOT_COUNT - 1)
			memset(&m_stSaveData.stAutoHuntData, 0, sizeof(m_stSaveData.stAutoHuntData));
		wcscpy(m_stSaveData.stAutoHuntData.aryGameOverCharac[m_stSaveData.stAutoHuntData.nCharacterCount], wszName);
		m_stSaveData.stAutoHuntData.nCharacterCount++;
	}

	SaveGameData();
}

PRotAccData CSettingInfo::GetRotateAccountData(WCHAR* wszAccount)
{
	PRotAccData pData = NULL;
	if (m_stSaveData.nSavedRotateCount < 0 || m_stSaveData.nSavedRotateCount > MAX_ROTATE_COUNT)
	{
		m_stSaveData.nSavedRotateCount = 0;
		memset(m_stSaveData.aryRotateData, 0, sizeof(m_stSaveData.aryRotateData));
	}
	for (int i = 0; i < m_stSaveData.nSavedRotateCount; i++)
	{
		if (wcscmp(m_stSaveData.aryRotateData[i].szGameAccount, wszAccount) == 0)
		{
			pData = &m_stSaveData.aryRotateData[i];
			break;
		}
	}

	if (pData == NULL && m_stSaveData.nSavedRotateCount < MAX_ROTATE_COUNT)
	{
		_SendLog(L"記錄賬號:%s(%d)", wszAccount, m_stSaveData.nSavedRotateCount);
		wcscpy(m_stSaveData.aryRotateData[m_stSaveData.nSavedRotateCount].szGameAccount, wszAccount);
		pData = &m_stSaveData.aryRotateData[m_stSaveData.nSavedRotateCount];
		m_stSaveData.nSavedRotateCount++;
	}

	return pData;
}
