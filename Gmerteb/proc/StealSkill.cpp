#include "stdafx.h"
#include "../core/GameLogin.h"
#include "../core/GameMap.h"
#include "../core/Skill.h"
#include "../core/Character.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../AutoEngine.h"
#include "StealSkill.h"
#include "SettingInfo.h"
#include "../core/core.h"
#include "../data/data.h"



CStealSkill g_stealSkill;

CStealSkill::CStealSkill()
{
	Init();
}

CStealSkill::~CStealSkill()
{

}

void CStealSkill::Init()
{
	m_eStatus = ESS_None;
}

void CStealSkill::StartProc()
{
	Init();
	m_eStatus = ESS_Start;
}

BOOL CStealSkill::IsStarted()
{
	return m_eStatus != ESS_None;
}

BOOL CStealSkill::StealAndEquip(DWORD dwSkillIndex, DWORD dwLayerIndex)
{
	if (IsExistStealSkill(dwSkillIndex))
	{
		XMsg(L"[StealSkill] Make stealed skill as main skill(%X, %X)", dwSkillIndex, dwLayerIndex);
		SetMainStealSkill(dwSkillIndex, dwLayerIndex);
		return Proc_Continue;
	}
	XMsg(L"[StealSkill] Still NoExist steal skill first(%X, %X)", dwSkillIndex, dwLayerIndex);
	SetSteal(dwSkillIndex);
	return Proc_Return;
}

BOOL CStealSkill::StealAndEquipOnce(DWORD dwSkillIndex, DWORD dwLayerIndex)
{
	XMsg(L"StealAndEquipOnce[0x%X][%d]", dwSkillIndex, dwLayerIndex);
	if (IsExistStealSkill(dwSkillIndex))
	{
		SetMainStealSkill(dwSkillIndex, dwLayerIndex);
		return TRUE;
	}
	SetSteal(dwSkillIndex);
	SetMainStealSkill(dwSkillIndex, dwLayerIndex);
	return TRUE;
}

BOOL CStealSkill::OnProc()
{
	PAdditionalSetting pAdditionalSetting = g_SettingInfo.GetAdditional();
	switch (m_eStatus)
	{
	case ESS_None:
	{
		return Proc_Continue;
	}
		break;
	case ESS_Start:
	{
		int nLevel = 0;
		if (CheckStealSkill() == FALSE || CheckAllSlotStealed(nLevel) == FALSE)
		{
			m_eStatus = ESS_Open;
			break;
		}
		m_eStatus = ESS_None;
		return Proc_Continue;
	}
		break;
	case ESS_Open:
	{
		if (g_Skill.IsOpenSkillMenu())
		{
			if (CheckStealSkill() == FALSE)
			{
				XMsg(L"[StealSkill] Remove all steal skill");
				RemoveAllStealSkill();
				m_eStatus = ESS_Steal_1;
			}
			else 
			{
				XMsg(L"[StealSkill] All Steal Skill Slots are not filled");
				m_eStatus = ESS_FillSlot;
			}
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[StealSkill] Open skill menu");
			CAutoEngine::SleepEngine(2000);
			g_Skill.OpenSkillMenu();
		}
		break;
	}
	case ESS_Steal_1:
	{
		XMsg(L"[StealSkill] Steal 1 Level skill ");
		if (pAdditionalSetting->bUseSetStealSkill && pAdditionalSetting->bUseLv1StealSkill)
		{
			if (pAdditionalSetting->dwLv1StealSkillID > 0)
			{
				if (StealAndEquip(pAdditionalSetting->dwLv1StealSkillID, 0) == Proc_Continue)
				{
					XMsg(L"[StealSkill] Move to Steal skill 30 Level(Set)");
					m_eStatus = ESS_Steal_2;
				}
			}
			else
			{
				XMsg(L"[StealSkill] Skill Level 1 empty, Move to Steal skill 30 Level(Set)");
				m_eStatus = ESS_Steal_2;
			}
		}
		else if (StealAndEquip(MAIN_STEAL_SKILL_1, 0) == Proc_Continue)
		{
			XMsg(L"[StealSkill] Move to Steal skill 30 Level");
			m_eStatus = ESS_Steal_2;
		}
		CAutoEngine::SleepEngine(2000);
	}
		break;
	case ESS_Steal_2:
	{
		XMsg(L"[StealSkill] Steal 30 Level skill");
		if (g_Character.GetCurLevel() < 30)
		{
			XMsg(L"[StealSkill] Level is lower than 30, skip stealing 30 lv Skill, Cur level:%d", g_Character.GetCurLevel());
			m_eStatus = ESS_FillSlot;
			break;
		}

		if (pAdditionalSetting->bUseSetStealSkill && pAdditionalSetting->bUseLv30StealSkill)
		{
			if (pAdditionalSetting->dwLv30StealSkillID > 0)
			{
				if (StealAndEquip(pAdditionalSetting->dwLv30StealSkillID, 1) == Proc_Continue)
				{
					XMsg(L"[StealSkill] Move to Steal skill 60 Level(Set)");
					m_eStatus = ESS_Steal_3;
				}
			}
			else
			{
				XMsg(L"[StealSkill] Skill Level 30 empty, Move to Steal skill 2(Set)");
				m_eStatus = ESS_Steal_3;
			}
		}
		else if (StealAndEquip(MAIN_STEAL_SKILL_2, 1) == Proc_Continue)
		{
			XMsg(L"[StealSkill] Move to Steal skill 60 Level");
			m_eStatus = ESS_Steal_3;
		}
		CAutoEngine::SleepEngine(2000);
	}
	break;
	case ESS_Steal_3:
	{
		XMsg(L"[StealSkill] Steal 60 Level skill");
		if (g_Character.GetCurLevel() < 60)
		{
			XMsg(L"[StealSkill] Level is lower than 60, skip stealing 60 lv Skill, Cur level:%d", g_Character.GetCurLevel());
			m_eStatus = ESS_FillSlot;
			break;
		}

		if (pAdditionalSetting->bUseSetStealSkill && pAdditionalSetting->bUseLv60StealSkill)
		{
			if (pAdditionalSetting->dwLv60StealSkillID > 0)
			{
				if (StealAndEquip(pAdditionalSetting->dwLv60StealSkillID, 2) == Proc_Continue)
				{
					XMsg(L"[StealSkill] Move to Steal skill 100 Level(Set)");
					m_eStatus = ESS_Steal_4;
				}
			}
			else
			{
				XMsg(L"[StealSkill] Skill Level 60 empty, Move to Steal skill Level 100(Set)");
				m_eStatus = ESS_Steal_4;
			}
		}
		else if (StealAndEquip(MAIN_STEAL_SKILL_3, 2) == Proc_Continue)
		{
			XMsg(L"[StealSkill] Move to Steal Skill Level 100");
			m_eStatus = ESS_Steal_4;
		}
		CAutoEngine::SleepEngine(2000);
	}
	break;
	case ESS_Steal_4:
	{
		XMsg(L"[StealSkill] Steal 100 Level skill");
		if (g_Character.GetCurLevel() < 100)
		{
			XMsg(L"[StealSkill] Level is lower than 100, skip stealing 100 lv Skill, Cur level:%d", g_Character.GetCurLevel());
			m_eStatus = ESS_FillSlot;
			break;
		}

		if (pAdditionalSetting->bUseSetStealSkill && pAdditionalSetting->bUseLv100StealSkill)
		{
			if (pAdditionalSetting->dwLv100StealSkillID > 0)
			{
				if (StealAndEquip(pAdditionalSetting->dwLv100StealSkillID, 3) == Proc_Continue)
				{
					XMsg(L"[StealSkill] Move to Finish(Set)");
					m_eStatus = ESS_FillSlot;
				}
			}
			else
			{
				XMsg(L"[StealSkill] Skill Level 100 empty, Move to Finish(Set)");
				m_eStatus = ESS_FillSlot;
			}
		}
		else if (StealAndEquip(MAIN_STEAL_SKILL_4, 3) == Proc_Continue)
		{
			XMsg(L"[StealSkill] Finish Steal skill");
			m_eStatus = ESS_FillSlot;
		}
		CAutoEngine::SleepEngine(2000);
	}
	break;
	case ESS_FillSlot:
	{
		int nLevel = 0;
		if (CheckAllSlotStealed(nLevel) == FALSE)
		{
			XMsg(L"[StealSkill] Fill unfilled slot, Level:%d", nLevel);
			FillUnfilledStealSlot(1);
			if(g_Character.GetCurLevel() >= 30)
				FillUnfilledStealSlot(30);
			if (g_Character.GetCurLevel() >= 60)
				FillUnfilledStealSlot(60);
			if (g_Character.GetCurLevel() >= 100)
				FillUnfilledStealSlot(100);
			CAutoEngine::SleepEngine(1000);
		}
		m_eStatus = ESS_Finish;
	}
	break;
	case ESS_Finish:
		if (g_Skill.IsOpenSkillMenu() == TRUE)
		{
			XMsg(L"[StealSkill] Close Skill menu");
			g_Skill.CloseSkillMenu();
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_eStatus = ESS_None;
		break;
	default:
		break;
	}
	return Proc_Return;
}

BOOL CStealSkill::CheckStealSkill()
{
	if (g_SettingInfo.GetMajor()->bStealSkill == FALSE) return TRUE;
	if (g_Character.GetCurLevel() < (int)g_SettingInfo.GetMajor()->dwStealSkillLevel) return TRUE;
	if (g_Character.GetCurJob() != e_JobType_Phantom) return TRUE;

	PAdditionalSetting pAdditionalSetting = g_SettingInfo.GetAdditional();
	if (pAdditionalSetting->bUseSetStealSkill)
	{
		if (pAdditionalSetting->bUseLv1StealSkill && pAdditionalSetting->dwLv1StealSkillID > 0 && IsExistMainSkill(pAdditionalSetting->dwLv1StealSkillID) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 30)
			return TRUE;
		if (pAdditionalSetting->bUseLv30StealSkill && pAdditionalSetting->dwLv30StealSkillID > 0 && IsExistMainSkill(pAdditionalSetting->dwLv30StealSkillID) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 60)
			return TRUE;
		if (pAdditionalSetting->bUseLv60StealSkill && pAdditionalSetting->dwLv60StealSkillID > 0 && IsExistMainSkill(pAdditionalSetting->dwLv60StealSkillID) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 100)
			return TRUE;
		if (pAdditionalSetting->bUseLv100StealSkill && pAdditionalSetting->dwLv100StealSkillID > 0 && IsExistMainSkill(pAdditionalSetting->dwLv100StealSkillID) < 0)
			return FALSE;
	}
	else
	{
		XMsg(L"[Default Steal] :%d %d %d %d", IsExistMainSkill(MAIN_STEAL_SKILL_1), IsExistMainSkill(MAIN_STEAL_SKILL_2), IsExistMainSkill(MAIN_STEAL_SKILL_3), IsExistMainSkill(MAIN_STEAL_SKILL_4));
		if (IsExistMainSkill(MAIN_STEAL_SKILL_1) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 30)
			return TRUE;
		if (IsExistMainSkill(MAIN_STEAL_SKILL_2) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 60)
			return TRUE;
		if (IsExistMainSkill(MAIN_STEAL_SKILL_3) < 0)
			return FALSE;
		if (g_Character.GetCurLevel() < 100)
			return TRUE;
		if (IsExistMainSkill(MAIN_STEAL_SKILL_4) < 0)
			return FALSE;
	}
	return TRUE;
}

UINT_PTR CStealSkill::GetSkillLayerList(int nSlotIdx)
{
	UINT_PTR dwSlotList = 0;

	UINT_PTR dwStealSkill = GetStealSkill();
	if (dwStealSkill)
	{
		UINT_PTR dwStealSkillList = __QWORD(dwStealSkill + 0x10);	// public Dictionary<int, StealSkill.LayerInfo> StealSkillDic;
		int nLayerCount = Dictionary_Get_Count(dwStealSkillList);
		if (nSlotIdx < nLayerCount)
		{
			UINT_PTR dwStealLayerInfo = Dictionary_Get_Item(dwStealSkillList, nSlotIdx);
			if (dwStealLayerInfo)
				dwSlotList = __QWORD(dwStealLayerInfo + 0x28);	// public List<Skill.BinaryFlyweight> subFlyweightList;
		}
	}

	return dwSlotList;
}

int g_arySkillLayerSlotCount[] = { 4, 4, 3, 2 };
int g_arySkillSlotLevel[] = {1, 30, 60, 100};
BOOL CStealSkill::CheckAllSlotStealed(int &nLevel)
{
	if (g_SettingInfo.GetMajor()->bStealSkill == FALSE || g_Character.GetCurLevel() < (int)g_SettingInfo.GetMajor()->dwStealSkillLevel)
		return TRUE;
	int nFilledCnt = 0;

	int nSkillMaxLevel = g_Character.GetCurSkillGrade() + 1;
	for (int i = 0; i < nSkillMaxLevel; i++)
	{
		UINT_PTR dwSubList = GetSkillLayerList(i);
		if (dwSubList == 0 || List_Get_Count(dwSubList) != g_arySkillLayerSlotCount[i])
		{
			if(dwSubList)
				XMsg(L"Steal Skill Slot Status, Level[%d], Status[%d/%d]", g_arySkillSlotLevel[i], List_Get_Count(dwSubList), g_arySkillLayerSlotCount[i]);
			else
				XMsg(L"Steal Skill Slot Status, Level[%d], StealList Ptr is Zero", g_arySkillSlotLevel[i]);

			nLevel = g_arySkillSlotLevel[i];
			break;
		}
		nFilledCnt++;
	}

	if (nFilledCnt == 4)
		return TRUE;

	return FALSE;
}

void CStealSkill::FillUnfilledStealSlot(int nLevel)
{
	DWORD aryEquipedSkill[30] = { 0, };
	int nEquipedCnt = 0;

	int nSkillCount = GetStealableSkillCountByLv(nLevel);
	XMsg(L"[StealSkill] Stealable Skill count, Level=> %d, Count=> %d", nLevel, nSkillCount);
	srand(GetTickCount());

	int nSlotLayerIdx = 0;
	while (g_arySkillSlotLevel[nSlotLayerIdx] != nLevel)
		nSlotLayerIdx++;

	UINT_PTR dwSubList = GetSkillLayerList(nSlotLayerIdx);
	int nFillCount = 0;
	if (dwSubList != 0)
		nFillCount = g_arySkillLayerSlotCount[nSlotLayerIdx] - List_Get_Count(dwSubList);
	else
		nFillCount = g_arySkillLayerSlotCount[nSlotLayerIdx];
	XMsg(L"[StealSkill] Fill Slot count, Level=> %d, Idx:%d, Count=> %d", nLevel, nSlotLayerIdx, nFillCount);

	int nFilled = 0;
	while (TRUE)
	{
		if (nFillCount == 0 || nFilled >= nFillCount)
			break;
		int nSkillIdx = rand() % nSkillCount;
		int nIdx = -1;
		for (int i = 0; i < sizeof(g_aryStealableSkills) / sizeof(_stSkillData); i++)
		{
			if (g_aryStealableSkills[i].nLearnLevel != nLevel) continue;
			nIdx++;
			if (IsExistStealSkill(g_aryStealableSkills[i].dwId)) continue;
			
			BOOL bEquiped = FALSE;
			for (int jj = 0; jj < nEquipedCnt; jj++)
			{
				if (aryEquipedSkill[jj] == g_aryStealableSkills[i].dwId)
				{
					bEquiped = TRUE;
					break;
				}
			}
			if(bEquiped == TRUE) continue;

			if (nIdx >= nSkillIdx)
			{
				SetSteal(g_aryStealableSkills[i].dwId);
				aryEquipedSkill[nEquipedCnt++] = g_aryStealableSkills[i].dwId;
				nFilled++;
				break;
			}
		}
	}
}

void CStealSkill::DoOnce()
{
	if (CheckStealSkill()) return;
	XMsg(L"[Steal Skill] ------------------STEAL Skill---------------");
	RemoveAllStealSkill();
	StealAndEquipOnce(MAIN_STEAL_SKILL_1, 0);
	StealAndEquipOnce(MAIN_STEAL_SKILL_2, 1);
	StealAndEquipOnce(MAIN_STEAL_SKILL_3, 2);
	StealAndEquipOnce(MAIN_STEAL_SKILL_4, 3);
}

void CStealSkill::SetSteal(DWORD dwSkillIndex)
{
	if (!dwSkillIndex) return;
	XMsg(L"SetSteal[0x%X]", dwSkillIndex);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_STEALSKILL_STEAL__SEND), dwSkillIndex);
}

void CStealSkill::UnSteal(DWORD dwSkillIndex)
{
	if (!dwSkillIndex) return;
	XMsg(L"UnSteal[0x%X]", dwSkillIndex);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_STEALSKILL_UNSTEAL__SEND), dwSkillIndex);
}

void CStealSkill::SetMainStealSkill(DWORD dwSkillIndex, DWORD dwLayerIndex)
{
	if (!dwSkillIndex || dwLayerIndex > 3) return;
	XMsg(L"SetMainStealSkill[0x%X][%d]", dwSkillIndex, dwLayerIndex);
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_STEALSKILL_SETMAIN__SEND), dwSkillIndex, dwLayerIndex);
}
void CStealSkill::UnSetMainStealSkill(DWORD dwLayerIndex)
{
	if (dwLayerIndex > 3) return;
	XMsg(L"UnSetMainStealSkill[0x%X]", dwLayerIndex);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_STEALSKILL_UNSETMAIN__SEND), dwLayerIndex);
}

UINT_PTR CStealSkill::GetStealSkill()
{
	UINT_PTR dwStealSkill = 0;
	UINT_PTR dwProperty = GetEntityUserProperty();
	if (dwProperty)
	{
		dwStealSkill = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY__GET_STEALSKILL), dwProperty);
	}
	return dwStealSkill;
}

BOOL CStealSkill::IsExistStealSkill(DWORD dwSkillIndex)
{
	UINT_PTR dwStealSkill = GetStealSkill();
	if (dwStealSkill)
	{
		return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_STEALSKILL_ISEXIST_SKILL), dwStealSkill, dwSkillIndex) & 0xFF;
	}
	return FALSE;
}

int CStealSkill::IsExistMainSkill(DWORD dwSkillIndex)
{
	UINT_PTR dwStealSkill = GetStealSkill();
	if (dwStealSkill)
	{
		return (int)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_STEALSKILL_ISEXIST_MAINSKILL), dwStealSkill, dwSkillIndex);
	}
	return -1;
}

DWORD CStealSkill::GetMainSkill(DWORD dwLayerIndex)
{
	UINT_PTR dwStealSkill = GetStealSkill();
	if (dwStealSkill)
	{
		UINT_PTR dwBinaryFlyweight = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_STEALSKILL_GET_MAINSKILL), dwStealSkill, dwLayerIndex);
		if (dwBinaryFlyweight)
		{
			SkillInfo* pInfo = g_Skill.FindSkillInfoWithPtr(dwBinaryFlyweight);
			if (pInfo) return pInfo->dwId;
		}
	}
	return 0;
}

void CStealSkill::RemoveAllStealSkill()
{
	XMsg(L"RemoveAllStealSkill");
	UnSetMainStealSkill(0);
	UnSetMainStealSkill(1);
	UnSetMainStealSkill(2);
	UnSetMainStealSkill(3);

	int nCount = sizeof(g_aryStealableSkills) / sizeof(_stSkillData);
	for (int i = 0; i < nCount; i++)
	{
		_stSkillData* pData = &g_aryStealableSkills[i];
		DWORD dwId = pData->dwId;
		BOOL bExist = FALSE;
		XMsg(L"[StealSkill] Check IsExist Steal Skill (%s)[%X]", pData->szSkillName, dwId);
		bExist = IsExistStealSkill(dwId);
		XMsg(L"[StealSkill] Check IsExist Steal Skill Result:%d", bExist);

		if (bExist)
		{
			XMsg(L"[StealSkill] Cancel Stealed Skill [%X]", dwId);
			UnSteal(dwId);
			XMsg(L"[StealSkill] Cancel Stealed Skill Success");
		}
		else
		{
		//	XMsg(L"Not IsExistStealSkill[0x%X]", dwId);
		}
	}
	
	XMsg(L"RemoveAllStealSkill[%d]", nCount);
}

int CStealSkill::GetStealableSkillCountByLv(int nLevel)
{
	int nCount = 0;
	int nAllCount = sizeof(g_aryStealableSkills) / sizeof(_stSkillData);
	for (int i = 0; i < nAllCount; i++)
	{
		if (g_aryStealableSkills[i].nLearnLevel == nLevel)
			nCount++;
	}

	return nCount;
}