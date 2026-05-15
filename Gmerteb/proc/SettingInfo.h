#pragma once
#include "../../common/define.h"
#include "../../common/BaseType.h"

enum E_ReadSetting_Type
{
	e_ReadSetting_None,
	e_ReadSetting_Pushed,
	e_ReadSetting_Shared
};

class CSettingInfo
{
public:
	CSettingInfo();
	~CSettingInfo();

public:
	AutoSetting* GetAutoSetting();
	MajorSetting* GetMajor();
	DungeonSetting* GetDungeon();
	StarForceSetting* GetStarForce();
	PartySetting* GetParty();
	HuntSetting* GetHunt();
	WorldHuntSetting* GetWorldHunt();
	ItemSetting* GetItem();
	ScheduleSetting* GetSchedule();
	AdditionalSetting* GetAdditional();
	ShopSetting* GetShop();
	WORD* GetLevelSchedule(DWORD dwLevel, DWORD& dwCount);
	AuctionSetting* GetAuction();
	ForgeSetting* GetForge();
	BOOL IsExistSchedule(E_HuntArea nHuntArea);

	BOOL OnSettingInfoProc();
	void SetReadSettingInfo(E_ReadSetting_Type nType);

	BOOL IsPartySettingValid();

	void SetRegistSellInfo(RegistSellInfo* pRegistSellInfo);
	int GetRegistSellItemCount();
	RegistSellItem* GetRegistSellItem(int nIndex);
	DWORD GetServerNoToEnter();
	BOOL ReadSetting();
	void SetSettingPath(WCHAR* wszPath);
	int GetCurPotionLevel(int nCharacLevel, BOOL bIsMp);

	int GetCurLevelMapIndex(int dwCurLevel);

	BOOL GetSaveGameDataPath(WCHAR* wszSaveFilePath);

	void SaveGameData(BOOL bReset = FALSE, BOOL bResetDaily = FALSE);

	void CheckResetData(BOOL bRegualr = FALSE);

	void LoadGameData();

	BOOL IsGameOverCharacter(WCHAR* wszName);

	void AddGameOverCharacter(WCHAR* wszName);
	PRotAccData GetRotateAccountData(WCHAR* wszAccount);

	SETTING_INFO* CSettingInfo::GetShared() { return &m_stSharedSetting; }
	GameSaveData* GetDailyData() { return &m_stSaveData; }
private:
	BOOL ReadPushSetting();

private:
	AutoSetting m_stAutoSetting;
	SETTING_INFO m_stSharedSetting;


	E_ReadSetting_Type m_bReadSetting;
	WCHAR	m_wszSettingName[MAX_PATH];

	RegistSellInfo m_aryRegistSell[MAX_DEVICE_NO];

	GameSaveData m_stSaveData;
};

extern CSettingInfo g_SettingInfo;

