#include "stdafx.h"
#include "AutoPet.h"
#include "../core/pet.h"
#include "../core/Skill.h"
#include "../core/Inven.h"
#include "../core/Character.h"
#include "../AutoEngine.h"
#include "SettingInfo.h"
#include "Schedule.h"

CAutoPet g_AutoPet;

CAutoPet::CAutoPet()
{
	m_nPetIdx = 0;
	m_nBuffSkillSlotIdx = 0;
	m_nLastBuffSkillIdx = -1;
	m_nPetStatus = EPES_Decide;
	m_nStatus = EPES_Decide;
	m_dwLastPetCheckTime = 0;
	m_nBuffSlotIdx = 0;
	m_dwPetEquipWaitTime = 0;
	m_nAutoPotionStaus = EAPS_Watch;
}

CAutoPet::~CAutoPet()
{
}

BOOL IsMountPetBuffSkill(_stSkillInfo* pInfo)
{
	BOOL bRet = FALSE;

	for (int i = 0; i < GD_BUFF_SKILL_COUNT + GD_BUFF_EX_SKILL_COUNT; i++)
	{
		PBuffSkillSetting pBuffSkillSetting = NULL;
		if (i < GD_BUFF_SKILL_COUNT)
			pBuffSkillSetting = &g_SettingInfo.GetHunt()->aryBuffSkill[i];
		else
			pBuffSkillSetting = &g_SettingInfo.GetAdditional()->aryBuffExSkill[i - GD_BUFF_SKILL_COUNT];
		if(pBuffSkillSetting->bUseBuff == FALSE) continue;
		if (wcscmp(pInfo->szKrName, pBuffSkillSetting->szBuffName) == 0)
		{
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

WORD CAutoPet::GetNextBuffSkillIdx()
{
	WORD wSkillID = 0;
	for (int i = m_nLastBuffSkillIdx + 1; i < g_Skill.GetSkillCount(); i++)
	{
		_stSkillInfo* pSkillInfo = g_Skill.GetSkillInfo(i);
		if (g_SettingInfo.GetHunt()->bMountPetBuff && g_Pet.IsMountBuffSkillExist() && IsMountPetBuffSkill(pSkillInfo) == FALSE) continue;
		if (pSkillInfo->IsBuff() == TRUE)
		{
			wSkillID = (WORD)(pSkillInfo->dwId + pSkillInfo->dwLevel - 1);
			m_nLastBuffSkillIdx = i;
			break;
		}
	}

	return wSkillID;
}

void CAutoPet::ShowCurStatus()
{
	XMsg(L"[AutoPet] Current Status:%d", m_nStatus);
}

BOOL CAutoPet::OnDefaultPetEquipProc()
{
	XMsg(L"[AutoPet] Current Status__:%d", m_nStatus);
	switch (m_nStatus)
	{
	case EPES_None:
		return Proc_Continue;
	case EPES_Decide:
	{
		if (g_Pet.IsDefaultPetEquiped() == FALSE && g_Pet.GetUnequipedDefaultPet())
		{
			XMsg(L"[AutoPet] Found default pet to Equip");
			m_nStatus = EPES_OpenPetDeck;
			m_nPetIdx = 0;
			break;
		}
		else
		{
			XMsg(L"[AutoPet] All pet are default pet");
			m_nStatus = EPES_Finish;
		}
		return Proc_Continue;
	}
	case EPES_OpenPetDeck:
	{
		XMsg(L"[AutoPet] EPES_OpenPetDeck");

		if (g_Pet.GetPetDeckPopup() != 0)
		{
			//g_Pet.RefreshDeckPetList(TRUE);
			if (m_nPetIdx < 3)
			{
				XMsg(L"[AutoPet] Reset %dth Pet", m_nPetIdx);
				if (g_Pet.GetDeckPet(m_nPetIdx)->bValid)
				{
					g_Pet.ResetPetDeck(m_nPetIdx);
					CAutoEngine::SleepEngine(1500);
				}
				m_nPetIdx++;
			}
			else
			{
				XMsg(L"[AutoPet] EPES_OpenPetDeck, PetDeck is opened, Goto check pets");
				m_nStatus = EPES_CheckPet;
				m_nPetIdx = 0;
			}
		}
		else
		{
			XMsg(L"[AutoPet] <EPES_OpenPetDeck> Open PetDeck");
			g_Pet.OpenPetPopup(m_nPetIdx);
			CAutoEngine::SleepEngine(2000);
		}

		break;
	}
	case EPES_CheckPet:
	{
		XMsg(L"[AutoPet] EPES_CheckPet");

		if (m_nPetIdx >= 3)
		{
			XMsg(L"[AutoPet] Equiped all pet, cannot set buff, finish");
			m_nPetStatus = EPES_Finish;
			break;
		}

		PPetInfo pPetInfo = g_Pet.GetDeckPet(m_nPetIdx);
		if (g_Pet.IsDefaultPetName(pPetInfo->wszEnName))
		{
			XMsg(L"[AutoPet] %dth Pet is Default Pet", m_nPetIdx);
			m_nPetIdx++;
			break;
		}

		PPetInfo pBagPet = g_Pet.GetUnequipedDefaultPet();
		if (pBagPet)
		{
			XMsg(L"[AutoPet] <EPES_CheckPet> Equip (%d)th pet", m_nPetIdx + 1);

			g_Pet.RegistPetToDeck(m_nPetIdx, pBagPet->dwItemPtr);
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[AutoPet] <EPES_CheckPet> No more pet to equip");
			m_nStatus = EPES_Finish;
			break;
		}

		break;
	}
	case EPES_Finish:
	{
		XMsg(L"[AutoPet] EPES_Finish");
		if (g_Pet.GetPetDeckPopup() != 0)
		{
			XMsg(L"[AutoPet] Close PetDeck Popup");
			g_Pet.ClosePetPopup();
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[AutoPet] Move to None status");
			g_nHuntStatus = e_HuntStatus_Decide;
			m_nStatus = EPES_None;
		}
		break;
	}
	}

	return Proc_Return;
}

BOOL CAutoPet::OnEquipPetProc()
{
	BOOL bRet = Proc_Return;
	static int s_nTryOpenBoxCount = 0;
	switch (m_nPetStatus)
	{
	case EPES_None:
	{
		static DWORD dwPrevLevel = 0;
		if (dwPrevLevel == 99 && g_Character.GetCurLevel() == 100)
		{
			m_nPetStatus = EPES_Decide;
			dwPrevLevel = g_Character.GetCurLevel();
			return Proc_Return;
		}
		dwPrevLevel = g_Character.GetCurLevel();
		return Proc_Continue;
	}
	case EPES_Decide:
	{
		/*if (m_dwPetEquipWaitTime == 0)
		{
			srand(GetTickCount());
			m_dwPetEquipWaitTime = (rand() % 1800) * 1000;
		}
		/ *if (m_dwLastPetCheckTime == 0)
			m_dwLastPetCheckTime = GetTickCount64();* /

		if (GetTickCount64() - m_dwLastPetCheckTime > m_dwPetEquipWaitTime)
		{*/
			BOOL bOpenBox = FALSE;
			if (g_Pet.IsBagPetExchange(bOpenBox) == TRUE)
			{
				XMsg(L"[AutoPet] EPES_Decide -> EPES_OpenPetDeck");
				m_nPetIdx = 0;
				if(bOpenBox)
					m_nPetStatus = EPES_OpenPetBox;
				else
				{
					m_nPetStatus = EPES_OpenPetDeck;
					s_nTryOpenBoxCount = 0;
				}
				break;
			}
		/*}*/
		return Proc_Continue;
	}
	case EPES_OpenPetBox:
	{
		PItemInfo pBoxInfo = g_InvenInfo.GetPetBoxPackageInfo();
		if (pBoxInfo)
		{
			g_InvenInfo.OpenBoxPackage(pBoxInfo);
			XMsg(L"[AutoPet] Open Pet Box Info");
			m_nPetStatus = EPES_OpenPetDeck;
			CAutoEngine::SleepEngine(1000);
			break;
		}
		s_nTryOpenBoxCount++;
		if (s_nTryOpenBoxCount >= 3)
			m_nPetStatus = EPES_OpenPetDeck;
	}
	break;
	case EPES_OpenPetDeck:
	{
		XMsg(L"[AutoPet] EPES_OpenPetDeck");

		if (g_Pet.GetPetDeckPopup() != 0)
		{
			XMsg(L"[AutoPet] Reset all deck");
			g_Pet.RefreshDeckPetList(TRUE);
			if (g_Pet.GetDeckPetCount() > 0)
			{
				g_Pet.ResetPetDeck(0);
				g_Pet.ResetPetDeck(1);
				g_Pet.ResetPetDeck(2);
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[AutoPet] EPES_OpenPetDeck, PetDeck is opened, Goto check pets");
				m_nPetStatus = EPES_CheckPet;
			}
		}
		else
		{
			XMsg(L"[AutoPet] <EPES_OpenPetDeck> Open PetDeck");
			g_Pet.OpenPetPopup(m_nPetIdx);
			CAutoEngine::SleepEngine(2000);
		}

		break;
	}
	case EPES_CheckPet:
	{
		XMsg(L"[AutoPet] EPES_CheckPet");

		g_Pet.RefreshDeckPetList(TRUE);

		if (g_Pet.IsAllPetSuper() == TRUE)
		{
			if (g_Pet.IsGroupSet() == FALSE)
			{
				XMsg(L"[AutoPet] All pets are super but not a group, reset");
				CAutoEngine::SleepEngine(1000);
			}
			else
			{
				XMsg(L"[AutoPet] All pets are super, EPES_CheckPet -> EPES_SetBuff");
				m_nPetStatus = EPES_UnRegisterAllBuff;
				m_nPetIdx = 0;
				m_nBuffSkillSlotIdx = 0;
				m_nBuffSlotIdx = 0;
				m_nLastBuffSkillIdx = -1;
			}
			break;
		}

		if (m_nPetIdx >= 3)
		{
			XMsg(L"[AutoPet] Equiped all pet, cannot set buff, finish");
			m_nPetStatus = EPES_Finish;
			break;
		}

		PPetInfo pPetInfo = g_Pet.GetDeckPet(m_nPetIdx);
		/*if (pPetInfo->bIsSuperPet == FALSE)
		{*/
			if (g_Pet.GetBagPetCount() > 0)
			{
				XMsg(L"[AutoPet] <EPES_CheckPet> Equip (%d)th pet", m_nPetIdx + 1);
				PPetInfo pPetInfo = g_Pet.GetFirstUniqPetInfo(TRUE);
				if (pPetInfo == NULL)
				{
					XMsg(L"[AutoPet] <EPES_CheckPet> Equip normal grade pet, (%d)th", m_nPetIdx + 1);
					pPetInfo = g_Pet.GetFirstUniqPetInfo(FALSE);
				}

				if (pPetInfo)
				{
					g_Pet.RegistPetToDeck(m_nPetIdx, pPetInfo->dwItemPtr);
					//if(pPetInfo->bIsSuperPet == FALSE)
					m_nPetIdx++;

					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					XMsg(L"[AutoPet] <EPES_CheckPet> No more pet");
					m_nPetStatus = EPES_Finish;
					break;
				}
			}
			else
			{
				XMsg(L"[AutoPet] <EPES_CheckPet> No super pet to equip, move to finish");
				m_nPetStatus = EPES_Finish;
			}
		/*}
		else
		{
			XMsg(L"[AutoPet] <EPES_CheckPet> (%d)th pet is super pet", m_nPetIdx + 1);
			m_nPetIdx++;
		}*/

		break;
	}
	case EPES_UnRegisterAllBuff:
	{
		if (g_SettingInfo.GetItem()->bNoEquipPetBuff)
		{
			XMsg(L"[AutoPet] Set to no equip pet buff");
			m_nPetStatus = EPES_Finish;
			break;
		}

		XMsg(L"[AutoPet] Unregister all pet buff");
		for (int i = 0; i < GD_DECK_PET_COUNT; i++)
		{
			for (int j = 0; j < GD_PET_MAX_BUFFSKILL_SLOT; j++)
				g_Pet.UnregisterPetBuffSkill(i, j);
		}
		XMsg(L"[AutoPet] Move to set pet buff");
		m_nPetStatus = EPES_SetBuff;
		break;
	}
	case EPES_SetBuff:
	{
		XMsg(L"[AutoPet] EPES_SetBuff, LastBuffSkill Idx <%d>", m_nLastBuffSkillIdx);

		WORD wSkillID = GetNextBuffSkillIdx();
		XMsg(L"[AutoPet] [EPES_SetBuff] BuffSkill ID: <%X>, AllIdx:%d, Pet Idx:%d, BuffSlotIdx:%d", wSkillID, m_nBuffSkillSlotIdx, m_nBuffSkillSlotIdx / 4, m_nBuffSkillSlotIdx % 4);
		if (wSkillID > 0)
		{
			g_Pet.SetBuffskillToPet(m_nBuffSkillSlotIdx / 4, m_nBuffSkillSlotIdx % 4, wSkillID);
			m_nBuffSkillSlotIdx++;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[AutoPet] [EPES_SetBuff] Move to enable EPES_Enable_Feverbuff");
			m_nPetStatus = EPES_Enable_Feverbuff;
		}

		break;
	}
	case EPES_Enable_Feverbuff:
	{
		XMsg(L"[AutoPet] EPES_Enable_Feverbuff, Enable feverbuff");

		g_Pet.SetPetFeverbuffEnabled();
		CAutoEngine::SleepEngine(1500);
		m_nPetStatus = EPES_Finish;

		break;
	}
	case EPES_Finish:
	{
		XMsg(L"[AutoPet] EPES_Finish");
		if (g_Pet.GetPetDeckPopup() != 0)
		{
			XMsg(L"[AutoPet] Close PetDeck Popup");
			g_Pet.ClosePetPopup();
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[AutoPet] Move to None status");
			m_dwLastPetCheckTime = GetTickCount64();
			m_dwPetEquipWaitTime = 0;
			m_nPetStatus = EPES_None;
		}
		break;
	}
	}

	return Proc_Return;
}

BOOL CAutoPet::OnPetAutoHpPotionProc()
{
	switch (m_nAutoPotionStaus)
	{
	case EAPS_Watch:
	{
		static QWORD s_dwPrevCheckTick = GetTickCount64();
		if (GetTickCount64() - s_dwPrevCheckTick < 60 * 1000)
			return Proc_Continue;
		s_dwPrevCheckTick = GetTickCount64();
		if (g_SettingInfo.GetMajor()->bAbsenceReward == FALSE)
			return Proc_Continue;
		if (g_Pet.IsPetAutoHpPotionSet() == FALSE && g_Pet.GetDeckPet(0)->bValid)
		{
			XMsg(L"[PetPotion] Auto Pet HP potion not set");
			m_nAutoPotionStaus = EAPS_Open;
			break;
		}
		else
		{
			XMsg(L"[PetPotion] Pet Hp Potion is Set");
		}
		return Proc_Continue;
	}
	case EAPS_Open:
	{
		XMsg(L"[PetPotion] EAPS_Open");

		if (g_Pet.GetPetDeckPopup() != 0)
		{
			XMsg(L"[PetPotion] Pet Popup is opened");
			m_nAutoPotionStaus = EAPS_Set;
		}
		else
		{
			XMsg(L"[PetPotion] <EPES_OpenPetDeck> Open PetDeck");
			int nAutoHpIdx = -1;
			for (int i = 0;i < 3; i++)
			{
				if (g_Pet.GetDeckPet(i)->bAutoHp == TRUE)
				{
					nAutoHpIdx = i;
					break;
				}
			}

			XMsg(L"AutoHp Pet Idx:%d", nAutoHpIdx);
			if (nAutoHpIdx == -1)
			{
				XMsg(L"[PetPotion] <EPES_OpenPetDeck> No AutoHp Pet");
				m_nAutoPotionStaus = EAPS_Close;
				break;
			}
			g_Pet.OpenPetPopup(nAutoHpIdx);
			CAutoEngine::SleepEngine(3000);
		}

		break;
	}
	case EAPS_Set:
	{
		XMsg(L"[PetPotion] EAPS_Set");
		int nIndex = 3;
		if (g_SettingInfo.GetMajor()->nPetPotionPer == 0)
			nIndex = 3;
		else
			nIndex = 4;

		g_Pet.SelectHpAutoPotionPercent(nIndex);
		XMsg(L"[PetPotion] EAPS_Set Success");
		CAutoEngine::SleepEngine(1000);
		m_nAutoPotionStaus = EAPS_Close;
		break;
	}
	case EAPS_Close:
	{
		XMsg(L"[PetPotion] EAPS_Close");
		if (g_Pet.GetPetDeckPopup() != 0)
		{
			XMsg(L"[PetPotion] Close PetDeck Popup");
			g_Pet.ClosePetPopup();
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[PetPotion] move to watch");
			m_nAutoPotionStaus = EAPS_Watch;
		}
		break;
	}
	}

	return Proc_Return;
}