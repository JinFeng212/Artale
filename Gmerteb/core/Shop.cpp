#include "stdafx.h"
#include "Shop.h"
#include "general.h"
#include "core.h"
#include "../data/data.h"

CShop g_ShopInfo;

CShop::CShop()
{
	InitShopItem();
}

CShop::~CShop()
{
}

int CShop::GetSelectedSubTab()
{
	int nSelectedSubTab = -1;
	UINT_PTR dwStore = __Field(ADDR_FUNC_SHOP_FIELD_GET_STORE);
	if (dwStore != 0)
	{
		nSelectedSubTab = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SHOP_SUBTAB_INDEX), dwStore);
	}
	return nSelectedSubTab;
}

UINT_PTR CShop::GetStoreControl()
{
	UINT_PTR dwStoreControl = 0;
	UINT_PTR dwStore = __Field(ADDR_FUNC_SHOP_FIELD_GET_STORE);
	if (dwStore != 0)
	{
		dwStoreControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_STORE_GET_CONTROL), dwStore);
	}

	return dwStoreControl;
}

void CShop::OpenShop(int nStoreIdx/*=0*/)
{
	CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORE_OPEN_SEND), 2, nStoreIdx, 0, -1, -1);
}


void CShop::CloseShop()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_CLOSE_ONUP));
}

BOOL CShop::IsOpenShop()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwStoreControl = GetStoreControl();
	if (dwStoreControl != 0)
	{
		bOpen = TRUE;
	}
	return bOpen;
}

UINT_PTR CShop::SelectMainTab(int nMainIndex)
{
	return CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_STORE_CHANGEMAINTAB), nMainIndex, 0, 0, 0, 0, -1);
}

int CShop::GetMainTabIndex(const WCHAR* szSearchTabName)
{
	int nIndex = -1;
	UINT_PTR dwStoreControl = GetStoreControl();
	WCHAR szTabName[MEDIUM_STRING_LEN];
	DEBUG_PRINT(dwStoreControl);
	if (dwStoreControl != 0)
	{
		UINT_PTR dwFrame = __QWORD(dwStoreControl + OFFSET_STORE_FRAME);
		DEBUG_PRINT(dwFrame);
		if (dwFrame != 0)
		{
			UINT_PTR dwMainTabList = __QWORD(dwFrame + OFFSET_STORE_FRAME_MAINLIST);
			DEBUG_PRINT(dwMainTabList);
			if (dwMainTabList != 0)
			{
				int nCount = 0;
				UINT_PTR dwTransform = __QWORD(dwMainTabList + OFFSET_TRANSFROM_ROOT);
				if (dwTransform)
					nCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TRANSFORM_GET_CHILD_COUNT), dwTransform);
				DEBUG_PRINT(nCount);

				for (int i = 0; i < nCount; i++)
				{
					UINT_PTR dwMainTabItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_FRAMESEARCHMAINTAB), dwFrame, i);
					XMsg(L"MainTabItem (%d) -> (%llX)", i + 1, dwMainTabItem);
					if (dwMainTabItem != 0)
					{
						UINT_PTR dwTextBasicSelectName = __QWORD(dwMainTabItem + OFFSET_TEXT_BASIC_NAME);
						DEBUG_PRINT(dwTextBasicSelectName);
						if (dwTextBasicSelectName != 0)
						{
							memset(szTabName, 0, sizeof(szTabName));
							if (_CUIText_GetText(dwTextBasicSelectName, szTabName) == TRUE)
							{
								XMsg(L"TabName:[%s]", szTabName);
								if (wcscmp(szTabName, szSearchTabName) == 0)
								{
									nIndex = i;
									break;
								}
							}
						}
					}
				}
			}
		}
	}

	return nIndex;
}

UINT_PTR CShop::GetCurMainTabHandle(int nMainIndex)
{
	UINT_PTR dwHandle = 0;

	UINT_PTR dwStore = __Field(ADDR_FUNC_SHOP_FIELD_GET_STORE);
	if(dwStore)
		dwHandle = __QWORD(dwStore + OFFSET_CATALOG_FLYWEIGHT);

	return dwHandle;
}

void CShop::SelectSubTab(int nMainIndex, int nSubIndex)
{
	UINT_PTR dwMainTabHandle = GetCurMainTabHandle(nMainIndex);
	DEBUG_PRINT(dwMainTabHandle);
	if(dwMainTabHandle == 0)
		return;
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_STORE_CHANGESUBTAB), dwMainTabHandle, nSubIndex, 0);
}

void CShop::SelectPotionMainTab()
{
	int nTabIndex = GetMainTabIndex(GD_STR_SHOP_POTION_MAIN_TAB_NAME);
	DEBUG_PRINT(nTabIndex);
	if (nTabIndex != -1)
	{
		SelectMainTab(nTabIndex);
	}
}

void CShop::SelectPotionSubTab(int nSubIndex)
{
	int nMainTabIndex = GetMainTabIndex(GD_STR_SHOP_POTION_MAIN_TAB_NAME);
	DEBUG_PRINT(nMainTabIndex);
	if (nMainTabIndex != -1)
	{
		SelectSubTab(nMainTabIndex, nSubIndex);
	}
}

void CShop::SelectGameMainTab()
{
	int nTabIndex = GetMainTabIndex(GD_STR_CASH_SHOP_GAME_MAIN_TAB_NAME);
	if (nTabIndex != -1)
	{
		SelectMainTab(nTabIndex);
	}
}

void CShop::SelectGameEaseSubTab()
{
	int nMainTabIndex = GetMainTabIndex(GD_STR_CASH_SHOP_GAME_MAIN_TAB_NAME);
	if (nMainTabIndex != -1)
	{
		SelectSubTab(nMainTabIndex, GD_STR_CASH_SHOP_EASE_SUB_TAB_INDEX);
	}
}

int CShop::GetShopItemCount()
{
	return m_dwShopItemCount;
}

void CShop::InitShopItem()
{
	m_dwShopItemCount = 0;
	memset(m_aryShopItemInfo, 0, sizeof(m_aryShopItemInfo));
}

void CShop::RefreshProductList(BOOL bPrint/*=FALSE*/)
{
	InitShopItem();

	do 
	{
		UINT_PTR dwProductStatic = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_PRODUCT_LIST_INSTANCE)));
		if(dwProductStatic == 0) break;
		// private Dictionary<string, List<ProductList.BinaryFlyweight>> groupTree; 
		UINT_PTR dwProdctDict = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PRODUCT_LIST_GET_GROUPTREE), dwProductStatic);
		if(dwProdctDict == 0) break;
		int nStoreCnt = 0;
		int nProductDictCnt = Dictionary_Get_Count(dwProdctDict);
		for (int i = 0; i < nProductDictCnt; i++)
		{
			UINT_PTR dwStoreType = Dictionary_Get_ItemKey(dwProdctDict, i);
			if(dwStoreType == 0) continue;
			GString strStoreType(dwStoreType);
			WCHAR szStoreType[MEDIUM_STRING_LEN] = { 0, };
			strStoreType.GetString(szStoreType);
			//XMsg(L"======================= Store (%d)-> Type (%s)", i, szStoreType);
			int nType = -1;
			if (wcscmp(szStoreType, L"Meso_Potion_HP") == 0)
				nType = 0;
			else if (wcscmp(szStoreType, L"Meso_Potion_MP") == 0)
				nType = 1;
			else if (wcscmp(szStoreType, L"Meso_Potion_Etc") == 0)
				nType = 2;
			nStoreCnt++;
			if(nType == -1) continue;
			UINT_PTR dwProductList = Dictionary_Get_Item(dwProdctDict, i);

			int nProductCount = List_Get_Count(dwProductList);

			for (int j = 0; j < nProductCount; j++)
			{
				UINT_PTR dwProductItem = List_Get_Item(dwProductList, j);
				if(dwProductItem == 0) continue;
				AddShopItem(dwProductItem, nType);
			}

			if (nStoreCnt == 3)
				break;
		}
	} while (FALSE);

	if (bPrint)
		PrintProductListInfo();
}

void CShop::RefreshGoaldleafProduct(BOOL bPrint)
{
	InitShopItem();
	do
	{
		UINT_PTR dwProductStatic = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_PRODUCT_LIST_INSTANCE)));
		if (dwProductStatic == 0) break;
		UINT_PTR dwProdctDict = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PRODUCT_LIST_GET_GROUPTREE), dwProductStatic);
		if (dwProdctDict == 0) break;
		int nProductDictCnt = Dictionary_Get_Count(dwProdctDict);
		for (int i = 0; i < nProductDictCnt; i++)
		{
			UINT_PTR dwStoreType = Dictionary_Get_ItemKey(dwProdctDict, i);
			if (dwStoreType == 0) continue;
			GString strStoreType(dwStoreType);
			WCHAR szStoreType[MEDIUM_STRING_LEN] = { 0, };
			strStoreType.GetString(szStoreType);
			int nType = 10;
			if (wcscmp(szStoreType, L"Goldleaf_Premium") != 0 && wcscmp(szStoreType, L"Goldleaf_Contents") != 0)
				continue;

			UINT_PTR dwProductList = Dictionary_Get_Item(dwProdctDict, i);

			int nProductCount = List_Get_Count(dwProductList);
			if (bPrint)
				XMsg(L"StoreType:%s, Count:%d", szStoreType, nProductCount);

			for (int j = 0; j < nProductCount; j++)
			{
				UINT_PTR dwProductItem = List_Get_Item(dwProductList, j);
				if (dwProductItem == 0) continue;
				AddShopItem(dwProductItem, nType);
			}
		}
	} while (FALSE);

	if(bPrint)
		PrintProductListInfo();
}

PShopItemInfo CShop::GetShopItemInfo(WCHAR* wszItemName)
{
	PShopItemInfo pItemInfo = NULL;
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		if (m_aryShopItemInfo[i].dwType != 10) continue;
		if (wcsstr(m_aryShopItemInfo[i].szItemEnName, wszItemName) != NULL)
		{
			pItemInfo = &m_aryShopItemInfo[i];
			break;
		}
	}

	return pItemInfo;
}

void CShop::AddShopItem(UINT_PTR dwProductListFly, int nType)
{
	if (m_dwShopItemCount < MAX_SHOP_ITEM_COUNT)
	{
		ShopItemInfo* pCurInfo = &m_aryShopItemInfo[m_dwShopItemCount];

		pCurInfo->dwType = nType;
		pCurInfo->dwPrice = (DWORD)__QWORD(dwProductListFly + OFFSET_PRODUCT_PRICE);
		UINT_PTR dwItemFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEM_FROM_PRODUCT), dwProductListFly);
		if(dwItemFlyweight)
			pCurInfo->dwItemIndex = __DWORD(dwItemFlyweight + 0x10);

		pCurInfo->dwProductListIndex = __DWORD(dwProductListFly + OFFSET_PRODUCT_LISTFY_INDEX);
		pCurInfo->dwFlyweight = dwProductListFly;
		if (nType == 10)
		{
			pCurInfo->nMaxBuyCnt = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EVENT_LIMIT_COUNT), dwProductListFly);
			if (pCurInfo->nMaxBuyCnt > 0)
				pCurInfo->nBuyedCnt = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENTLIMIT_GET_COUNT), dwProductListFly);
		}
		//pCurInfo->dwLevel = __DWORD(dwProductListFly + 0x68); // public int BuyLimitLevelMin;

		UINT_PTR dwEnName = __QWORD(dwProductListFly + 0x20);
		GString strName(dwEnName);
		strName.GetString(pCurInfo->szItemEnName);
		UINT_PTR dwKrName = _ConvertEn2Kr(dwEnName);

		if (dwKrName != 0)
		{
			GString strKrName(dwKrName);
			strKrName.GetString(pCurInfo->szItemKrName);
		}

		m_dwShopItemCount++;
	}
}

void CShop::PrintProductListInfo()
{
	XMsg(L"================= Shop Product List Count:%d", m_dwShopItemCount);
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		ShopItemInfo* pProductInfo = &m_aryShopItemInfo[i];
		XMsg(L"[Shop] i = %d, ItemIndex = %X, ProductListIndex = %X, Price = %d, level = %d, BuyedCount:%d/%d,name = %s,%s",
			i + 1, pProductInfo->dwItemIndex, pProductInfo->dwProductListIndex, pProductInfo->dwPrice, pProductInfo->dwLevel, pProductInfo->nBuyedCnt, pProductInfo->nMaxBuyCnt, pProductInfo->szItemEnName, pProductInfo->szItemKrName);
	}
}

void CShop::BuyPotionItem(WCHAR* szItemName, DWORD dwCount)
{
	int nIndex = -1;
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		if (wcscmp(m_aryShopItemInfo[i].szItemKrName, szItemName) == 0)
		{
			nIndex = i;
			break;
		}
	}

	if (nIndex != -1)
	{
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_aryShopItemInfo[nIndex].dwProductListIndex, m_aryShopItemInfo[nIndex].dwItemIndex, 1, dwCount, 0, 0);
	}
}

void CShop::BuyHpPotionItem(DWORD dwLevel, DWORD dwCount)
{
	int nIndex = -1;
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		if (m_aryShopItemInfo[i].dwType == 0)
		{
			DWORD dwPotionLevel = 0;

			dwPotionLevel = GetPotionItemLevel(m_aryShopItemInfo[i].szItemEnName);

			if (dwPotionLevel == dwLevel)
			{
				//XMsg(L"[BuyPotion] Potion found, level:%d", dwLevel);
				nIndex = i;
				break;
			}
		}
	}

	if (nIndex != -1)
	{
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_aryShopItemInfo[nIndex].dwProductListIndex, m_aryShopItemInfo[nIndex].dwItemIndex, 1, dwCount, 0, 0);
	}
}

void CShop::BuyMpPotionItem(DWORD dwLevel, DWORD dwCount)
{
	int nIndex = -1;
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		if (m_aryShopItemInfo[i].dwType == 1)
		{
			DWORD dwPotionLevel = 0;

			dwPotionLevel = GetPotionItemLevel(m_aryShopItemInfo[i].szItemEnName);

			if (dwPotionLevel == dwLevel)
			{
				nIndex = i;
				break;
			}
		}
	}

	if (nIndex != -1)
	{
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_aryShopItemInfo[nIndex].dwProductListIndex, m_aryShopItemInfo[nIndex].dwItemIndex, 1, dwCount, 0, 0);
	}
}

void CShop::BuyReturnSheet(DWORD dwCount)
{
	for (int i = 0; i < m_dwShopItemCount; i++)
	{
		if (wcscmp(m_aryShopItemInfo[i].szItemKrName, GD_STR_RETURN_SHEET_NAME) == 0 || 
			wcscmp(m_aryShopItemInfo[i].szItemEnName, GD_STR_RETURN_SHEET_EN_NAME) == 0 ||
			wcsstr(m_aryShopItemInfo[i].szItemEnName, (WCHAR*)L"Potion_Return_Town") != NULL)
		{
			XMsg(L"ReturnSheet ProductListIndex => [%X] Item Index => [%X], dwCount=> [%d]", m_aryShopItemInfo[i].dwProductListIndex, m_aryShopItemInfo[i].dwItemIndex, dwCount);
			CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_SHOP_ITEM_BUY), m_aryShopItemInfo[i].dwProductListIndex, m_aryShopItemInfo[i].dwItemIndex, 1, dwCount, 0, 0);
			break;
		}
	}
}

BOOL CShop::IsFreeTreasureBoxTime()
{
	BOOL bIsFreeTime = FALSE;
	bIsFreeTime = (BOOL)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_GLOBAL_IS_FREE_TIME));
	return bIsFreeTime;
}

void RefreshMesoAdvancedCount()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_REFRESH_ADVANCED_SELECTEDCOUNT));
}

BOOL CShop::IsOpenGachaFailPopup()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_CACHA_FAIL_POPUP);
}

void CShop::ConfirmGachaFailPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_GACHA_FAIL_POPUP));
}

BOOL CShop::IsNewTreasureBoxBuyed()
{
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount)
	{
		UINT_PTR dwLimiter = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ACCOUNT_LIMITER), dwAccount);
		if (dwLimiter)
		{
			// public const AccountLimiter.EType GachaAdvencedMeso =
			UINT_PTR dwValue = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_LIMITER_SEARCH), dwLimiter, 0xD8, 0);
			if (dwValue)
			{
				DWORD dwBuyedCount = __DWORD(dwValue + OFFSET_STOCK_VALUE);
				//DEBUG_PRINT(dwBuyedCount);
				if (dwBuyedCount > 0)
					return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CShop::IsGachaConfirmPopupVisible()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_GACHA_CONFIRM_POPUP);
}

UINT_PTR CShop::GetEquipTreasureBoxFreeTime()
{
	UINT_PTR dwEquipFreeTime = 0;
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount != 0)
	{
		UINT_PTR dwTimeRecode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_TIME_RECODE), dwAccount);
		if (dwTimeRecode != 0)
		{
			dwEquipFreeTime = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_TIME_RECORD_ACCOUNT_GET_GACHA_EQUIP_FREE_TIME), dwTimeRecode, dwTimeRecode);
		}
	}
	return dwEquipFreeTime;
}

UINT_PTR CShop::GetArmorTreasureBoxFreeTime()
{
	UINT_PTR dwArmorFreeTime = 0;
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount != 0)
	{
		UINT_PTR dwTimeRecode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_TIME_RECODE), dwAccount);
		if (dwTimeRecode != 0)
		{
			dwArmorFreeTime = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_TIME_RECORD_ACCOUNT_GET_GACHA_ARMOR_FREE_TIME), dwTimeRecode, dwTimeRecode);
		}
	}
	return dwArmorFreeTime;
}

UINT_PTR CShop::GetAccTreasureBoxFreeTime()
{
	UINT_PTR dwAccFreeTime = 0;
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount != 0)
	{
		UINT_PTR dwTimeRecode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_TIME_RECODE), dwAccount);
		if (dwTimeRecode != 0)
		{
			dwAccFreeTime = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_TIME_RECORD_ACCOUNT_GET_GACHA_ACC_FREE_TIME), dwTimeRecode, dwTimeRecode);
		}
	}
	return dwAccFreeTime;
}

BOOL CShop::IsOpenFreeTreasureBoxResult()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_GACHA_RESULT_POPUP);
}

void CShop::CloseFreeTreasureBoxResult()
{
	if (IsOpenFreeTreasureBoxResult() == TRUE)
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_GLOBAL_CLOSE_RESULT_POPUP));
	}
}

void CShop::SelectGachaIndex(int nIndex)
{
	UINT_PTR dwGachaGlobal = __Field(ADDR_FUNC_FIELD_GET_GACHA_GLOBAL);
	if (dwGachaGlobal)
	{
		UINT_PTR dwGachaCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_GLOBAL_GET_CONTROL), dwGachaGlobal);
		if (dwGachaCtrl)
		{
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GACHAGLOBAL_SET_SELECTED_GACHA), dwGachaCtrl, 2);
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_IS_PENDONG), dwGachaCtrl, 0);
		}
	}
}

void CShop::OpenTenTimeNormalBox()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ONE_TIME_EQUIP_FREE_GLOBAL_ONUP), 2);
}

void CShop::GetFreeTreasureBox()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ONE_TIME_EQUIP_FREE_GLOBAL_ONUP), 5);
}

void CShop::OpenTenTimeAdvancedBox()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ONE_TIME_EQUIP_FREE_GLOBAL_ONUP), 7);
}

BOOL CShop::IsOpenTreasureBox()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwGachaGlobalField = __Field(ADDR_FUNC_FIELD_GET_GACHA_GLOBAL);
	if (dwGachaGlobalField != 0)
	{
		UINT_PTR dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_GLOBAL_GET_CONTROL), dwGachaGlobalField);
		if (dwControl != 0)
		{
			bOpen = TRUE;
		}
	}
	return bOpen;
}

BOOL CShop::IsOpenCompleteTreasureBox()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwGachaGlobalField = __Field(ADDR_FUNC_FIELD_GET_GACHA_GLOBAL);
	if (dwGachaGlobalField != 0)
	{
		UINT_PTR dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_GLOBAL_GET_CONTROL), dwGachaGlobalField);
		if (dwControl != 0)
		{
			UINT_PTR dwGameObject = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwControl);
			if (dwGameObject != 0)
			{
				UINT_PTR dwTransform = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_TRANSFORM), dwGameObject);

				if (dwTransform != 0)
				{
					bOpen = TRUE;
				}
			}
		}
	}
	return bOpen;
}

void CShop::OpenTreasureBoxDialog()
{
	CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORE_OPEN_SEND), 1, 6, 0, -1, -1);
}

void CShop::ConfirmGachaPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_CONFIRM_ONUP));
}

void CShop::CancelGachaConfirmPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GACHA_CANCEL_ONUP));
}

void CShop::OpenCashShop()
{
#if 0
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_ON_UP));
#endif
}

void CShop::InsertMiniTicketCard()
{
#if 0
	ShopItemInfo* pShopItemInfo = NULL;
	for (DWORD i = 0; i < m_dwShopItemCount; i++)
	{
		if (wcscmp(m_aryShopItemInfo[i].szItemKrName, GD_STR_MINI_TICKET_ITEM_NAME) == 0)
		{
			pShopItemInfo = &m_aryShopItemInfo[i];
			break;
		}
	}

	if (pShopItemInfo != NULL)
	{
		if (pShopItemInfo->dwCard != 0)
		{
			DWORD dwCristalShop = __DWORD(pShopItemInfo->dwCard + 0xA8);
			DWORD dwICatalog = 0;
			DWORD dwStoreControl = GetStoreControl();
			if (dwStoreControl != 0)
			{
				DWORD dwCatalog = __DWORD(dwStoreControl + 0x20);
				if (dwCatalog != 0)
				{
					dwICatalog = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_CATALOG_GET_CATALOG), dwCatalog, 1);
				}
			}
			CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_STORE_INSERT_CART), dwICatalog, dwCristalShop, 0, 0);
		}
	}
#endif
}

void CShop::ClickBtnAllBuy()
{
	//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_BTN_ALL_BUY_ON_UP));
}

void CShop::ClickPrepareConfirm()
{
	//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_PREPARE_CONFIRM_ON_UP));
}

void CShop::ClickBuy()
{
	//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_BUY_ON_UP));
}

void CShop::ClickBuyConfirm()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_BUY_CONFIRM_ON_UP), 0);
}

void CShop::ClickSuccessConfirm()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CASH_SHOP_SUCCESS_CONFIRM_ON_UP));
}

///////////////////////////////////////////////////////////// Sell Auto Setting


UINT_PTR CShop::GetSellAutoSettingPopup()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwAutoSetting = __Field(ADDR_FUNC_FIELD_GET_AUTOSETTING_POPUP);
	if (dwAutoSetting)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_AUTOSETTING_POPUP_CTRL), dwAutoSetting);

	return dwCtrl;
}

void CShop::OpenSellAutoSettingPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_AUTOSETTING_POPUP));
}

UINT_PTR CShop::GetDisassemSettingPopup()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwAutoSetting = __Field(ADDR_FUNC_FIELD_GET_DISASSEM_POPUP);
	if (dwAutoSetting)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DISASSEM_POPUP_CTRL), dwAutoSetting);

	return dwCtrl;
}

void CShop::OpenDisassemSettingPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_DISASSEM_SETTING_POPUP));
}

