#pragma once
#include "../common/config.h"
#include "../common/network/MProtocal.h"

class CClientInfo;

class CEmulatorInfo
{
public:
	CEmulatorInfo();
	CEmulatorInfo(CClientInfo* pClientInfo);
	CEmulatorInfo(const CEmulatorInfo& other);
	~CEmulatorInfo();

private:
	void Init();

public:
	int GetEmulNo();
	void SetEmulNo(int nEmulNo);

	int GetSubGameNo();
	void SetSubGameNo(int nSubNo);

	CString GetRegion();
	void SetRegion(CString sRegion);
	
	CString GetServer();
	void SetServer(CString sServer);

	CString GetCharName();
	void SetCharName(CString sCharName);

	int GetCharacterSlotNo();
	void SetCharacterSlotNo(int nNo);

	int GetLevel();
	void SetLevel(int nLevel);

	CString GetStatus();
	void SetStatus(CString sStatus);

	__int64 GetTotalMoney();
	__int64 GetMoney();
	void SetMoney( __int64 nMoney);

	__int64 GetRedMoney();
	void SetRedMoney(__int64 nMoney);

	__int64 GetStorageGold();
	void SetStorageGold(__int64 nMoney);

	__int64 GetStorageBonusGold();
	void SetStorageBonusGold(__int64 nMoney);

	int GetInventory();
	void SetInventory(int nInventory);

	int GetParty();
	void SetParty(int nParty);
	
	E_JobType GetJob();
	void SetJob(E_JobType dwJob);

	int GetBattlePoint();
	void SetBattlePoint(DWORD dwBattlePoint);

	int GetCurChannel();
	void SetCurChannel(DWORD dwCurChannel);

	BOOL GetIsStrangerExist();
	void SetIsStrangerExist(BOOL bExistStranger);

	int GetAdventurePoint();
	void SetAdventurePoint(DWORD dwAdventurePoint);
	int GetStarForce();
	void SetStarForce(DWORD dwStarForce);

	int GetAraneForce();

	void SetAraneForce(DWORD dwStarForce);

	CString GetCardName();
	void SetCardName(CString strCardName);

	CString GetCurLocation();
	void SetCurLocation(CString strLocation);

	int GetCardRemainTime();
	void SetCardRemainTime(int nRemainTime);

	BOOL GetPetExpireSoon();
	void SetPetExpireSoon(BOOL bExpireSoon);

	BlockTime GetAccountBlockTime();
	void SetAccountBlockTime(BlockTime stBlockTime);

	DWORD GetChangeTime();

	CClientInfo* GetClientInfo();
	void SetClientInfo(CClientInfo* pClientInfo);

	BOOL operator==(const CEmulatorInfo& other);
	
private:
	int				m_nEmulNo;
	int				m_nSubNo;
	CString			m_sRegion;
	CString			m_sServer;
	CString			m_sCharName;
	int				m_nLevel;
	CString			m_sStatus;
	__int64			m_nMoney;
	__int64			m_nRedMoney;
	__int64			m_nStorageGold;
	__int64			m_nStorageBonusGold;
	int				m_nInventory;
	int				m_nParty;
	int				m_nBattlePoint;
	int				m_nCharacterSlotNo;
	int				m_nCurChannel;
	BOOL			m_bIsStrangerExist;
	int				m_nAdventurePoint;
	int				m_nStarForce;
	int				m_nAraneForce;
	CString			m_strCardName;
	int				m_nCardRemainTime;
	BlockTime		m_stGameBlockTime;
	E_JobType		m_nJob;
	DWORD			m_dwChangeTime;
	CClientInfo*	m_pClientInfo;
	BOOL			m_bPetExpireSoon;
	CString			strCurLocation;
};

