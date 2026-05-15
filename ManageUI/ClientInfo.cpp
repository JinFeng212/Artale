#include "stdafx.h"
#include "ClientInfo.h"
#include "EmulatorInfo.h"
#include "../common/network/MClientSocket.h"
#include "../common/dbg.h"
#include "ManageUI.h"
#include "ManageUIDlg.h"

CClientInfo::CClientInfo()
{
	Init();
}


CClientInfo::CClientInfo(CMClientSocket* pClientSocket)
{
	Init();
	m_pClientSocket = pClientSocket;
}

CClientInfo::~CClientInfo()
{
	CleanEmulator();

	if (m_pClientSocket != NULL)
	{
		delete m_pClientSocket;
		m_pClientSocket = NULL;
	}
}

void CClientInfo::Init()
{
	m_pClientSocket = NULL;
	m_sComName = _T("");
	m_sComName = _T("");
	m_sCpuName = _T("");
	m_dCpuUsage = 0.0;
	m_nMemoryFree = 0;
	m_nMemoryTotal = 0;
	m_sGpuName = _T("");
	m_nGpuUsage = 0;
	m_nGpuMemoryUsage = 0;
	m_nGpuMemoryTotal = 0;
	m_aryEmulators.clear();
	m_bGabageClient = FALSE;
}

CMClientSocket* CClientInfo::GetClientSocket()
{
	return m_pClientSocket;
}

void CClientInfo::SetClientSocket(CMClientSocket* pClientSocket)
{
	m_pClientSocket = pClientSocket;
}

CString CClientInfo::GetComName()
{
	return m_sComName;
}

void CClientInfo::SetComName(CString sComputerName)
{
	m_sComName = sComputerName;
}

CString CClientInfo::GetCpuName()
{
	return m_sCpuName;
}

void CClientInfo::SetCpuName(CString sCpuName)
{
	m_sCpuName = sCpuName;
}

double CClientInfo::GetCpuUsage()
{
	return m_dCpuUsage;
}

void CClientInfo::SetCpuUsage(double dCpuUsage)
{
	m_dCpuUsage = dCpuUsage;
}

__int64 CClientInfo::GetMemoryFree()
{
	return m_nMemoryFree;
}

void CClientInfo::SetMemoryFree(__int64 nMemoryFree)
{
	m_nMemoryFree = nMemoryFree;
}

__int64 CClientInfo::GetMemoryTotal()
{
	return m_nMemoryTotal;
}

void CClientInfo::SetMemoryTotal(__int64 nMemoryTotal)
{
	m_nMemoryTotal = nMemoryTotal;
}

CString CClientInfo::GetGpuName()
{
	return m_sGpuName;
}

void CClientInfo::SetGpuName(CString sGpuName)
{
	m_sGpuName = sGpuName;
}

int CClientInfo::GetGpuUsage()
{
	return m_nGpuUsage;
}

void CClientInfo::SetGpuUsage(int nGpuUsage)
{
	m_nGpuUsage = nGpuUsage;
}

int CClientInfo::GetGpuMemoryUsage()
{
	return m_nGpuMemoryUsage;
}

void CClientInfo::SetGpuMemoryUsage(int nGpuMemoryUsage)
{
	m_nGpuMemoryUsage = nGpuMemoryUsage;
}

int CClientInfo::GetGpuMemoryTotal()
{
	return m_nGpuMemoryTotal;
}

void CClientInfo::SetGpuMemoryTotal(int nGpuMemoryTotal)
{
	m_nGpuMemoryTotal = nGpuMemoryTotal;
}

CEmulatorInfo* CClientInfo::GetEmulatorByNo(int nEmulNo, int nSubNo)
{
	CEmulatorInfo* pResult = NULL;
	for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pEmulator = *itor;
		if (pEmulator->GetEmulNo() == nEmulNo && pEmulator->GetSubGameNo() == nSubNo)
		{
			pResult = pEmulator;
			break;
		}
	}
	return pResult;
}

CEmulatorInfo* CClientInfo::AddEmulator(CEmulatorInfo* pEmulator)
{
	CEmulatorInfo* pNewEmulator = NULL;
	CEmulatorInfo* pExistEmulator = GetEmulatorByNo(pEmulator->GetEmulNo(), pEmulator->GetSubGameNo());

	if (pExistEmulator != NULL)
	{
		pExistEmulator->SetRegion(pEmulator->GetRegion());
		pExistEmulator->SetServer(pEmulator->GetServer());
		pExistEmulator->SetCharName(pEmulator->GetCharName());
		pExistEmulator->SetLevel(pEmulator->GetLevel());
		pExistEmulator->SetMoney(pEmulator->GetMoney());
		pExistEmulator->SetRedMoney(pEmulator->GetRedMoney());
		pExistEmulator->SetStorageGold(pEmulator->GetStorageGold());
		pExistEmulator->SetStorageBonusGold(pEmulator->GetStorageBonusGold());
		pExistEmulator->SetInventory(pEmulator->GetInventory());
		pExistEmulator->SetParty(pEmulator->GetParty());
		pExistEmulator->SetJob(pEmulator->GetJob());
		pExistEmulator->SetBattlePoint(pEmulator->GetBattlePoint());
		pExistEmulator->SetCharacterSlotNo(pEmulator->GetCharacterSlotNo());
		pExistEmulator->SetCurChannel(pEmulator->GetCurChannel());
		pExistEmulator->SetIsStrangerExist(pEmulator->GetIsStrangerExist());
		pExistEmulator->SetAccountBlockTime(pEmulator->GetAccountBlockTime());
		pExistEmulator->SetAdventurePoint(pEmulator->GetAdventurePoint());
		pExistEmulator->SetStarForce(pEmulator->GetStarForce());
		pExistEmulator->SetAraneForce(pEmulator->GetStarForce());
		pExistEmulator->SetCardName(pEmulator->GetCardName());
		pExistEmulator->SetCurLocation(pEmulator->GetCurLocation());
		pExistEmulator->SetCardRemainTime(pEmulator->GetCardRemainTime());
		pExistEmulator->SetPetExpireSoon(pEmulator->GetPetExpireSoon());

		pNewEmulator = pExistEmulator;
	}
	else
	{
		pNewEmulator = new CEmulatorInfo;
		*pNewEmulator = *pEmulator;
		m_aryEmulators.push_back(pNewEmulator);
	}

	return pNewEmulator;
}

CEmulatorInfo* CClientInfo::ModifyEmulator(CEmulatorInfo* pEmulator)
{
	CEmulatorInfo* pModifyEmulator = GetEmulatorByNo(pEmulator->GetEmulNo(), pEmulator->GetSubGameNo());
	if (pModifyEmulator != NULL)
	{
		pModifyEmulator->SetRegion(pEmulator->GetRegion());
		pModifyEmulator->SetServer(pEmulator->GetServer());
		pModifyEmulator->SetCharName(pEmulator->GetCharName());
		pModifyEmulator->SetLevel(pEmulator->GetLevel());
		pModifyEmulator->SetMoney(pEmulator->GetMoney());
		pModifyEmulator->SetRedMoney(pEmulator->GetRedMoney());
		pModifyEmulator->SetStorageGold(pEmulator->GetStorageGold());
		pModifyEmulator->SetStorageBonusGold(pEmulator->GetStorageBonusGold());
		pModifyEmulator->SetInventory(pEmulator->GetInventory());
		pModifyEmulator->SetParty(pEmulator->GetParty());
		pModifyEmulator->SetBattlePoint(pEmulator->GetBattlePoint());
		pModifyEmulator->SetCharacterSlotNo(pEmulator->GetCharacterSlotNo());
		pModifyEmulator->SetCurChannel(pEmulator->GetCurChannel());
		pModifyEmulator->SetIsStrangerExist(pEmulator->GetIsStrangerExist());
		pModifyEmulator->SetAccountBlockTime(pEmulator->GetAccountBlockTime());
		pModifyEmulator->SetAdventurePoint(pEmulator->GetAdventurePoint());
		pModifyEmulator->SetStarForce(pEmulator->GetStarForce());
		pModifyEmulator->SetAraneForce(pEmulator->GetStarForce());
		pModifyEmulator->SetJob(pEmulator->GetJob());
		pModifyEmulator->SetCardName(pEmulator->GetCardName());
		pModifyEmulator->SetCurLocation(pEmulator->GetCurLocation());
		pModifyEmulator->SetCardRemainTime(pEmulator->GetCardRemainTime());
		pModifyEmulator->SetPetExpireSoon(pEmulator->GetPetExpireSoon());
	}
	return pModifyEmulator;
}

void CClientInfo::DeleteEmulator(int nEmulNo)
{
	for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pDeleteEmulator = *itor;
		if (pDeleteEmulator != NULL && pDeleteEmulator->GetEmulNo() == nEmulNo)
		{
			delete pDeleteEmulator;
			m_aryEmulators.erase(itor);
			break;
		}
	}
}

void CClientInfo::CleanEmulator()
{
	for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pDeleteEmulator = *itor;
		delete pDeleteEmulator;
	}
	m_aryEmulators.clear();
}

int CClientInfo::GetEmulatorCount()
{
	return (int)m_aryEmulators.size();
}

CEmulatorInfo* CClientInfo::GetEmulatorByIndex(int nIndex)
{
	CEmulatorInfo* pEmulator = NULL;
	if (nIndex >= 0 && nIndex < GetEmulatorCount())
	{
		pEmulator = m_aryEmulators[nIndex];
	}
	return pEmulator;
}

int CClientInfo::GetHunttingCount()
{
	int nHunttingCount = 0;
	for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pEmulator = *itor;
		if (pEmulator != NULL)
		{
			if (pEmulator->GetStatus() == _T("Huntting"))
				nHunttingCount++;
		}
	}
	return nHunttingCount;
}

float CClientInfo::GetAverageLevel()
{
	float fAverage = 0.0f;
	int nSumLevel = 0;
	int nCount = 0;
	for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pEmulator = *itor;
		if (pEmulator != NULL)
		{
			int nLevel = pEmulator->GetLevel();
			if (nLevel != 0)
			{
				nSumLevel += nLevel;
				nCount++;
			}
		}
	}

	if (nCount > 0)
		fAverage = (float)nSumLevel / (float)nCount;
	return fAverage;
}

__int64 CClientInfo::GetSumMoney(BOOL bRedMoney/*=FALSE*/)
{
	__int64 nSumMoney = 0;
	/*for (vector<CEmulatorInfo*>::iterator itor = m_aryEmulators.begin(); itor != m_aryEmulators.end(); itor++)
	{
		CEmulatorInfo* pEmulator = *itor;
		if (pEmulator != NULL)
		{
			nSumMoney += pEmulator->GetMoney();
			//nSumMoney += pEmulator->GetTotalMoney();
		}
	}*/
	

	return theMainDlg->GetTotalMoney(GetComName().GetBuffer(), bRedMoney);
}

__int64 CClientInfo::GetGoldProduction(BOOL bRedGold/*=FALSE*/)
{
	return theMainDlg->GetProductionMoney(GetComName().GetBuffer(), bRedGold);
}

float CClientInfo::GetMemoryPercent()
{
	float fPercent = 0.0f;
	if (m_nMemoryTotal > 0)
	{
		fPercent = 100 * (float)(m_nMemoryTotal - m_nMemoryFree) / (float)m_nMemoryTotal;
	}
	return fPercent;
}

float CClientInfo::GetGpuMemoryPercent()
{
	float fPercent = 0.0f;
	if (m_nGpuMemoryTotal > 0)
	{
		fPercent = 100 * (float)(m_nGpuMemoryUsage) / (float)m_nGpuMemoryTotal;
	}
	return fPercent;
}
