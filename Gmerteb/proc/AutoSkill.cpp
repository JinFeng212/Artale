#include "stdafx.h"
#include <stdlib.h>
#include "AutoSkill.h"
#include "SettingInfo.h"
#include "AutoHunt.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/Skill.h"
#include "../core/pet.h"
#include "../core/Inven.h"
#include "../AutoEngine.h"
#include "../core/core.h"
#include "../data/data.h"
#include "../ComUIManager.h"

#define LD_STOP_SKILL_INTERVAL	2000

CAutoSkill g_AutoSkill;

CAutoSkill::CAutoSkill()
{
	memset(m_aryUseSkillTime, 0, sizeof(m_aryUseSkillTime));
	memset(m_aryStopSkillTime, 0, sizeof(m_aryStopSkillTime));

	memset(m_aryAttackSkillCoolState, 0, sizeof(m_aryAttackSkillCoolState));
	memset(m_aryCoolReleaseTime, 0, sizeof(m_aryCoolReleaseTime));

	m_nRecomStatus = EMUS_Check;
	m_bIsRecommendedSkillSet = FALSE;
}

CAutoSkill::~CAutoSkill()
{
}

BOOL CAutoSkill::OnProc()
{
	BOOL bRet = Proc_Continue;

	if (IsDirectMoving() == FALSE)
	{
		if (g_nHuntStatus != e_HuntStatus_Quest || IsRide() == FALSE)
		{
			bRet = OnFeverProc();
			if (bRet == Proc_Return)
				return bRet;

			bRet = OnAutoBuffProc();
			if (bRet == Proc_Return)
				return bRet;

			bRet = OnItemBuffProc();
			if (bRet == Proc_Return)
				return bRet;
		}
	}

	return bRet;
}

BOOL CAutoSkill::OnAutoBuffProc()
{
	// Commented for debug
	if (IsNoHuntState())
		return Proc_Continue;

	BOOL bRet = Proc_Continue;
	SkillInfo* pSkillInfo = NULL;

	if (g_Character.GetCurJob() == e_JobType_Kinesis && g_Character.GetCurLevel() >= 100)
	{
		pSkillInfo = g_Skill.GetSkillInfo(L"終極技 - B.P.M");
		if (pSkillInfo && g_Skill.IsUsedBuffEx(pSkillInfo) == FALSE && g_Skill.IsCoolTimeProgress(pSkillInfo) == FALSE)
		{
			if (g_Skill.UseSkill(pSkillInfo) != 0)
			{
				//XMsg(L"[AutoBuff] Use Buff skill (%s)", szAnsiName);
				return Proc_Return;
			}
		}
	}

	if (g_SettingInfo.GetHunt()->bAutoBuff == 1)
	{
		if (g_Pet.IsMountBuffSkillExist() == FALSE)
		{
			for (int dwIndex = 0; dwIndex < g_Skill.GetSkillCount(); dwIndex++)
			{
				pSkillInfo = g_Skill.GetSkillInfo(dwIndex);
				if (pSkillInfo != NULL && pSkillInfo->IsBuff() == TRUE)
				{
					//XMsg(L"[AutoBuff] Current use buffSkill (%s) Using:%d CoolTime:%d", szAnsiName, g_Skill.IsUsedBuff(pSkillInfo), g_Skill.IsCoolTimeProgress(pSkillInfo));
					if (g_Skill.IsUsedBuffEx(pSkillInfo) == FALSE && g_Skill.IsCoolTimeProgress(pSkillInfo) == FALSE)
					{
						if (wcscmp(pSkillInfo->szEnName, L"Skill_BowMaster_QuiverCartridge"))	// 이 버프스킬은 사용해도 버프목록에 추가가 되지 않으므로 무한사용한다
						{
							if (g_Skill.UseSkill(pSkillInfo) != 0)
							{
								XMsg(L"[AutoBuff] Use Buff skill (%s)", pSkillInfo->szEnName);
								bRet = Proc_Return;
								break;
							}
						}
					}
				}
			}
		}
		else
		{
			for (int i = 0; i < GD_BUFF_SKILL_COUNT + GD_BUFF_EX_SKILL_COUNT; i++)
			{
				PBuffSkillSetting pBuffSkillSetting = NULL;
				if (i < GD_BUFF_SKILL_COUNT)
					pBuffSkillSetting = &g_SettingInfo.GetHunt()->aryBuffSkill[i];
				else
					pBuffSkillSetting = &g_SettingInfo.GetAdditional()->aryBuffExSkill[i - GD_BUFF_SKILL_COUNT];
				if (pBuffSkillSetting->bUseBuff == 1)
				{
					pSkillInfo = g_Skill.IsLearnedSkill(pBuffSkillSetting->szBuffName);

					if (pSkillInfo != NULL && g_Skill.IsUsedBuffEx(pSkillInfo) == FALSE && g_Skill.IsCoolTimeProgress(pSkillInfo) == FALSE)
					{
						XMsg(L"[Auto Buff] Use Buff [%d]", i + 1);

						if (wcscmp(pSkillInfo->szEnName, L"Skill_BowMaster_QuiverCartridge"))	// 이 버프스킬은 사용해도 버프목록에 추가가 되지 않으므로 무한사용한다
						{
							XMsg(L"[AutoBuff2] Use Buff skill (%s)", pSkillInfo->szEnName);
							if (g_Skill.UseSkill(pSkillInfo) != 0)
							{
								bRet = Proc_Return;
								break;
							}
						}
					}
				}
			}
		}
	}

	if (bRet == Proc_Return)
	{
		CAutoEngine::SleepEngine(2000);
	}

	return bRet;
}

BOOL CAutoSkill::OnFeverProc()
{
	BOOL bRet = Proc_Continue;

	if (g_SettingInfo.GetMajor()->bAutoFever == 1)
	{
		if (g_Skill.IsFullFeverBuff() == TRUE)
		{
			//XMsg(L"[Auto Fever] Active Fever Buff. Use.");
			g_Skill.UseFeverBuff();
			bRet = Proc_Return;
		}
	}

	if (bRet == Proc_Return)
	{
		CAutoEngine::SleepEngine(1000);
	}

	return bRet;
}

BOOL CAutoSkill::OnItemBuffProc()
{
	BOOL bRet = Proc_Continue;

	DWORD dwItemCount = g_SettingInfo.GetItem()->dwBuffItemCount;
	QWORD dwItemNo = 0;
	WCHAR* p2 = NULL;
// 	PItemInfo pMesoDiscountTicketInfo = g_InvenInfo.GetMesoDiscountTicket();
// 	if (pMesoDiscountTicketInfo)
// 	{
// 		SC_Unicode16ToUtf8(pMesoDiscountTicketInfo->szEnName, szTicketName);
// 		XMsg(L"[Meso ticket] Use meso Discount ticket [%lld][%s]", pMesoDiscountTicketInfo->dwNo, szTicketName);
// 		g_InvenInfo.UseTicketSend(pMesoTicketInfo->dwNo);
// 		return Proc_Return;
// 	}

	for (DWORD dwIndex = 0; dwIndex < dwItemCount; dwIndex++)
	{
		WCHAR* szItemName = g_SettingInfo.GetItem()->aryBuffItemNames[dwIndex];
		dwItemNo = g_InvenInfo.GetItemNo(szItemName);

		PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByItemNo(dwItemNo);
		if (dwItemNo && pItemInfo)
		{
			WCHAR* szBuffPotion = wcsstr(pItemInfo->szEnName, GD_STR_BUFFPOTION_PREFIX);
			if(szBuffPotion == NULL)
				szBuffPotion = wcsstr(pItemInfo->szEnName, GD_STR_BUFFPOTION_PREFIX2);
			if (szBuffPotion != NULL)
			{
				szBuffPotion += wcslen(GD_STR_BUFFPOTION_PREFIX);
				if (g_Skill.IsUsedBuff(szBuffPotion) == FALSE || wcsstr(szItemName, (WCHAR*)L"炒豬肉") != NULL)
				{
					XMsg(L"[BuffPotion] ------------------UseBuffPotion <%s>", szBuffPotion);
					g_InvenInfo.UseBuffItem(dwItemNo);
					bRet = Proc_Return;
					break;
				}
			}
		}
	}

	return bRet;
}

void CAutoSkill::RefreshAttackSkillState()
{
	PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
	PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();
	for (int i = 0; i < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		PAttackSkillSetting pSkill = NULL;
		if (i < GD_ATTACK_SKILL_COUNT)
			pSkill = &pHuntSetting->aryAttackSkill[i];
		else
			pSkill = &pAddSetting->aryAttackExSkill[i - GD_ATTACK_SKILL_COUNT];

		PSkillInfo pSkillInfo = g_Skill.IsLearnedSkill(pSkill->szSkillName);
		if (pSkillInfo)
		{
			if (m_aryCoolReleaseTime[i] == 0 || (m_aryAttackSkillCoolState[i] == 1 && g_Skill.IsCoolTimeProgress(pSkillInfo) == 0))
				m_aryCoolReleaseTime[i] = GetTickCount64();
		}
		m_aryAttackSkillCoolState[i] = g_Skill.IsCoolTimeProgress(pSkillInfo);
	}
}

BOOL IsInSkill(PSkillInfo pSkillInfo)
{
	BOOL bIsInSkill = FALSE;
#if 1
	if(g_Skill.GetCurrentSkillBinaryFlyweight() == pSkillInfo->dwPtr)
		bIsInSkill = TRUE;
#else
	DWORD bIsInSkill = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_CHECK_IN_SKILL), pSkillInfo->dwPtr);
	if (wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_JaguarSoul") == 0 
		|| wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_SonicRoar") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Evan_DragonDive") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Evan_MagicDebris") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Evan_ThunderCircle") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Evan_EarthCircle") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Evan_DragonBreath") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_Swipe") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_WildHunter_WildLure") == 0
		|| wcscmp(pSkillInfo->szEnName, L"Skill_Pathfinder_GlyphofImpalement") == 0)
		bIsInSkill = FALSE;
#endif

	return bIsInSkill;
}

BOOL CAutoSkill::IsAllSkillFinished(int nIdx)
{
	BOOL bFinished = TRUE;

	PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
	PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();
	for (int i = 0; i < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		PAttackSkillSetting pSkill = NULL;
		if (i < GD_ATTACK_SKILL_COUNT)
			pSkill = &pHuntSetting->aryAttackSkill[i];
		else
			pSkill = &pAddSetting->aryAttackExSkill[i - GD_ATTACK_SKILL_COUNT];

		if(pSkill->bUseSkill == FALSE) continue;
		PSkillInfo pSkillInfo = g_Skill.GetSkillInfo(pSkill->szSkillName);
		if(pSkillInfo == NULL) continue;
		DWORD dwCheckInSkill = IsInSkill(pSkillInfo);
		if (dwCheckInSkill)
		{
			m_aryUseSkillTime[i] = GetTickCount64();
			bFinished = FALSE;
			break;
		}
		DWORD dwInterval = pSkill->dwSkillInterval;
		if ((GetTickCount64() - m_aryUseSkillTime[i]) < dwInterval)
		{
			XMsg(L"[ContinuousSkill] Skill is not finised yet [%d]", i);
			bFinished = FALSE;
			break;
		}
	}
	return bFinished;
}

BOOL CAutoSkill::UseAttackSkill(BOOL bNoConditionSlot/*=FALSE*/)
{
	BOOL bRet = Proc_Continue;

	// Commented for debug
	if (IsNoHuntState())
		return Proc_Continue;

	if (g_SettingInfo.GetAdditional()->bUseContinuousSkillLimit)
	{
		static DWORD dwSkillUseInterval = 0;
		if (dwSkillUseInterval == 0)
		{
			int nMin = g_SettingInfo.GetAdditional()->dwContinuosSkillUseMin;
			int nMax = g_SettingInfo.GetAdditional()->dwContinuosSkillUseMax;
			if (nMin >= nMax)
			{
				nMax = 10;
				nMin = 5;
			}
			dwSkillUseInterval = nMin + rand() % (nMax - nMin);
			XMsg(L"[ContiuousSkill Check] Use skill Inerval:%d", dwSkillUseInterval);
		}

		static DWORD dwPrevSkillId = 0;
		static UINT_PTR dwStartTime = 0;
		DWORD dwCurSkillID = 0;

		PSkillInfo pCurSkill = g_Skill.GetCurrentUseSkillInfo();
		if (pCurSkill)
			dwCurSkillID = pCurSkill->dwId;

		if (dwCurSkillID == 0)
		{
			XMsg(L"[ContiuousSkill Check] No Skill Using state");
			dwPrevSkillId = 0;
			dwStartTime = 0;
			dwSkillUseInterval = 0;
		}
		else
		{
			if (dwPrevSkillId != dwCurSkillID)
			{
				XMsg(L"[ContiuousSkill Check] Skill use started");
				dwStartTime = GetTickCount64();
				dwPrevSkillId = dwCurSkillID;
			}
		}

		if (dwStartTime > 0 && GetTickCount64() - dwStartTime >= dwSkillUseInterval * 1000)
		{
			XMsg(L"[ContiuousSkill Check] Stop current skill");
			g_Skill.StopPreviousSkill();
		}
	}
#if 0
	if (g_SettingInfo.GetMajor()->bUseMagicalMove && 
		g_SettingInfo.GetMajor()->bMagicalMoveOnlyUpDown == FALSE && 
		g_Character.GetCurJob() == e_JobType_Marksman)
	{
		BOOL bUseSkill = FALSE;

		BOOL bNotUsable = FALSE;
		static int nSkillIdx = 0;
		do
		{
			PSkillInfo pSkill1 = g_Skill.GetSkillInfo(GD_STR_MARKSMAN_SKILL_1);
			/*if (nSkillIdx == 0)
			{*/
				if (pSkill1/* && g_Skill.IsUseableSkill(pSkill1) == TRUE*/)
				{
					XMsg(L"[MarksMan] Use first fixed Skill");
					g_Skill.UseSkill(pSkill1, TRUE);
					bUseSkill = TRUE;
					//break;
				}
				else
				{
					XMsg(L"[MarksMan] First fixed Skill not usable!!!");
					bNotUsable = TRUE;
				}
			/*}*/

			PSkillInfo pSkill2 = g_Skill.GetSkillInfo(GD_STR_MARKSMAN_SKILL_2);
			/*if (bNotUsable || nSkillIdx == 1)
			{*/
				if (pSkill2/* && g_Skill.IsUseableSkill(pSkill2) == TRUE*/)
				{
					XMsg(L"[MarksMan] Use second fixed Skill");
					bUseSkill = TRUE;
					g_Skill.UseSkill(pSkill2, TRUE);
					//break;
				}
				else
				{
					XMsg(L"[MarksMan] Second fixed Skill not usable!!!");
					bNotUsable = TRUE;
				}
			/*}*/

			PSkillInfo pSkill3 = g_Skill.GetSkillInfo(GD_STR_MARKSMAN_SKILL_3);
			if (pSkill3/* && g_Skill.IsUseableSkill(pSkill3) == TRUE*/)
			{
				XMsg(L"[MarksMan] Use third fixed Skill");
				bUseSkill = TRUE;
				g_Skill.UseSkill(pSkill3, TRUE);
			}
		} while (FALSE);
		
		nSkillIdx++;
		if (nSkillIdx >= 3)
			nSkillIdx = 0;

		return Proc_Return;
	}
#endif

	srand(GetTickCount());
	static UINT_PTR s_dwSkillWaitTime = 0;
	static UINT_PTR s_dwLastSkillUseTime = 0;
	if (bNoConditionSlot || (g_SettingInfo.GetHunt()->bUseEquipedSkill && (int)g_Character.GetCurLevel() > (int)g_SettingInfo.GetHunt()->dwUseEquipedSkillLevel))
	{
#if 1
		if (GetTickCount64() - s_dwLastSkillUseTime > s_dwSkillWaitTime && g_AutoSkill.UseRandomSlotSkill() == Proc_Return)
		{
			int nSleepTime = 500;
			if (bNoConditionSlot)
			{
				nSleepTime = 800 + rand() % 400;
			}
			else
			{
				int nDist = g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeTo - g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeFrom;
				if (nDist > 0)
					nSleepTime = g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeFrom + (rand() % nDist);
				DEBUG_PRINT(nSleepTime);

				if (nSleepTime < 500)
					nSleepTime = 500;
			}
			//CAutoEngine::SleepEngine(nSleepTime);
			s_dwLastSkillUseTime = GetTickCount64();
			s_dwSkillWaitTime = nSleepTime;
			return Proc_Return;
		}
#else
		if (g_AutoSkill.UseAttackSkillInSlot() == Proc_Return)
		{
			int nSleepTime = 500;
			int nDist = g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeTo - g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeFrom;
			if (nDist > 0)
				nSleepTime = g_SettingInfo.GetHunt()->dwUseEquipedSkillCoolTimeFrom + (rand() % nDist);
			DEBUG_PRINT(nSleepTime);

			if (nSleepTime < 500)
				nSleepTime = 500;
			CAutoEngine::SleepEngine(nSleepTime);
			return Proc_Return;
		}
#endif
	}
	else
	{
		SkillInfo* pSkillInfo = NULL;
		int dwCurGrade = g_Character.GetCurSkillGrade();
		AttackSkillSetting* aryAttackSkill = g_SettingInfo.GetHunt()->aryAttackSkill;
		int nCount = 0;
		static int nIndex = 0;


		PHuntSetting pHuntSetting = g_SettingInfo.GetHunt();
		PAdditionalSetting pAddSetting = g_SettingInfo.GetAdditional();

		while (nCount < GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT)
		{
			if (nIndex >= GD_ATTACK_SKILL_COUNT + GD_ATTACK_EX_SKILL_COUNT)
				nIndex = 0;

			PAttackSkillSetting pSkill = NULL;
			if (nIndex < GD_ATTACK_SKILL_COUNT)
				pSkill = &pHuntSetting->aryAttackSkill[nIndex];
			else
				pSkill = &pAddSetting->aryAttackExSkill[nIndex - GD_ATTACK_SKILL_COUNT];

			if (pSkill->bUseSkill == 1)
			{
				//if (IsAllSkillFinished(nIndex) == TRUE)
				if(g_Skill.GetCurrentSkillBinaryFlyweight() == 0)
				{
					pSkillInfo = g_Skill.IsLearnedSkill(pSkill->szSkillName);
					if (pSkillInfo != NULL && /*m_aryCoolReleaseTime[nIndex] > 0 && GetTickCount64() - m_aryCoolReleaseTime[nIndex] > 2000 && */
						(pSkill->bUseLevel == 0 || (int)pSkillInfo->dwGrade >= dwCurGrade))
					{
						if (g_Skill.IsUseableSkill(pSkillInfo) == TRUE && GetTickCount64() - m_aryUseSkillTime[nIndex] >= pSkill->dwSkillInterval)
						{
							XMsg(L"[Auto Attack Skill] Use attack skill(%s)(%s)", pSkillInfo->szKrName, pSkillInfo->szEnName);
							if (g_Skill.IsContinueUseSkill(pSkillInfo))
							{
								if (g_Skill.UseSkillSlotHandler(pSkillInfo))
								{
									XMsg(L"[Slot Attack] Use Slot Attack Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);
									m_aryUseSkillTime[nIndex] = GetTickCount64();
									bRet = Proc_Return;
								}
							}
							else
							{
								if (g_Skill.UseSkill(pSkillInfo) != 0)
								{
									m_aryUseSkillTime[nIndex] = GetTickCount64();
									bRet = Proc_Return;
								}
							}
						}
					}
				}
			}
			nCount++;
			nIndex++;

			if (bRet == Proc_Return)
				break;
		}
	}

	return bRet;
}

BOOL CAutoSkill::UseAttackSkillInSlot()
{
	// Commented for debug
	if (IsNoHuntState())
		return Proc_Continue;

	BOOL bRet = Proc_Continue;

	int nSlotCount = g_Skill.GetSkillSlotCount();
	if (nSlotCount == 0)
	{
		XMsg(L"[UseRandomSlotSkill] No any registered skill slot");
		return Proc_Continue;
	}

	int nTryCnt = 0;
	while (nTryCnt < 100)
	{
		int nIndex = rand() % nSlotCount;
		PSkillInfo pSkillInfo = g_Skill.GetSkillInfoBySlotIdx(nIndex);
		if (pSkillInfo && pSkillInfo->IsActive()/* && wcsstr_16_32(pSkillInfo->szEnName, (WCHAR*)L"Skill_Preset_") == NULL*/)
		{
			//XMsg(L"[Slot Attack] Random Active Skill Slot Index <%d>", nIndex);
			if (g_Skill.IsUseableSkill(pSkillInfo) == TRUE)
			{
				if (g_Skill.UseSkillSlotHandler(pSkillInfo))
				{
					XMsg(L"[Slot Attack] Use Slot Attack Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);
					bRet = Proc_Return;
					break;
				}
			}
		}
		nTryCnt++;
	}

	return bRet;
}

BOOL CAutoSkill::IsAllSlotSkillFinished()
{
	BOOL bSkillFinished = TRUE;

	for (int i = 0; i < g_Skill.GetSkillSlotCount(); i++)
	{
		PSkillInfo pSkillInfo = g_Skill.GetSkillInfoBySlotIdx(i);
		if(pSkillInfo == NULL) continue;
#if 0
		if (g_Skill.IsContinueUseSkill(pSkillInfo) && m_aryUseSkillTime[i] > 0)
		{
			if (GetTickCount64() - m_aryUseSkillTime[i] < 20 * 1000)
			{
#else
		BOOL bIsInSkill = IsInSkill(pSkillInfo);
#endif
		if(bIsInSkill)
		{
			XMsg(L"[Continuous Skill] Skill [%s][%s] not finished yet", pSkillInfo->szKrName, pSkillInfo->szEnName);
			bSkillFinished = FALSE;
			break;
		}
	}

	return bSkillFinished;
}

BOOL CAutoSkill::UseRandomSlotSkill()
{
	// Commented for debug
	if (IsNoHuntState())
		return Proc_Continue;

	BOOL bRet = Proc_Continue;
	
	int nSlotCount = g_Skill.GetSkillSlotCount();
	if (nSlotCount == 0)
	{
		XMsg(L"[UseRandomSlotSkill] No any registered skill slot");
		return Proc_Continue;
	}

	if (IsAllSlotSkillFinished() == FALSE)
	{
		return Proc_Continue;
	}

	int nTryCnt = 0;
	while (nTryCnt < 100)
	{
		int nIndex = rand() % nSlotCount;
		PSkillInfo pSkillInfo = g_Skill.GetSkillInfoBySlotIdx(nIndex);
		//DEBUG_PRINT(pSkillInfo);
		if (pSkillInfo && pSkillInfo->IsActive()/* && wcsstr_16_32(pSkillInfo->szEnName, (WCHAR*)L"Skill_Preset_") == NULL*/)
		{
			XMsg(L"[Slot Attack] Random Active Skill Slot Index <%d>", nIndex);
			XMsg(L"[Slot Attack] Try to use Slot Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);

			if (g_Skill.IsUseableSkill(pSkillInfo) == TRUE)
			{
				XMsg(L"[Slot Attack] Usable skill");
				if (g_Skill.IsContinueUseSkill(pSkillInfo))
				{
					if (g_Skill.UseSkillSlotHandler(pSkillInfo))
					{
						m_aryUseSkillTime[nIndex] = GetTickCount64();
						bRet = Proc_Return;
						break;
					}
				}
				else
				{
					if (g_Skill.UseSkill(pSkillInfo) != 0)
					{
						XMsg(L"[Slot Attack] Use Slot Attack Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);
						m_aryUseSkillTime[nIndex] = GetTickCount64();
						bRet = Proc_Return;
						break;
					}
				}
			}
		}
		nTryCnt++;
	}

	return bRet;
}


BOOL CAutoSkill::UseRandomSlotSkillInEpisodeDG()
{
	BOOL bRet = Proc_Continue;

	int nSlotCount = g_Skill.GetSkillSlotCount();
	XMsg(L"[EpiSkill]==========0============(%d)", nSlotCount);
	if (nSlotCount == 0)
	{
		XMsg(L"[UseRandomSlotSkillInEpisodeDG] No any registered skill slot");
		return Proc_Continue;
	}
	XMsg(L"[EpiSkill]==========1============");
	static UINT_PTR s_dwPrevSikilUseTime = 0;
	static DWORD s_dwSkillUseInterval = 1200;
	if (s_dwPrevSikilUseTime > 0 && GetTickCount64() - s_dwPrevSikilUseTime < s_dwSkillUseInterval)
	{
		return Proc_Continue;
	}
	XMsg(L"[EpiSkill]==========2============");

	if (IsAllSlotSkillFinished() == FALSE)
		return Proc_Continue;
	XMsg(L"[EpiSkill]==========3============");

	int nTryCnt = 0;
	while (nTryCnt < 100)
	{
		int nIndex = rand() % nSlotCount;
		PSkillInfo pSkillInfo = g_Skill.GetSkillInfoBySlotIdx(nIndex);
		XMsg(L"[EpiSkill]==========4============");
		if (pSkillInfo && pSkillInfo->IsActive()/* && wcsstr(pSkillInfo->szEnName, L"Skill_Preset_") == NULL*/)
		{
			XMsg(L"[Slot Attack] Random Active Skill Slot Index <%d>", nIndex);
			XMsg(L"[Slot Attack] Try to use Slot Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);

			if (g_Skill.IsUseableSkill(pSkillInfo) == TRUE)
			{
				XMsg(L"[Slot Attack] Usable skill");
				if (g_Skill.IsContinueUseSkill(pSkillInfo))
				{
					if (g_Skill.UseSkillSlotHandler(pSkillInfo))
					{
						s_dwPrevSikilUseTime = GetTickCount64();
						s_dwSkillUseInterval = 900;
					}
				}
				else
				{
					if (g_Skill.UseSkill(pSkillInfo) != 0)
					{
						XMsg(L"[Slot Attack] Use Slot Attack Skill, EnName: %s, KrName: %s", pSkillInfo->szEnName, pSkillInfo->szKrName);
						s_dwPrevSikilUseTime = GetTickCount64();
						s_dwSkillUseInterval = 1000;
						bRet = Proc_Return;
						break;
					}
				}
			}
		}
		nTryCnt++;
	}

	return bRet;
}

BOOL CAutoSkill::MountSiaSkillProc()
{
	static BOOL s_bSetStella = FALSE;
	if (s_bSetStella == FALSE)
	{
		s_bSetStella = TRUE;
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_SET_STELLA), 0x12BD9);
		return Proc_Return;
	}

	PSkillInfo pBoomSkill = g_Skill.GetSkillInfo(L"Skill_Sia_Boom");
	if (pBoomSkill == NULL)
		return Proc_Continue;
	PSkillInfo pRaySkill = g_Skill.GetSkillInfo(L"Skill_Sia_Ray");
	if (pRaySkill == NULL)
		return Proc_Continue;
	PSkillInfo pFallSkill = g_Skill.GetSkillInfo(L"Skill_Sia_Fall");
	if (pFallSkill == NULL)
		return Proc_Continue;
	PSkillInfo pLinkSkill = g_Skill.GetSkillInfo(L"Skill_Sia_Link");
	if (pLinkSkill == NULL)
		return Proc_Continue;

	/*for (int i = 0; i < 4; i++)
	{
		if (i == 2)
		{
			if (g_Skill.GetPresetSkillPtr(i) == pRaySkill->dwPtr) continue;
		}
		else
		{
			if (g_Skill.GetPresetSkillPtr(i) == pBoomSkill->dwPtr) continue;
		}

		for (int j = 0; j < 4; j++)
		{
			DWORD dwSkillPtr = g_Skill.GetPresetSkill(i, j);
			if (dwSkillPtr)
			{
				XMsg(L"[SiaSkill] Unset Preset Skill(%d,%d)", i, j);
				g_Skill.UnsetPresetSkill(i, j);
				return Proc_Continue;
			}
		}
	}*/

	for (int j = 0; j < 4; j++)
	{
		UINT_PTR dwSkillPtr = g_Skill.GetPresetSkill(0, j);
		if (dwSkillPtr != pBoomSkill->dwPtr)
		{
			_SendLog(L"[施亞] 設定自訂(0,%d)", j);
			g_Skill.SetPresetSkill(0, j, pBoomSkill->dwId);
			return Proc_Return;
		}
	}

	if (g_Skill.GetPresetSkill(1, 3) != pFallSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(1,3)");
		g_Skill.SetPresetSkill(1, 3, pFallSkill->dwId);
		return Proc_Return;
	}
	for (int i = 0; i < 3; i++)
	{
		UINT_PTR dwSkillPtr = g_Skill.GetPresetSkill(1, i);
		if (dwSkillPtr != pBoomSkill->dwPtr)
		{
			XMsg(L"[施亞] 設定自訂(%d)(%d)", 1, i);
			g_Skill.SetPresetSkill(1, i, pBoomSkill->dwId);
			return Proc_Return;
		}
	}


	if (g_Skill.GetPresetSkill(2, 2) != pBoomSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(%d)(%d)", 2, 2);
		g_Skill.SetPresetSkill(2, 2, pBoomSkill->dwId);
		return Proc_Return;
	}
	if (g_Skill.GetPresetSkill(2, 3) != pFallSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(2,3)");
		g_Skill.SetPresetSkill(2, 3, pFallSkill->dwId);
		return Proc_Return;
	}
	for (int i = 0; i < 2; i++)
	{
		UINT_PTR dwSkillPtr = g_Skill.GetPresetSkill(2, i);
		if (dwSkillPtr != pRaySkill->dwPtr)
		{
			XMsg(L"[施亞] 設定自訂(%d)(%d)", 2, i);
			g_Skill.SetPresetSkill(2, i, pRaySkill->dwId);
			return Proc_Return;
		}
	}

	if (g_Skill.GetPresetSkill(3, 2) != pFallSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(3,2)");
		g_Skill.SetPresetSkill(3, 2, pFallSkill->dwId);
		return Proc_Return;
	}
	if (g_Skill.GetPresetSkill(3, 3) != pLinkSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(3,3)");
		g_Skill.SetPresetSkill(3, 3, pLinkSkill->dwId);
		return Proc_Return;
	}
	if (g_Skill.GetPresetSkill(3, 0) != pBoomSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(3,0)");
		g_Skill.SetPresetSkill(3, 0, pBoomSkill->dwId);
		return Proc_Return;
	}
	if (g_Skill.GetPresetSkill(3, 1) != pBoomSkill->dwPtr)
	{
		XMsg(L"[施亞] 設定自訂(3,1)");
		g_Skill.SetPresetSkill(3, 1, pBoomSkill->dwId);
		return Proc_Return;
	}

	PSkillInfo pStellarSkill = g_Skill.GetSkillInfo(L"Skill_Sia_StellarMemorize");
	if (pStellarSkill && pStellarSkill->nQuickSlotIdx != 9)
	{
		if (pStellarSkill->nQuickSlotIdx != -1)
		{
			XMsg(L"[施亞] 解除卡槽<1>:%d", pStellarSkill->nQuickSlotIdx);
			g_Skill.UnregistSlot(pStellarSkill->nQuickSlotIdx);
			return Proc_Continue;
		}
		XMsg(L"[施亞] 登錄卡槽<1>");
		g_Skill.RegistSlot(9, pStellarSkill->dwId + pStellarSkill->dwLevel - 1);
		return Proc_Continue;
	}

	for (int i = 0; i < 4; i++)
	{
		PSkillInfo pPresetSkill = g_Skill.FindSkillInfoWithID(0xAAB4 + i);
		if (pPresetSkill != NULL && pPresetSkill->nQuickSlotIdx != i)
		{
			if (pPresetSkill->nQuickSlotIdx != -1)
			{
				XMsg(L"[施亞] 解除卡槽<2>:%d,%d", i, pPresetSkill->nQuickSlotIdx);
				g_Skill.UnregistSlot(pPresetSkill->nQuickSlotIdx);
				return Proc_Continue;
			}
			XMsg(L"[施亞] 登錄卡槽<2>:%d", i);
			g_Skill.RegistSlot(i, pPresetSkill->dwId + pPresetSkill->dwLevel - 1);
			return Proc_Continue;
		}
	}

	return Proc_Continue;
}

void CAutoSkill::StartSkillSetProc()
{
	m_nRecomStatus = EMUS_Check;
	m_bIsRecommendedSkillSet = FALSE;
}

BOOL CAutoSkill::MountRecommendedSkillProc()
{
	static int nOpenSettingCount = 0;
	switch (m_nRecomStatus)
	{
	case EMUS_Check:
	{
		if (g_Character.GetCurLevel() < 100)
		{
			m_nRecomStatus = EMUS_Finish;
			break;
		}
		XMsg(L"[MountRecom] Ask UI Skill Set [%s]", g_Character.GetCurName());
		//g_ComUIManager.SendDStringPacket(e_SO_UI_IsSet_Skill, 0, g_Character.GetCurName());
		CAutoEngine::SleepEngine(2000);
		m_nRecomStatus = EMUS_Wait;
	}
	break;
	case EMUS_Wait:
	{
		if (m_bIsRecommendedSkillSet)
		{
			XMsg(L"[MountRecom] Skill Already Set");
			m_nRecomStatus = EMUS_Finish;
		}
		else
		{
			XMsg(L"[MountRecom] Skill Not Set, Start");
			m_nRecomStatus = EMUS_OpenSkill;
		}
	}
	break;
	case EMUS_OpenSkill:
	{
		if (g_Skill.IsOpenSkillMenu())
		{
			XMsg(L"[MountRecom] Skill Popup is opened");
			m_nRecomStatus = EMUS_OpenRecommendSetting;
			nOpenSettingCount = 0;
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[MountRecom] Open Skill Popup");
			g_Skill.OpenSkillMenu();
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case EMUS_OpenRecommendSetting:
	{
		if (nOpenSettingCount > 2)
		{
			XMsg(L"[MountRecom] Open Recommend Failed");
			m_nRecomStatus = EMUS_Close;
			nOpenSettingCount = 0;
			break;
		}

		if (g_Skill.GetRecommnededSkillSettingPopup())
		{
			XMsg(L"[MountRecom] Recommended Skill Setting Popup is opened");
			m_nRecomStatus = EMUS_OpenApplyPopup;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[MountRecom] Open Recommended Skill Setting Popup");
			g_Skill.OpenRecommendedSkillSettingPopup();
			nOpenSettingCount++;
			CAutoEngine::SleepEngine(2000);
		}
	}
	break;
	case EMUS_OpenApplyPopup:
	{
		XMsg(L"[MountRecom] Open apply popup");
		g_Skill.OpenApplyPopup();
		CAutoEngine::SleepEngine(1500);
		m_nRecomStatus = EMUS_Confirm;
	}
	break;
	case EMUS_Confirm:
	{
		XMsg(L"[MountRecom] Confirm apply popup");
		g_Skill.ConfirmApplyPopup();
		g_ComUIManager.SendDStringPacket(e_SO_UI_Set_Rec_Skill, 0, g_Character.GetCurName());
		CAutoEngine::SleepEngine(1500);
		m_nRecomStatus = EMUS_Close;
	}
	break;
	case EMUS_Close:
	{
		if (g_Skill.IsOpenSkillMenu() == TRUE)
		{
			XMsg(L"[MountRecom] Close skill popup");
			g_Skill.CloseSkillMenu();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		m_bIsRecommendedSkillSet = TRUE;
		m_nRecomStatus = EMUS_Finish;
	}
	break;
	case EMUS_Finish:
	{
		int nCurLevel = g_Character.GetCurLevel();
		if (m_bIsRecommendedSkillSet == FALSE && nCurLevel >= 100)
		{
			_SendLog(_T("角色達到了100級，安裝技能"));
			m_nRecomStatus = EMUS_Check;
			break;
		}

		static int nPrevSkill = 0;
		if ((nPrevSkill > 0 && nPrevSkill < 150 && nCurLevel >= 150) ||
			(nPrevSkill > 0 && nPrevSkill < 170 && nCurLevel >= 170) ||
			(nPrevSkill > 0 && nPrevSkill < 200 && nCurLevel >= 200))
		{
			m_nRecomStatus = EMUS_OpenSkill;
			_SendLog(_T("嘗試安裝技能(%d)"), nCurLevel);
			nPrevSkill = nCurLevel;
			break;
		}
		nPrevSkill = nCurLevel;

		static QWORD qwPrevCheck = GetTickCount64();
		if (GetTickCount64() - qwPrevCheck > 5 * 60 * 1000)
		{
			qwPrevCheck = GetTickCount64();
			if (g_Skill.IsSkillExistMounted() == FALSE)
			{
				_SendLog(_T("安裝技能空白，再安裝"));
				m_nRecomStatus = EMUS_OpenSkill;
				break;
			}
		}

		return Proc_Continue;
	}
	break;
	default:
		break;
	}

	return Proc_Return;
}

void CAutoSkill::SetRecommendedSkillSet(BOOL bSet)
{
	m_bIsRecommendedSkillSet = bSet;
}