#include "stdafx.h"
#include "Skill.h"
#include "general.h"
#include "Character.h"
#include "../proc/SettingInfo.h"
#include "core.h"
#include "asmfunc.h"
#include "Inven.h"

CSkill g_Skill;

CSkill::CSkill()
{
	m_dwSkillCount = 0;
	memset(m_arySkillInfo, 0, sizeof(m_arySkillInfo));

	m_dwBuffCount = 0;
	memset(m_aryBuffInfo, 0, sizeof(m_aryBuffInfo));

	m_dwFeverBuffInfoCount = 0;
	memset(m_aryFeverBuffInfo, 0, sizeof(m_aryFeverBuffInfo));

	m_dwLastSkillUseTime = 0;
	m_dwLastUsedSkillID = 0;

	m_nCurDownSlotIdx = -1;
	m_dwSlotDownTick = 0;
	m_dwSlotUseTime = 0;
	m_dwLastDownProcessedBtn = 0;
}

CSkill::~CSkill()
{
}

BOOL CSkill::IsPresetSkill(DWORD dwSkillID)
{
	return dwSkillID >= 0xAAB4 && dwSkillID <= 0xAAB7;
}

BOOL CSkill::IsStealedSkill(PSkillInfo pSkillInfo)
{
	BOOL bSteal = FALSE;
	if (g_Character.GetCurJob() != e_JobType_Phantom)
		return bSteal;

	if (wcsstr(pSkillInfo->szEnName, L"Skill_Phantom_") == NULL)
		bSteal = TRUE;
	return bSteal;
}

UINT_PTR CSkill::GetSkillDeckInfo()
{
	UINT_PTR dwSkillDeckInfo = 0;
	UINT_PTR dwEntityObject = GetEntityObject();
	if (dwEntityObject != 0)
	{
		UINT_PTR dwEntityUser = _GetEntityUserInfo(dwEntityObject);
		if (dwEntityUser != 0)
		{
			dwSkillDeckInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_USE_GET_SKILL_DECK), dwEntityUser);
		}
	}
	return dwSkillDeckInfo;
}

void CSkill::GetSkillTypeName(UINT_PTR dwPtr, WCHAR* szEnType, WCHAR* szKrType)
{
	DWORD dwLen = 0;
	if (__QWORD(dwPtr + OFFSET_SKILL_LANG_FLY) != 0)
	{
		UINT_PTR dwEnName = __QWORD(__QWORD(dwPtr + OFFSET_SKILL_LANG_FLY) + 0x20); // public class Skill.BinaryLanguageFlyweight : -> public string Type;
		if (dwEnName != 0)
		{
			GString strEnType(dwEnName);
			dwLen = strEnType.GetString(szEnType);

			UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);
			GString strKrType(dwKrName);
			dwLen = strKrType.GetString(szKrType);
		}
	}
}

void CSkill::GetSkillName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName)
{
	//0x26924D5 ItemNameRef_Draw_m513857538를 참고함
	UINT_PTR dwEnName = 0, dwKrName = 0;
	DWORD dwLen = 0;

	if (__QWORD(dwFlyweight + OFFSET_SKILL_LANG_FLY) != 0)
	{
		dwEnName = __QWORD(__QWORD(dwFlyweight + OFFSET_SKILL_LANG_FLY) + 0x18);
		if (dwEnName != 0)
		{
			GString strEnName(dwEnName);
			dwLen = strEnName.GetString(szEnName);

			dwKrName = _ConvertEn2Kr(dwEnName);

			if (dwKrName != 0)
			{
				GString strKrName(dwKrName);
				dwLen = strKrName.GetString(szKrName);
			}
		}
	}
}

void CSkill::UpdateSkillFlyweight(UINT_PTR dwFlyweight, PSkillInfo pSkillInfo)
{
	if (dwFlyweight == 0)
		return;
	//XMsg(L"[RefreshSkill] ============9");

	UINT_PTR dwPool = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_POOL_FLYWEIGHT), dwFlyweight);
	if(dwPool)
		pSkillInfo->dwId = __DWORD(dwPool + OFFSET_SKILL_FLYWEIGHT_IDX);

	//XMsg(L"[RefreshSkill] ============10");
	UINT_PTR dwTailFlyweight = __QWORD(dwFlyweight + OFFSET_SKILL_TAILFLYWEIGHT);
	if (dwTailFlyweight != 0)
	{
		UINT_PTR dwTailPool = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_POOL_FLYWEIGHT), dwTailFlyweight);
		if(dwTailPool)
			pSkillInfo->dwMaxLevel = __DWORD(dwTailPool + OFFSET_SKILL_LEVEL);
		//XMsg(L"[RefreshSkill] ============11==%d", pSkillInfo->dwMaxLevel);
	}
	GetSkillName(dwPool, pSkillInfo->szEnName, pSkillInfo->szKrName);
	GetSkillTypeName(dwPool, pSkillInfo->szEnType, pSkillInfo->szKrType);
	
	//XMsg(L"[RefreshSkill] ============13");

	if (dwPool)
	{
		UINT_PTR dwUpgrade = __QWORD(dwPool + OFFSET_SKILL_BINARY_UPGRADE);
		if (dwUpgrade)
		{
			pSkillInfo->dwLearnLevel = __DWORD(dwUpgrade + OFFSET_REQUIRED_LEVEL);
			//pSkillInfo->dwSkillIndex = __DWORD(dwUpgrade + OFFSET_SKILL_INDEX);
		}
	}

	//XMsg(L"[RefreshSkill] ============14");
	int nSlotIdx = -1;
	//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SKILL_QUICKSLOT_IDX), pSkillInfo->dwSkillIndex, (DWORD)&nSlotIdx);
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SKILL_QUICKSLOT_IDX), dwFlyweight, (UINT_PTR)&nSlotIdx);
	//XMsg(L"[RefreshSkill] ============15");
	pSkillInfo->nQuickSlotIdx = nSlotIdx;
}

void CSkill::UpdateSkill(UINT_PTR dwPtr, PSkillInfo pSkillInfo)
{
	UINT_PTR dwFlyweight = 0;
	//XMsg(L"[RefreshSkill] ============4");
	pSkillInfo->dwPtr = dwPtr;
	dwFlyweight = __QWORD(dwPtr + OFFSET_SKILL_ROOT_FLYWEIGHT);
	//XMsg(L"[RefreshSkill] ============41");
	pSkillInfo->dwFlyweight = dwFlyweight;
	//XMsg(L"[RefreshSkill] ============42");
	UINT_PTR dwPool = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_POOL_FLYWEIGHT), dwPtr);
	//XMsg(L"[RefreshSkill] ============5(%llX)", dwPool);
	if (dwPool)
	{
		pSkillInfo->dwLevel = __DWORD(dwPool + OFFSET_SKILL_LEVEL);
		//XMsg(L"[RefreshSkill] ============6==%d", pSkillInfo->dwLevel);
	}
	pSkillInfo->nQuickSlotIdx = -1;
	pSkillInfo->dwSkillIndex = __DWORD(dwPtr + OFFSET_SKILLID_PTR);

	UINT_PTR dwSkillLayer = __QWORD(dwPtr + OFFSET_SKILL_SKILLLAYER);
	if (dwSkillLayer != 0)
	{
		pSkillInfo->dwGrade = __DWORD(dwSkillLayer + OFFSET_SKILL_FLYWEIGT_IDX);
		/*if (dwSkillLayerIdx != 0)
		{
			pSkillInfo->dwGrade = __DWORD(dwSkillLayerIdx + 0x08);
		}*/
	}
	//XMsg(L"[RefreshSkill] ============7");

	UpdateSkillFlyweight(dwFlyweight, pSkillInfo);
	//XMsg(L"[RefreshSkill] ============8");
}

void CSkill::RefreshSkill(BOOL bPrint)
{
	// SkillElement_get_Flyweight_m2209527624
	m_dwSkillCount = 0;
	memset(m_arySkillInfo, 0, sizeof(m_arySkillInfo));

	SkillInfo stSkillInfo;

	//XMsg(L"[RefreshSkill] ============1");
	UINT_PTR dwSkillDeckInfo = GetSkillDeckInfo();
	if (dwSkillDeckInfo != 0)
	{
		UINT_PTR dwSkillTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_SKILL_TREE), dwSkillDeckInfo);

		int nCount = Dictionary_Get_Count(dwSkillTree);

		if(bPrint)
			XMsg(L"SkillCount:%d", nCount);

		//XMsg(L"[RefreshSkill] ============2");
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwValue = Dictionary_Get_Item(dwSkillTree, i);
			memset(&stSkillInfo, 0, sizeof(stSkillInfo));
			if (dwValue != 0)
			{
				//XMsg(L"[RefreshSkill] ============3:%llX", dwValue);
				UpdateSkill(dwValue, &stSkillInfo);
				if (AddNewSkillInfo(&stSkillInfo) == TRUE)
				{
					if (bPrint == TRUE)
					{
						XMsg(L"[Skill] Value[%llX], Name[%s], EnName[%s], Type[%s], Id[%X], Level[%d][%d][%d], Flyweight[%llX], Grade[%X], SkillIndex[%X], QuickSlot:%d",
							dwValue, stSkillInfo.szKrName, stSkillInfo.szEnName, stSkillInfo.szEnType, stSkillInfo.dwId,
							stSkillInfo.dwLevel, stSkillInfo.dwMaxLevel, stSkillInfo.dwLearnLevel,
							stSkillInfo.dwFlyweight, stSkillInfo.dwGrade, stSkillInfo.dwSkillIndex, stSkillInfo.nQuickSlotIdx);
					}
				}
			}
		}
	}

	if (bPrint)
	{
		for (int i = 0; i < GetSkillSlotCount(); i++)
		{
			PSkillInfo pSkill = GetSkillInfoBySlotIdx(i);
			if (pSkill)
			{
				XMsg(L"Skill Slot(%02d) -> Ptr:%X,SkillID:%X(%X),Type:%s,EN:%s,TW:%s,Level:%d", i, pSkill->dwPtr, pSkill->dwId, pSkill->dwSkillIndex, pSkill->szEnType, pSkill->szEnName, pSkill->szKrName, pSkill->dwLevel);
			}
			else
				XMsg(L"Skill Slot(%02d) -> EMPTY", i);
		}
	}
}

BOOL CSkill::AddNewSkillInfo(SkillInfo* pNewSkill)
{
	BOOL bAdd = FALSE;
	if (m_dwSkillCount < MAX_SKILL_COUNT)
	{
		if (wcslen(pNewSkill->szKrName) > 0)
		{
			BOOL bExist = FALSE;
			for (int dwIndex = 0; dwIndex < m_dwSkillCount; dwIndex++)
			{
				if (wcscmp(m_arySkillInfo[dwIndex].szKrName, pNewSkill->szKrName) == 0)
				{
					bExist = TRUE;
					if (m_arySkillInfo[dwIndex].dwLevel < pNewSkill->dwLevel && pNewSkill->dwLearnLevel != 0)
					{
						m_arySkillInfo[dwIndex] = *pNewSkill;
						bAdd = TRUE;
					}
					break;
				}
			}

			if (bExist == FALSE)
			{
				m_arySkillInfo[m_dwSkillCount] = *pNewSkill;
				m_dwSkillCount++;
				bAdd = TRUE;
			}
		}
	}
	return bAdd;
}

int CSkill::GetSkillCount()
{
	return m_dwSkillCount;
}

SkillInfo* CSkill::GetSkillInfo(int dwIndex)
{
	SkillInfo* pSkillInfo = 0;

	if (dwIndex < m_dwSkillCount)
	{
		pSkillInfo = &m_arySkillInfo[dwIndex];
	}

	return pSkillInfo;
}

SkillInfo* CSkill::GetSkillInfo(const WCHAR* wszSkillEnName)
{
	SkillInfo* pSkillInfo = NULL;

	for (int i = 0; i < m_dwSkillCount; i++)
	{
		if (wcscmp(m_arySkillInfo[i].szEnName, wszSkillEnName) == 0)
		{
			pSkillInfo = &m_arySkillInfo[i];
			break;
		}
	}

	return pSkillInfo;
}

UINT_PTR CSkill::GetPresetSkillPtr(int nPresetIndex)
{
	UINT_PTR dwSkillPtr = 0;
	UINT_PTR dwSkillDeck = GetSkillDeckInfo();
	if (dwSkillDeck)
		dwSkillPtr = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PRESET_SKILL), dwSkillDeck, nPresetIndex);

	return dwSkillPtr;
}

PSkillInfo CSkill::GetPresetSkillInfo(int nPresetIndex)
{
	UINT_PTR dwSkillPtr = GetPresetSkillPtr(nPresetIndex);
	if (dwSkillPtr)
	{
		PSkillInfo pPtr = FindSkillInfoWithPtr(dwSkillPtr);
		if (pPtr)
			return pPtr;
	}

	return NULL;
}

PSkillInfo CSkill::GetPresetSkillInfo(PSkillInfo pSkill)
{
	if (IsPresetSkill(pSkill->dwId) == FALSE || g_Character.GetCurJob() != e_JobType_Phantom)
		return pSkill;
	UINT_PTR dwSkillDeck = GetSkillDeckInfo();
	if (dwSkillDeck)
	{
		UINT_PTR dwSkillPtr = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PRESET_SKILL), dwSkillDeck, pSkill->dwId - 0xAAB4);
		if (dwSkillPtr)
		{
			PSkillInfo pPtr = FindSkillInfoWithPtr(dwSkillPtr);
			if (pPtr)
				return pPtr;
		}
	}

	return pSkill;
}

SkillInfo* CSkill::FindSkillInfoWithPtr(UINT_PTR dwSkillPtr)
{
	SkillInfo* pSkillInfo = NULL;
	if (m_dwSkillCount)
	{
		for (int i = 0; i < m_dwSkillCount; i++)
		{
			if (dwSkillPtr == m_arySkillInfo[i].dwPtr)
			{
				pSkillInfo = &m_arySkillInfo[i];
				break;
			}
		}
	}
	return pSkillInfo;
}

SkillInfo* CSkill::FindSkillInfoWithID(DWORD dwID)
{
	SkillInfo* pSkillInfo = NULL;
	if (m_dwSkillCount > 0)
	{
		for (int i = 0; i < m_dwSkillCount; i++)
		{
			if (dwID == m_arySkillInfo[i].dwId)
			{
				pSkillInfo = &m_arySkillInfo[i];
				break;
			}
		}
	}
	return pSkillInfo;
}

SkillInfo* CSkill::IsLearnedSkill(WCHAR* szSkillName)
{
	SkillInfo* pSkillInfo = NULL;

	if (wcslen(szSkillName) > 0 && wcsstr(szSkillName, L"(未學到)") == NULL)
	{
		for (int dwIndex = 0; dwIndex < m_dwSkillCount; dwIndex++)
		{
			if (wcscmp(m_arySkillInfo[dwIndex].szKrName, szSkillName) == 0)
			{
				int nIdx = dwIndex;
				/*if (IsPresetSkill(m_arySkillInfo[dwIndex].dwId))
					pSkillInfo = GetPresetSkillInfo(&m_arySkillInfo[dwIndex]);
				else*/
					pSkillInfo = &m_arySkillInfo[nIdx];
				break;
			}
		}
	}

	return pSkillInfo;
}


BOOL CSkill::IsActiveSkillUpgradable(PSkillInfo pSkillInfo, DWORD dwGrade)
{
	BOOL bUpgradable = FALSE;
	if (pSkillInfo != NULL && pSkillInfo->IsEqualGrade(dwGrade) == TRUE && pSkillInfo->IsUpgrade() == TRUE)
	{
		if (g_Skill.IsUpgradable(pSkillInfo) == TRUE && g_Skill.IsCoolTimeProgress(pSkillInfo) == 0)
			bUpgradable = TRUE;
	}
	return bUpgradable;
}

BOOL CSkill::IsUpgradable(SkillInfo* pSkillInfo)
{
	BOOL bUpgradable = TRUE;
	if (pSkillInfo->dwId == 0xAA79 || 
		pSkillInfo->dwId == 0x1069 || 
		pSkillInfo->dwId == 0x4B6 || 
		pSkillInfo->dwId == 0x8283 || 
		pSkillInfo->dwId == 0x8C6)
		return FALSE;
	if(wcscmp(pSkillInfo->szKrName, L"潛水-回來吧！") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"閃雷之躍") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"風之氣息") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"大地氣息") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"氣息-回來吧！") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"塵土之躍") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"迅捷-回來吧！") == 0 ||
		wcscmp(pSkillInfo->szKrName, L"風之捷") == 0)
		return FALSE;


	if (pSkillInfo != NULL && pSkillInfo->dwFlyweight != 0)
	{
		UINT_PTR dwPoolFly = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_POOL_FLYWEIGHT), pSkillInfo->dwFlyweight);
		if (dwPoolFly)
		{
			UINT_PTR dwSpParent = __QWORD(dwPoolFly + OFFSET_SKILL_BINARY_UPGRADE);
			if (dwSpParent != 0)
			{
				UINT_PTR dwSpParentFlyweight = __QWORD(dwSpParent + OFFSET_SKILL_PARENT);
				if (dwSpParentFlyweight != 0)
				{
					bUpgradable = FALSE;
				}
			}
		}
	}

	return bUpgradable;
}

void CSkill::SkillUpgrade(DWORD dwSkillId)
{
	XMsg(L"[Skill] Skill Upgrade Skill Id = %X", dwSkillId);
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_UPGRADE_SEND), dwSkillId, 0, 0, 0);
}

int CSkill::GetTotalSkillPoint()
{
	int dwSkillPoint = 0;
	dwSkillPoint += (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), 0);
	dwSkillPoint += (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), 1);
	dwSkillPoint += (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), 2);
	dwSkillPoint += (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), 3);
	dwSkillPoint += (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), 4);
	return dwSkillPoint;
}

int CSkill::GetSkillPoint(DWORD dwGrade)
{
	return (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_POINT), dwGrade);
}

BOOL CSkill::IsUseableSkill(SkillInfo* pSkillInfo)
{
	BOOL bIsUse = FALSE;
	if (pSkillInfo != NULL && pSkillInfo->dwPtr != 0)
	{
		if (pSkillInfo->dwId == 0xA030 && IsUsedBuff(L"JaguarRider"))
			return bIsUse;
		if (pSkillInfo->dwId == 0x9C88)
			return bIsUse;
		if (wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_SecretAssembly") == 0)
			return bIsUse;

		//XMsg(L"IsUsableSkill ----- %d,%d,%d", IsCoolTimeProgress(pSkillInfo), pSkillInfo->IsActive(), GetSkillPreProcessorSkill());
		if (IsCoolTimeProgress(pSkillInfo) == 0 && (pSkillInfo->IsActive() == FALSE || GetSkillPreProcessorSkill() == 0/* || IsPhantomNoCheckSkill(pSkillInfo)*/))
		{
			//XMsg(L"=============================== Can Use Skill : <<<%d>>>", CanUseSkill(pSkillInfo));
			if (CanUseSkill(pSkillInfo) != 0)
			{
				bIsUse = TRUE;
			}
		}
	}
	return bIsUse;
}

int CSkill::GetSkillSlotIndex(SkillInfo* pSkillInfo)
{
	int nSlotIdx = -1;
	if(pSkillInfo)
		nSlotIdx = pSkillInfo->nQuickSlotIdx;

	return nSlotIdx;
}

int CSkill::GetSkillSlotIndex(DWORD dwSkillID)
{
	int nSlotIdx = -1;

	for (int i = 0; i < m_dwSkillCount; i++)
	{
		if (m_arySkillInfo[i].dwId == dwSkillID)
		{
			nSlotIdx = m_arySkillInfo[i].nQuickSlotIdx;
			break;
		}
	}
	return nSlotIdx;
}


BOOL CSkill::IsContinueUseSkill(SkillInfo *pSkillInfo)
{
	return TRUE;

	if (IsPresetSkill(pSkillInfo->dwId))
		pSkillInfo = GetPresetSkillInfo(pSkillInfo);

	if (pSkillInfo->dwId == 0xB0A5 ||
		pSkillInfo->dwId == 0xB091 ||
		pSkillInfo->dwId == 0x8D19 || 
		pSkillInfo->dwId == 0x8D0F ||
		(wcsstr(pSkillInfo->szKrName, L"巨型火炮") != NULL && wcsstr(pSkillInfo->szKrName, L"SPLASH") != NULL))
		return TRUE;

	return FALSE;
}

void CSkill::StopPreviousSkill()
{
	if (m_dwLastDownProcessedBtn > 0)
	{
		CUIButtonUpProcess(m_dwLastDownProcessedBtn);
		m_dwLastDownProcessedBtn = 0;
	}
}

BOOL CSkill::UseSkillSlotHandler(SkillInfo* pSkillInfo)
{
	int nSkillIdx = pSkillInfo->nQuickSlotIdx;

	if (nSkillIdx != -1)
	{
		XMsg(L"[SlotSkill] ================ Set Skill Slot down [%s][%s] SkillIdx:%d", pSkillInfo->szKrName, pSkillInfo->szEnName, nSkillIdx);
		int nUseTime = 20000;
		StopPreviousSkill();
		UINT_PTR dwButton = GetSkillSlotButton(nSkillIdx);
		m_dwLastDownProcessedBtn = dwButton;
		CUIButtonDownProcess(dwButton, 960, 196);
		return TRUE;
	}

	return FALSE;
}

void CSkill::ReleaseTimeoutSkill()
{
	if (m_dwSlotDownTick > 0 && m_nCurDownSlotIdx > -1)
	{
		if (GetTickCount64() - m_dwSlotDownTick > m_dwSlotUseTime)
			ReleaseDownSlot();
	}
}

BOOL CSkill::SetDownSlot(int nIdx, UINT_PTR dwUseTime)
{
	if (m_nCurDownSlotIdx > -1 || m_dwSlotDownTick != 0)
		return FALSE;

	UINT_PTR dwButton = GetSkillSlotButton(nIdx);
	CUIButtonDownProcess(dwButton, 960, 196);
	m_nCurDownSlotIdx = nIdx;
	m_dwSlotDownTick = GetTickCount64();
	m_dwSlotUseTime = dwUseTime;
	return TRUE;
}

void CSkill::ReleaseDownSlot()
{
	if (m_nCurDownSlotIdx == -1)
		return;
	XMsg(L"[SlotSkill] Set Skill Slot Up SkillIdx:%d", m_nCurDownSlotIdx);

	//SkillSlot_OnUp(m_nCurDownSlotIdx);
	UINT_PTR dwButton = GetSkillSlotButton(m_nCurDownSlotIdx);
	CUIButtonUpProcess(dwButton);
	m_nCurDownSlotIdx = -1;
	m_dwSlotDownTick = 0;
	m_dwSlotUseTime = 0;
}

UINT_PTR CSkill::UseSkill(SkillInfo* pSkillInfo, BOOL bNotCheckUsable/*=FALSE*/)
{
	BOOL bUseSkill = FALSE;
	UINT_PTR dwUse = 0;

	XMsg(L"[UseSkill] --------------1------------");
	if (pSkillInfo != NULL && pSkillInfo->dwPtr != 0)
	{
		if (bNotCheckUsable == TRUE)
		{
			XMsg(L"[UseSkill] --------------2------------");
			bUseSkill = TRUE;
		}
		else if (IsCoolTimeProgress(pSkillInfo) == 0 && CanUseSkill(pSkillInfo) != 0)
		{
			XMsg(L"[UseSkill] --------------3------------");
			static UINT_PTR dwPrevSkillUseTime = 0;
			if (GetTickCount64() - dwPrevSkillUseTime < 400)
				return dwUse;
			dwPrevSkillUseTime = GetTickCount64();
			bUseSkill = TRUE;
		}

		XMsg(L"[UseSkill] --------------4------------");
		if (bUseSkill)
		{
 			m_dwLastSkillUseTime = GetTickCount64();

			UINT_PTR* dwFlag = new UINT_PTR;
			XMsg(L"[UseSkill] Use Skill <%llX> <%s><%s> SkillID:%X", pSkillInfo->dwPtr, pSkillInfo->szKrName, pSkillInfo->szEnName, pSkillInfo->dwId);
			dwUse = FnCallwith10Param((UINT_PTR)dwFlag, pSkillInfo->dwPtr, pSkillInfo->dwPtr, 0, 0, 0, 0, 0, 0, pSkillInfo->dwPtr, Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_USE_ADVANCE));
			delete dwFlag;

			if (dwUse != 0)
				m_dwLastUsedSkillID = pSkillInfo->dwId;
			XMsg(L"[UseSkill] Use Skill Finisehd");
		}
	}
	return dwUse;
}

UINT_PTR CSkill::StopSkill(SkillInfo* pSkillInfo)
{
	UINT_PTR dwStop = 0;

	if (pSkillInfo != NULL && pSkillInfo->dwPtr != 0)
	{
		dwStop = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_STOP_SKILL), pSkillInfo->dwId + pSkillInfo->dwLevel - 1);
	}
	return dwStop;
}

void CSkill::EndSkill()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_END_SKILL), 0);
}

BOOL CSkill::CanUseSkill(SkillInfo* pSkillInfo)
{
	BOOL bUse = FALSE;
	DWORD dwCanUse = 1;
	if (pSkillInfo != NULL && pSkillInfo->dwPtr != 0)
	{
		UINT_PTR dwSwitchSkillPtr = CallParam7Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SWITCH_SKILL), pSkillInfo->dwPtr, 0, 0, 0, 0, 0, 0);
		if (dwSwitchSkillPtr)
		{
			dwCanUse = (DWORD)CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_CAN_USE_SKILL), pSkillInfo->dwPtr, 0, 1, 0, 0);
		}
	}

	if (dwCanUse == 0 || dwCanUse == 1)
		bUse = TRUE;
	else
		bUse = FALSE;

	return bUse;
}

UINT_PTR CSkill::GetSkillPreProcessorSkill()
{
	UINT_PTR dwCurSkill = 0;
	UINT_PTR SkillPreProcessor = __Field(ADDR_FUNC_FIELD_GET_SKILLPREPROCESSOR);
	if (SkillPreProcessor)
	{
		dwCurSkill = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILLPREPROCESSOR_GET_SKILL), SkillPreProcessor);
	}
	return dwCurSkill;
}

BOOL CSkill::IsPhantomNoCheckSkill(SkillInfo* pSkillInfo)
{
	if (pSkillInfo->dwId == 0x8D19 || pSkillInfo->dwId == 0x8D0F)
		return TRUE;
	return FALSE;
}

DWORD CSkill::IsCoolTimeProgress(SkillInfo* pSkillInfo)
{
	DWORD bIsCoolTime = FALSE;

	if (pSkillInfo != NULL && pSkillInfo->dwId != 0)
	{
		bIsCoolTime = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_FIELD_GET_SKILL_COOL_TIME), pSkillInfo->dwId);
	}

	return bIsCoolTime;
}

BOOL CSkill::IsUsedBuffEx(SkillInfo* pSkillInfo)
{
	BOOL bUsed = FALSE;
	if (pSkillInfo != NULL && pSkillInfo->IsBuff() == TRUE)
	{
		for (int dwIndex = 0; dwIndex < m_dwBuffCount; dwIndex++)
		{
			if (wcsstr(pSkillInfo->szKrName, L"強化閃光瞬步") != NULL)
			{
				if (wcsstr(m_aryBuffInfo[dwIndex].szKrName, pSkillInfo->szKrName) != NULL)
				{
					bUsed = TRUE;
					break;
				}
			}
			else if (wcscmp(pSkillInfo->szKrName, m_aryBuffInfo[dwIndex].szKrName) == 0)
			{
				//XMsg(L"[Is Used Buff] %s, %s", szBuffSkillName, szBuff);
				bUsed = TRUE;
				break;
			}
		}
	}

	return bUsed;
}

BOOL CSkill::IsUsedBuff(SkillInfo* pSkillInfo)
{
	BOOL bUsed = FALSE;
	if (pSkillInfo != NULL && pSkillInfo->IsBuff() == TRUE)
	{
		for (int dwIndex = 0; dwIndex < m_dwBuffCount; dwIndex++)
		{
			WCHAR* szUnderLine = wcsstr(m_aryBuffInfo[dwIndex].szEnName, L"_");
			if (szUnderLine)
			{
				//strcat(szBuffName, (char*)(szUnderLine + 1));
				*szUnderLine = L'\0';
			}

			if (wcsstr(pSkillInfo->szEnName, m_aryBuffInfo[dwIndex].szEnName) != NULL)
			{
				//XMsg(L"[Is Used Buff] %s, %s", szBuffSkillName, szBuff);
				bUsed = TRUE;
				break;
			}
		}
	}

	return bUsed;
}

BOOL CSkill::IsUsedBuff(WCHAR* szBuffName)
{
	BOOL bUsed = FALSE;

	WCHAR wszBuffReal[MEDIUM_STRING_LEN] = { 0, };
	if (szBuffName[0])
	{
		wcscpy(wszBuffReal, szBuffName);
		WCHAR* wszTail = wcsstr(wszBuffReal, _T("_"));
		if (wszTail != NULL)
			*wszTail = L'\0';
	}
	if (!wszBuffReal[0])
		return FALSE;

	for (int dwIndex = 0; dwIndex < m_dwBuffCount; dwIndex++)
	{
		if (wcsstr(m_aryBuffInfo[dwIndex].szEnName, wszBuffReal) != NULL)
		{
			bUsed = TRUE;
			break;
		}
	}
	return bUsed;
}

BOOL CSkill::IsUsedBuffGuild(WCHAR* szBuffName)
{
	BOOL bUsed = FALSE;

	WCHAR wszBuffReal[MEDIUM_STRING_LEN] = { 0, };
	if (szBuffName[0])
	{
		wcscpy(wszBuffReal, szBuffName);
		WCHAR* wszTail = wcsrchr(wszBuffReal, _T('_'));
		if (wszTail != NULL)
			*wszTail = L'\0';
	}
	if (!wszBuffReal[0])
		return FALSE;

	for (int dwIndex = 0; dwIndex < m_dwBuffCount; dwIndex++)
	{
		if (wcsstr(m_aryBuffInfo[dwIndex].szEnName, wszBuffReal) != NULL)
		{
			bUsed = TRUE;
			break;
		}
	}
	return bUsed;
}

void CSkill::GetBuffName(UINT_PTR dwFlyweight, WCHAR* szBuffEnName, WCHAR* szBuffKrName)
{
	DWORD dwLen = 0;

	if (dwFlyweight != 0)
	{
		UINT_PTR dwEnName = __QWORD(dwFlyweight + 0x50/*OFFSET_BUFFUCON_NAME*/);
		if (dwEnName != 0)
		{
			GString strEnName(dwEnName);
			dwLen = strEnName.GetString(szBuffEnName);

			UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);
			GString strKrName;
			strKrName.SetBuffer(dwKrName);
			dwLen = strKrName.GetString(szBuffKrName);
		}
	}
}

void CSkill::RefreshBuff(BOOL bPrint)
{
	char szBuffName[MEDIUM_STRING_LEN] = { 0, };
	char szBuffEnName[MEDIUM_STRING_LEN] = { 0, };
	m_dwBuffCount = 0;
	memset(m_aryBuffInfo, 0, sizeof(m_aryBuffInfo));
	UINT_PTR dwFieldPC = GetPlayerAgent();
	//XMsg(L"[RefreshBuff]  FieldPC [%llX]", dwFieldPC);
	if (dwFieldPC != 0)
	{
		//XMsg(L"[RefreshBuff]  ================1==============");
		UINT_PTR dwBuffManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BUFF_AGENT_GET_MANAGER), dwFieldPC);
		//XMsg(L"[RefreshBuff]  ================2==============");
		UINT_PTR dwBuffList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BUFF_MANAGER_GET_BUFFLIST), dwBuffManager);
		//XMsg(L"[RefreshBuff]  ================3==============");
		if (dwBuffList != 0)
		{
			int dwBuffCount = List_Get_Count(dwBuffList);
			//FuncParam2 fn_ListGetitem = (FuncParam2)Ida2Real_MemoryAddr(ADDR_FUNC_LIST_1_GET_ITEM);
			//FuncParam1 fn_BuffGetFlyweight = (FuncParam1)Ida2Real_MemoryAddr(ADDR_FUNC_BUFF_GET_FLYWEIGHT);

			//XMsg(L"[RefreshBuff]  ================4==============:%d", dwBuffCount);

			for (int dwIndex = 0; dwIndex < dwBuffCount; dwIndex++)
			{
				//DWORD dwItem = fn_ListGetitem(dwBuffList, dwIndex);

				//XMsg(L"[RefreshBuff]  ================5==============");
				UINT_PTR dwItem = 0;
				if (dwBuffList)
					dwItem = List_Get_Item(dwBuffList, dwIndex);

				if (dwItem != 0)
				{
					//XMsg(L"[RefreshBuff]  ================6==============");
					UINT_PTR dwFlyweight = __QWORD(dwItem + OFFSET_BUFF_BINARYFLYWEIGHT);

					m_aryBuffInfo[m_dwBuffCount].dwPtr = dwItem;
					m_aryBuffInfo[m_dwBuffCount].dwFlyweight = dwFlyweight;
					if (dwFlyweight != 0)
					{
						GetBuffName(dwFlyweight, m_aryBuffInfo[m_dwBuffCount].szEnName, m_aryBuffInfo[m_dwBuffCount].szKrName);
					}
					//XMsg(L"[RefreshBuff]  ================7==============");

					if (bPrint == TRUE)
					{
						XMsg(L"[Buff] Ptr [%llX], Flyweight [%llX], Name [%s], EnName [%s]", dwItem, dwFlyweight, m_aryBuffInfo[m_dwBuffCount].szKrName, m_aryBuffInfo[m_dwBuffCount].szEnName);
					}

					m_dwBuffCount++;
				}
			}
		}
	}
	//XMsg(L"[RefreshBuff]  ================8==============");
}

int CSkill::GetBuffCount()
{
	return m_dwBuffCount;
}

BuffInfo* CSkill::GetBuffInfo(int dwIndex)
{
	BuffInfo* pBuffInfo = 0;
	if (dwIndex < m_dwBuffCount)
	{
		pBuffInfo = &m_aryBuffInfo[dwIndex];
	}
	return pBuffInfo;
}

BOOL CSkill::CloseQuickSkillWnd()
{
	BOOL bClose = FALSE;

	UINT_PTR dwQuickSkillField = __Field(ADDR_FUNC_SKILL_FIELD_GET_QUICK_SKILL_MANAGER);
	if (dwQuickSkillField != 0)
	{
		DWORD dwIsShow = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_QUICK_SKILL_MANAGER_GET_IS_SHOW), dwQuickSkillField);
		if (dwIsShow != 0)
		{
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_MAIN_INTERFACE_CLOSE_QUICK_SKILL_SET));
			bClose = TRUE;
		}
	}

	return bClose;
}

UINT_PTR GetSkillSlotTree()
{
	UINT_PTR dwSlotTree = 0;
	// Constructor_CallbackLoadComplete_m2567937204
	//DWORD dwSkillButtons = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BASE_MODULE_INSTANCE), __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_SLOT_BUTTONS_OBJECT)));
	UINT_PTR dwSkillButtons = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAINHUDUI_GET_SKILLBUTTONS_INSTANCE));
	if (dwSkillButtons)
		dwSlotTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONTROL_GET_SKILL_TREE), dwSkillButtons);
	return dwSlotTree;
}

int CSkill::GetSkillSlotCount()
{
	int nSlotCount = 0;
	UINT_PTR dwSlotTree = GetSkillSlotTree();

	if (dwSlotTree)
		nSlotCount = Dictionary_Get_Count(dwSlotTree);
	return nSlotCount;
}

UINT_PTR CSkill::GetSkillSlot(int nSlotIdx)
{
	UINT_PTR dwSlot = 0;

	UINT_PTR dwSkillTree = GetSkillSlotTree();
	if (dwSkillTree && nSlotIdx < GetSkillSlotCount())
		dwSlot = Dictionary_Get_Item(dwSkillTree, nSlotIdx);

	return dwSlot;
}

UINT_PTR CSkill::GetSkillSlotButton(int nSlotIdx)
{
	UINT_PTR dwButton = 0;

	UINT_PTR dwSlot = GetSkillSlot(nSlotIdx);
	if (dwSlot)
		dwButton = __QWORD(dwSlot + OFFSET_SKILLSLOT_BUTTON);

	return dwButton;
}

UINT_PTR CSkill::GetSkillSlotBtnHandler(int nSlotIdx)
{
	UINT_PTR dwHandler = 0;
	// Constructor_CallbackLoadComplete_m2567937204
	UINT_PTR dwButton = GetSkillSlotButton(nSlotIdx);
	if (dwButton)
		dwHandler = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_GET_HANDLER), dwButton); // CUIButton_get_Handler_m2991189425

	return dwHandler;
}

void CSkill::SkillSlot_OnDown(int nSlotIdx)
{
	UINT_PTR dwHandler = GetSkillSlotBtnHandler(nSlotIdx);
	if (dwHandler)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_ONDOWN), dwHandler, 0);
}

void CSkill::SkillSlot_OnHover(int nSlotIdx)
{
	UINT_PTR dwHandler = GetSkillSlotBtnHandler(nSlotIdx);
	if (dwHandler)
		 CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_ONHOVER), dwHandler, 0);
}

void CSkill::SkillSlot_OnLongDown(int nSlotIdx)
{
	UINT_PTR dwHandler = GetSkillSlotBtnHandler(nSlotIdx);
	if (dwHandler)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_ONLONGDOWN), dwHandler, 0);
}

void CSkill::SkillSlot_OnDownHover(int nSlotIdx)
{
	UINT_PTR dwHandler = GetSkillSlotBtnHandler(nSlotIdx);
	if (dwHandler)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_ONDOWN_HOVER), dwHandler, 1);
}


void CSkill::SkillSlot_OnUp(int nSlotIdx)
{
	UINT_PTR dwHandler = GetSkillSlotBtnHandler(nSlotIdx);
	if (dwHandler)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_ONUP), dwHandler, 0);
}

UINT_PTR CSkill::GetUserFeverBuff()
{
	UINT_PTR dwFeverBuff = 0;
	UINT_PTR dwEntityUserInfo = GetEntityUserInfo();
	if (dwEntityUserInfo)
	{
		dwFeverBuff = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_FEVER_BUFF), dwEntityUserInfo); // User_get_FeverBuff_m2114949273
	}

	return dwFeverBuff;
}

DWORD CSkill::GetFeverBuffPoint()
{
	UINT_PTR dwUserFeverBuff = GetUserFeverBuff();
	DWORD dwFeverPoint = 0;
	if (dwUserFeverBuff)
	{
		dwFeverPoint = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FEVER_GET_POINT), dwUserFeverBuff); // FeverBuff_get_Point_m859305903
	}
	return dwFeverPoint;
}

DWORD CSkill::GetFeverBuffMaxPoint()
{
	DWORD dwMaxFeverPoint = 0;
	UINT_PTR dwUserFeverBuff = GetUserFeverBuff();

	if (dwUserFeverBuff)
	{
		UINT_PTR dwFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FEVER_FLYWEIGHT), dwUserFeverBuff); // FeverBuff_get_ActiveFlyweight_m878712440
		if (dwFlyweight)
		{
			dwMaxFeverPoint = __DWORD(dwFlyweight + OFFSET_FEVER_FLYWEIGHT);
			/*if (dwMaxPtr)
				dwMaxFeverPoint = _Integer_get_Value(dwMaxPtr);*/
		}
	}

	return dwMaxFeverPoint;
}

BOOL CSkill::IsFullFeverBuff()
{
	BOOL bFull = FALSE;

	if (GetFeverBuffPoint() > 0 && GetFeverBuffPoint() >= GetFeverBuffMaxPoint())
	{
		bFull = TRUE;
	}

	return bFull;
}

void CSkill::UseFeverBuff()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_USE_ONUP));
}

void CSkill::RegistSlot(int dwSlotIndex, DWORD dwSkillId)
{
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_SET_QUICK_SLOT_SEND), dwSlotIndex, dwSkillId, 0);
}

void CSkill::UnregistSlot(int dwSlotIndex)
{
	return;

	UINT_PTR dwSlotTree = GetSkillSlotTree();
	if (dwSlotTree != 0)
	{
		int nSlotCount = Dictionary_Get_Count(dwSlotTree);
		XMsg(L"[Unregist Skill] %d/%d", dwSlotIndex, nSlotCount);
		if (dwSlotIndex < nSlotCount)
		{
			UINT_PTR dwSlotItem = Dictionary_Get_Item(dwSlotTree, dwSlotIndex);
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_SLOT_CLEAR), dwSlotItem);
		}
	}
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_CLEAR_QUICK_SLOT_SEND), dwSlotIndex, 0);
}

PSkillInfo CSkill::GetSkillInfoBySlotIdx(int nIndex)
{
	PSkillInfo pSkill = NULL;

	for (int i = 0; i < m_dwSkillCount; i++)
	{
		if (m_arySkillInfo[i].nQuickSlotIdx == nIndex)
		{
			pSkill = &m_arySkillInfo[i];
			break;
		}
	}

	return pSkill;
}

int CSkill::GetEmptySlotIndex()
{
	int nSlotIndex = -1;

	for (int nIndex = 0; nIndex < GetSkillSlotCount(); nIndex++)
	{
		if (GetSkillInfoBySlotIdx(nIndex) == NULL)
		{
			nSlotIndex = nIndex;
			break;
		}
	}

	return nSlotIndex;
}

BOOL CSkill::IsSkillToRegistExist()
{
	BOOL bExist = FALSE;

	PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
	PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();
	for (int i = 0; i < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		PAttackSkillSetting pSkill = NULL;
		if (i < GD_ATTACK_SKILL_COUNT)
		{
			//XMsg(L"MountSetting=====(%d)", pHuntSetting->aryMount100LvSkill[i]);
			if (pHuntSetting->aryMount100LvSkill[i] == 0) continue;
			pSkill = &pHuntSetting->aryAttackSkill[i];
		}
		else
		{
			//XMsg(L"MountSetting=====(%d)", pAddSetting->aryMount100LvSkill[i - GD_ATTACK_SKILL_COUNT]);
			if (pAddSetting->aryMount100LvSkill[i - GD_ATTACK_SKILL_COUNT] == 0) continue;
			pSkill = &pAddSetting->aryAttackExSkill[i - GD_ATTACK_SKILL_COUNT];
		}
		if (pSkill->szSkillName[0] == 0) continue;
		PSkillInfo pSkillInfo = GetSkillInfo(pSkill->szSkillName);
		if (pSkillInfo != NULL)
		{
			XMsg(L"MountSetting:Exist");
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

int CSkill::GetSkillSlotToUnregist(int nCurGrade)
{
	int nSlotIndex = -1;
	int nSkillIndex = -1;

	for (int idxSlot = 0; idxSlot < GetSkillSlotCount(); idxSlot++)
	{
		PSkillInfo pSkillInfo = GetSkillInfoBySlotIdx(idxSlot);
		if(pSkillInfo == NULL) continue;
		if (g_Skill.IsStealedSkill(pSkillInfo)) continue;

		if (IsPresetSkill(pSkillInfo->dwId))
		{
			//XMsg(L"==================Unregist===1");
			nSlotIndex = idxSlot;
			break;
		}

		if(wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_JaguarRider") == 0)
			continue;

		if (g_Character.GetCharJob() == e_JobType_Kinesis && g_Character.GetCurLevel() >= 60)
		{
			if (pSkillInfo->dwId != 0x10629 && pSkillInfo->dwId != 0x10651)
			{
				XMsg(L"[MountSkill] Kinesis, Unamount skills except two skill");
				nSlotIndex = idxSlot;
			}
			break;
		}

		if (g_Character.GetCurLevel() < 100 || IsSkillToRegistExist() == FALSE)
		{
			if (g_Character.GetCharJob() == e_JobType_Phantom && g_Character.GetCurLevel() >= 100)
			{
				if (pSkillInfo->dwId != 0x8D0F && pSkillInfo->dwId != 0x8D19)
				{
					XMsg(L"[MountSkill] Phantom, Unamount skills except two skill");
					nSlotIndex = idxSlot;
					break;
				}
			}

			if (pSkillInfo->dwId == 0x8CB5 || pSkillInfo->dwId == 0x08CB4)
			{
				//XMsg(L"==================Unregist===2");
				nSlotIndex = idxSlot;
				break;
			}

			BOOL bPathFinder = g_Character.GetCurJob() == e_JobType_PathFinder && nCurGrade == 3;
			if ((!bPathFinder && (int)pSkillInfo->dwGrade < nCurGrade) || (bPathFinder && pSkillInfo->dwGrade < 2))
			{
				//XMsg(L"==================Unregist===3");
				nSlotIndex = idxSlot;
				break;
			}
		}
		else
		{
			PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
			PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();
			BOOL bExist = FALSE;
			for (int i = 0; i < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT; i++)
			{
				PAttackSkillSetting pSkill = NULL;
				if (i < GD_ATTACK_SKILL_COUNT)
				{
					if (pHuntSetting->aryMount100LvSkill[i] == 0) continue;
					pSkill = &pHuntSetting->aryAttackSkill[i];
				}
				else
				{
					if (pAddSetting->aryMount100LvSkill[i - GD_ATTACK_SKILL_COUNT] == 0) continue;
					pSkill = &pAddSetting->aryAttackExSkill[i - GD_ATTACK_SKILL_COUNT];
				}

				if (pSkill->szSkillName[0] == 0) continue;
				if (wcscmp(pSkill->szSkillName, pSkillInfo->szKrName) == 0)
				{
					bExist = TRUE;
					break;
				}
			}

			if (bExist == FALSE)
			{
				//XMsg(L"==================Unregist===3");
				nSlotIndex = idxSlot;
			}
		}
	}

	return nSlotIndex;
}

void CSkill::SetPresetSkillEx(int nPresetIndex, int nSubIdx, DWORD dwSkillIndex)
{
	UINT_PTR dwSkillDeck = GetSkillDeckInfo();
	if (dwSkillDeck)
	{
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_SEND_SET_PRESET_SKILL), nPresetIndex, nSubIdx, dwSkillIndex);
	}
}

void CSkill::SetPresetSkill(int nPresetIndex, int nSubIdx, DWORD dwSkillIndex)
{
	if (GetPresetSkill(nPresetIndex, nSubIdx) != 0)
	{
		XMsg(L"Unset Preset to set (%d,%d)", nPresetIndex, nSubIdx);
		UnsetPresetSkill(nPresetIndex, nSubIdx);
		return;
	}
	SetPresetSkillEx(nPresetIndex, nSubIdx, dwSkillIndex);
}

void CSkill::UnsetPresetSkill(int nPresetIndex, int nSubIdx)
{
	UINT_PTR dwSkillDeck = GetSkillDeckInfo();
	if (dwSkillDeck)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNSET_SEND_PRESET_SKILL), nPresetIndex, nSubIdx);
	}
}

UINT_PTR CSkill::GetPresetSkill(int nPresetIndex, int nSubIdx)
{
	UINT_PTR dwSkillDeck = GetSkillDeckInfo();
	if (dwSkillDeck)
	{
		return CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_GET_PRESET_SKILL), dwSkillDeck, nPresetIndex, nSubIdx);
	}

	return 0;
}

BOOL CSkill::IsRegistSlot(UINT_PTR dwSkillPtr)
{
	BOOL bRegisted = FALSE;
	for (int nIndex = 0; nIndex < GetSkillSlotCount(); nIndex++)
	{
		PSkillInfo pSkill = GetSkillInfoBySlotIdx(nIndex);
		if(pSkill == NULL) continue;
		if (pSkill->dwPtr == dwSkillPtr)
		{
			bRegisted = TRUE;
			break;
		}
	}
	return bRegisted;
}

void CSkill::RefreshFeverBuff(BOOL bPrint)
{
	m_dwFeverBuffInfoCount = 0;
	memset(m_aryFeverBuffInfo, 0, sizeof(m_aryFeverBuffInfo));

	//XMsg(L"========feverbuff============1");
	UINT_PTR dwFeverBuff = GetUserFeverBuff();
	if (dwFeverBuff != 0)
	{
		UINT_PTR dwFeverBuffTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FEVER_BUFF_GET_TREE), dwFeverBuff);
		//XMsg(L"========feverbuff============2");
		if (dwFeverBuffTree != 0)
		{
			m_dwFeverBuffInfoCount = Dictionary_Get_Count(dwFeverBuffTree);
			//XMsg(L"========feverbuff============3（%d)", m_dwFeverBuffInfoCount);

			for (int i = 0; i < m_dwFeverBuffInfoCount; i++)
			{
				UINT_PTR dwValue = Dictionary_Get_Item(dwFeverBuffTree, i);
				m_aryFeverBuffInfo[i].dwNo = i;
				m_aryFeverBuffInfo[i].dwValue = dwValue;
				//XMsg(L"========feverbuff============4");
				if (dwValue != 0)
				{
					m_aryFeverBuffInfo[i].dwProvide = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FEVER_BUFF_DATA_GET_PROVIDE), dwValue);
					UINT_PTR dwFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FEVER_BUFF_DATA_GET_FLYWEIGHT), dwValue);
					m_aryFeverBuffInfo[i].dwFlyweight = dwFlyweight;
					//XMsg(L"========feverbuff============5(%X)", dwFlyweight);
					if (dwFlyweight != 0)
					{
						//XMsg(L"========feverbuff============6");
						m_aryFeverBuffInfo[i].dwCurIndex = __DWORD(dwFlyweight + OFFSET_FEVER_INDEX);
						m_aryFeverBuffInfo[i].dwCurMoney = __DWORD(dwFlyweight + OFFSET_FEVER_MONEY);
						m_aryFeverBuffInfo[i].dwCrystal = __DWORD(dwFlyweight + OFFSET_FEVER_CRYSTAL);
						UINT_PTR dwNextFlyweight = __QWORD(dwFlyweight + OFFSET_FEVER_NEXT_FLYWEIGHT);
						//XMsg(L"========feverbuff============7(%X)", dwNextFlyweight);
						if (dwNextFlyweight)
						{
							m_aryFeverBuffInfo[i].dwNextFlyweight = dwNextFlyweight;
							m_aryFeverBuffInfo[i].dwNextIndex = __DWORD(dwNextFlyweight + OFFSET_FEVER_INDEX);
							m_aryFeverBuffInfo[i].dwNextMoney =__DWORD(dwNextFlyweight + OFFSET_FEVER_MONEY);
							m_aryFeverBuffInfo[i].dwNextCrystal = __DWORD(dwNextFlyweight + OFFSET_FEVER_CRYSTAL);
						}
						//XMsg(L"========feverbuff============8");
					}
				}
			}
		}
	}
	//XMsg(L"========feverbuff============9");

	if (bPrint == TRUE)
	{
		for (int dwIndex = 0; dwIndex < m_dwFeverBuffInfoCount; dwIndex++)
		{
			XMsg(L"[FeverBuff Info] (%d) => Provide [%d] FeverIndex [%d] Flyweight [%X] Money [%d] Crystal [%d], NextIndex [%d] NextFlyweight [%X] Money [%d] Crystal [%d]",
				m_aryFeverBuffInfo[dwIndex].dwNo,
				m_aryFeverBuffInfo[dwIndex].dwProvide,
				m_aryFeverBuffInfo[dwIndex].dwCurIndex,
				m_aryFeverBuffInfo[dwIndex].dwFlyweight,
				m_aryFeverBuffInfo[dwIndex].dwCurMoney,
				m_aryFeverBuffInfo[dwIndex].dwCrystal,
				m_aryFeverBuffInfo[dwIndex].dwNextIndex,
				m_aryFeverBuffInfo[dwIndex].dwNextFlyweight,
				m_aryFeverBuffInfo[dwIndex].dwNextMoney,
				m_aryFeverBuffInfo[dwIndex].dwNextCrystal);
		}		
	}
	//XMsg(L"========feverbuff============10");
}

void CSkill::BuyFeverBuff(int nFeverBuffIndex)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_BUY_FEVER_BUFF_SEND), nFeverBuffIndex);
}

DWORD CSkill::GetBuyFeverBuffIndex()
{
 	DWORD dwBuyIndex = 0;
	for (int i = 0; i < m_dwFeverBuffInfoCount; i++)
	{
		/*if(i == 2 || i == 3 || i == 4 || i == 7)
			continue;*/
		FeverBuffInfo* pFeverInfo = &m_aryFeverBuffInfo[i];
		if(pFeverInfo->dwNextFlyweight == 0)
			continue;
		if (pFeverInfo->dwProvide == 0)
		{
			if(pFeverInfo->dwCrystal > 0)
				continue;

			if (g_InvenInfo.GetGameMoney() > pFeverInfo->dwCurMoney)
			{
				dwBuyIndex = pFeverInfo->dwCurIndex;
				break;
			}
		}
		else
		{
			if(pFeverInfo->dwNextCrystal > 0)
				continue;
			if (g_InvenInfo.GetGameMoney() > pFeverInfo->dwNextMoney)
			{
				dwBuyIndex = pFeverInfo->dwNextIndex;
				break;
			}
		}
	}

 	return dwBuyIndex;
}

UINT_PTR CSkill::GetFieldGlobalFeverBuff()
{
	return __Field(ADDR_FUNC_FIELD_GET_GLOBAL_FEVERBUFF);
}

UINT_PTR CSkill::GetGlobalFeverBuffCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwGlobalBuff = GetFieldGlobalFeverBuff();
	if (dwGlobalBuff)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GLOBAL_FEVERBUFF_GET_CTRL), dwGlobalBuff);

	return dwCtrl;
}

void CSkill::OpenFeverDlg()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FEVERBUFF_ONUP));
}

void CSkill::CloseFeverDlg()
{
	UINT_PTR dwCtrl = GetGlobalFeverBuffCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_FVERBUFF_CLOSEBTN);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}

void CSkill::OpenSkillMenu()
{
	CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_SKILL_MENU), 0, 0, -1, 0, -1);
}

void CSkill::CloseSkillMenu()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_SKILL_MENU));
}

BOOL CSkill::IsOpenSkillMenu()
{
	UINT_PTR dwSkillMenu = __Field(ADDR_FUNC_GET_SKILLMENU);
	if (dwSkillMenu)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SKILLMENU_CTRL), dwSkillMenu);
		if (dwCtrl)
			return TRUE;
	}
	return FALSE;
}

BOOL CSkill::IsOpenQuickSkillManager()
{
	BOOL bIsShow = FALSE;
	UINT_PTR dwManager = __Field(ADDR_FUNC_FIELD_GET_QUICK_SKILL_MANAGER);
	if (dwManager)
		bIsShow = __DWORD(dwManager + OFFSET_SKILLMANAGER_SHOW);

	return bIsShow;
}

void CSkill::CloseQuickSkillEquip()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_QUICK_SKILL_EQUIP));
}

void CSkill::PrintSkillResource()
{
	// 1.8500.3556	0x24CFA9C
	/*
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(0x8A356F0));
	DWORD dwSkillStatic = CallNoParamFunc(Ida2Real_MemoryAddr(0x5D5120C));
	DEBUG_PRINT(dwSkillStatic);
	if (dwSkillStatic == 0) return;
	DWORD dwBinaryContainer = CallParam1Func(Ida2Real_MemoryAddr(0x5D52ED8), dwSkillStatic);
	DEBUG_PRINT(dwBinaryContainer);
	//int nCount = CallParam1Func(Ida2Real_MemoryAddr(0x5B1E640), dwBinaryContainer);
	int nCount = 100000000;
	DEBUG_PRINT(nCount);
	SkillInfo stSkillInfo;

	char szTypeName[MEDIUM_STRING_LEN];
	char szSkillName[MEDIUM_STRING_LEN];
	char szSkillEnName[MEDIUM_STRING_LEN] = { 0, };

	for (int i = 0; i < nCount; i++)
	{
		DWORD dwSkillFlyweight = CallParam3Func(Ida2Real_MemoryAddr(0x6BF4E58), dwBinaryContainer, i, __DWORD(Ida2Real_MemoryAddr(0x8A356F0)));
		if(dwSkillFlyweight == 0) continue;;
		DWORD dwLogicFlyweight = __DWORD(dwSkillFlyweight + 0x30);
		//XMsg(L"Skill (%d) -> %X", i + 1, dwSkillFlyweight);
		if (dwLogicFlyweight == 0) continue;
		memset(&stSkillInfo, 0, sizeof(stSkillInfo));
		stSkillInfo.dwSkillIndex = __DWORD(dwSkillFlyweight + 0xC);
		UpdateSkillFlyweight(dwLogicFlyweight, &stSkillInfo);
		memset(szTypeName, 0, sizeof(szTypeName));
		SC_Unicode16ToUtf8(stSkillInfo.szEnType, szTypeName);
		memset(szSkillName, 0, sizeof(szSkillName));
		SC_Unicode16ToUtf8(stSkillInfo.szKrName, szSkillName);
		memset(szSkillEnName, 0, sizeof(szSkillEnName));
		SC_Unicode16ToUtf8(stSkillInfo.szEnName, szSkillEnName);
		BOOL bUIHide = __BYTE(dwSkillFlyweight + 0x34);
		DWORD dwSort = __BYTE(dwSkillFlyweight + 0x1C);


		XMsg(L"[Skill] Value[%X], Flyweight:%X, Name[%s], EnName[%s], Type[%s], Id[%X], Level[%d][%d][%d], Flyweight[%X], Grade[%X], SkillIndex[%X], QuickSlot:%d, Sort:%X(%d), UIHide:%d",
			dwSkillFlyweight, dwLogicFlyweight, szSkillName, szSkillEnName, szTypeName, stSkillInfo.dwId,
			stSkillInfo.dwLevel, stSkillInfo.dwMaxLevel, stSkillInfo.dwLearnLevel,
			stSkillInfo.dwFlyweight, stSkillInfo.dwGrade, stSkillInfo.dwSkillIndex, stSkillInfo.nQuickSlotIdx, dwSort, dwSort, bUIHide);
	}*/
}

UINT_PTR CSkill::GetCurrentSkillBinaryFlyweight()
{
	UINT_PTR dwFlyweight = 0;

	UINT_PTR dwEntityObject = GetEntityObject();
	if (dwEntityObject != 0)
	{
		UINT_PTR dwEntityUser = _GetEntityUserInfo(dwEntityObject);
		if (dwEntityUser != 0)
		{
			UINT_PTR dwSkill = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_USER_GET_SKILL), dwEntityUser);
			if (dwSkill)
				dwFlyweight = __QWORD(dwSkill + OFFSET_CUR_USE_SKILL);
		}
	}

	return dwFlyweight;
}

PSkillInfo CSkill::GetCurrentUseSkillInfo()
{
	PSkillInfo pSkill = NULL;
	UINT_PTR dwPtr = GetCurrentSkillBinaryFlyweight();
	if (dwPtr)
	{
		for (int i = 0; i < m_dwSkillCount; i++)
		{
			if (m_arySkillInfo[i].dwPtr == dwPtr)
			{
				pSkill = &m_arySkillInfo[i];
				break;
			}
		}
	}

	return pSkill;
}

UINT_PTR CSkill::GetRecommnededSkillSettingPopup()
{
	UINT_PTR dwCtrl = 0;
	XMsg(L"[GetRecommnededSkillSettingPopup] ==1");
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_RECOMMENDED_SKILLL_SETTING));
	UINT_PTR dwRecomSetting = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_RECOMMENDED_SKILLL_SETTING)));
	DEBUG_PRINT(dwRecomSetting);
	if (dwRecomSetting)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_RECOMMENDED_SKILKL_CTRL), dwRecomSetting);
	XMsg(L"[GetRecommnededSkillSettingPopup] ==2");
	return dwCtrl;
}

void CSkill::OpenApplyPopup()
{
	UINT_PTR dwCtrl = GetRecommnededSkillSettingPopup();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_RECOMSKILL_SET);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}

void CSkill::ConfirmApplyPopup()
{
	UINT_PTR dwCtrl = GetRecommnededSkillSettingPopup();
	if (dwCtrl)
	{
		UINT_PTR dwApplyPopup = __QWORD(dwCtrl + OFFSET_RECOM_APPLYPOPUP);
		if (dwApplyPopup)
		{
			UINT_PTR dwBtn = __QWORD(dwApplyPopup + OFFSET_RECOMCONFIRM_BTN);
			CUIButtonTouch(dwBtn);
		}
	}
}

void CSkill::OpenRecommendedSkillSettingPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_RECOMSKILL_POPUP));
}

BOOL CSkill::IsSkillExistMounted()
{
	for (int i = 0; i < m_dwSkillCount; i++)
	{
		if (m_arySkillInfo[i].nQuickSlotIdx > -1)
			return TRUE;
	}
	return FALSE;
}