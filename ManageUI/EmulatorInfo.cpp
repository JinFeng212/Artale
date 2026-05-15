#include "Storage.h"
#include "stdafx.h"
#include "EmulatorInfo.h"
#include "ClientInfo.h"


CEmulatorInfo::CEmulatorInfo()
{
	Init();
}

CEmulatorInfo::CEmulatorInfo(CClientInfo* pClientInfo)
{
	Init();
	m_pClientInfo = pClientInfo;
}

CEmulatorInfo::CEmulatorInfo(const CEmulatorInfo& other)
{
	m_nEmulNo = other.m_nEmulNo;
	m_nSubNo = other.m_nSubNo;
	m_sRegion = other.m_sRegion;
	m_sServer = other.m_sServer;
	m_sCharName = other.m_sCharName;
	m_nLevel = other.m_nLevel;
	m_sStatus = other.m_sStatus;
	m_nMoney = other.m_nMoney;
	m_nRedMoney = other.m_nRedMoney;
	m_nStorageGold = other.m_nStorageGold;
	m_nInventory = other.m_nInventory;
	m_nParty = other.m_nParty;
	m_nBattlePoint = other.m_nBattlePoint;
	m_nCharacterSlotNo = other.m_nCharacterSlotNo;
	m_nStarForce = other.m_nStarForce;
	m_nJob = other.m_nJob;
	m_dwChangeTime = other.m_dwChangeTime;
	m_pClientInfo = other.m_pClientInfo;
	m_bIsStrangerExist = other.m_bIsStrangerExist;
	m_nCurChannel = other.m_nCurChannel;
	m_bPetExpireSoon = other.m_bPetExpireSoon;
}

CEmulatorInfo::~CEmulatorInfo()
{
}

void CEmulatorInfo::Init()
{
	m_nEmulNo = -1;
	m_nSubNo = -1;
	m_sRegion = _T("");
	m_sServer = _T("");
	m_sCharName = _T("");
	m_nLevel = 0;
	m_sStatus = _T("Running");
	m_nMoney = 0;
	m_nRedMoney = 0;
	m_nStorageGold = 0;
	m_nInventory = 0;
	m_nParty = 0;
	m_dwChangeTime = 0;
	m_nJob = e_JobType_None;
	m_nBattlePoint = 0;
	m_nCharacterSlotNo = 0;
	m_nStarForce = 0;
	m_pClientInfo = NULL;
	m_nCurChannel = 0;
	m_bIsStrangerExist = FALSE;
	memset(&m_stGameBlockTime, 0, sizeof(m_stGameBlockTime));
}

int CEmulatorInfo::GetEmulNo()
{
	return m_nEmulNo;
}

void CEmulatorInfo::SetEmulNo(int nEmulNo)
{
	m_nEmulNo = nEmulNo;
}

int CEmulatorInfo::GetSubGameNo()
{
	return m_nSubNo;
}

void CEmulatorInfo::SetSubGameNo(int nSubNo)
{
	m_nSubNo = nSubNo;
}

CString CEmulatorInfo::GetRegion()
{
	return m_sRegion;
}

void CEmulatorInfo::SetRegion(CString sRegion)
{
	m_sRegion = sRegion;
}

CString CEmulatorInfo::GetServer()
{
	return m_sServer;
}

void CEmulatorInfo::SetServer(CString sServer)
{
	m_sServer = sServer;
}

CString CEmulatorInfo::GetCardName()
{
	return m_strCardName;
}

void CEmulatorInfo::SetCardName(CString strCardName)
{
	m_strCardName = strCardName;
}

CString CEmulatorInfo::GetCurLocation()
{
	return strCurLocation;
}

void CEmulatorInfo::SetCurLocation(CString strLocation)
{
	strCurLocation = strLocation;
}

int CEmulatorInfo::GetCardRemainTime()
{
	return m_nCardRemainTime;
}

void CEmulatorInfo::SetCardRemainTime(int nCardRemainTime)
{
	m_nCardRemainTime = nCardRemainTime;
}

BOOL CEmulatorInfo::GetPetExpireSoon()
{
	return m_bPetExpireSoon;
}

void CEmulatorInfo::SetPetExpireSoon(BOOL bExpireSoon)
{
	m_bPetExpireSoon = bExpireSoon;
}

BlockTime CEmulatorInfo::GetAccountBlockTime()
{
	return m_stGameBlockTime;
}

void CEmulatorInfo::SetAccountBlockTime(BlockTime stBlockTime)
{
	if(m_stGameBlockTime.dwYear == 0)
		m_stGameBlockTime = stBlockTime;
}

CString CEmulatorInfo::GetCharName()
{
	return m_sCharName;
}

void CEmulatorInfo::SetCharName(CString sCharName)
{
	m_sCharName = sCharName;
}

int CEmulatorInfo::GetCharacterSlotNo()
{
	return m_nCharacterSlotNo;
}

void CEmulatorInfo::SetCharacterSlotNo(int nNo)
{
	m_nCharacterSlotNo = nNo;
}

int CEmulatorInfo::GetLevel()
{
	return m_nLevel;
}

void CEmulatorInfo::SetLevel(int nLevel)
{
	m_nLevel = nLevel;
}

CString CEmulatorInfo::GetStatus()
{
	return m_sStatus;
}

void CEmulatorInfo::SetStatus(CString sStatus)
{
	m_sStatus = sStatus;
}

__int64 CEmulatorInfo::GetTotalMoney()
{
	return m_nMoney;
}

__int64 CEmulatorInfo::GetMoney()
{
	return m_nMoney;
}

void CEmulatorInfo::SetMoney(__int64 nMoney)
{
	if (m_nMoney != nMoney)
	{
		m_nMoney = nMoney;
		m_dwChangeTime = GetTickCount();

		if (GetTotalMoney() == 0)
			m_sStatus = _T("Login");
		else
			m_sStatus = _T("Huntting");
	}
}

__int64 CEmulatorInfo::GetRedMoney()
{
	return m_nRedMoney;
}

void CEmulatorInfo::SetRedMoney(__int64 nMoney)
{
	if (m_nRedMoney != nMoney)
	{
		m_nRedMoney = nMoney;
		m_dwChangeTime = GetTickCount();

		if (GetTotalMoney() == 0)
			m_sStatus = _T("Login");
		else
			m_sStatus = _T("Huntting");
	}
}

__int64 CEmulatorInfo::GetStorageGold()
{
	return m_nStorageGold;
}

void CEmulatorInfo::SetStorageGold(__int64 nMoney)
{
	if (m_nStorageGold != nMoney)
	{
		m_nStorageGold = nMoney;
		m_dwChangeTime = GetTickCount();
	}
}

__int64 CEmulatorInfo::GetStorageBonusGold()
{
	return m_nStorageBonusGold;
}

void CEmulatorInfo::SetStorageBonusGold(__int64 nMoney)
{
	if (m_nStorageBonusGold != nMoney)
	{
		m_nStorageBonusGold = nMoney;
		m_dwChangeTime = GetTickCount();
	}
}

int CEmulatorInfo::GetInventory()
{
	return m_nInventory;
}

void CEmulatorInfo::SetInventory(int nInventory)
{
	m_nInventory = nInventory;
}

int CEmulatorInfo::GetParty()
{
	return m_nParty;
}

void CEmulatorInfo::SetParty(int nParty)
{
	m_nParty = nParty;
}

E_JobType CEmulatorInfo::GetJob()
{
	return m_nJob;
}

void CEmulatorInfo::SetJob(E_JobType dwJob)
{
	m_nJob = dwJob;
}

int CEmulatorInfo::GetBattlePoint()
{
	return m_nBattlePoint;
}


void CEmulatorInfo::SetBattlePoint(DWORD dwBattlePoint)
{
	m_nBattlePoint = dwBattlePoint;
}

int CEmulatorInfo::GetCurChannel()
{
	return m_nCurChannel;
}

void CEmulatorInfo::SetCurChannel(DWORD nCurChannel)
{
	m_nCurChannel = nCurChannel;
}

BOOL CEmulatorInfo::GetIsStrangerExist()
{
	return m_bIsStrangerExist;
}

void CEmulatorInfo::SetIsStrangerExist(BOOL bExistStranger)
{
	m_bIsStrangerExist = bExistStranger;
}

int CEmulatorInfo::GetAdventurePoint()
{
	return m_nAdventurePoint;
}

void CEmulatorInfo::SetAdventurePoint(DWORD dwAdventurePoint)
{
	m_nAdventurePoint = dwAdventurePoint;
}

int CEmulatorInfo::GetStarForce()
{
	return m_nStarForce;
}


void CEmulatorInfo::SetStarForce(DWORD dwStarForce)
{
	m_nStarForce = dwStarForce;
}

int CEmulatorInfo::GetAraneForce()
{
	return m_nAraneForce;
}

void CEmulatorInfo::SetAraneForce(DWORD dwStarForce)
{
	m_nAraneForce = dwStarForce;
}

DWORD CEmulatorInfo::GetChangeTime()
{
	return m_dwChangeTime;
}

CClientInfo* CEmulatorInfo::GetClientInfo()
{
	return m_pClientInfo;
}

void CEmulatorInfo::SetClientInfo(CClientInfo* pClientInfo)
{
	m_pClientInfo = pClientInfo;
}

BOOL CEmulatorInfo::operator==(const CEmulatorInfo& other)
{
	BOOL bEqual = FALSE;
	if (m_nEmulNo == other.m_nEmulNo && m_nSubNo == other.m_nSubNo)
		bEqual = TRUE;
	return bEqual;
}
