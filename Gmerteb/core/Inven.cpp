#include "stdafx.h"
#include "Inven.h"
#include "general.h"
#include <inttypes.h>
#include "Character.h"
#include "Forge.h"
#include "pet.h"
#include "core.h"
#include "../data/data.h"
#include "../ComUIManager.h"
#include "../proc/SettingInfo.h"

CInven g_InvenInfo;

CInven::CInven()
{
	memset(m_aryBagInfo, 0, sizeof(m_aryBagInfo));
	m_dwBagCount = 0;
	memset(m_arySuitInfo, 0, sizeof(m_arySuitInfo));
	m_dwSuitCount = 0;

	m_bInitSellFlag = FALSE;
	m_bInitDisassembleFlag = FALSE;
}

CInven::~CInven()
{
}

void CInven::OpenBag()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_OPEN));
}

void CInven::SelectTab(DWORD dwNo)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELECT_TAB), dwNo, 1);
}

UINT_PTR CInven::FieldGetBagRenewal()
{
	return __Field(ADDR_FUNC_INVEN_FIELD_GET_BAGRENEWAL);
}

BOOL CInven::IsOpenBag()
{
	BOOL bOpen = FALSE;
	UINT_PTR qwBag = FieldGetBagRenewal();
	if (qwBag)
	{
		UINT_PTR dwBagCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BAG_RENEWAL_CTRL), qwBag);
		if (dwBagCtrl != 0)
			return TRUE;
	}

	return FALSE;
}

BOOL IsLevelUpAvailableItem(PItemInfo pItemInfo)
{
	//XMsg(L"bSealed=>%d, bUnique=>%d, dwEquipMaxLevel=>%d, EquipLevel=>%d", pItemInfo->bSealed, pItemInfo->bIsUnique, pItemInfo->dwEquipMaxLevel, pItemInfo->dwEquipLevel);
	if (pItemInfo->bSealed == TRUE || pItemInfo->bIsUnique == TRUE)
		return FALSE;
	if (pItemInfo->dwEquipMaxLevel > 0 && pItemInfo->dwEquipLevel < pItemInfo->dwEquipMaxLevel)
		return TRUE;
	return FALSE;
}

void CInven::CloseBag()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_CLOSE));
}

UINT_PTR CInven::GetInvenInfo()
{
	UINT_PTR dwInvenInfo = 0;

	UINT_PTR dwEntityUser = GetEntityUserInfo();

	if (dwEntityUser != 0)
	{
		dwInvenInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_USER_BAG_INFO), dwEntityUser);
	}

	return dwInvenInfo;
}

int CInven::GetInvenSize()
{
	int dwSize = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwSize = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_SIZE), dwInvenInfo);
	}

	return dwSize;
}

int CInven::GetInvenMaxSize()
{
	int dwMaxSize = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwMaxSize = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_MAX_SIZE), dwInvenInfo);
	}

	return dwMaxSize;
}

int CInven::GetInvenNumerableItemCount()
{
	int dwItemCount = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwItemCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_ITEM_COUNT), dwInvenInfo);
	}

	return dwItemCount;
}

int CInven::GetSuitItemCount()
{
	return m_dwSuitCount;
}

QWORD CInven::GetGameMoney()
{
	QWORD dwMoney = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwMoney += CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_GAME_MONEY_NORMAL), dwInvenInfo);
		dwMoney += CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_GAME_MONEY_BONUS), dwInvenInfo);
	}

	return dwMoney;
}

QWORD CInven::GetGameMoneyNormal()
{
	QWORD dwMoney = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwMoney = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_GAME_MONEY_NORMAL), dwInvenInfo);
	}

	return dwMoney;
}

QWORD CInven::GetGameMoneyBonus()
{
	QWORD dwMoney = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwMoney = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_GAME_MONEY_BONUS), dwInvenInfo);
	}

	return dwMoney;
}

QWORD CInven::GetGoldLeaf()
{
	QWORD dwGoldLeaf = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwGoldLeaf = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_GOLD_LEAF), dwInvenInfo);
	}

	return dwGoldLeaf;
}

QWORD CInven::GetCash()
{
	QWORD dwCash = 0;
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount != 0)
	{
		dwCash = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_CASH), dwAccount);
	}
	return dwCash;
}

UINT_PTR CInven::GetInvenFlyweight()
{
	UINT_PTR dwFlyweight = 0;
	UINT_PTR dwInvenInfo = GetInvenInfo();

	if (dwInvenInfo != 0)
	{
		dwFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_FLYWEIGHT), dwInvenInfo);
	}

	return dwFlyweight;
}

UINT_PTR CInven::GetItemBase(UINT_PTR dwItemInfo)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_BASE), dwItemInfo);
}

BOOL CInven::GetItemExpired(UINT_PTR dwItemInfo)
{
	BOOL dwIsExpired = FALSE;
	UINT_PTR dwItemPeriod = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEM_PERIOD), dwItemInfo);
	if (dwItemPeriod)
		dwIsExpired = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEM_EXPIRED), dwItemPeriod) & 0xFF);

	return dwIsExpired;
}

QWORD CInven::GetBaseItemNo(UINT_PTR dwItemBase)
{
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_BASE_GET_ITEM_NO), dwItemBase, 0);
}

int CInven::GetItemStackCount(UINT_PTR dwItemValue)
{
	return (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_ITEM_GET_STACK_COUNT), dwItemValue);
}

UINT_PTR CInven::GetItemFlyweight(UINT_PTR dwItemBase)
{
	return __QWORD(dwItemBase + OFFSET_ITEM_FLYWEIGHT);
}

UINT_PTR CInven::GetItemEquipment(UINT_PTR dwItemValue)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_ITEM_GET_EQUIP), dwItemValue);
}

UINT_PTR CInven::UsePotion(QWORD dwItemNo)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_USE_POTION_ITEM), dwItemNo);
}

DWORD CInven::GetBestPotionStrategyID(BOOL bMpPotion/*=FALSE*/)
{
	DWORD dwItemIndex = 0;
	
	DWORD dwMaxValue = 0;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		PItemInfo pItemInfo = &m_aryBagInfo[i];
		if (pItemInfo->dwType != 5 && pItemInfo->dwType != 4) continue;
		if (bMpPotion == FALSE)
		{
			if (pItemInfo->dwHpValue > dwMaxValue)
			{
				dwMaxValue = pItemInfo->dwHpValue;
				dwItemIndex = pItemInfo->dwItemIndex;
			}
		}
		else
		{
			if (pItemInfo->dwMpValue > dwMaxValue)
			{
				dwMaxValue = pItemInfo->dwMpValue;
				dwItemIndex = pItemInfo->dwItemIndex;
			}
		}
	}
	return dwItemIndex;
}

void CInven::UsePotion(WCHAR* szItemName)
{
	QWORD dwItemNo = 0;
	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (wcscmp(m_aryBagInfo[nIndex].szKrName, szItemName) == 0)
		{
			dwItemNo = m_aryBagInfo[nIndex].dwNo;
			break;
		}
	}

	if (dwItemNo != 0)
	{
		UsePotion(dwItemNo);
	}
}

UINT_PTR CInven::UseBuffItem(QWORD dwItemNo)
{
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_USE_BUFF_ITEM), dwItemNo, FALSE);
}

DWORD CInven::GetItemType(UINT_PTR dwItem) /*DWORD dwFlyweight*/
{
	// SellItemPopup_GetEquipType_m2890359119	
	// private EquipType GetEquipType(Item item)
	DWORD dwType = (DWORD)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_EQUIP_TYPE), 0, dwItem);

	return dwType;
}

// SellItemPopup_GetEquipType_m2890359119
// private EquipType GetEquipType(Item item)
void CInven::GetEquipTypeName(UINT_PTR dwFlyweight, WCHAR* szEnType, WCHAR* szKrType)
{
	DWORD dwLen = 0;
	UINT_PTR dwTemp1 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_EQUIP);
	if (dwTemp1 != 0)
	{
		UINT_PTR dwTemp2 = __QWORD(dwTemp1 + OFFSET_EQUIP_PARTS);
		if (dwTemp2 != 0)
		{
			UINT_PTR dwTemp4 = __QWORD(dwTemp2 + OFFSET_PARTS_CODE);
			if (dwTemp4 != 0)
			{
				UINT_PTR dwEnName = dwTemp4;
				UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);

				GString strEnType;
				strEnType.SetBuffer(dwEnName);
				dwLen = strEnType.GetString(szEnType);

				GString strKrType;
				strKrType.SetBuffer(dwKrName);
				dwLen = strKrType.GetString(szKrType);
			}
		}
	}
}

void CInven::GetItemName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName)
{
	//0x26924D5 ItemNameRef_Draw_m513857538를 참고함
	// public class ItemNameRef : IDraw, public void Draw(PopupType popupType, Popup popup, Info info)
	UINT_PTR dwEnName = 0, dwKrName = 0;
	DWORD dwLen = 0;

	/*if (dwFlyweight != 0 && __DWORD(dwFlyweight + 0x08) != 0)
	{
		dwEnName = __DWORD(__DWORD(dwFlyweight + 0x08) + OFFSET_STRING_FROM_PTR);	// Line 123*/
	{
		dwEnName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_LANGUAGE), dwFlyweight);
		if (dwEnName != 0)
		{
			GString strEnName;
			strEnName.SetBuffer(dwEnName);
			dwLen = strEnName.GetString(szEnName);

			dwKrName = _ConvertEn2Kr(dwEnName);

			if (dwKrName != 0)
			{
				GString strKrName;
				strKrName.SetBuffer(dwKrName);
				dwLen = strKrName.GetString(szKrName);
			}
		}
	}
}

BOOL CInven::GetEquipItemType(UINT_PTR dwEquip, UINT_PTR dwFlyweight, WCHAR* szItemType)
{
	BOOL bRet = FALSE;
	if (dwEquip != 0 && dwFlyweight != 0 && szItemType != NULL)
	{
		UINT_PTR dwEquipItemType = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_ITEM_TYPE), dwEquip, dwFlyweight);
		if (dwEquipItemType != 0)
		{
			GString sEquipItemType;
			sEquipItemType.SetBuffer(dwEquipItemType);
			sEquipItemType.GetString(szItemType);
			bRet = TRUE;
		}
	}
	return bRet;
}

int CInven::GetEquipGrade(UINT_PTR dwFlyweight)
{
	int nGrade = 0;
	// internal bool <CheckUnsetItem>b__0(IntegratedGrade.Flyweight.Type grade) 
	// internal bool <SetAutoSettingList>b__8(Grade.Flyweight.Type checkGrade) 을 참고 private sealed class SellItemPopup.<>c__DisplayClass44_0
	if (dwFlyweight != 0)
	{
		UINT_PTR qwTemp1 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), dwFlyweight); // __DWORD(dwPair + 0x54);	// public Item.BinaryEquip Equip; public class Item.BinaryFlyweight
		if (qwTemp1 != 0)
		{
			UINT_PTR qwTemp2 = __QWORD(qwTemp1 + OFFSET_EQUP_GRADE);
			if (qwTemp2 != 0)
			{
				nGrade = __DWORD(qwTemp2 + OFFSET_ITEM_GRADE);
			}
		}
	}

	return nGrade;
}

BOOL CInven::GetItemPetInfo(UINT_PTR dwFlyweight, BOOL& bIsSuperPet, UINT_PTR& dwBinaryFlyweight, BOOL &bAutoHp, BOOL &bAutoMp)
{
	BOOL bIsPet = FALSE;
	UINT_PTR dwPetInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_PETINFO), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_BINARY_PET);
	dwBinaryFlyweight = dwPetInfo;
	if (dwPetInfo)
	{
		UINT_PTR dwDummyCode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PET_GET_DUMMY_CODE), dwPetInfo);
		if (dwDummyCode)
		{
			UINT_PTR dwVal1 = __QWORD(dwDummyCode + OFFSET_PET_BFLYWEIGHT);
			if (dwVal1)
			{
				bAutoHp = __BYTE(dwVal1 + 0x20);
				bAutoMp = __BYTE(dwVal1 + 0x21);
				UINT_PTR dwVal2 = __QWORD(dwVal1 + OFFSET_PET_BFLYWEIGHT_FUNCTION);
				if (dwVal2)
				{
					bIsPet = TRUE;
					bIsSuperPet = __BYTE(dwVal2 + 0x10);
				}
			}
		}
	}
	return bIsPet;
}

DWORD CInven::GetItemJobType(UINT_PTR dwFlyweight, DWORD& dwJobSetType)	// public enum JobSet.EType 
{
	DWORD dwJobType = 0;
	if (dwFlyweight)
	{
		UINT_PTR dwEquipInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_EQUIP);
		DEBUG_PRINT(dwEquipInfo);
		if (dwEquipInfo)
		{
			UINT_PTR dwJobInfo = __QWORD(dwEquipInfo + OFFSET_EQUIP_JOBSET);
			DEBUG_PRINT(dwJobInfo);
			if (dwJobInfo)
			{
				// public class JobSet.Binary : BinarySubflyweight<JobSet.Binary, JobSet>
				dwJobSetType = __DWORD(dwJobInfo + 0x18);
				dwJobType = __WORD(dwJobInfo + 0x1C);
			}
		}
	}

	return dwJobType;
}

DWORD CInven::RefreshBag(BOOL bPrint)
{
	//0x3A2D94B BagRenewal_SyncData_m1183798635	함수를 참고함
	m_dwBagCount = 0;
	memset(m_aryBagInfo, 0, sizeof(m_aryBagInfo));

	g_Pet.InitBagPetInfo();

	UINT_PTR dwInvenInfo = GetInvenInfo();

	// XMsg(L"[BagTest]=====001==============");
	if (dwInvenInfo != 0)
	{
		UINT_PTR dwBagItemTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BAG_GET_ITEM_TREE), dwInvenInfo);

		// XMsg(L"[BagTest]=====002==============");
		if (dwBagItemTree != 0)
		{
			UINT_PTR dwEnumerator[128] = { 0, };
			UINT_PTR dwEnumeratorInstance = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_INVEN_DICTIONARY_GET_ENUMERATOR_INSTANCE));
			CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DICTIONARY_GET_ENUMERATOR), (UINT_PTR)dwEnumerator, dwBagItemTree, dwEnumeratorInstance);
			// XMsg(L"[BagTest]=====003==============");

			//FuncParam3 fn_EnumeratorGetCurrent = (FuncParam3)Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_ENUMERATOR_GET_CURRENT);
			//DWORD dwEnumeratorGetCurrentInstance = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_INVEN_ENUMERATOR_GET_CURRENT_INSTANCE));
			//FuncParam2 fn_KeyValuePairGetValue = (FuncParam2)Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_KEY_VALUE_PAIR_GET_VALUE);
			//DWORD dwKeyValuePairGetValueInstance = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_INVEN_KEY_VALUE_PAIR_GET_VALUE_INSTANCE));
			if (dwEnumeratorInstance == 0/* || dwEnumeratorGetCurrentInstance == 0 || dwKeyValuePairGetValueInstance == 0*/)
				return 0;
			UINT_PTR dwEnumeratorMoveNextRuntimeMethodVar = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_INVEN_ENUMERATOR_MOVENEXT_RUNTIMEMETHOD));
			// XMsg(L"[BagTest]=====004==============");

			if (dwEnumeratorMoveNextRuntimeMethodVar != 0)
			{
				while (CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DICTIONARY_ENUMERATOR_MOVENEXT), (UINT_PTR)dwEnumerator, dwEnumeratorMoveNextRuntimeMethodVar))
				{
					UINT_PTR dwValue = __QWORD((UINT_PTR)dwEnumerator + 0x18);
					if (dwValue == 0) break;
					// XMsg(L"[BagTest]=====1==============");
					UINT_PTR dwBase = GetItemBase(dwValue);
					QWORD dwItemNo = GetBaseItemNo(dwBase);
					int dwItemCount = GetItemStackCount(dwValue);
					// public EQuickSlotPlace QuickSlotPlace;
					UINT_PTR dwFlyweight = GetItemFlyweight(dwBase);
					UINT_PTR dwEquip = GetItemEquipment(dwValue);

					if (dwEquip)
					{
						UINT_PTR dwDefaultFlyWeight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEFAULT_FLYWEIGHT), dwEquip);
						if (dwDefaultFlyWeight)
							m_aryBagInfo[m_dwBagCount].dwEnchantLevel = __DWORD(dwDefaultFlyWeight + 0x10);
					}

					UINT_PTR dwJobInfo = 0;
					UINT_PTR dwGenderInfo = 0;
					DWORD dwUseLevel = 0;
					DWORD dwHpValue = 0;
					DWORD dwMpValue = 0;
					UINT_PTR dwPetBinaryFlyweight = 0;
					// XMsg(L"[BagTest]=====2==============");

					m_aryBagInfo[m_dwBagCount].dwBind = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BASE_GET_BIND), dwBase);
					if (dwFlyweight != 0)
					{
						// XMsg(L"[BagTest]=====3==============(%d):%llX", m_dwBagCount, dwFlyweight);
						m_aryBagInfo[m_dwBagCount].dwItemIndex = __DWORD(dwFlyweight + 0x10);
						memset(m_aryBagInfo[m_dwBagCount].szEnName, 0, sizeof(m_aryBagInfo[m_dwBagCount].szEnName));
						memset(m_aryBagInfo[m_dwBagCount].szKrName, 0, sizeof(m_aryBagInfo[m_dwBagCount].szKrName));
						// XMsg(L"[BagTest]=====3-1==============");
						GetItemName(dwFlyweight, m_aryBagInfo[m_dwBagCount].szEnName, m_aryBagInfo[m_dwBagCount].szKrName);
						// XMsg(L"[BagTest]=====3-2==============");
						UINT_PTR dwEquipInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_EQUIP);
						// XMsg(L"[BagTest]=====3-3==============");
						if (dwEquipInfo != 0)
						{
							dwGenderInfo = __QWORD(dwEquipInfo + OFFSET_EQUIP_GENDER_INFO);
							dwJobInfo = __QWORD(dwEquipInfo + OFFSET_EQUIP_JOBSET);
							//m_aryBagInfo[m_dwBagCount].dwEquipTrade = __DWORD(dwEquipInfo + 0x08);
						}
						// XMsg(L"[BagTest]=====4==============");
						// public BinaryPotion Potion;
						UINT_PTR dwPotionInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARY_POTION), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_EQUIP + 4);
						if (dwPotionInfo != 0)
						{
							dwUseLevel = __DWORD(dwPotionInfo + 0x18);
							dwHpValue = __DWORD(dwPotionInfo + 0x1C);
							dwMpValue = __DWORD(dwPotionInfo + 0x20);
						}
						// XMsg(L"[BagTest]=====5==============");
						m_aryBagInfo[m_dwBagCount].dwSellPrice = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_SELLPRICE), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_TRADE - 8);
						m_aryBagInfo[m_dwBagCount].bShopSell = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_SHOPSELL), dwFlyweight) & 0xFF); // __BYTE(dwFlyweight + OFFSET_ITEM_TRADE - 3);
						m_aryBagInfo[m_dwBagCount].bStorage = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_STORAGE), dwFlyweight) & 0xFF); // __BYTE(dwFlyweight + OFFSET_ITEM_TRADE - 1);
						m_aryBagInfo[m_dwBagCount].bTrade = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_TRADE), dwFlyweight) & 0xFF); // __BYTE(dwFlyweight + OFFSET_ITEM_TRADE);
						m_aryBagInfo[m_dwBagCount].dwStrategy = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_GET_ISTRATEGY), dwFlyweight);
						m_aryBagInfo[m_dwBagCount].bIsExpired = (BOOL)(GetItemExpired(dwValue) & 0xFF);
						// XMsg(L"[BagTest]=====6==============");

						// XMsg(L"[BagTest]=====7==============");

						GetEquipTypeName(dwFlyweight, m_aryBagInfo[m_dwBagCount].szEquipEnName, m_aryBagInfo[m_dwBagCount].szEquipKrName);

						BOOL bIsSuperPet = FALSE;
						// XMsg(L"[BagTest]=====8==============");
						if (m_aryBagInfo[m_dwBagCount].bIsExpired == FALSE)
						{
							BOOL bAutoHp = FALSE, bAutoMp = FALSE;
							BOOL bIsPet = GetItemPetInfo(dwFlyweight, bIsSuperPet, dwPetBinaryFlyweight, bAutoHp, bAutoMp);
							if (bIsPet)
							{
								int nPetCount = g_Pet.GetBagPetCount();
								PPetInfo pPetInfo = g_Pet.GetBagPetInfo(nPetCount);
								int dwPetUniqueIdx = g_Pet.GetPetUniqueIdx(m_aryBagInfo[m_dwBagCount].szEnName);
								pPetInfo->dwItemPtr = dwValue;
								pPetInfo->dwItemFlyweight = dwFlyweight;
								pPetInfo->bIsSuperPet = bIsSuperPet;
								pPetInfo->nUniqueIdx = dwPetUniqueIdx;
								pPetInfo->bAutoHp = bAutoHp;
								pPetInfo->bAutoMp = bAutoMp;
								wcscpy(pPetInfo->wszEnName, m_aryBagInfo[m_dwBagCount].szEnName);
								g_Pet.SetBagPetCount(nPetCount + 1);
							}
						}

						// XMsg(L"[BagTest]=====9==============");
						UINT_PTR dwJewelInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_JEWEL), dwFlyweight); // __DWORD(dwFlyweight + OIFFSET_ITEM_JEWEL);
						if (dwJewelInfo)
						{
							UINT_PTR dwColorFlyweight = __QWORD(dwJewelInfo + 0x20);	// public JewelColor.Flyweight Color;
							UINT_PTR dwGradeFlyweight = __QWORD(dwJewelInfo + 0x28);
							if (dwColorFlyweight && dwGradeFlyweight)
							{
								m_aryBagInfo[m_dwBagCount].bIsJewel = TRUE;
								m_aryBagInfo[m_dwBagCount].dwJewelColor = __DWORD(dwColorFlyweight + OFFSET_JEWEL_COLER);
								m_aryBagInfo[m_dwBagCount].dwJewelGrade = __DWORD(dwGradeFlyweight + OFFSET_JEWEL_GRADE);
							}
						}
					}
					// XMsg(L"[BagTest]=====10==============");
					DWORD dwGender = 0;
					if (dwGenderInfo != 0)
					{
						dwGender = __WORD(dwGenderInfo + OFFSET_GENDER_INFO);
					}
					// XMsg(L"[BagTest]=====11==============");
					if (dwJobInfo != 0)
						m_aryBagInfo[m_dwBagCount].dwJob = __WORD(dwJobInfo + OFFSET_EQUIP_JOB_INFO);
					DWORD dwGrade = GetEquipGrade(dwFlyweight);
					// XMsg(L"[BagTest]=====12==============");
					m_aryBagInfo[m_dwBagCount].dwGrade = dwGrade;

					if (dwEquip != 0)
					{
						m_aryBagInfo[m_dwBagCount].bSealed = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_IS_SEALED), dwEquip) & 0xFF);
						UINT_PTR dwEquipLevelFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_LEVEL_FLYWEIGHT), dwEquip);
						if (dwEquipLevelFlyweight != 0)
						{
							m_aryBagInfo[m_dwBagCount].dwEquipLevel = __DWORD(dwEquipLevelFlyweight + OFFSET_EQUIP_LEVEL_VALUE);
							m_aryBagInfo[m_dwBagCount].bIsMaxLevel = __DWORD(dwEquipLevelFlyweight + OFFSET_EQUIP_IS_MAXLEVEL);

						}
						//m_aryBagInfo[m_dwBagCount].dwEquipMaxLevel = dwGrade * 5;
						m_aryBagInfo[m_dwBagCount].dwEquipMaxLevel = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_MAX_LEVEL), dwEquip);
						if (m_aryBagInfo[m_dwBagCount].bIsMaxLevel)
							m_aryBagInfo[m_dwBagCount].dwEquipMaxLevel = m_aryBagInfo[m_dwBagCount].dwEquipLevel;

						m_aryBagInfo[m_dwBagCount].dwEmblemFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_EMBLEM_FLYWEIGHT), dwEquip);
						m_aryBagInfo[m_dwBagCount].dwEmblemUpgradeFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_EMBLEM_UPGRADE_FLYWEIGHT), dwEquip);
						m_aryBagInfo[m_dwBagCount].bEquipable = (BOOL)(CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUITBAG_RENEWAL_IS_AVAILABLE_ITEM), dwValue, 1, 0) & 0xFF);
						m_aryBagInfo[m_dwBagCount].bIsLocked = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_IS_LOCKED), dwEquip) & 0xFF);

						/*DWORD dwType = GetItemType(dwValue);
						if (dwType == 4)
							m_aryBagInfo[m_dwBagCount].dwType = 8;*/
					}

					m_aryBagInfo[m_dwBagCount].qwPtr = dwValue;
					m_aryBagInfo[m_dwBagCount].dwNo = dwItemNo;
					m_aryBagInfo[m_dwBagCount].qwBase = dwBase;
					m_aryBagInfo[m_dwBagCount].dwCount = dwItemCount;
					m_aryBagInfo[m_dwBagCount].qwFlyweight = dwFlyweight;
					m_aryBagInfo[m_dwBagCount].dwEquip = dwEquip;
					m_aryBagInfo[m_dwBagCount].dwUseLevel = dwUseLevel;
					m_aryBagInfo[m_dwBagCount].dwHpValue = dwHpValue;
					m_aryBagInfo[m_dwBagCount].dwMpValue = dwMpValue;
					m_aryBagInfo[m_dwBagCount].dwGender = 0;
					if (m_aryBagInfo[m_dwBagCount].dwMpValue > 0)
						m_aryBagInfo[m_dwBagCount].dwType = 5;
					else if (m_aryBagInfo[m_dwBagCount].dwHpValue > 0)
						m_aryBagInfo[m_dwBagCount].dwType = 4;
					m_aryBagInfo[m_dwBagCount].nRemainDays = GetItemTermDay(dwValue);

					if (bPrint == TRUE)
					{
						XMsg(L"[Inven] (%d)=> name[%s][%s] equipname[%s][%s], no[%llX], ptr[%llX], base[%llX], count[%d], flyweight[%llX], equip[%X], job[%d], Equipable:[%d], Gender[%d], equipLv[%d], equipMaxLv[%d], Enchant:%d, grade[%X], useLv[%d], HP[%d], MP[%d], sealed[%d], SellPrice[%d], ShopSell[%d], Storage[%d], Trade[%d], type[%d], EmblemFlyweight[%X], EmblemUpgradeFlyweight[%X], Strategy:%llX, ItemIndex:%X, Expired:%d, PetBinaryFlyweight:%X, IsJewel:%d, JewelColor:%d, JewelGrade:%d, RemainDays:%d",
							m_dwBagCount, m_aryBagInfo[m_dwBagCount].szEnName, m_aryBagInfo[m_dwBagCount].szKrName, m_aryBagInfo[m_dwBagCount].szEquipKrName, m_aryBagInfo[m_dwBagCount].szEquipEnName, dwItemNo, dwValue, dwBase, dwItemCount, dwFlyweight, dwEquip,
							m_aryBagInfo[m_dwBagCount].dwJob, m_aryBagInfo[m_dwBagCount].bEquipable, m_aryBagInfo[m_dwBagCount].dwGender, m_aryBagInfo[m_dwBagCount].dwEquipLevel, m_aryBagInfo[m_dwBagCount].dwEquipMaxLevel, m_aryBagInfo[m_dwBagCount].dwEnchantLevel, m_aryBagInfo[m_dwBagCount].dwGrade,
							dwUseLevel, dwHpValue, dwMpValue,
							m_aryBagInfo[m_dwBagCount].bSealed, m_aryBagInfo[m_dwBagCount].dwSellPrice, m_aryBagInfo[m_dwBagCount].bShopSell,
							m_aryBagInfo[m_dwBagCount].bStorage, m_aryBagInfo[m_dwBagCount].bTrade, m_aryBagInfo[m_dwBagCount].dwType,
							m_aryBagInfo[m_dwBagCount].dwEmblemFlyweight, m_aryBagInfo[m_dwBagCount].dwEmblemUpgradeFlyweight, m_aryBagInfo[m_dwBagCount].dwStrategy, m_aryBagInfo[m_dwBagCount].dwItemIndex, m_aryBagInfo[m_dwBagCount].bIsExpired, dwPetBinaryFlyweight,
							m_aryBagInfo[m_dwBagCount].bIsJewel, m_aryBagInfo[m_dwBagCount].dwJewelColor, m_aryBagInfo[m_dwBagCount].dwJewelGrade, m_aryBagInfo[m_dwBagCount].nRemainDays);
					}
					m_dwBagCount++;
					// XMsg(L"[BagTest]=====13==============");
				}
			}
		}
	}

	if (bPrint)
	{
		for (int i = 0; i < g_Pet.GetBagPetCount(); i++)
		{
			PPetInfo pPetInfo = g_Pet.GetBagPetInfo(i);
			XMsg(L"[BagPet] %d => Flyweight:%llX, IsSuperPet:%d, UniqueIdx:%d", i + 1, pPetInfo->dwItemFlyweight, pPetInfo->bIsSuperPet, pPetInfo->nUniqueIdx);
		}
	}

	return m_dwBagCount;
}

int CInven::GetItemCount()
{
	return m_dwBagCount;
}

ItemInfo* CInven::GetItemInfo(int dwIndex)
{
	ItemInfo* pItemInfo = NULL;

	if (dwIndex < m_dwBagCount)
	{
		pItemInfo = &m_aryBagInfo[dwIndex];
	}

	return pItemInfo;
}

ItemInfo* CInven::GetItemInfoByItemNo(QWORD dwItemNo)
{
	ItemInfo* pItemInfo = NULL;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		ItemInfo* pTempInfo = &m_aryBagInfo[i];
		if (pTempInfo->dwNo == dwItemNo)
		{
			pItemInfo = pTempInfo;
			break;
		}
	}

	return pItemInfo;
}

BOOL CInven::IsEqualPotionLevel(ItemInfo* pItemInfo, int nLevel)
{
	BOOL bEqual = FALSE;
	DWORD dwItemLevel = GetPotionItemLevel(pItemInfo->szEnName);
	if (nLevel == -1)
		bEqual = TRUE;
	else if (dwItemLevel == nLevel)
		bEqual = TRUE;

	return bEqual;
}

int CInven::GetHpPotionCount(int nLevel)
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (m_aryBagInfo[dwIndex].dwType == 4 && m_aryBagInfo[dwIndex].dwHpValue > 0 && IsEqualPotionLevel(&m_aryBagInfo[dwIndex], nLevel) == TRUE)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}
	return dwCount;
}

int CInven::GetMpPotionCount(int nLevel)
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (m_aryBagInfo[dwIndex].dwType == 5 && m_aryBagInfo[dwIndex].dwMpValue > 0 && IsEqualPotionLevel(&m_aryBagInfo[dwIndex], nLevel) == TRUE)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}
	return dwCount;
}

int CInven::GetReturnSheetCount()
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szKrName, GD_STR_RETURN_SHEET_NAME) == 0)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}
	return dwCount;
}

void CInven::EquipItem(WCHAR* szItemName)
{
	// 0x24ED7AF BtnEquip_Equip_OnUp_m3176211669 함수를 참고
	QWORD dwItemNo = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szKrName, szItemName) == 0)
		{
			dwItemNo = m_aryBagInfo[dwIndex].dwNo;
			break;
		}
	}

	if (dwItemNo != 0)
		EquipItem(dwItemNo);
}

void CInven::EquipItem(QWORD qwItemNo, BOOL bUnequip/*=FALSE*/)
{
	if (bUnequip == FALSE)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_MOVE_BAG_TO_SUIT_SEND), qwItemNo, 0);
	}
	else
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_MOVE_SUIT_TO_BAG_SEND), qwItemNo);
	}
}

UINT_PTR CInven::GetSuitInfo()
{
	UINT_PTR dwSuitInfo = 0;
	UINT_PTR dwUserProperty = GetEntityUserProperty();

	if (dwUserProperty != 0)
	{
		dwSuitInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY_GET_SUIT), dwUserProperty);
	}

	return dwSuitInfo;
}

void CInven::RefreshSuit(BOOL bPrint)
{
	// Suit_SyncTree_m1584178355를 참고

	memset(m_arySuitInfo, 0, sizeof(m_arySuitInfo));
	m_dwSuitCount = 0;

	//XMsg(L"Suit===================1");
	UINT_PTR dwSuitInfo = GetSuitInfo();
	//XMsg(L"Suit===================2:%llX", dwSuitInfo);
	if (dwSuitInfo != 0)
	{
		//XMsg(L"Suit===================3");
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUIT_SET_HAS_DESTROYED_SUIT), dwSuitInfo, 0);
		//XMsg(L"Suit===================4");
		UINT_PTR dwSuitSlotTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUIT_GET_SLOT_TREE), dwSuitInfo);
		//XMsg(L"Suit===================5:%llX", dwSuitSlotTree);

		if (dwSuitSlotTree != 0)
		{
			UINT_PTR dwEnumerator[20] = { 0, };
			UINT_PTR dwEnumerator2[20] = { 0, };
			//XMsg(L"Suit===================4");
			UINT_PTR dwGetEnumeratorInstance = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_SUIT_DICTIONARY_GET_ENUMERATOR_INSTANCE));
			//XMsg(L"Suit===================5");
			if (dwGetEnumeratorInstance == 0)
				return;
			CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUIT_DICTIONARY_GET_ENUMERATOR), (UINT_PTR)dwEnumerator, dwSuitSlotTree, dwGetEnumeratorInstance);
			//XMsg(L"Suit===================6");
			memcpy((void*)dwEnumerator2, (void*)dwEnumerator, sizeof(dwEnumerator));
			UINT_PTR dwEnumeratorMoveNextRuntimeMethod = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_SUIT_ITEMS_MOVE_NEXT_RUNTIME_METHOD));
			//XMsg(L"Suit===================7:%llX", dwEnumeratorMoveNextRuntimeMethod);

			if (dwEnumeratorMoveNextRuntimeMethod != 0)
			{
				//XMsg(L"Suit===================8");
				while (CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUIT_ENUMERATOR_MOVENEXT), (UINT_PTR)dwEnumerator2, dwEnumeratorMoveNextRuntimeMethod))
				{
					//XMsg(L"Suit===================9");
					CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_DICT_SUIT_GET_CURRENT), (UINT_PTR)dwEnumerator, (UINT_PTR)dwEnumerator2, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_SUIT_DICT_INSTANCE)));
					//XMsg(L"Suit===================11:%llX", dwEnumerator);
					UINT_PTR dwValue = __QWORD((UINT_PTR)dwEnumerator + 0x10);
					UINT_PTR dwBase = 0;
					QWORD dwItemNo = 0;
					DWORD dwItemCount = 0;
					UINT_PTR dwEquip = 0;
					UINT_PTR dwFlyweight = 0;
					UINT_PTR dwJobInfo = 0;
					UINT_PTR dwGenderInfo = 0;
					DWORD dwGender = 0;
					DWORD dwJob = 0;
					//XMsg(L"Suit===================12:%llX", dwValue);

					if (dwValue != 0)
					{
						dwBase = GetItemBase(dwValue);
						dwItemCount = GetItemStackCount(dwValue);
						dwEquip = GetItemEquipment(dwValue);
					}

					//XMsg(L"Suit===================13");
					if (dwBase != 0)
					{
						dwFlyweight = GetItemFlyweight(dwBase);
						dwItemNo = GetBaseItemNo(dwBase);
					}

					//XMsg(L"Suit===================14");
					if (dwFlyweight != 0)
					{
						GetItemName(dwFlyweight, m_arySuitInfo[m_dwSuitCount].szEnName, m_arySuitInfo[m_dwSuitCount].szKrName);
						//XMsg(L"Suit===================15");
						//m_arySuitInfo[m_dwSuitCount].dwType = GetItemType(dwValue);
						GetEquipTypeName(dwFlyweight, m_arySuitInfo[m_dwSuitCount].szEquipEnName, m_arySuitInfo[m_dwSuitCount].szEquipKrName);
						//XMsg(L"Suit===================16");
						UINT_PTR dwTemp1 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), dwFlyweight); // __DWORD(dwFlyweight + OFFSET_ITEM_EQUIP);
						//XMsg(L"Suit===================17");
						if (dwTemp1)
						{
							dwJobInfo = __QWORD(dwTemp1 + OFFSET_EQUIP_JOBSET);
							dwGenderInfo = __QWORD(dwTemp1 + OFFSET_EQUIP_GENDER_INFO);
							UINT_PTR dwTemp2 = __QWORD(dwTemp1 + OFFSET_ITEM_UPGRADE);
							if (dwTemp2)
								m_arySuitInfo[m_dwSuitCount].dwEnchantMaxLevel = __DWORD(dwTemp2 + OFFSET_ENCHANT_MAX_LEVEL);
							m_arySuitInfo[m_dwSuitCount].bIsUnique = __BYTE(dwTemp1 + OFFSET_EQUIP_UNIQUE);
						}
						//XMsg(L"Suit===================18");
					}

					if (dwGenderInfo != 0/* && __DWORD(dwGenderInfo + 0x1C) != 0*/)
					{
						dwGender = __WORD(dwGenderInfo + OFFSET_GENDER_INFO);
					}
					//XMsg(L"Suit===================19");
					if (dwJobInfo != 0)
					{
						dwJob = __DWORD(dwJobInfo + OFFSET_EQUIP_JOB_INFO);
					}
					//XMsg(L"Suit===================20");
					if (dwEquip != 0)
					{
						UINT_PTR dwEquipLevelFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_LEVEL_FLYWEIGHT), dwEquip);
						if (dwEquipLevelFlyweight != 0)
						{
							m_arySuitInfo[m_dwSuitCount].dwEquipLevel = __DWORD(dwEquipLevelFlyweight + OFFSET_EQUIP_LEVEL_VALUE);
							m_arySuitInfo[m_dwSuitCount].bIsMaxLevel = __DWORD(dwEquipLevelFlyweight + OFFSET_EQUIP_IS_MAXLEVEL);
						}
						m_arySuitInfo[m_dwSuitCount].bSealed = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_IS_SEALED), dwEquip) & 0xFF);

						// Enchant_isAvailableItem_m3395139742, At the end of function
						UINT_PTR dwDefaultFlyWeight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEFAULT_FLYWEIGHT), dwEquip);
						if (dwDefaultFlyWeight)
							m_arySuitInfo[m_dwSuitCount].dwEnchantLevel = __DWORD(dwDefaultFlyWeight + 0x10);

						m_arySuitInfo[m_dwSuitCount].dwEmblemFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_EMBLEM_FLYWEIGHT), dwEquip);
						m_arySuitInfo[m_dwSuitCount].dwEmblemUpgradeFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_EMBLEM_UPGRADE_FLYWEIGHT), dwEquip);

						m_arySuitInfo[m_dwSuitCount].dwPotentialGrade = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_POTENTIAL_GRADE), dwEquip);
						m_arySuitInfo[m_dwSuitCount].bValued = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_VALUED), dwEquip) & 0xFF);
					}
					//XMsg(L"Suit===================21");

					m_arySuitInfo[m_dwSuitCount].qwPtr = dwValue;
					m_arySuitInfo[m_dwSuitCount].dwNo = dwItemNo;
					m_arySuitInfo[m_dwSuitCount].qwFlyweight = dwFlyweight;
					m_arySuitInfo[m_dwSuitCount].qwBase = dwBase;
					m_arySuitInfo[m_dwSuitCount].dwEquip = dwEquip;
					DWORD dwGrade = GetEquipGrade(dwFlyweight);
					m_arySuitInfo[m_dwSuitCount].dwGrade = dwGrade;
					//m_arySuitInfo[m_dwSuitCount].dwEquipMaxLevel = dwGrade * 5;
					m_arySuitInfo[m_dwSuitCount].dwEquipMaxLevel = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_MAX_LEVEL), dwEquip);
					if (m_arySuitInfo[m_dwSuitCount].bIsMaxLevel)
						m_arySuitInfo[m_dwSuitCount].dwEquipMaxLevel = m_arySuitInfo[m_dwSuitCount].dwEquipLevel;
					//XMsg(L"Suit===================22");

					if (bPrint == TRUE)
					{
						XMsg(L"[Suit] name[%s][%s], equip_name[%s][%s], no[%llX], ptr[%llX], base[%llX], count[%d], flyweight[%X], equip[%llX], Job[%d], Gender[%d], EquipLevel[%d] (%d), EquipMaxLevel[%d], Grade[%d], bSealed[%d], bIsUnique[%d], EnchantLevel[%d], MaxEnchantLevel[%d], PotentialGrade[%d], Valuated[%d]",
							m_arySuitInfo[m_dwSuitCount].szKrName, m_arySuitInfo[m_dwSuitCount].szEnName, m_arySuitInfo[m_dwSuitCount].szEquipKrName, m_arySuitInfo[m_dwSuitCount].szEquipEnName, dwItemNo, dwValue, dwBase, dwItemCount, dwFlyweight, dwEquip, dwJob, dwGender, m_arySuitInfo[m_dwSuitCount].dwEquipLevel, m_arySuitInfo[m_dwSuitCount].bIsMaxLevel, m_arySuitInfo[m_dwSuitCount].dwEquipMaxLevel, m_arySuitInfo[m_dwSuitCount].dwGrade, m_arySuitInfo[m_dwSuitCount].bSealed, m_arySuitInfo[m_dwSuitCount].bIsUnique, m_arySuitInfo[m_dwSuitCount].dwEnchantLevel, m_arySuitInfo[m_dwSuitCount].dwEnchantMaxLevel,
							m_arySuitInfo[m_dwSuitCount].dwPotentialGrade, m_arySuitInfo[m_dwSuitCount].bValued);
					}

					m_dwSuitCount++;
				}
			}
		}
	}
}

void CInven::ShowDisassemble()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SHOW_DISASSEMBLE_ONUP));
}

DWORD CInven::IsShowDisassemble()
{
	DWORD dwIsShow = 0;

	UINT_PTR dwBagRenewal = __Field(ADDR_FUNC_INVEN_FIELD_GET_BAGRENEWAL);

	if (dwBagRenewal != 0)
	{
		UINT_PTR dwDisassembleNew = __Field(ADDR_FUNC_INVEN_FIELD_DISASSEMBLENEW);
		if (dwDisassembleNew != 0)
		{
			//DWORD dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DISASSEMBLENEW_GET_CONTROL), dwDisassembleNew);

			//if (dwControl != 0)
			{
				dwIsShow = 1;
			}
		}
	}

	return dwIsShow;
}

void CInven::DisassembleAll()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DISASSEMBLE_ALL_ONUP));
}

DWORD CInven::GetDisassembleCount()
{
	DWORD dwCount = 0;

	UINT_PTR dwDisassembleNew = __Field(ADDR_FUNC_INVEN_FIELD_DISASSEMBLENEW);
	if (dwDisassembleNew != 0)
	{
		UINT_PTR dwItemList = __QWORD(dwDisassembleNew + OFFSET_DISSASEMBLE_SELECTED);
		if (dwItemList != 0)
			dwCount = List_Get_Count(dwItemList);
	}

	return dwCount;
}

void CInven::ConfirmDisassemble()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DISASSEMBLE_CONFIRM_ONUP));
}

BOOL CInven::IsOpenCheckUniqueItem()
{
	return __IsValidField(ADDR_FUNC_INVEN_FIELD_GET_DISASSEMBLE_WARNING_POPUP);
}

void CInven::CloseCheckUniqueItem()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_CLOSE_CHECK_UNIQUE_ITEM));
}


void CInven::ConfirmDisassembleResult()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_DISASSEMBLERESULT_CONFIRM_ONUP));
}

void CInven::ShowSellItemDialog()
{
	UINT_PTR dwParam[4];
	memset(dwParam, 0, sizeof(dwParam));
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SHOW_SELLITEMPOPUP_ONUP), (UINT_PTR)dwParam);
}

UINT_PTR CInven::GetSellItemPopup()
{
	UINT_PTR dwSellItemPopup = 0;

	UINT_PTR dwBagRenewal = __Field(ADDR_FUNC_INVEN_FIELD_GET_BAGRENEWAL);

	if (dwBagRenewal != 0)
	{
		dwSellItemPopup = __Field(ADDR_FUNC_INVEN_FIELD_SELLITEMPOPUP);
	}

	return dwSellItemPopup;
}

void CInven::ClickSellButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELLITEMPOPUP_SELLITEM_ONUP));
}

DWORD CInven::GetSellItemCount()
{
	DWORD dwCount = 0;

	UINT_PTR dwSellItemPopup = __Field(ADDR_FUNC_INVEN_FIELD_SELLITEMPOPUP);
	if (dwSellItemPopup != 0)
	{
		UINT_PTR dwItemList = __QWORD(dwSellItemPopup + OFFSET_SELECTED_ITEM_LIST);
		if (dwItemList != 0)
			dwCount = List_Get_Count(dwItemList);
	}

	return dwCount;
}

int CInven::GetSellItemAllStackCount()
{
	int dwCount = 0;

	UINT_PTR dwSellItemPopup = __Field(ADDR_FUNC_INVEN_FIELD_SELLITEMPOPUP);
	if (dwSellItemPopup != 0)
	{
		UINT_PTR dwItemList = __QWORD(dwSellItemPopup + OFFSET_SELECTED_ITEM_LIST);
		if (dwItemList != 0)
		{
			int nCount = List_Get_Count(dwItemList);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwItem = List_Get_Item(dwItemList, i);
				int dwStackCount = 0;
				if (dwItem)
					dwStackCount = __DWORD(dwItem + OFFSET_SELLITEM_STACK_COUNT);
				dwCount += dwStackCount;
			}
		}
	}

	return dwCount;
}

void CInven::ClickConfirmSellButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELLITEM_CONFIRM_ONUP));
}

void CInven::ClickCancelSellButton()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELLITEM_CANCEL_ONUP));
}

UINT_PTR CInven::GetSellItemWarningPopup()
{
	return __Field(ADDR_FUNC_INVEN_SELLITEM_SELL_WARNING_POPUP);
}

UINT_PTR CInven::GetSellItemInfoPopup()
{
	return __Field(ADDR_FUNC_GET_SELLITEM_INFO_POPUP);
}

void CInven::ConfirmSellItemWarningPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELLITEM_CONFIRM_WARNING_ONUP));
}

void CInven::CancelSellWarningPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_SELLITEM_CANCEL_WARNING_ONUP));
}

UINT_PTR CInven::GetQuickEquipManager()
{
	UINT_PTR dwShowWnd = 0;

	UINT_PTR dwQuickEquipManagerField = __Field(ADDR_FUNC_INVEN_FIELD_GET_QUICK_EQUIP_MANAGER);
	if (dwQuickEquipManagerField != 0)
	{
		dwShowWnd = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_QUICK_EQUIP_MANAGER_GET_VISIBLEINFO), dwQuickEquipManagerField);
	}

	return dwShowWnd;
}

BOOL CInven::IsQuickEquipManagerOpen()
{
	UINT_PTR qwInfo = GetQuickEquipManager();
	if (qwInfo)
	{
		return __BYTE(qwInfo + 0x11) && __BYTE(qwInfo + 0x10);
	}

	return FALSE;
}

QWORD CInven::GetQuickEquipItemNo()
{
	QWORD dwItemNo = 0;

	UINT_PTR dwShowWnd = GetQuickEquipManager();
	if (dwShowWnd != 0)
	{
		dwItemNo = __QWORD(dwShowWnd + 0x18);	// public class QuickEquipManager.ComparedInfo , private ulong <ItemNo>k__BackingField;
		if (dwItemNo == 0)
		{
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_EQUIP_MANAGER_GET_ITEM), dwShowWnd);
			if (dwItem)
			{
				UINT_PTR dwBase = GetItemBase(dwItem);
				if (dwBase)
					dwItemNo = GetBaseItemNo(dwBase);
			}
		}
		//XMsg(L"[Inven] Quick Equip Item No = [%X][%llX]", dwShowWnd, dwItemNo);
	}

	return dwItemNo;
}

void CInven::QuickEquip()
{
	UINT_PTR dwEquip = 0;
	QWORD dwItemNo = GetQuickEquipItemNo();

	if (dwItemNo != 0)
	{
		XMsg(L"[Inven] Quick Equip");
		UINT_PTR dwQuickEquipManagerField = __Field(ADDR_FUNC_INVEN_FIELD_GET_QUICK_EQUIP_MANAGER);
		if (dwQuickEquipManagerField)
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_EQUIP_CONFIRM_ONUP), dwQuickEquipManagerField);
	}
}

BOOL CInven::QuickEquipConfrim()
{
	UINT_PTR dwQuickEquipManagerField = __Field(ADDR_FUNC_INVEN_FIELD_GET_QUICK_EQUIP_MANAGER);
	if (dwQuickEquipManagerField)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_EQUIP_CONFIRM_ONUP), dwQuickEquipManagerField);
	}
	return TRUE;
}

BOOL CInven::QuickEquipClose()
{
	UINT_PTR dwQuickEquipManagerField = __Field(ADDR_FUNC_INVEN_FIELD_GET_QUICK_EQUIP_MANAGER);
	if (dwQuickEquipManagerField)
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_EQUIP_CLOSE_ONUP));
	}
	return TRUE;
}

BOOL CInven::IsExistDirectMoveStone()
{
	BOOL bExist = FALSE;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (m_aryBagInfo[dwIndex].dwType == 0)
		{
			if (wcscmp(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_TELEPORT_STONE_NAME) == 0)
			{
				XMsg(L"[Inven] Exist Direct Move Stone.");
				bExist = TRUE;
				break;
			}
		}
	}

	return bExist;
}

void CInven::ReturnVillage()
{
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		//if (m_aryBagInfo[dwIndex].dwType == 5)
		{
			if (wcscmp(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_RETURN_SHEET_NAME) == 0)
			{
				CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_USE_RETURN_ITEM_SEND), m_aryBagInfo[dwIndex].dwNo);
				break;
			}
		}
	}
}

BOOL CInven::IsExistChargeAutoPlayTime()
{
	BOOL bExist = FALSE;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (m_aryBagInfo[dwIndex].dwType == 0)
		{
			if ((((wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_AUTO_PLAY_CHARGE_ITEM_NAME_1) != NULL) ||
				(wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_AUTO_PLAY_CHARGE_ITEM_NAME_2) != NULL)) &&
				wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_EXCHANGE_TICKET) == NULL) ||
				wcscmp(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"AutoHuntPotion_30Min") == 0 ||
				wcscmp(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)L"自動戰鬥 補充券(30分)") == 0)
			{
				XMsg(L"[Inven] Exist Auto Play Charge Item.");
				bExist = TRUE;
				break;
			}
		}
	}

	return bExist;
}

void CInven::UseChargeAutoPlayTime()
{
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (m_aryBagInfo[dwIndex].dwType == 0)
		{
			// GD_STR_ITEM_NAME_RANDOM_BOX
			if ((((wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_AUTO_PLAY_CHARGE_ITEM_NAME_1) != NULL) ||
				(wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_AUTO_PLAY_CHARGE_ITEM_NAME_2) != NULL)) &&
				wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_EXCHANGE_TICKET) == NULL) ||
				wcscmp(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"AutoHuntPotion_30Min") == 0 ||
				wcscmp(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)L"自動戰鬥 補充券(30分)") == 0)
			{
				XMsg(L"[Inven] Use charge auto play time. %s, %s, %llX", m_aryBagInfo[dwIndex].szKrName, m_aryBagInfo[dwIndex].szEnName, m_aryBagInfo[dwIndex].dwNo);
				CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_AUTO_HUNT_POTION_SEND), m_aryBagInfo[dwIndex].dwNo);
				break;
			}
		}
	}
}

void CInven::UseDirectMoveStone()
{
	if (!IsDirectMoving())
	{
		return;
	}
	XMsg(L"[DirectMoveStone] Try Use direct move stone");
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_DIRECT_MOVE_ON_UP));
}

DWORD CInven::GetMiniTicketCount()
{
	DWORD dwCount = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_MINI_TICKET_ITEM_NAME) != NULL)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}

	return dwCount;
}

DWORD CInven::GetEvolvingCoinCount()
{
	DWORD dwCount = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_EVOLVING_COIN_ITEM_NAME) != NULL)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}

	return dwCount;
}

DWORD CInven::GetReviveItemCount1()
{
	DWORD dwCount = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_DESTINY_WHEEL_ITEM_NAME) != NULL)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}

	return dwCount;
}

DWORD CInven::GetReviveItemCount2()
{
	DWORD dwCount = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)GD_STR_BEYOND_WHEEL_ITEM_NAME) != NULL)
		{
			dwCount += m_aryBagInfo[dwIndex].dwCount;
		}
	}

	return dwCount;
}

QWORD CInven::GetItemNo(const WCHAR* szItemName, BOOL bExceptCoupon/*=FALSE*/)
{
	QWORD dwItemNo = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szKrName, szItemName) == 0)
		{
			if (bExceptCoupon)
			{
				//XMsg(L"[ExpandStorageItem] English Name is [%s]", m_aryBagInfo[dwIndex].szKrName);
				if (wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"_Coupon") != NULL)
					continue;
			}
			dwItemNo = m_aryBagInfo[dwIndex].dwNo;
			break;
		}
	}

	return dwItemNo;
}

PItemInfo CInven::GetItemInfoByWName(const WCHAR* szItemName, BOOL bExceptCoupon/*=FALSE*/)
{
	PItemInfo pItemInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szKrName, szItemName) == 0)
		{
			if (bExceptCoupon)
			{
				//XMsg(L"[ExpandStorageItem] English Name is [%s]", m_aryBagInfo[dwIndex].szEnName);
				if (wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"_Coupon") != NULL)
					continue;
			}
			pItemInfo = &m_aryBagInfo[dwIndex];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetBagItemInfoMaxGrade(WCHAR* szItemName)
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	int nLevel = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, szItemName) != NULL)
		{
			if ((int)m_aryBagInfo[dwIndex].dwGrade > nMaxGrade ||
				((int)m_aryBagInfo[dwIndex].dwGrade == nMaxGrade && (int)m_aryBagInfo[dwIndex].dwEquipLevel > nLevel))
			{
				nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
				nLevel = m_aryBagInfo[dwIndex].dwEquipLevel;
				pItemInfo = &m_aryBagInfo[dwIndex];
				break;
			}
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetBagItemInfoMaxGrade(const WCHAR* szItemName)
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcsstr(m_aryBagInfo[dwIndex].szKrName, (WCHAR*)szItemName) != NULL && (int)m_aryBagInfo[dwIndex].dwGrade > nMaxGrade)
		{
			nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
			pItemInfo = &m_aryBagInfo[dwIndex];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetSuitItemInfo(const WCHAR* szItemName)
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	for (int dwIndex = 0; dwIndex < m_dwSuitCount; dwIndex++)
	{
		if (wcsstr(m_arySuitInfo[dwIndex].szKrName, (WCHAR*)szItemName) != NULL)
		{
			pItemInfo = &m_arySuitInfo[dwIndex];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetQuestRewardBoxInfo(BOOL &bIsJobSelectBox)
{
	PItemInfo pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (IsRemainDateValid(&m_aryBagInfo[nIndex]) == FALSE)
			continue;

		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)L"Comeback_Unique_Weapon") != NULL)
		{
			pItemInfo = &m_aryBagInfo[nIndex];
			bIsJobSelectBox = TRUE;
			break;
		}

		for (int j = e_Equip_Unique; j < E_Equip_Grade_Num; j++)
		{
			WCHAR wszTemp[MAX_STRING_LEN] = { 0, };
			wcscpy(wszTemp, GD_STR_ALL_BOX_WEAPON);
			wcscat(wszTemp, g_aryEquipGradeWideString[j]);
			if (wcscmp(m_aryBagInfo[nIndex].szEnName, wszTemp) == 0)
			{
				bIsJobSelectBox = TRUE;
				pItemInfo = &m_aryBagInfo[nIndex];
				break;
			}

			memset(wszTemp, 0, sizeof(wszTemp));
			wcscpy(wszTemp, GD_STR_ALL_BOX_ARMOR);
			wcscat(wszTemp, g_aryEquipGradeWideString[j]);
			if (wcscmp(m_aryBagInfo[nIndex].szEnName, wszTemp) == 0)
			{
				bIsJobSelectBox = TRUE;
				pItemInfo = &m_aryBagInfo[nIndex];
				break;
			}
		}

		if (pItemInfo)
			break;
	}

	return pItemInfo;
}

UINT_PTR CInven::GetItemPopupBoxInfoChoicePopupField()
{
	return __Field(ADDR_FUNC_FIELD_GET_ITEM_POPUP_BOX_INFO_CHOICE_POPUP);
}

UINT_PTR CInven::GetItemPopupBoxInfoChoicePopupControl()
{
	UINT_PTR dwPopupControl = 0;
	UINT_PTR dwPopupField = GetItemPopupBoxInfoChoicePopupField();
	if (dwPopupField != 0)
	{
		dwPopupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_POPUP_BOX_INFO_CHOICE_POPUP_GET_CONTROL), dwPopupField);
	}
	return dwPopupControl;
}

int CInven::GetClassChoiceBoxIndex()
{
	int nIdx = -1;

	E_JobBranch_Type nBranchType = GetJobBranchType((E_JobType)g_Character.GetCurJob());
	UINT_PTR dwPopupControl = GetItemPopupBoxInfoChoicePopupControl();
	if (dwPopupControl != 0)
	{
		UINT_PTR dwItemList = __QWORD(dwPopupControl + OFFSET_CHOICE_POPUP_ITEM_LIST);
		if (dwItemList != 0)
		{
			int nCount = _CUIListNew_get_Count(dwItemList);
			XMsg(L"ChoiceBox Item Count (%d)", nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwListItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LISTNEW_SEARCH), dwItemList, i);

				if (dwListItem != 0)
				{
					UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);

					if (nCount <= 5)
					{
						UINT_PTR dwItemName = __QWORD(dwItem + OFFSET_ITEMINFO_NAME);
						WCHAR wszItemName[MAX_STRING_LEN] = { 0, };
						_CUIText_GetText(dwItemName, wszItemName);

						XMsg(L"ChoiceBox (%d) -> Name:[%s]", i + 1, wszItemName);

						if (wcsstr(wszItemName, g_aryBranchTypeString[nBranchType]) != NULL)
						{
							nIdx = i;
							break;
						}
					}
					else
					{
						UINT_PTR dwItemSlot = __QWORD(dwItem + OFFSET_ITEMINFO_CUITEM_SLOT);
						if (dwItemSlot)
						{
							UINT_PTR dwFlyweight = __QWORD(dwItemSlot + OFFSET_ITEMSLOT_FLYWEIGHT);
							DEBUG_PRINT(dwFlyweight);
							DWORD dwJobSetType = 0;
							DWORD dwJobType = GetItemJobType(dwFlyweight, dwJobSetType);
							XMsg(L"[%d] JobTypeCompare JobSetType:[%d] SlotType :[%d] MyJob [%d] Branch: [%d]", i + 1, dwJobSetType, dwJobType, g_Character.GetCurJob(), nBranchType + 1);
							if (dwJobType > 0 && ((dwJobSetType == 2 && dwJobType == nBranchType + 1) || (dwJobSetType >= 3 && dwJobType == g_Character.GetCurJob())))
							{
								nIdx = i;
								break;
							}
						}
					}
				}
			}
		}
	}

	return nIdx;
}

void CInven::CheckChoiceBoxItem(int dwIndex)
{
	UINT_PTR dwPopupControl = GetItemPopupBoxInfoChoicePopupControl();
	if (dwPopupControl != 0)
	{
		UINT_PTR dwItemList = __QWORD(dwPopupControl + OFFSET_CHOICE_POPUP_ITEM_LIST);
		if (dwItemList != 0)
		{
			int nItemCount = _CUIListNew_get_Count(dwItemList);
			XMsg(L"ChoiceBox List Item Count:%d/%d", dwIndex, nItemCount);
			if (dwIndex >= nItemCount)
				return;
			UINT_PTR dwListItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LISTNEW_SEARCH), dwItemList, dwIndex);
			DEBUG_PRINT(dwListItem);
			if (dwListItem != 0)
			{
				UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
				DEBUG_PRINT(dwItem);
				UINT_PTR dwCheckButton = __QWORD(dwItem + OFFSET_ITEMINFO_BTN);	// private void LoadComplete(ItemPopupBoxInfoChoicePopup objectControl)
				DEBUG_PRINT(dwCheckButton);
				if (dwCheckButton != 0)
				{
					UINT_PTR dwHandler = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_GET_HANDLER), dwCheckButton);
					DEBUG_PRINT(dwHandler);
					if (dwHandler != 0)
					{
						CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHOICE_POPUP_ITEM_CHECK_ON_UP), dwHandler);
					}
				}
			}
		}
	}
}

void CInven::ClickUseChoiceBox()
{
	UINT_PTR dwPopupControl = GetItemPopupBoxInfoChoicePopupControl();
	if (dwPopupControl != 0)
	{
		UINT_PTR dwBtnUse = __QWORD(dwPopupControl + OFFSET_CHOICE_POPUP_BTN_USE);
		if (dwBtnUse != 0)
		{
			//UINT_PTR dwHandler = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_GET_HANDLER), dwBtnUse);
			//_Static_set_Temp(dwBtnUse);
			//CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHOICE_BOX_BTN_USE_ON_UP), dwHandler);
			CUIButtonTouch(dwBtnUse);
		}
	}
}

void CInven::CloseChoiceBoxResult()
{
	UINT_PTR dwStaticInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHOICE_BOX_STATICE_INSTANCE));
	if (dwStaticInstance != 0)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHOICE_BOX_CLOSE_ALL), dwStaticInstance);
	}
}

QWORD CInven::GetQuestRewardRandomBox()
{
	QWORD dwItemNo = 0;

	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (IsRemainDateValid(&m_aryBagInfo[dwIndex]) == FALSE) continue;
		if (wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)GD_STR_QUEST_REWARD_RANDOM_BOX) != NULL ||
			(wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"NU_Event_") == NULL && wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)GD_STR_BOX_PACKAGE_PREFIX) != NULL &&
			(wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)GD_STR_WEAPON_EQUIP_NAME_UNDERLINE) != NULL || wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)GD_STR_ARMOR_EQUIP_NAME_UNDERLINE) != NULL)) ||
			(wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)GD_STR_BOXPACKAGE_JEWEL_BOX) != NULL && wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"TradeBox_") == NULL) ||
			wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"RandomBox_GuildDungeon_Persnal_") != NULL)
		{
			dwItemNo = m_aryBagInfo[dwIndex].dwNo;
			break;
		}

		if(wcscmp(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"NU_Event_BoxPackage_Armor_Legendary_Name") != 0 &&
			wcscmp(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"NU_Event_BoxPackage_Weapon_Legendary_Name") != 0 &&
			wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"NU_Event_BoxPackage_") != NULL && 
			(wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"_Armor_Legendary_Name") != NULL || wcsstr(m_aryBagInfo[dwIndex].szEnName, (WCHAR*)L"_Weapon_Legendary_Name") != NULL))
		{
			dwItemNo = m_aryBagInfo[dwIndex].dwNo;
			break;
		}
	}

	return dwItemNo;
}

void CInven::OpenQuestRewardRandomBox(QWORD dwItemNo)
{
	if (dwItemNo != 0)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_USE_RANDOM_BOX_SEND), dwItemNo);
	}
}

UINT_PTR GetRandomBoxResultPopupCtrl()
{
	UINT_PTR qwCtrl = 0;
	UINT_PTR qwPopup = __Field(ADDR_FUNC_INVEN_FIELD_GET_RANDOM_BOX_RESULT_POPUP);
	if (qwPopup)
		qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_RANDOMBOX_CTRL), qwPopup);
	return qwCtrl;
}

BOOL CInven::IsOpenRandomBoxResultPopup()
{
	UINT_PTR qwCtrl = GetRandomBoxResultPopupCtrl();
	return qwCtrl != 0;
}

BOOL CInven::CloseRandomBoxResultPopup()
{
	static int s_nCloseResult = 0;
	BOOL bClose = FALSE;
	if (IsOpenRandomBoxResultPopup() == TRUE)
	{
		//if (s_nCloseResult % 2 == 0)
		{
			UINT_PTR qwCtrl = GetRandomBoxResultPopupCtrl();
			if (qwCtrl)
			{
				UINT_PTR qwBtn = __QWORD(qwCtrl + OFFSET_RABDOMBOX_CONFIRM);
				if (qwBtn)
				{
					CUIButtonTouch(qwBtn);
					bClose = TRUE;
				}
			}
		}
		/*else
		{
			_SendLog(L"關閉箱子結果單床(2)");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_CLOSE_RANDOM_BOX_RESULT_POPUP));
			bClose = TRUE;
		}*/
		s_nCloseResult++;
	}
	return bClose;
}

void CInven::OpenBoxPackage(PItemInfo pItemInfo)
{
	if (pItemInfo)
	{
		CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_OPEN_BOX_PACKAGE_SEND), pItemInfo->dwNo, pItemInfo->dwStrategy, pItemInfo->dwCount, 0);
	}
}

BOOL CInven::IsOpenBoxInfoSuccessPopup()
{
	return __IsValidField(ADDR_FUNC_INVEN_FIELD_GET_BOX_INFO_SUCCESS_POPUP);
}

BOOL CInven::CloseBoxInfoSuccessPopup()
{
	BOOL bClose = FALSE;
	if (IsOpenBoxInfoSuccessPopup() == TRUE)
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_BOX_INFO_SUCCESS_POPUP_CLOSE));
		bClose = TRUE;
	}
	return bClose;
}

void CInven::UseExpandBagTicket(QWORD dwItemNo, int nItemCount)
{
	if (dwItemNo != 0)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_USE_EXPAND_BAG_TICKET_SEND), dwItemNo, nItemCount);
	}
}

void CInven::UseExpandStorageTicket(QWORD dwItemNo)
{
	if (dwItemNo != 0)
	{
		UINT_PTR dwStorageFlyweight = GetStorageFlyweight();
		if (dwStorageFlyweight != 0)
		{
			UINT_PTR dwNextFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_FLYWEIGHT_GET_NEXT), dwStorageFlyweight);
			if (dwNextFlyweight != 0)
			{
				UINT_PTR dwIndex = __WORD(dwNextFlyweight + OFFSET_STORAGE_INDEX);
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_USE_EXPAND_STORAGE_TICKET_SEND), dwIndex, dwItemNo);
			}
		}
	}
}

UINT_PTR CInven::GetStorageFlyweight()
{
	UINT_PTR dwStorageFlyweight = 0;

	UINT_PTR dwUser = GetEntityUserInfo();
	if (dwUser != 0)
	{
		UINT_PTR dwStorage = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_USE_GET_STORAGE), dwUser);
		if (dwStorage != 0)
		{
			dwStorageFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_GET_FLYWEIGHT), dwStorage);
		}
	}

	return dwStorageFlyweight;
}

BOOL CInven::IsOpenStorage()
{
	return __IsValidField(ADDR_FUNC_STORAGE_FIELD_GET_STORAGE);
}

void CInven::OpenStorage()
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_READ_STORAGE_SEND), 0, 0);
}

void CInven::CloseStorage()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_BAG_CLOSE));
}

BOOL CInven::IsExistNormalWeaponRankupStone()
{
	BOOL bExist = FALSE;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_UPGRADE_STONE_WEAPON_NORMAL) != NULL && m_aryBagInfo[nIndex].dwCount >= 10)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CInven::IsExistRareWeaponRankupStone()
{
	BOOL bExist = FALSE;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_UPGRADE_STONE_WEAPON_RARE) != NULL && m_aryBagInfo[nIndex].dwCount >= 10)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CInven::IsExistNormalArmorRankupStone()
{
	BOOL bExist = FALSE;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_UPGRADE_STONE_ARMOR_NORMAL) != NULL && m_aryBagInfo[nIndex].dwCount >= 10)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CInven::IsExistRareArmorRankupStone()
{
	BOOL bExist = FALSE;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_UPGRADE_STONE_ARMOR_RARE) != NULL && m_aryBagInfo[nIndex].dwCount >= 10)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

PItemInfo CInven::GetAnyAbrasiveItemInfo()
{
	PItemInfo pItemInfo = GetWeaponAbrasiveItemInfo();
	if (pItemInfo == NULL)
		pItemInfo = GetArmorAbrasiveItemInfo();
	return pItemInfo;
}

BOOL IsAbrasiveLowGrade(WCHAR* wszName)
{
	if (wcsstr(wszName, (WCHAR*)L"(普通)") != NULL ||
		wcsstr(wszName, (WCHAR*)L"(稀有)") != NULL ||
		wcsstr(wszName, (WCHAR*)L"(史詩)") != NULL)
		return TRUE;
	return FALSE;
}

ItemInfo* CInven::GetWeaponAbrasiveItemInfo(std::vector<QWORD>* pList/*=NULL*/, PItemInfo pTargetItem/*=NULL*/)
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (pTargetItem)
		{
			if (wcsstr(pTargetItem->szEnName, L"BurningEvent_") == NULL)
			{
				if (wcsstr(m_aryBagInfo[nIndex].szEnName, L"ItemBurning_") != NULL)
					continue;
			}
		}

		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)L"TradeBox_") == NULL &&
			(wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_WEAPON_ABRASIVE_1) != NULL ||
			wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_WEAPON_ABRASIVE_2) != NULL)
			&& (!IsAbrasiveLowGrade(m_aryBagInfo[nIndex].szKrName) || m_aryBagInfo[nIndex].dwCount >= 7))
		{
			if (pList != NULL)
			{
				BOOL bExist = FALSE;
				
				for (std::vector<QWORD>::iterator c1_Iter = pList->begin(); c1_Iter != pList->end(); c1_Iter++)
				{
					QWORD qwUID = *c1_Iter;
					XMsg(L"Alreay Registered ID:%llX, Inven UID:%llX", qwUID, m_aryBagInfo[nIndex].dwNo);
					if (qwUID == m_aryBagInfo[nIndex].dwNo)
					{
						bExist = TRUE;
						XMsg(L"Already Registerd");
						break;
					}
				}
				if (bExist) continue;
			}

			XMsg(L"Found UnRegisterd:%llX Count:%d", m_aryBagInfo[nIndex].dwNo, m_aryBagInfo[nIndex].dwCount);
			pItemInfo = &m_aryBagInfo[nIndex];
			break;
		}
	}

	return pItemInfo;
}

ItemInfo* CInven::GetArmorAbrasiveItemInfo(std::vector<QWORD>* pList/*=NULL*/, PItemInfo pTargetItem/*=NULL*/)
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwBagCount; nIndex++)
	{
		if (pTargetItem)
		{
			if (wcsstr(pTargetItem->szEnName, L"BurningEvent_") == NULL)
			{
				if (wcsstr(m_aryBagInfo[nIndex].szEnName, L"ItemBurning_") != NULL)
					continue;
			}
		}

		if (wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)L"TradeBox_") == NULL &&
			(wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_ARMOR_ABRASIVE_1) != NULL ||
			wcsstr(m_aryBagInfo[nIndex].szEnName, (WCHAR*)GD_STR_ARMOR_ABRASIVE_2) != NULL)
			&& (!IsAbrasiveLowGrade(m_aryBagInfo[nIndex].szKrName) || m_aryBagInfo[nIndex].dwCount >= 7))
		{
			if (pList != NULL)
			{
				BOOL bExist = FALSE;

				for (std::vector<QWORD>::iterator c1_Iter = pList->begin(); c1_Iter != pList->end(); c1_Iter++)
				{
					QWORD qwUID = *c1_Iter;
					XMsg(L"Alreay Registered ID:%llX, Inven UID:%llX", qwUID, m_aryBagInfo[nIndex].dwNo);
					if (qwUID == m_aryBagInfo[nIndex].dwNo)
					{
						XMsg(L"Already Registerd");
						bExist = TRUE;
						break;
					}
				}
				if (bExist) continue;
			}

			XMsg(L"Found UnRegisterd:%llX Count:%d", m_aryBagInfo[nIndex].dwNo, m_aryBagInfo[nIndex].dwCount);
			pItemInfo = &m_aryBagInfo[nIndex];
			break;
		}
	}

	return pItemInfo;
}

ItemInfo* CInven::GetLevelupWeaponItemInfo()
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_WEAPON_EQUIP_NAME) == 0)
		{
			if (IsLevelUpAvailableItem(&m_arySuitInfo[nIndex]))
			{
				pItemInfo = &m_arySuitInfo[nIndex];
				break;
			}
		}
	}

	return pItemInfo;
}

ItemInfo* CInven::GetRankupWeaponItemInfo()
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_WEAPON_EQUIP_NAME) == 0)
		{
			if (m_arySuitInfo[nIndex].dwEquipLevel == m_arySuitInfo[nIndex].dwEquipMaxLevel)
			{
				pItemInfo = &m_arySuitInfo[nIndex];
				break;
			}
		}
	}

	return pItemInfo;
}

ItemInfo* CInven::GetLevelupArmorItemInfo()
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_GLOVES_EQUIP_NAME) == 0 && IsLevelUpAvailableItem(&m_arySuitInfo[nIndex]))
		{
			pItemInfo = &m_arySuitInfo[nIndex];
			break;
		}
	}

	if (pItemInfo == NULL)
	{
		for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
		{
			if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_BELT_EQUIP_NAME) == 0 && IsLevelUpAvailableItem(&m_arySuitInfo[nIndex]))
			{
				pItemInfo = &m_arySuitInfo[nIndex];
				break;
			}
		}
	}

	if (pItemInfo == NULL)
	{
		for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
		{
			if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CLOTHES_EQUIP_NAME) == 0 && IsLevelUpAvailableItem(&m_arySuitInfo[nIndex]))
			{
				pItemInfo = &m_arySuitInfo[nIndex];
				break;
			}
		}
	}

	if (pItemInfo == NULL)
	{
		for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
		{
			if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CAP_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_HAT_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_OUTFIT_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_PANTS_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_SHOES_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_SHOULDER_EQUIP_NAME) == 0 ||
				wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CAPE_EQUIP_NAME) == 0)
			{
				if (IsLevelUpAvailableItem(&m_arySuitInfo[nIndex]))
				{
					pItemInfo = &m_arySuitInfo[nIndex];
					break;
				}
			}
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetEquipedItemInfo(WCHAR* wszEquipTypeEnName)
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, wszEquipTypeEnName) == 0)
		{
			pItemInfo = &m_arySuitInfo[nIndex];
			break;
		}
	}
	return pItemInfo;
}

BOOL CInven::IsEquipAvailableItem(UINT_PTR dwPtr)
{
	return (BOOL)(CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SUITBAG_RENEWAL_IS_AVAILABLE_ITEM), dwPtr, 1, 0) & 0xFF);
}

PItemInfo CInven::GetBestInvenWeaponInfo()
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	int nLevel = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if(wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, GD_STR_WEAPON_EQUIP_NAME) != 0) continue;
		if(m_aryBagInfo[dwIndex].bSealed || IsEquipAvailableItem(m_aryBagInfo[dwIndex].qwPtr) == FALSE) continue;
		if(g_InvenInfo.IsMapleSuperEquip(&m_aryBagInfo[dwIndex]) == TRUE) continue;
		if ((int)m_aryBagInfo[dwIndex].dwGrade > nMaxGrade ||
			((int)m_aryBagInfo[dwIndex].dwGrade == nMaxGrade && (int)m_aryBagInfo[dwIndex].dwEquipLevel > nLevel))
		{
			nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
			nLevel = m_aryBagInfo[dwIndex].dwEquipLevel;
			pItemInfo = &m_aryBagInfo[dwIndex];
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetBestInvenEquipInfo(WCHAR* wszEquipType)
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	int nLevel = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, wszEquipType) != 0) continue;
		if (m_aryBagInfo[dwIndex].bSealed || IsEquipAvailableItem(m_aryBagInfo[dwIndex].qwPtr) == FALSE) continue;
		if (g_InvenInfo.IsMapleSuperEquip(&m_aryBagInfo[dwIndex]) == TRUE) continue;
		if ((int)m_aryBagInfo[dwIndex].dwGrade > nMaxGrade ||
			((int)m_aryBagInfo[dwIndex].dwGrade == nMaxGrade && (int)m_aryBagInfo[dwIndex].dwEquipLevel > nLevel))
		{
			nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
			nLevel = m_aryBagInfo[dwIndex].dwEquipLevel;
			pItemInfo = &m_aryBagInfo[dwIndex];
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetBestInvenEnchantInfo(WCHAR* wszEquipType)
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	int nLevel = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, wszEquipType) != 0) continue;
		if (m_aryBagInfo[dwIndex].bSealed || IsEquipAvailableItem(m_aryBagInfo[dwIndex].qwPtr) == FALSE) continue;
		if (g_InvenInfo.IsMapleSuperEquip(&m_aryBagInfo[dwIndex]) == TRUE) continue;
		if (m_aryBagInfo[dwIndex].dwGrade > e_Equip_Unique) continue;
		if (m_aryBagInfo[dwIndex].dwEnchantLevel > 12) continue;
		if (/*m_aryBagInfo[dwIndex].dwGrade > nMaxGrade ||
			(m_aryBagInfo[dwIndex].dwGrade == nMaxGrade && */(int)m_aryBagInfo[dwIndex].dwEnchantLevel > nLevel && (int)m_aryBagInfo[dwIndex].dwEnchantLevel >= 10/*)*/)
		{
			nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
			nLevel = m_aryBagInfo[dwIndex].dwEnchantLevel;
			pItemInfo = &m_aryBagInfo[dwIndex];
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetInvenFashionSubWeapon(BOOL bIsEpic)
{
	PItemInfo pInfo = NULL;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, (WCHAR*)GD_STR_SUB_WEAPON_EQUIP_NAME) != 0) continue;
		if (m_aryBagInfo[dwIndex].bSealed || IsEquipAvailableItem(m_aryBagInfo[dwIndex].qwPtr) == FALSE) continue;
		if (((bIsEpic && m_aryBagInfo[dwIndex].dwGrade >= e_Equip_Epic) || (bIsEpic == FALSE && m_aryBagInfo[dwIndex].dwGrade >= e_Equip_Rare)) &&
			(pInfo == NULL || m_aryBagInfo[dwIndex].dwGrade > pInfo->dwGrade))
		{
			pInfo = &m_aryBagInfo[dwIndex];
		}
	}

	return pInfo;
}

PItemInfo CInven::GetVehicleInfo()
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	for (int dwIndex = 0; dwIndex < m_dwBagCount; dwIndex++)
	{
		if (wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, L"Vehicle") != 0) continue;
		//if (m_aryBagInfo[dwIndex].bSealed || IsEquipAvailableItem(m_aryBagInfo[dwIndex].dwPtr) == FALSE) continue;
		if ((int)m_aryBagInfo[dwIndex].dwGrade >= nMaxGrade)
		{
			nMaxGrade = m_aryBagInfo[dwIndex].dwGrade;
			pItemInfo = &m_aryBagInfo[dwIndex];
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetMapleSuperWeaponItem()
{
	PItemInfo pItemInfo = NULL;

	int nMaxGrade = 0;
	int nLevel = 0;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		/*if (wcscmp(m_aryBagInfo[dwIndex].szEquipEnName, GD_STR_WEAPON_EQUIP_NAME) != 0) continue;
		if (m_aryBagInfo[dwIndex].bSealed/ * || IsEquipAvailableItem(m_aryBagInfo[dwIndex].dwPtr) == FALSE* /) continue;*/
		if (g_InvenInfo.IsMapleSuperEquip(m_aryBagInfo[i].dwNo) == TRUE)
		{
			pItemInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pItemInfo;
}

ItemInfo* CInven::GetRankupArmorItemInfo()
{
	ItemInfo* pItemInfo = NULL;

	for (int nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CAP_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_HAT_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CLOTHES_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_OUTFIT_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_PANTS_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_GLOVES_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_SHOES_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_CAPE_EQUIP_NAME) == 0 ||
			wcscmp(m_arySuitInfo[nIndex].szEquipEnName, (WCHAR*)GD_STR_BELT_EQUIP_NAME) == 0)
		{
			if (m_arySuitInfo[nIndex].dwEquipLevel == m_arySuitInfo[nIndex].dwEquipMaxLevel)
			{
				pItemInfo = &m_arySuitInfo[nIndex];
				break;
			}
		}
	}

	return pItemInfo;
}

BOOL CInven::IsExistLevelupItem()
{
	BOOL bExist = FALSE;

	ItemInfo* pAbrasiveInfo = NULL;
	ItemInfo* pEquipInfo = NULL;
	QWORD dwMoney = GetGameMoney();

	if (dwMoney > 100 * 10000)
	{
		pEquipInfo = GetLevelupWeaponItemInfo();
		if (pEquipInfo != NULL)
		{
			pAbrasiveInfo = GetWeaponAbrasiveItemInfo();
			if (pAbrasiveInfo != NULL)
			{
				bExist = TRUE;
			}
		}

		if (bExist == FALSE)
		{
			pEquipInfo = GetLevelupArmorItemInfo();
			if (pEquipInfo != NULL)
			{
				pAbrasiveInfo = GetArmorAbrasiveItemInfo();
				if (pAbrasiveInfo != NULL)
				{
					bExist = TRUE;
				}
			}
		}
	}

	return bExist;
}

PItemInfo CInven::GetEnchantableItemInfo()
{
	PItemInfo pWeaponInfo = NULL;
	QWORD dwMoney = GetGameMoney();

	do
	{
		if (dwMoney < GD_ENCHANT_ITEM_MONEY_MIN)
			break;

		for (int i = 0; i < m_dwSuitCount; i++)
		{
			PItemInfo pItemInfo = &m_arySuitInfo[i];

			if (wcscmp(pItemInfo->szEquipEnName, L"Weapon") != 0) continue;
			if (pItemInfo->dwEnchantLevel < GD_STANDARD_ENCHANT_LEVEL &&
				pItemInfo->dwEnchantLevel < pItemInfo->dwEnchantMaxLevel &&
				g_Forge.IsAvailableEnchantItem(pItemInfo->qwPtr))
			{
				pWeaponInfo = pItemInfo;
				break;
			}
		}
	} while (0);

	return pWeaponInfo;
}

BOOL CInven::IsTradeItem(ItemInfo* pItemInfo)
{
	// NeedFix Code Dummy
	// Auction_RefrashInventory_m3380365952
	BOOL bTrade = FALSE;

	if (pItemInfo->dwEquipTrade != 0 || (pItemInfo->dwEquip != 0 && pItemInfo->bSealed != 1))
	{
		if (pItemInfo->dwBind != 1 && pItemInfo->dwBind != 3 && IsMapleSuperEquip(pItemInfo->dwNo) == FALSE)
		{
			if (pItemInfo->dwBind != 0 || pItemInfo->bTrade != 0)
			{
				UINT_PTR dwPackage = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PACKAGE_FLYWEIGHT), pItemInfo->qwFlyweight); // __DWORD(pItemInfo->dwFlyweight + OFFSET_PACKAGE_FLYWEIGHT);
				if (dwPackage != 0)
				{ 
					UINT_PTR dwCode = __QWORD(dwPackage + OFFSET_PACKAGE_CODE);
					if (dwCode != 0)
					{
						UINT_PTR dwCodeValue = __QWORD(dwCode);
						GString strCodeValue(dwCodeValue);
						WCHAR szCodeValue[MEDIUM_STRING_LEN];
						memset(szCodeValue, 0, sizeof(szCodeValue));

						strCodeValue.GetString(szCodeValue);

						if (wcscmp(szCodeValue, L"Weapon") == 0 || wcscmp(szCodeValue, L"Armor") == 0)
						{
							/*if (wcscmp(pItemInfo->szEquipEnName, L"SubWeapon") == 0)
							{
								if (pItemInfo->dwGrade == e_Equip_Epic)
									bTrade = TRUE;
							}*/
							if (pItemInfo->dwGrade == e_Equip_Unique)
								bTrade = TRUE;
						}
					}
				}
			}
		}
	}

	return bTrade;
}

QWORD CInven::GetTradeItemNo(PItemInfo pItemInfo/*=NULL*/)
{
	QWORD dwItemNo = 0;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (m_aryBagInfo[i].dwEquip != 0 &&
			IsTradeItem(&m_aryBagInfo[i]) == TRUE)
		{
			XMsg(L"[Inven] Trade Item, Name[%s(%s)] EquipName[%s(%s)]", m_aryBagInfo[i].szKrName, m_aryBagInfo[i].szEnName, m_aryBagInfo[i].szEquipKrName, m_aryBagInfo[i].szEquipEnName);
			dwItemNo = m_aryBagInfo[i].dwNo;
			if (pItemInfo != NULL)
				memcpy(pItemInfo, &m_aryBagInfo[i], sizeof(ItemInfo));
			break;
		}
	}
	return dwItemNo;
}

PItemInfo CInven::GetMesoExchangeTicket()
{
	PItemInfo pTicketInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		PItemInfo pItemInfo = &m_aryBagInfo[i];
		if (wcsstr(pItemInfo->szEnName, (WCHAR*)GD_STR_MESO_EXCHANGE_TICKET) != NULL)
			pTicketInfo = pItemInfo;
	}
	return pTicketInfo;
}

PItemInfo CInven::GetMesoDiscountTicket()
{
	PItemInfo pTicketInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		PItemInfo pItemInfo = &m_aryBagInfo[i];
		if (wcsstr(pItemInfo->szEnName, (WCHAR*)L"MesoDiscount") != NULL && wcsstr(pItemInfo->szEnName, (WCHAR*)L"Storage") != NULL)
			pTicketInfo = pItemInfo;
	}
	return pTicketInfo;
}

void CInven::UseMesoTicketItem(QWORD qwItemNo)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_USE_RANDOMMONEY_SEND), (UINT_PTR)qwItemNo);
}

void CInven::UseTicketSend(QWORD qwItemNo)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_USETICKET_SEND), (UINT_PTR)qwItemNo);
}

void CInven::DropItemSend(QWORD qwItemNo, int nCount)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_DROPITEM_SEND), qwItemNo, nCount);
	
}

PItemInfo CInven::GetPetBoxPackageInfo()
{
	PItemInfo pBoxInfo = NULL;

	if (g_bAutoUsePetBox == FALSE)
		return pBoxInfo;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_PET_BOX_020_DILODILO) == 0 ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Box_Pet_DiloDilo_Growth") != NULL)
		{
			pBoxInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pBoxInfo;
}

PItemInfo CInven::GetBoxAutojobRandomBox()
{
	PItemInfo pBoxInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		//if (IsRemainDateValid(&m_aryBagInfo[i]) == FALSE) continue;
		if (wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_QUEST_REWARD_BOX) != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"史詩輔助武器箱") != NULL)
		{
			pBoxInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pBoxInfo;
}

PItemInfo CInven::GetBoxPackageInfo()
{
	PItemInfo pBoxInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (IsRemainDateValid(&m_aryBagInfo[i]) == FALSE) continue;
		if ((g_bAutoUseAbrasiveBox && ((wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_AUTUMN_BOX) != NULL && wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_ABRASIVE) != NULL) ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_ABRASIVE_PACKAGE) != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_PREMIUM_ABRASIVE_PREFIX) != NULL ||
			(wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"EpisodeDungeon_") != NULL && wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"_Reward_AbrasiveBox") != NULL))) ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_NEW_ATTENDANCE_PLAYBOX) != NULL ||
			//wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_M4U_ONTIME_BOX) == 0 ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_POTION_LEVEL) != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_ONTIME_ARCHMAGEFP_BOX) != NULL ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_PACKAGE_BOX_KAISER_ONTIME) == 0 ||
			(g_bAutoUsePetBox && wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_PREFIX) != NULL && wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_REWARD_PET) != NULL) ||
			(wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"NU_Event_BoxPackage_") != NULL &&
				wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"_Legendary_Name") != NULL &&
				wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"_Armor_Legendary_Name") == NULL &&
				wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"_Weapon_Legendary_Name") == NULL &&
				wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"NU_Event_BoxPackage_Armor_") == NULL &&
				wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"NU_Event_BoxPackage_Weapon_") == NULL) ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Panda_Ticket_Box") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"WeeklyMission_Reward_Box") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Box_NewUser_Hunt_") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"GuideMission_Reward_") != NULL ||
			(g_bAutoUsePetBox && wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Comeback_Event_Box_Pet") != NULL) ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Happy3rdAnniversary_Ontime_0") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Box_NewUser_Grow_0") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Happy3rdAnniversary_attendance_0") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Box_NewUser_Ticket_0") != NULL ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"maintenance_Reward_Box") != NULL ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"PackageBox_AngelicBuster_Ontime_Box") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"PackageBox_DualBlade_Ontime_Box") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"PackageBox_Explorers_Remaster_Ontime_Box") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Event_2022HolyDayMrKim_Reward") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Box_Shield_Growth") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"PackageBox_Sia_Ontime_Box") == 0 ||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"1_7500_AttendanceMonth_2022_02_Reward_") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"犰狳犰狳寵物箱") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"每週任務獎勵想") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"成長支援卷軸箱") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"特殊簽到箱") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"遊戲進行支援箱") != NULL ||
			wcsstr(m_aryBagInfo[i].szKrName, (WCHAR*)L"狩獵支援箱") != NULL
			/*||
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_QUEST_REWARD_BOX) != NULL
			 || wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_AUTO_PLAY_CHARGE_RANDOM_BOX) != NULL*/)
		{
			XMsg(L"[Open Box Package] Box package found");
			pBoxInfo = &m_aryBagInfo[i];
			break;
		}
	}
	return pBoxInfo;
}

PItemInfo CInven::GetAdventureBoxInfo()
{
	PItemInfo pBoxInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (IsRemainDateValid(&m_aryBagInfo[i]) == FALSE) continue;
		if (wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_MAPLE_ADVENTURE_REWARD_3) == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_MAPLE_ADVENTURE_REWARD_8) == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)GD_STR_BOX_MAPLE_ADVENTURE_REWARD_1_1) == 0)
		{
			XMsg(L"[AdventureBox] Box_MapleAdventure_Reward Box found");
			pBoxInfo = &m_aryBagInfo[i];
			break;
		}
	}
	return pBoxInfo;
}

PItemInfo CInven::GetAdventureAutoJobRandomBox()
{
	PItemInfo pBoxInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (IsRemainDateValid(&m_aryBagInfo[i]) == FALSE) continue;
		if (wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"Event_BoxPackage_") != NULL &&
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"_Armor_") != NULL &&
			wcsstr(m_aryBagInfo[i].szEnName, (WCHAR*)L"NU_Event_") == NULL)
		{
			XMsg(L"[AdventureBox] AutoJobRandomBox found");
			pBoxInfo = &m_aryBagInfo[i];
			break;
		}
	}
	return pBoxInfo;
}

PItemInfo CInven::GetBagMaxLevelEquip(E_Equip_Grade nGrade, BOOL bWeapon, BOOL bCheckEquipable/*=FALSE*/)
{
	PItemInfo pItemInfo = NULL;
	int nMaxLevel = 0;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		PItemInfo pTempInfo = &m_aryBagInfo[i];
		if(nGrade != e_Equip_None)
			if((E_Equip_Grade)pTempInfo->dwGrade != nGrade) continue;
		if(g_qwPrevEuipedEquipment != 0 && g_qwPrevEuipedEquipment == pTempInfo->dwNo) continue;
		if(IsMapleSuperEquip(pTempInfo)) continue;
		if(pTempInfo->dwEquip == 0) continue;
		if(bCheckEquipable == TRUE)
			if(pTempInfo->bEquipable == FALSE) continue;
		if (pTempInfo->szEquipEnName[0] != 0)
		{
			if (bWeapon == TRUE)
			{
				if (wcscmp(pTempInfo->szEquipEnName, GD_STR_WEAPON_EQUIP_NAME) == 0)
				{
					if (nMaxLevel < (int)pTempInfo->dwEquipLevel)
					{
						nMaxLevel = pTempInfo->dwEquipLevel;
						pItemInfo = pTempInfo;
					}
				}
			}
			else
			{
				if (wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_CAP_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_HAT_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_LONGCOAT_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_OUTFIT_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_PANTS_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_SHOES_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_SHOULDER_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_GLOVES_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_BELT_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_CLOTHES_EQUIP_NAME) == 0 ||
					wcscmp(pItemInfo->szEquipEnName, (WCHAR*)GD_STR_CAPE_EQUIP_NAME) == 0)
				{
					if (nMaxLevel < (int)pTempInfo->dwEquipLevel)
					{
						nMaxLevel = pTempInfo->dwEquipLevel;
						pItemInfo = pTempInfo;
					}
				}
			}
		}
	}

	return pItemInfo;
}

void CInven::ValuateItem(QWORD dwItemNo)
{
	if (dwItemNo != 0)
	{
		CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_VALUATION_ITEM_SEND), dwItemNo, 0, 0);
	}
}

PItemInfo CInven::GetValuateEquip()
{
	ItemInfo* pItemInfo = NULL;
	int nIndex = 0;
	for (nIndex = 0; nIndex < m_dwSuitCount; nIndex++)
	{
		if (m_arySuitInfo[nIndex].dwGrade < e_Equip_Epic) continue;
		if (m_arySuitInfo[nIndex].dwGrade > e_Equip_Mythic) continue;
		if (m_arySuitInfo[nIndex].bSealed == 0 && m_arySuitInfo[nIndex].bValued == 0 && m_arySuitInfo[nIndex].dwPotentialGrade != 0)
		{
			pItemInfo = &m_arySuitInfo[nIndex];
			break;
		}
	}

	return pItemInfo;
}

BOOL CInven::IsMapleSuperEquip(QWORD dwItemNo)
{
	BOOL bGood = FALSE;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (m_aryBagInfo[i].dwNo == dwItemNo)
		{
			if(IsMapleSuperEquip(&m_aryBagInfo[i]))
			{
				bGood = TRUE;
				break;
			}
		}
	}

	return bGood;
}

BOOL CInven::IsMapleSuperEquip(PItemInfo pItemInfo)
{
	BOOL bGood = FALSE;

	if (pItemInfo->dwGrade >= e_Equip_Unique && (pItemInfo->dwEmblemFlyweight != 0 || pItemInfo->dwEmblemUpgradeFlyweight != 0))
		bGood = TRUE;

	return bGood;
}

void CInven::UnlockItem(QWORD qwItemNo)
{
	UINT_PTR dwRecvList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLE_ITEMS_LIST_TYPE_INFO)));
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNLOCK_ITEM_RECV_LIST_CONSTRUCTOR), dwRecvList, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLEITEM_LIST_RUNTIME_METHOD)));
	UINT_PTR dwListAddObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLEITEM_LIST_ADD_RUNTIME_METHOD));

	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNLOCK_ITEM_RECV_LIST_ADD), dwRecvList, 0, qwItemNo, dwListAddObject);
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_LOCK_SEND), dwRecvList, FALSE);
}

PItemInfo CInven::GetM4UBoxItemInfo()
{
	PItemInfo pItemInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{

		if (IsRemainDateValid(&m_aryBagInfo[i]) == FALSE)
			continue;
		if (wcscmp(m_aryBagInfo[i].szEnName, GD_STR_M4U_WHITE_WEAPON_BOX) == 0)
		{
			pItemInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetSealedEquipment()
{
	PItemInfo pItemInfo = NULL;
	for (int i = 0; i < m_dwSuitCount; i++)
	{
		if (m_arySuitInfo[i].dwGrade < e_Equip_Unique) continue;
		if (m_arySuitInfo[i].bSealed == 1)
		{
			pItemInfo = &m_arySuitInfo[i];
			break;
		}
	}

	return pItemInfo;
}

void CInven::UseRestoreScroll(PItemInfo pItemInfo)
{
	if (pItemInfo == NULL)
		return;

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_USE_RESTORE_SCROLL_SEND), pItemInfo->qwPtr);
}

PItemInfo CInven::GetItemByNameEx(WCHAR* wszKeyword, BOOL bCnName/*=FALSE*/)
{
	PItemInfo pItemInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		BOOL bCheck = FALSE;
		if (bCnName && wcsstr(m_aryBagInfo[i].szKrName, wszKeyword) != NULL)
			bCheck = TRUE;
		if (bCnName == FALSE && wcsstr(m_aryBagInfo[i].szEnName, wszKeyword) != NULL)
			bCheck = TRUE;
		if (bCheck)
		{
			pItemInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetItemByName(WCHAR* wszKeyword, BOOL bCnName/*=FALSE*/)
{
	PItemInfo pItemInfo = NULL;
	for (int i = 0; i < m_dwBagCount; i++)
	{
		WCHAR* wszName = m_aryBagInfo[i].szEnName;
		if (bCnName == TRUE)
			wszName = m_aryBagInfo[i].szKrName;

		if (wcscmp(wszName, wszKeyword) == 0)
		{
			pItemInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetItemInfoByPtr(UINT_PTR dwPtr)
{
	ItemInfo* pItemInfo = NULL;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		ItemInfo* pTempInfo = &m_aryBagInfo[i];
		if (pTempInfo->qwPtr == dwPtr)
		{
			pItemInfo = pTempInfo;
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetSuitItemInfoByPtr(UINT_PTR dwPtr)
{
	ItemInfo* pItemInfo = NULL;

	for (int i = 0; i < m_dwSuitCount; i++)
	{
		ItemInfo* pTempInfo = &m_arySuitInfo[i];
		if (pTempInfo->qwPtr == dwPtr)
		{
			pItemInfo = pTempInfo;
			break;
		}
	}

	return pItemInfo;
}

int CInven::GetNormalAbrasiveCount()
{
	int nCount = 0;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Armor_Abrasive_Normal") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Weapon_Abrasive_Normal") == 0)
		{
			nCount++;
		}
	}

	return nCount;
}

void CInven::AddSellItem(UINT_PTR dwItemPtr)
{
	UINT_PTR dwSellItemPopup = GetSellItemPopup();
	if(dwSellItemPopup && dwItemPtr)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELLITEMPOPUP_ADD_SELL_ITEM), dwSellItemPopup, dwItemPtr);
}

PItemInfo CInven::GetNormalAbrasiveItemInfo(int& nStartIdx)
{
	PItemInfo pItemInfo = NULL;

	for (int i = nStartIdx; i < m_dwBagCount; i++)
	{
		if (wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Armor_Abrasive_Normal") == 0 ||
			wcscmp(m_aryBagInfo[i].szEnName, (WCHAR*)L"Weapon_Abrasive_Normal") == 0)
		{
			pItemInfo = &m_aryBagInfo[i];
			nStartIdx = i + 1;
			break;
		}
	}

	return pItemInfo;
}

PItemInfo CInven::GetMultipleRandomBox()
{
	PItemInfo pBoxInfo = NULL;
	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pItem = g_InvenInfo.GetItemInfo(i);
		if (IsRemainDateValid(pItem) == FALSE)
			continue;
		if (wcsstr(pItem->szEnName, (WCHAR*)L"RandomBox_DimensionInvade_") != NULL ||
			wcsstr(pItem->szEnName, (WCHAR*)L"RandomBox_New_DimensionInvade_") != NULL ||
			wcsstr(pItem->szEnName, (WCHAR*)L"RandomBox_New_DimensionInvade_Hidden") != NULL ||
			wcsstr(pItem->szKrName, (WCHAR*)L"武公入門箱") != NULL ||
			wcsstr(pItem->szEnName, (WCHAR*)L"_ConnectionTimeReward_Box") != NULL ||
			wcsstr(pItem->szKrName, (WCHAR*)L"武公進階箱") != NULL)
		{
			pBoxInfo = pItem;
			break;
		}
	}

	return pBoxInfo;
}

BOOL CInven::QA_UseMultipleRandomBoxSend(PItemInfo pItemInfo)
{
	UINT_PTR dwListPtr = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLE_ITEMS_LIST_TYPE_INFO)));
	DEBUG_PRINT(dwListPtr);
	if (dwListPtr)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNLOCK_ITEM_RECV_LIST_CONSTRUCTOR), dwListPtr, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLEITEM_LIST_RUNTIME_METHOD)));
		int nAddCount = 0;
		for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
		{
			PItemInfo pItem = g_InvenInfo.GetItemInfo(i);
			if (pItem && pItem->dwNo == pItemInfo->dwNo)
			{
				CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNLOCK_ITEM_RECV_LIST_ADD), dwListPtr, pItem->dwNo, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DISASSEMBLEITEM_LIST_ADD_RUNTIME_METHOD)));
				nAddCount++;
			}
		}

		if (nAddCount > 0)
		{
			UINT_PTR dwArray = __QWORD(dwListPtr + 0x10);
			ViewHexData((void*)dwArray, 0x50);
			if (dwArray)
			{
				CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_USE_MULTIPLE_RANDOMBOX_SEND), dwArray);
				return Proc_Return;
			}
		}
	}

	return Proc_Continue;
}

void CInven::IncreaseMaxChoiceItem()
{
	UINT_PTR dwChoicePopup = GetItemPopupBoxInfoChoicePopupField();
	if (dwChoicePopup)
	{
		UINT_PTR dwTempVal[32] = { 0, };
		dwTempVal[2] = dwChoicePopup;
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHOICE_BOX_INCREASE_MAX), (UINT_PTR)dwTempVal);
	}
}

BOOL CInven::IsAvailableScrollMaterial(PItemInfo pItemInfo)
{
	do
	{
		if (pItemInfo->dwEquip == 0) break;
		if (pItemInfo->dwType == 8) break;
		if (pItemInfo->bSealed == TRUE) break;
		if (pItemInfo->dwEnchantLevel > 0) break;
		if (pItemInfo->dwEquipLevel > 1) break;
		if (wcscmp(pItemInfo->szEquipEnName, L"Title") == 0) break;
		if (pItemInfo->dwGrade == e_Equip_Unique)
			return TRUE;
	} while (FALSE);

	return FALSE;
}

PItemInfo CInven::IsInvenUniqueItemExist()
{
	PItemInfo pItemInfo = NULL;

	for (int i = 0; i < m_dwBagCount; i++)
	{
		if (m_aryBagInfo[i].dwEquip == 0) continue;
		if (m_aryBagInfo[i].dwType == 8) continue;
		if (m_aryBagInfo[i].bSealed == TRUE) continue;
		if (m_aryBagInfo[i].dwEnchantLevel > 0) continue;
		if (m_aryBagInfo[i].dwEquipLevel > 1) continue;
		if (m_aryBagInfo[i].dwEnchantMaxLevel == 0 && m_aryBagInfo[i].dwEquipMaxLevel == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"Title") == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"Badge") == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"Medal") == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"Forehead") == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"EyeAcc") == 0) continue;
		if (wcscmp(m_aryBagInfo[i].szEquipEnName, L"Ring") == 0) continue;
		if (m_aryBagInfo[i].dwGrade == e_Equip_Unique)
		{
			pItemInfo = &m_aryBagInfo[i];
			break;
		}
	}

	return pItemInfo;
}

UINT_PTR CInven::GetItemPopup()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwItemPopup = __Field(ADDR_FUNC_FEILD_GET_ITEMPOPUP);
	if (dwItemPopup)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEMPOPUP_CONTROL), dwItemPopup);

	return dwCtrl;
}

void CInven::ConfirmUseItem()
{
	UINT_PTR dwCtrl = GetItemPopup();
	DEBUG_PRINT(dwCtrl);
	if (dwCtrl)
	{
		UINT_PTR dwPopup = __QWORD(dwCtrl + OFFSET_ITEMPOPUP_POPUP);
		DEBUG_PRINT(dwPopup);
		if (dwPopup)
		{
			UINT_PTR dwButtonSet = __QWORD(dwPopup + OFFSET_POPUP_BUTTONSET);
			DEBUG_PRINT(dwButtonSet);
			if (dwButtonSet)
			{
				UINT_PTR dwBtnUse = __QWORD(dwButtonSet + OFFSET_BTNSET_BTNUSE);
				DEBUG_PRINT(dwBtnUse);
				if (dwBtnUse)
					CUIButtonTouch(dwBtnUse);
			}
		}
	}
}

void CInven::OpenItemPopup(PItemInfo pItem)
{
	BYTE aryTemp[256] = { 0, };
	memset(aryTemp, 0, sizeof(aryTemp));
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_ITEMPOPUP), (UINT_PTR)aryTemp, pItem->qwPtr);
}

int CInven::GetItemLevelInfo(UINT_PTR qwItem, int& nEnchantLv)
{
	int nLevel = 0;
	UINT_PTR dwEquip = GetItemEquipment(qwItem);
	if (dwEquip != 0)
	{
		UINT_PTR dwEquipLevelFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_LEVEL_FLYWEIGHT), dwEquip);
		if (dwEquipLevelFlyweight != 0)
			nLevel = __DWORD(dwEquipLevelFlyweight + 0x10);
		UINT_PTR dwDefaultFlyWeight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEFAULT_FLYWEIGHT), dwEquip);
		if (dwDefaultFlyWeight)
			nEnchantLv = __DWORD(dwDefaultFlyWeight + 0x10);
	}

	return nLevel;
}

int CInven::GetItemTermDay(UINT_PTR qwItem)
{
	int nDays = 0;
	UINT_PTR qwPeriod = __QWORD(qwItem + OFFSET_ITEM_PERIOD);
	if (qwPeriod)
	{
		if (__DWORD(qwPeriod + 0x10) == 1)
		{
			nDays = 1000;
		}
		else
		{
			UINT_PTR qwEndTime = __QWORD(qwPeriod + 0x18);
			UINT_PTR qwNow = DateTime_get_Now();
			UINT_PTR qwDiff = GetDateTimeDiff(qwEndTime, qwNow);
			nDays = qwDiff / 36000000000 / 24;
		}
	}

	return nDays;
}

BOOL CInven::IsRemainDateValid(PItemInfo pItemInfo)
{
	if (g_SettingInfo.GetMajor()->bCheckRemainDate == FALSE)
		return TRUE;
	if (pItemInfo->nRemainDays >= g_SettingInfo.GetMajor()->nRemainDateVal)
		return FALSE;
	return TRUE;
}