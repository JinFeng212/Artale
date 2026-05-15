#include "stdafx.h"
#include "pet.h"
#include "general.h"
#include "Inven.h"
#include "Character.h"
#include <inttypes.h>
#include "core.h"
#include "../proc/SettingInfo.h"

CPet g_Pet;

CPet::CPet()
{
	m_nBagPetCount = 0;
	memset(m_aryBagPetList, 0, sizeof(m_aryBagPetList));

	m_nDeckPetCount = 0;
	memset(m_aryDeckPetList, 0, sizeof(m_aryDeckPetList));
}

UINT_PTR GetUserPetDeck()
{
	UINT_PTR dwPetDeck = 0;
	UINT_PTR dwUserInfo = GetEntityUserInfo();
	if (dwUserInfo)
		dwPetDeck = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_USER_GET_PETDECK), dwUserInfo);
	return dwPetDeck;
}

PPetInfo CPet::GetFirstUniqPetInfo(BOOL bOnlySuperPet/*=FALSE*/)
{
	PPetInfo pBagPet = NULL;

	pBagPet = GetBagGroupPetInfo();
	if (pBagPet != NULL)
	{
		XMsg(L"[GetFirstUniqPetInfo] Found group pet");
		return pBagPet;
	}

	for (int i = 0; i < m_nBagPetCount; i++)
	{
		PPetInfo pBagPetInfo = GetBagPetInfo(i);
		if(bOnlySuperPet == TRUE && pBagPetInfo->bIsSuperPet == FALSE) continue;
		BOOL bExist = FALSE;
		PPetInfo pDectPet = NULL;
		for (int j = 0; j < GD_DECK_PET_COUNT; j++)
		{
			pDectPet = GetDeckPet(j);
			if (pDectPet && pDectPet->dwItemPtr > 0 && pDectPet->dwItemFlyweight > 0 && pDectPet->dwItemFlyweight == pBagPetInfo->dwItemFlyweight)
			{
				bExist = TRUE;
				break;
			}
		}

		if (bExist == FALSE)
			pBagPet = pBagPetInfo;
	}
	return pBagPet;
}

DWORD CPet::GetPetUniqueIdx(WCHAR* wszEnName)
{
	DWORD dwVal = 0;

	WCHAR* szPos = wcsstr(wszEnName, L"Pet_");
	if (szPos != NULL)
	{
		szPos += 4;
		dwVal = wcstoul(szPos, NULL, 10);
	}
	return dwVal;
}

BOOL CPet::IsExpirePetExist()
{
	BOOL bExist = FALSE;
	for (int i = 0; i < GD_DECK_PET_COUNT; i++)
	{
		if(m_aryDeckPetList[i].dwItemFlyweight == 0) continue;
		if (m_aryDeckPetList[i].nRemainHour < 96)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

void CPet::RefreshDeckPetList(BOOL bPrint /*= FALSE*/)
{
	m_nDeckPetCount = 0;
	memset(m_aryDeckPetList, 0, sizeof(m_aryDeckPetList));
	// BtnEquip_PetEquip$$OnUp

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IS_POSSIBLE_REGIST_PET), 0);

	UINT_PTR dwPetDeck = GetUserPetDeck();
	if (dwPetDeck)
	{
		UINT_PTR dwPetTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_DECK_GET_SLOTTREE), dwPetDeck);
		if (dwPetTree)
		{
			UINT_PTR dwGlobalVal = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_DECK_PET_OBJECT));
			if (dwGlobalVal)
			{
				for (int i = 0; i < GD_DECK_PET_COUNT; i++)
				{
					UINT_PTR dwPetInfo = 0;
					DWORD dwValid = (DWORD)CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DECK_PET), dwPetTree, i, (UINT_PTR)&dwPetInfo, dwGlobalVal);
					m_aryDeckPetList[i].bValid = dwValid;
					if (bPrint)
						XMsg(L"Pet Info (%d) => Valid:%d, Ptr: [%X]", i, dwValid, dwPetInfo);
					if (dwValid && dwPetInfo)
					{
						if (IsBadReadPtr((void*)dwPetInfo, 0x18)) continue;
						UINT_PTR dwValue = __QWORD(dwPetInfo + 0x18);
						if (dwValue)
						{
							UINT_PTR dwBase = g_InvenInfo.GetItemBase(dwValue);
							if (dwBase)
							{
								UINT_PTR dwFlyWeight = g_InvenInfo.GetItemFlyweight(dwBase);
								m_aryDeckPetList[i].dwItemPtr = dwValue;
								m_aryDeckPetList[i].dwItemFlyweight = dwFlyWeight;
								if (dwFlyWeight)
								{
									BOOL bIsSuper = FALSE;
									UINT_PTR dwPetBinaryFlyweight = 0;
									BOOL bAutoHp = FALSE, bAutoMp = FALSE;
									g_InvenInfo.GetItemPetInfo(dwFlyWeight, bIsSuper, dwPetBinaryFlyweight, bAutoHp, bAutoMp);
									m_aryDeckPetList[i].bIsSuperPet = bIsSuper;
									m_aryDeckPetList[i].bAutoHp = bAutoHp;
									m_aryDeckPetList[i].bAutoMp = bAutoMp;
									WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
									WCHAR wszKrName[MEDIUM_STRING_LEN] = { 0, };
									g_InvenInfo.GetItemName(dwFlyWeight, wszName, wszKrName);
									m_aryDeckPetList[i].nUniqueIdx = g_Pet.GetPetUniqueIdx(wszName);
									wcscpy(m_aryDeckPetList[i].wszEnName, wszName);
									m_nDeckPetCount++;
								}
							}
						}
					}

					UINT_PTR dwPetItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PET_ITEM), i);	// private static Item getPetItem(int slotindex)
					if (dwPetItem)
					{
						UINT_PTR dwPeriod = __QWORD(dwPetItem + OFFSET_ITEM_PERIOD);
						if (dwPeriod)
						{
							QWORD qwDateTime = __QWORD(dwPeriod + 0x18);
							QWORD qwNowTime = DateTime_get_Now();
							// public static TimeSpan op_Subtraction(DateTime d1, DateTime d2)
							QWORD qwDiff = GetDateTimeDiff(qwDateTime, qwNowTime);
						//	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_OP_TIME_SUBSTRACTION), qwDateTime, qwNowTime);
							m_aryDeckPetList[i].nRemainHour = (DWORD)(qwDiff / 36000000000);
						}
					}

					if (bPrint)
					{
						for (int i = 0; i < GD_DECK_PET_COUNT; i++)
						{
							XMsg(L"DeckPet <%d> => Flyweight:%X, IsSuper:%d, UniqueIdx:%d, RemainHour:%d", i + 1, 
								m_aryDeckPetList[i].dwItemFlyweight, 
								m_aryDeckPetList[i].bIsSuperPet, 
								m_aryDeckPetList[i].nUniqueIdx,
								m_aryDeckPetList[i].nRemainHour);
						}
					}
				}
			}
		}
	}
}

void CPet::InitBagPetInfo()
{
	m_nBagPetCount = 0;
	memset(m_aryBagPetList, 0, sizeof(m_aryBagPetList));
}

BOOL CPet::GetPetFeverbuffEnabled()
{
	BOOL bEnabled = FALSE;
	UINT_PTR dwUserDeckPet = GetUserPetDeck();
	if (dwUserDeckPet)
		bEnabled = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PET_FEVERBUFF_ENABLED), dwUserDeckPet) & 0xFF);
	return bEnabled;
}

void CPet::SetPetFeverbuffEnabled()
{
	UINT_PTR dwUserDeckPet = GetUserPetDeck();
	if (dwUserDeckPet)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SET_PET_FEVERBUFF_ENABLED), dwUserDeckPet, 1);
}

PPetInfo CPet::GetBagGroupPetInfo()
{
	PPetInfo pGroupPet = NULL;
	if (m_aryDeckPetList[0].dwItemPtr != 0)
	{
		if (m_aryDeckPetList[1].dwItemPtr != 0)
		{
			for (int i = 0; i < m_nBagPetCount; i++)
			{
				PPetInfo pPetInfo = GetBagPetInfo(i);
				//XMsg(L"[BagPetInfo] [%d]=>(%d, %d) [%d, %d]", i + 1, pFirstPet->bIsSuperPet, pPetInfo->bIsSuperPet, pFirstPet->nUniqueIdx, pPetInfo->nUniqueIdx);
				int nDiff = pPetInfo->nUniqueIdx - m_aryDeckPetList[0].nUniqueIdx;
				if (nDiff < 0)
					nDiff = -nDiff;
				if (m_aryDeckPetList[0].bIsSuperPet == pPetInfo->bIsSuperPet &&
					nDiff < 4 &&
					wcscmp(m_aryDeckPetList[0].wszEnName, pPetInfo->wszEnName) != 0 &&
					wcscmp(m_aryDeckPetList[1].wszEnName, pPetInfo->wszEnName) != 0 &&
					pPetInfo->dwItemFlyweight != m_aryDeckPetList[0].dwItemFlyweight &&
					pPetInfo->dwItemFlyweight != m_aryDeckPetList[1].dwItemFlyweight)
				{
					pGroupPet = pPetInfo;
					break;
				}
			}
		}
		else
		{
			for (int i = 0; i < m_nBagPetCount; i++)
			{
				PPetInfo pPetInfo = GetBagPetInfo(i);
				//XMsg(L"[BagPetInfo] [%d]=>(%d, %d) [%d, %d]", i + 1, pFirstPet->bIsSuperPet, pPetInfo->bIsSuperPet, pFirstPet->nUniqueIdx, pPetInfo->nUniqueIdx);
				int nDiff = pPetInfo->nUniqueIdx - m_aryDeckPetList[0].nUniqueIdx;
				if (nDiff < 0)
					nDiff = -nDiff;
				if (m_aryDeckPetList[0].bIsSuperPet == pPetInfo->bIsSuperPet &&
					nDiff < 4 &&
					wcscmp(m_aryDeckPetList[0].wszEnName, pPetInfo->wszEnName) != 0 &&
					pPetInfo->dwItemFlyweight != m_aryDeckPetList[0].dwItemFlyweight)
				{
					pGroupPet = pPetInfo;
					break;
				}
			}
		}
	}

	return pGroupPet;
}

BOOL CPet::IsAllPetSuper()
{
	int nSuperPet = 0;
	for (int i = 0; i < GD_DECK_PET_COUNT; i++)
	{
		PPetInfo pPetInfo = &m_aryDeckPetList[i];
		if (pPetInfo->bIsSuperPet == TRUE)
			nSuperPet++;
	}

	if (nSuperPet == GD_DECK_PET_COUNT)
		return TRUE;
	return FALSE;
}

BOOL CPet::IsMountBuffSkillExist()
{
	BOOL bExist = FALSE;

	for (int i = 0; i < GD_BUFF_SKILL_COUNT + GD_BUFF_EX_SKILL_COUNT; i++)
	{
		PBuffSkillSetting pBuffSetting = NULL;
		if (i < GD_BUFF_SKILL_COUNT)
			pBuffSetting = &g_SettingInfo.GetHunt()->aryBuffSkill[i];
		else
			pBuffSetting = &g_SettingInfo.GetAdditional()->aryBuffExSkill[i - GD_BUFF_SKILL_COUNT];
		if (pBuffSetting->bUseBuff && pBuffSetting->szBuffName[0])
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CPet::IsGroupSet()
{
	int nPetIdx = 0;
	PPetInfo pPetInfo1 = &m_aryDeckPetList[0];
	PPetInfo pPetInfo2 = &m_aryDeckPetList[1];
	PPetInfo pPetInfo3 = &m_aryDeckPetList[2];

	if (wcscmp(pPetInfo1->wszEnName, pPetInfo2->wszEnName) == 0 ||
		wcscmp(pPetInfo2->wszEnName, pPetInfo3->wszEnName) == 0 ||
		wcscmp(pPetInfo1->wszEnName, pPetInfo3->wszEnName) == 0)
		return FALSE;

	/*if (pPetInfo1->nUniqueIdx == 0 || pPetInfo2->nUniqueIdx == 0 || pPetInfo3->nUniqueIdx == 0)
		return TRUE;*/
	int nDiff1 = pPetInfo1->nUniqueIdx - pPetInfo2->nUniqueIdx;
	if (nDiff1 < 0)
		nDiff1 = -nDiff1;
	int nDiff2 = pPetInfo1->nUniqueIdx - pPetInfo3->nUniqueIdx;
	if (nDiff2 < 0)
		nDiff2 = -nDiff2;

	if (nDiff1 < 4 && nDiff2 < 4)
		return TRUE;
	if (GetBagGroupPetInfo() != NULL)
		return FALSE;
	return TRUE;
}

BOOL CPet::IsBagPetExchange(BOOL &bOpenBox)
{
	if (g_SettingInfo.GetHunt()->bMountPetBuff)
	{
		if (IsMountBuffSkillExist() == FALSE)
			return FALSE;
	}

	if (IsAllPetSuper())
	{
		if (GetPetFeverbuffEnabled())
			return FALSE;
		else
			return TRUE;
	}
	else
	{
		if (GetBagPetCount() > 0)
		{
			if(GetFirstUniqPetInfo(TRUE) != NULL)
				return TRUE;
			else
			{
				if (m_nDeckPetCount < GD_DECK_PET_COUNT && GetFirstUniqPetInfo() != NULL)
					return TRUE;
				else
					return FALSE;
			}
		}
		else
		{
			if (g_InvenInfo.GetPetBoxPackageInfo() != NULL)
			{
				bOpenBox = TRUE;
				return TRUE;
			}
			else
				return FALSE;
		}
	}
	return FALSE;
}

void CPet::RegistPetToDeck(int nPetNo, UINT_PTR dwItemPtr)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PETDECK_REGIST_SLOT), nPetNo, dwItemPtr);
}

void CPet::UnregisterPetBuffSkill(int nPetSlotIdx, int nSlotIdx)
{
	if (nSlotIdx == 0)
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_SET_BUFSKILL_REGIST_CLEAR), nPetSlotIdx);
	else
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_BUFFSKILL_REGIST_CLEAR), nPetSlotIdx, nSlotIdx);
}

void CPet::SetBuffskillToPet(int nPetIdx, int nIdx, WORD wBuffskillID)
{
	if (nIdx >= GD_PET_MAX_BUFFSKILL_SLOT)
		return;

	if (nIdx == 0)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_BUFFSKILL_REGIST), nPetIdx, wBuffskillID);
	else
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_BUFFSKILL_SET_REGIST), nPetIdx, nIdx, wBuffskillID);
}

void CPet::OpenPetPopup(int nPetIdx)
{
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_PETDECK_POPUP_OPEN), nPetIdx, 0, 0);
}

void CPet::ClosePetPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PETDECK_POPUP_CLOSE));
}

UINT_PTR CPet::GetPetDeckPopup()
{
	return __Field(ADDR_FUNC_FIELD_GET_PETDECK_POPUP);
}

void CPet::ResetPetDeck(int nSlotIdx)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PETDECT_RESCISSION_PET_SEND), nSlotIdx);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PETDECT_UNREGIST_PET), nSlotIdx);
}

CPet::~CPet()
{
}

BOOL CPet::IsDefaultPetName(WCHAR* wszPetName)
{
	if (wcsstr(wszPetName, (WCHAR*)L"Pet_") == NULL) return FALSE;
	if (wcsstr(wszPetName, (WCHAR*)L"_DinoBoy") != NULL ||
		wcsstr(wszPetName, (WCHAR*)L"_DinoGirl") != NULL ||
		wcsstr(wszPetName, (WCHAR*)L"_Husky") != NULL ||
		wcsstr(wszPetName, (WCHAR*)L"_BrownPuppy") != NULL)
		return TRUE;

	return FALSE;
}

BOOL CPet::IsDefaultPetEquiped()
{
	if (IsDefaultPetName(m_aryDeckPetList[0].wszEnName) && IsDefaultPetName(m_aryDeckPetList[1].wszEnName))
		return TRUE;

	return FALSE;
}

PPetInfo CPet::GetUnequipedDefaultPet()
{
	PPetInfo pBagPet = NULL;

	for (int i = 0; i < m_nBagPetCount; i++)
	{
		PPetInfo pBagPetInfo = GetBagPetInfo(i);
		if (IsDefaultPetName(pBagPetInfo->wszEnName) == FALSE) continue;
		pBagPet = pBagPetInfo;
		break;
	}
	return pBagPet;
}

BOOL CPet::SelectHpAutoPotionPercent(int nIdx)
{
	UINT_PTR dwPopup = g_Pet.GetPetDeckPopup();
	if (dwPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PET_DECK_POPUP_CTRL), dwPopup);
		if (dwCtrl == 0) return FALSE;
		UINT_PTR dwHp = __QWORD(dwCtrl + OFFSET_PET_HPPOTION);
		if (dwHp)
		{
			UINT_PTR dwList = __QWORD(dwHp + OFFSET_HPPOTION_LIST);
			if (dwList)
			{
				int nCount = List_Get_Count(dwList);
				UINT_PTR dwItem = List_Get_Item(dwList, nIdx);
				if (dwItem)
				{
					QWORD dwBtn = __QWORD(dwItem + 0x10); // public class AutoPotionStatus.Point
					if (dwBtn && GetGameCtrlActiveHierarchy(dwBtn))
					{
						CUIButtonTouch(dwBtn);
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}

BOOL CPet::IsPetAutoHpPotionSet()
{
	UINT_PTR dwPlayerInfo = g_Character.GetPlayerInfo();
	if (dwPlayerInfo)
	{
		UINT_PTR dwValue = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_HP_POTION_FLYWEIGHT), dwPlayerInfo);
		if (dwValue)
		{
			DWORD dwVal = __DWORD(dwValue + OFFSET_PET_POTION_RATE);
			if((g_SettingInfo.GetMajor()->nPetPotionPer == 0 && dwVal == 70) ||
				(g_SettingInfo.GetMajor()->nPetPotionPer == 1 && dwVal == 90))
				return TRUE;
		}
	}

	return FALSE;
}