#include "stdafx.h"
#include "Auction.h"
#include "general.h"
#include "core.h"
#include "Inven.h"
#include "../../common/define.h"
#include "../../common/globalvariable.h"
#include "gstring.h"
#include "../data/data.h"
#include "asmfunc.h"
#include "../proc/SettingInfo.h"
#include "../proc/AutoDuty.h"

CAuction g_Auction;

CAuction::CAuction()
{
	m_nMainCategoryCount = 0;
	memset(m_aryMainCategoryInfo, 0, sizeof(m_aryMainCategoryInfo));

	m_nSubCategoryCount = 0;
	memset(m_arySubCategoryInfo, 0, sizeof(m_arySubCategoryInfo));

	m_nSummaryCount = 0;
	memset(m_arySummaryInfo, 0, sizeof(m_arySummaryInfo));

	m_nSellDetailCount = 0;
	memset(m_arySellItemInfo, 0, sizeof(m_arySellItemInfo));

	m_nRegistDetailCount = 0;
	memset(m_aryRegistItemInfo, 0, sizeof(m_aryRegistItemInfo));

	m_nAutoTradeItemCount = 0;
	memset(m_aryAutoTradeItemList, 0, sizeof(m_aryAutoTradeItemList));
}

CAuction::~CAuction()
{
}

int CAuction::GetSellItemSummaryIdx(PRegistSellItem pBuyItem)
{
	int nIdx = -1;
	for (int i = 0; i < m_nSummaryCount; i++)
	{
		PSummaryInfo pSummaryInfo = &m_arySummaryInfo[i];
		if (wcscmp(pSummaryInfo->szKrName, pBuyItem->szItemName) == 0 && pSummaryInfo->dwGrade == pBuyItem->dwGrade)
		{
			nIdx = i;
			break;
		}
	}
	
	return nIdx;
}

BOOL CAuction::IsOpenAuction()
{
	BOOL bOpen = FALSE;
	UINT_PTR qwAuctionCtrl = GetAuctionRenewalControl();

	if (qwAuctionCtrl != 0)
	{
		bOpen = TRUE;
	}
	return bOpen;
}

void CAuction::OpenAuction()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_OPEN_ON_UP));
}

void CAuction::CloseAuction()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_MAIN_CLOSE));
}

void CAuction::SelectTab(int nIndex)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_MAIN_CHANGE_TAB), nIndex);
}

int CAuction::GetSelectedTab()
{
	int nSelectedTab = 0;
	UINT_PTR qwAuctionField = GetAuctionRenewalField();
	if (qwAuctionField)
		nSelectedTab = __DWORD(qwAuctionField + OFFSET_AUCTION_TAB_RENEWAL);
	return nSelectedTab;
}

UINT_PTR CAuction::GetAuctionRenewalField()
{
	return __Field(ADDR_FUNC_AUCTION_FIELD_GET_AUCTION_RENEWAL);
}

UINT_PTR CAuction::GetAuctionRenewalControl()
{
	UINT_PTR qwAuctionControl = 0;
	UINT_PTR qwField = GetAuctionRenewalField();
	if (qwField != 0)
	{
		qwAuctionControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_RENEWAL_MAIN_GET_CONTROL), qwField);
	}

	return qwAuctionControl;
}

void CAuction::AuctionItemInfo(UINT_PTR dwAuctionItem, AuctionItem* pAuctionItem)
{
	if (pAuctionItem != NULL && dwAuctionItem != 0)
	{
		pAuctionItem->dwAuctionItem = dwAuctionItem;
		pAuctionItem->dwAuctionNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_GET_AUCTION_NO), dwAuctionItem);
		pAuctionItem->dwSellPrice = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_GET_SELL_PRICE), dwAuctionItem);
		pAuctionItem->dwCharNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_GET_CHAR_NO), dwAuctionItem);
		pAuctionItem->dwSellState = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_GET_SELL_STATE), dwAuctionItem);
		UINT_PTR qwItemPtr = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_GET_ITEM), dwAuctionItem);
		pAuctionItem->qwItemPtr = qwItemPtr;
		UINT_PTR qwItemBase = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_GET_BASE), qwItemPtr);
		pAuctionItem->qwItemBase = qwItemBase;
		pAuctionItem->dwItemNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BASE_GET_ITEM_NO), qwItemBase);
		UINT_PTR qwItemFlyweight = __QWORD(qwItemBase + 0x18);
		pAuctionItem->qwItemFlyweight = qwItemFlyweight;
		UINT_PTR qwEquip = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INVEN_ITEM_GET_EQUIP), qwItemPtr);
		pAuctionItem->qwEquip = qwEquip;
		pAuctionItem->dwItemIndex = __DWORD(qwItemFlyweight + 0x10);
		pAuctionItem->dwCreateTime = __QWORD(dwAuctionItem + OFFSET_AUCTION_CREATE_TIME);		
		if (qwItemFlyweight != 0)
		{
			UINT_PTR dwEquipInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BINARYEQUIP_FLYWEIGHT), qwItemFlyweight);
			if (dwEquipInfo != 0)
			{
				UINT_PTR dwTemp1 = __QWORD(dwEquipInfo + OFFSET_ITEM_UPGRADE);
				if (dwTemp1 != 0)
				{
					pAuctionItem->nItemUpgradeLevel = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_COUNT), qwEquip);
				}
				dwTemp1 = __QWORD(dwEquipInfo + OFFSET_ITEM_MASTER_PIECE);
				if (dwTemp1 != 0)
				{
					if (dwTemp1 != 0)
					{
						UINT_PTR dwLabelFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_GET_LABEL_FLYWEIGHT), qwEquip);
						if (dwLabelFlyweight != 0)
						{
							pAuctionItem->nItemUpgradeLevel = __WORD(dwLabelFlyweight + OFFSET_ITEM_UPGRADE_LEVEL);
						}
					}
				}

				UINT_PTR dwJobInfo = __QWORD(dwEquipInfo + OFFSET_EQUIP_JOBSET);
				if (dwJobInfo != 0)
					pAuctionItem->dwItemJob = __DWORD(dwJobInfo + OFFSET_EQUIP_JOB_INFO);

				pAuctionItem->dwEquipLevel = __DWORD(dwEquipInfo + OFFSET_ITEM_LEVEL);
				pAuctionItem->dwItemGrade = CInven::GetEquipGrade(qwItemFlyweight);
			}
		}
		CInven::GetItemName(qwItemFlyweight, pAuctionItem->szItemEnName, pAuctionItem->szItemKrName);
		CInven::GetEquipTypeName(qwItemFlyweight, pAuctionItem->szTypeEnName, pAuctionItem->szTypeName);
		memset(pAuctionItem->szTypeName, 0, sizeof(pAuctionItem->szTypeName));
		CInven::GetEquipItemType(qwEquip, qwItemFlyweight, pAuctionItem->szTypeName);
	}
}

UINT_PTR CAuction::GetMainCategoryFlyweight(const WCHAR* szCode)
{
	UINT_PTR dwFlyweight = 0;
	for (int i = 0; i < m_nMainCategoryCount; i++)
	{
		if (wcscmp(m_aryMainCategoryInfo[i].szCodeName, szCode) == 0)
		{
			dwFlyweight = m_aryMainCategoryInfo[i].qwFlyweight;
			break;
		}
	}
	return dwFlyweight;
}

UINT_PTR CAuction::GetMainCategoryFlyweight(int nIndex)
{
	UINT_PTR dwFlyweight = 0;
	if (nIndex >= 0 && nIndex < m_nMainCategoryCount)
		dwFlyweight = m_aryMainCategoryInfo[nIndex].qwFlyweight;
	return dwFlyweight;
}

void CAuction::InitSummaryInfo()
{
	m_nSummaryCount = 0;
	memset(m_arySummaryInfo, 0, sizeof(m_arySummaryInfo));
}

AuctionItem* CAuction::GetBuyItemDetail(UINT_PTR dwBuyItemPriceLimit)
{
	AuctionItem* pAuctionItem = NULL;
	for (int i = 0; i < m_nSellDetailCount; i++)
	{
		if (m_arySellItemInfo[i].dwSellPrice < dwBuyItemPriceLimit)
		{
			pAuctionItem = &m_arySellItemInfo[i];
			break;
		}
	}
	return pAuctionItem;
}

WCHAR aryJobGradeString[6][MEDIUM_STRING_LEN] = { L"普通", L"稀有", L"史詩" , L"罕見" , L"傳說" , L"神話" };	// 노말, 휘귀, 에픽, 레어, 전설, 신화

BOOL CAuction::GetEquipSubCategoryOrder(DWORD dwItemJob, const WCHAR* szSecond, int nGrade, int& nFirst, int& nSecond, int& nThird)
{
	BOOL bRet = FALSE;
	
	WCHAR szFirst[MEDIUM_STRING_LEN];
	memset(szFirst, 0, sizeof(szFirst));
	if (dwItemJob == e_JobType_DawnWarrior ||
		dwItemJob == e_JobType_Aran ||
		dwItemJob == e_JobType_DarkKnight ||
		dwItemJob == e_JobType_Hero ||
		dwItemJob == e_JobType_Paladin ||
		dwItemJob == e_JobType_DemonSlayer ||
		dwItemJob == e_JobType_DemonAvenger ||
		dwItemJob == e_JobType_Blaster ||
		dwItemJob == e_JobType_Hayato ||
		dwItemJob == e_JobType_Erel ||
		dwItemJob == e_JobType_Kaiser ||
		dwItemJob == e_JobType_None)
		wcscpy(szFirst, L"劍士");
	else if (dwItemJob == e_JobType_WindArcher ||
		dwItemJob == e_JobType_BowMaster ||
		dwItemJob == e_JobType_Marksman ||
		dwItemJob == e_JobType_WildHunter ||
		dwItemJob == e_JobType_Mercedes ||
		dwItemJob == e_JobType_Lel ||
		dwItemJob == e_JobType_Kain ||
		dwItemJob == e_JobType_PathFinder)
		wcscpy(szFirst, L"弓箭手");
	else if (dwItemJob == e_JobType_NightWalker ||
		dwItemJob == e_JobType_NightLord ||
		dwItemJob == e_JobType_Shadower ||
		dwItemJob == e_JobType_Phantom ||
		dwItemJob == e_JobType_Xenon ||
		dwItemJob == e_JobType_Hoyoung ||
		dwItemJob == e_JobType_DualBlade)
		wcscpy(szFirst, L"盜賊");
	else if (dwItemJob == e_JobType_BlazeWizard ||
		dwItemJob == e_JobType_Evan ||
		dwItemJob == e_JobType_Luminous ||
		dwItemJob == e_JobType_Bishop ||
		dwItemJob == e_JobType_ArchMage ||
		dwItemJob == e_JobType_ArchMage_Fire ||
		dwItemJob == e_JobType_BattleMage ||
		dwItemJob == e_JobType_Kinesis ||
		dwItemJob == e_JobType_SiaAstelle ||
		dwItemJob == e_JobType_Kanna ||
		dwItemJob == e_JobType_Lynn)
		wcscpy(szFirst, L"法師");
	else if (dwItemJob == e_JobType_ThunderBreaker ||
		dwItemJob == e_JobType_buccaneer ||
		dwItemJob == e_JobType_EunWol ||
		dwItemJob == e_JobType_Mechanic ||
		dwItemJob == e_JobType_AngelicBuster ||
		dwItemJob == e_JobType_Cannoneer ||
		dwItemJob == e_JobType_Corsair ||
		dwItemJob == e_JobType_Ark)
		wcscpy(szFirst, L"海盜");	// 海賊
	else if (dwItemJob == e_JobType_Mercedes)
	{
		if(wcscmp(szSecond, L"指虎") == 0)
			wcscpy(szFirst, L"海盜");	// 海賊
		else
			wcscpy(szFirst, L"弓箭手");
	}
	else if (dwItemJob == e_JobType_Corsair)
	{
		if (wcscmp(szSecond, L"長杖") == 0)
			wcscpy(szFirst, L"法師");	// 海賊
		else
			wcscpy(szFirst, L"海盜");
	}
	else
		return bRet;
	if (wcscmp(szSecond, L"雙手劍") == 0)
		wcscpy(szFirst, L"劍士");

	XMsg(L"GetCategory [%s][%s][%s]", szFirst, szSecond, aryJobGradeString[nGrade - 1]);

	for (int i = 0; i < m_nSubCategoryCount; i++)
	{
		if (wcscmp(m_arySubCategoryInfo[i].szFirst, szFirst) == 0 &&
			wcscmp(m_arySubCategoryInfo[i].szSecond, szSecond) == 0 &&
			wcscmp(m_arySubCategoryInfo[i].szThird, aryJobGradeString[nGrade - 1]) == 0)
		{
			nFirst = m_arySubCategoryInfo[i].nFirstOrder;
			nSecond = m_arySubCategoryInfo[i].nSecondOrder;
			nThird = m_arySubCategoryInfo[i].nThirdOrder;
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

BOOL CAuction::GetAccessorySubCategoryOrder(const WCHAR* szFirst, int nGrade, int& nFirst, int& nSecond)
{
	BOOL bRet = FALSE;

	for (int i = 0; i < m_nSubCategoryCount; i++)
	{
		if (wcscmp(m_arySubCategoryInfo[i].szFirst, szFirst) == 0 &&
			wcscmp(m_arySubCategoryInfo[i].szSecond, aryJobGradeString[nGrade - 1]) == 0)
		{
			nFirst = m_arySubCategoryInfo[i].nFirstOrder;
			nSecond = m_arySubCategoryInfo[i].nSecondOrder;
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

BOOL CAuction::IsIncludePrice(UINT_PTR dwMinPrice, UINT_PTR dwMaxPrice, UINT_PTR dwPrice)
{
	BOOL bInclude = FALSE;
	DOUBLE dwRealPrice = (DOUBLE)dwPrice * 0.999;
	if (dwMinPrice < dwPrice && dwRealPrice < dwMaxPrice)
	{
		bInclude = TRUE;
	}
	return bInclude;
}

SummaryInfo* CAuction::GetSummaryInfo(const WCHAR* szItemName, DWORD dwGrade, UINT_PTR dwPrice)
{
	SummaryInfo* pSummary = NULL;
	for (int i = 0; i < m_nSummaryCount; i++)
	{
		if (wcscmp(m_arySummaryInfo[i].szKrName, szItemName) == 0 &&
			m_arySummaryInfo[i].dwGrade == dwGrade &&
			IsIncludePrice(m_arySummaryInfo[i].dwMinPrice, m_arySummaryInfo[i].dwMaxPrice, dwPrice) == TRUE)
		{
			pSummary = &m_arySummaryInfo[i];
			break;
		}
	}
	return pSummary;
}

SummaryInfo* CAuction::GetSummaryInfo(int nIdx)
{
	return &m_arySummaryInfo[nIdx];
}

void CAuction::InitSellItemDetail()
{
	m_nSellDetailCount = 0;
	memset(m_arySellItemInfo, 0, sizeof(m_arySellItemInfo));
}

BOOL CAuction::GetSellItemDetail(BOOL bPrint)
{
	BOOL bNext = FALSE;

	AuctionItem aryTempSellItems[16];
	memset(aryTempSellItems, 0, sizeof(aryTempSellItems));
	int nCount = 0;

	UINT_PTR dwUserAuction = GetUserAuction();

	if (dwUserAuction != 0)
	{
		UINT_PTR dwSellItemDetailList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_SELL_ITEM_DETAIL_LIST), dwUserAuction);
		if (dwSellItemDetailList != 0)
		{
			nCount = List_Get_Count(dwSellItemDetailList);
			for (int i = 0; i < nCount; i++)
			{
				AuctionItem* pSellItem = &aryTempSellItems[i];
				UINT_PTR dwAuctionItem = List_Get_Item(dwSellItemDetailList, i);
				if (dwAuctionItem)
				{
					AuctionItemInfo(dwAuctionItem, pSellItem);

					if (bPrint == TRUE)
					{
						XMsg(L"[Auction] ptr [%llX], No [%llX], Price [%llu], CharNo [%llX], SellState [%d], Item [%X], Base [%llX], ItemNo [%llX], Flyweight [%llX], ItemIndex [%X], ItemGrade [%d], ItemJob [%X], ItemUpgradeLevel [%d], CreateTime [%llX]",
							dwAuctionItem, pSellItem->dwAuctionNo, pSellItem->dwSellPrice, pSellItem->dwCharNo, pSellItem->dwSellState,
							pSellItem->qwItemPtr, pSellItem->qwItemBase, pSellItem->dwItemNo, pSellItem->qwItemFlyweight, pSellItem->dwItemIndex, pSellItem->dwItemGrade,
							pSellItem->dwItemJob, pSellItem->nItemUpgradeLevel, pSellItem->dwCreateTime);
					}
				}
			}
		}
	}
	BOOL bExist = FALSE;

	for (int i = 0; i < nCount; i++)
	{
		if (bExist == TRUE)
			break;

		for (int j = 0; j < m_nSellDetailCount; j++)
		{
			if (aryTempSellItems[i].dwItemNo == m_arySellItemInfo[j].dwItemNo)
			{
				bExist = TRUE;
				break;
			}
		}
	}

	if (bExist == FALSE && m_nSellDetailCount < LD_DETAIL_MAX_COUNT)
	{
		for (int i = 0; i < nCount; i++)
		{
			m_arySellItemInfo[m_nSellDetailCount] = aryTempSellItems[i];
			m_nSellDetailCount++;
		}
	}

	if (bExist == FALSE && nCount > 0 && nCount % 10 == 0)
		bNext = TRUE;

	return bNext;
}

AuctionItem* CAuction::GetBuyItemDetail(RegistSellItem* pBuyerItem)
{
	AuctionItem* pAuctionItem = NULL;
	for (int i = 0; i < m_nSellDetailCount; i++)
	{
		if (m_arySellItemInfo[i].dwCharNo == pBuyerItem->dwCharNo &&
			m_arySellItemInfo[i].dwItemNo == pBuyerItem->dwItemNo)
		{
			pAuctionItem = &m_arySellItemInfo[i];
			break;
		}
	}
	return pAuctionItem;
}

void CAuction::PurchaseItem(AuctionItem* pAuctionItem)
{
	if (pAuctionItem != NULL)
	{
		FnCallwith10Param(0, pAuctionItem->qwItemPtr, pAuctionItem->dwSellPrice, pAuctionItem->dwAuctionNo, pAuctionItem->dwCharNo, pAuctionItem->dwCreateTime, 0, 1, 0, 0, Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_PURCHASE_SUBMIT_EXECUTE));
	}
}

BOOL CAuction::IsOpenBuyCompletePopup()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwPopupField = __Field(ADDR_FUNC_AUCTION_FIELD_GET_AUCTION_BUY_ITEM_COMPLETE_POPUP);
	if (dwPopupField != 0)
	{
		UINT_PTR dwPopupCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_BUY_ITEM_COMPLETE_CTRL), dwPopupField);
		if (dwPopupCtrl != 0)
			bOpen = TRUE;
	}

	return bOpen;
}

BOOL CAuction::IsOpenAuctionNoticePopup()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwPopup = __Field(ADDR_FUNC_GET_AUCTION_NOTICE_POPUP);
	if (dwPopup != 0)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_AUCTION_NOTICE_POPUP_CTRL), dwPopup);
		if(dwCtrl)
			bOpen = TRUE;
	}
	return bOpen;
}

void CAuction::CloseAuctionNoticePopup()
{
	FnCallwithoutParam(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_NOTICE_POPUP_CLOSE));
}

void CAuction::CloseBuyCompletePopup()
{
	FnCallwithoutParam(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_BUY_ITEM_COMPLETE_POPUP_CLOSE));
}

void CAuction::RegistrationSalseItem(UINT_PTR dwItemNo, int nCount, UINT_PTR dwPrice)
{
	if (dwItemNo != 0 && nCount > 0 && dwPrice > 0)
	{
		XMsg(L"[Auction] Regist Item. No [%llX], Count [%d], Price [%lld]", dwItemNo, nCount, dwPrice);
		FnCallwith10Param(0, 0, dwItemNo, nCount, dwPrice, 0, 0, 0, 0, 0, Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_ITEM_SALES_REGISTRATION_SEND));
	}
}

UINT_PTR CAuction::GetSellRegistFunctionPopup()
{
	return __Field(ADDR_FUNC_GET_AUCTIONRENEWAL_FUNCTION_POPUP);
}

void CAuction::OpenSellRegistPopup(UINT_PTR dwFlyweight, UINT_PTR dwItemPtr)
{
	// SelectItem$$OnUp_XXXXX
	if (dwFlyweight > 0)
	{
		UINT_PTR dwItemInfo = __QWORD(dwFlyweight + 0x20); // private Item.BinaryFlyweight.AuctionCachingData _auctionCachingData;
		if (dwItemInfo)
		{
			UINT_PTR dwItemSellInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ITEM_CONTAINAER_SEARCH), dwItemInfo);
			if (dwItemSellInfo)
			{
				CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_FUNCTION_POPUP_OPENSELL), 4, dwItemSellInfo, dwItemPtr, 0);
				UINT_PTR v56 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_POPUP_OPENSELL_OBJECT_1)));
				DEBUG_PRINT(v56);
				CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_FILTER_CTOR), v56);
				UINT_PTR v57 = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_POPUP_OPENSELL_OBJECT_2)));
				DEBUG_PRINT(v57);
				CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_AUCTION_DATA_CTOR), v57, 2, 1, 1);
				UINT_PTR v58 = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GETBUYINFO_FUNC));
				DEBUG_PRINT(v58);
				FnCallwith7Param(v58, v56, v57, 0, 0, 0, 0, Ida2Real_MemoryAddr(ADDR_FUNC_BUYINFO_SETINFO));
			}
		}
	}
}

void CAuction::CloseAuctionFunctionPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_AUCTION_FUNCTION_POPUP));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ITEMPOPUP_CLOSE_ALL));
}

BOOL CAuction::IsOpenAuctionRegistPopup()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwPopupField = __Field(ADDR_FUNC_AUCTION_FIELD_GET_AUCTION_REGIST_POPUP);
	if (dwPopupField != 0)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_AUCTION_REGIST_POPUP_CTRL), dwPopupField);
		if(dwCtrl)
			bOpen = TRUE;
	}
	return bOpen;
}

void CAuction::CloseAuctionRegistPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_REGIST_POPUP_CLOSE));
}

void CAuction::AuctionPopupAllClose()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_POPUP_ALL_CLOSE));
}

int CAuction::GetTradeSellItemCount()
{
	int nCount = 0;

	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction != 0)
	{
		UINT_PTR dwSellItemTree = __QWORD(dwUserAuction + OFFSET_TRADESELLITEM_LIST);
		if (dwSellItemTree != 0)
		{
			nCount = Dictionary_Get_Count(dwSellItemTree);
		}
	}
	return nCount;
}

int CAuction::GetTradeSellItemSpaceSize()
{
	int nCount = 0;
	
	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction != 0)
	{
		nCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_TOTAL_TRADE_ITEM_SPACE_SIZE), dwUserAuction);
	}
	return nCount;
}

void CAuction::SearchRegistItems()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SEARCH_TRADE_ITEM_SEND));
}

UINT_PTR CAuction::GetUserAuction()
{
	UINT_PTR dwUserAuction = 0;
	UINT_PTR dwEntityUserInfo = GetEntityUserInfo();
	if (dwEntityUserInfo != 0)
		dwUserAuction = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_USER_GET_AUCTION), dwEntityUserInfo);
	return dwUserAuction;
}

int CAuction::GetRegistItemDetail(BOOL bPrint)
{
	m_nRegistDetailCount = 0;
	memset(m_aryRegistItemInfo, 0, sizeof(m_aryRegistItemInfo));

	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction != 0)
	{
		UINT_PTR dwSellItemTree = __QWORD(dwUserAuction + OFFSET_TRADESELLITEM_LIST);	// ADDR_FUNC_AUCTION_GET_TRADE_SELL_ITEM_TREE
		if (bPrint)
			DEBUG_PRINT(dwSellItemTree);
		if (dwSellItemTree != 0)
		{
			int nSellItemCount = ArrayDictionary_GetCount(dwSellItemTree);
			if (bPrint)
				XMsg(L"SellITemCount:%d", nSellItemCount);
			/* Pending...
			for (int i = 0; i < nSellItemCount; i++)
			{
				DWORD dwAuctionItem = Dictionary_Get_Item2Ex(dwSellItemTree, i, 0x10);
				if (dwAuctionItem != 0)
				{
					AuctionItem* pRegistItem = &m_aryRegistItemInfo[m_nRegistDetailCount];
					AuctionItemInfo(dwAuctionItem, pRegistItem);
					char szTypeName[MEDIUM_STRING_LEN] = { 0, };
					SC_Unicode16ToUtf8(pRegistItem->szTypeName, szTypeName);

					if (bPrint == TRUE)
					{
						XMsg(L"[AuctionSellItem] (%d) -> ptr [%X], No [%llX], Price [%llu], CharNo [%llX], SellState [%d], Item [%X], Base [%X], ItemNo [%llX], Flyweight [%X], ItemIndex [%X], ItemGrade [%d], ItemJob [%X], ItemUpgradeLevel [%d], CreateTime [%llX] TypeName[%s]",
							i + 1, dwAuctionItem, pRegistItem->dwAuctionNo, pRegistItem->dwSellPrice, pRegistItem->dwCharNo, pRegistItem->dwSellState,
							pRegistItem->dwItemPtr, pRegistItem->dwItemBase, pRegistItem->dwItemNo, pRegistItem->dwItemFlyweight, pRegistItem->dwItemIndex, pRegistItem->dwItemGrade,
							pRegistItem->dwItemJob, pRegistItem->nItemUpgradeLevel, pRegistItem->dwCreateTime, szTypeName);
					}
					m_nRegistDetailCount++;
				}
			}
			*/
		}
	}

	return m_nRegistDetailCount;
}

void CAuction::ReceiveMoney(AuctionItem* pAuctionItem)
{
	if (pAuctionItem != NULL)
	{
		XMsg(L"[SaledItem] Recv Money [%llX][%llX][%X][%llX][%X]", pAuctionItem->dwAuctionNo, pAuctionItem->dwItemNo, pAuctionItem->dwItemIndex, pAuctionItem->dwSellPrice, pAuctionItem->nItemUpgradeLevel);
		FnCallwith8Param(pAuctionItem->dwAuctionNo, pAuctionItem->dwItemNo, pAuctionItem->dwItemIndex, pAuctionItem->dwSellPrice, pAuctionItem->nItemUpgradeLevel, pAuctionItem->dwCreateTime, 0, 1, Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_RECEIVE_MONEY_SEND));
	}
}

void CAuction::CancelDeal(AuctionItem* pAuctionItem, int nIdx)
{
	UINT_PTR dwSlotInfo = GetRegisteredSellItemInfo(nIdx);
	XMsg(L"[CancelDeal] ItemSlotInfo: (%d) -> %llX", nIdx + 1, dwSlotInfo);
	if (dwSlotInfo)
	{
		UINT_PTR dwAuctionItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_AUCTION_ITEM), dwSlotInfo);
		XMsg(L"[CancelDeal] Slot AuctionItem: (%d) -> %llX", nIdx + 1, dwAuctionItem);
		if (dwAuctionItem)
		{
			UINT_PTR dwData3[3] = { 0, };
			dwData3[2] = dwAuctionItem;
			BYTE dwData2[0x200] = { 0, };
			__QWORD(dwData2 + OFFSET_CONTENTS_DATA_SELL) = (UINT_PTR)dwData3;
			BYTE dwData1[0x200] = { 0, };
			__QWORD(dwData1 + OFFSET_INFO_CONTENTS_DATA) = (UINT_PTR)dwData2;
			UINT_PTR dwTempData[3] = { 0, };
			dwTempData[2] = (UINT_PTR)dwData1;

			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUTIONSELL_REREGIST_ONUP), (UINT_PTR)dwTempData);
		}
	}
}

AuctionItem* CAuction::FindRecvMoneyItem()
{
	AuctionItem* pRecvInfo = NULL;
	for (int i = 0; i < m_nRegistDetailCount; i++)
	{
		if (m_aryRegistItemInfo[i].dwSellState == e_Auction_Item_SoldOut)
		{
			pRecvInfo = &m_aryRegistItemInfo[i];
			break;
		}
	}
	return pRecvInfo;
}

AuctionItem* CAuction::FindCancelDealItem()
{
	// g_bAutoTradeMode == TRUE && GetAutoTradeItemCount() == 0
	AuctionItem* pCancelInfo = NULL;
	for (int i = 0; i < m_nRegistDetailCount; i++)
	{
		if (m_aryRegistItemInfo[i].dwSellState == e_Auction_Item_Cancel || m_aryRegistItemInfo[i].dwSellState == e_Auction_Item_Expire || IsExpireItem(&m_aryRegistItemInfo[i]) == TRUE)
		{
			pCancelInfo = &m_aryRegistItemInfo[i];
			break;
		}
	}
	return pCancelInfo;
}

int CAuction::GetAutoTradeItemCount()
{
	return m_nAutoTradeItemCount;
}

int CAuction::GetGameNoToBuy(UINT_PTR qwItemNo)
{
	int nRet = -1;
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		if (m_aryAutoTradeItemList[i].qwItemNo == qwItemNo)
		{
			nRet = m_aryAutoTradeItemList[i].nGameNo;
			break;
		}
	}

	return nRet;
}

void CAuction::AddAutoTradeItemInfo(int nGameNo, UINT_PTR qwGameMoney)
{
	XMsg(L"[AutoTrade] Add Trade Item Count :%d", m_nAutoTradeItemCount);
	int nIdx = -1;
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		if (m_aryAutoTradeItemList[i].nGameNo == nGameNo)
		{
			nIdx = i;
			break;
		}
	}
	if (nIdx > -1)
	{
		m_aryAutoTradeItemList[nIdx].qwGameMoney = qwGameMoney;
		return;
	}

	memset(&m_aryAutoTradeItemList[m_nAutoTradeItemCount], 0, sizeof(m_aryAutoTradeItemList[m_nAutoTradeItemCount]));
	m_aryAutoTradeItemList[m_nAutoTradeItemCount].nGameNo = nGameNo;
	m_aryAutoTradeItemList[m_nAutoTradeItemCount].qwGameMoney = qwGameMoney;
	m_nAutoTradeItemCount++;

	XMsg(L"[AutoTrade] Added Trade Item Count :%d", m_nAutoTradeItemCount);
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		XMsg(L"[AutoTrade] TradeInfo (%d) GameNo:%d Money:%lld ItemNo:%lld", i + 1, m_aryAutoTradeItemList[i].nGameNo, m_aryAutoTradeItemList[i].qwGameMoney, m_aryAutoTradeItemList[i].qwItemNo);
	}
}

void CAuction::RemoveAutoTradeInfo(UINT_PTR qwItemNo)
{
	XMsg(L"[AutoTrade] Remove Trade Item Info [%lld]", qwItemNo);
	int nIdx = -1;
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		if (m_aryAutoTradeItemList[i].qwItemNo == qwItemNo)
		{
			nIdx = i;
			break;
		}
	}

	XMsg(L"[AutoTrade] Remove Trade Item Info [%lld] Idx:%d", qwItemNo, nIdx);

	if (nIdx > -1)
	{
		// Pending...
		//GetNetwork()->SendEventPacketToUI(e_SO_UI_AutoTrade_SellComplete, m_aryAutoTradeItemList[nIdx].nGameNo, m_aryAutoTradeItemList[nIdx].qwItemNo);
		for (int i = nIdx; i < m_nAutoTradeItemCount - 1; i++)
			memcpy(&m_aryAutoTradeItemList[i], &m_aryAutoTradeItemList[i + 1], sizeof(m_aryAutoTradeItemList[i]));
		memset(&m_aryAutoTradeItemList[m_nAutoTradeItemCount - 1], 0, sizeof(m_aryAutoTradeItemList[m_nAutoTradeItemCount - 1]));
		m_nAutoTradeItemCount--;
	}

	XMsg(L"[AutoTrade] Trade Item Count :%d", m_nAutoTradeItemCount);
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		XMsg(L"[AutoTrade] TradeInfo (%d) GameNo:%d Money:%lld ItemNo:%lld", i + 1, m_aryAutoTradeItemList[i].nGameNo, m_aryAutoTradeItemList[i].qwGameMoney, m_aryAutoTradeItemList[i].qwItemNo);
	}
}

void CAuction::PrintAutoTradeItemInfo()
{
	XMsg(L"[AutoTrade] Trade Item Count :%d", m_nAutoTradeItemCount);
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		XMsg(L"[AutoTrade] TradeInfo (%d) GameNo:%d Money:%lld ItemNo:%lld", i + 1, m_aryAutoTradeItemList[i].nGameNo, m_aryAutoTradeItemList[i].qwGameMoney, m_aryAutoTradeItemList[i].qwItemNo);
	}
}

PAutoTradeInfo CAuction::GetUnregisteredTradeInfo()
{
	PAutoTradeInfo pTradeInfo = NULL;
	for (int i = 0; i < m_nAutoTradeItemCount; i++)
	{
		if (m_aryAutoTradeItemList[i].qwItemNo == 0)
		{
			pTradeInfo = &m_aryAutoTradeItemList[i];
			break;
		}
	}

	return pTradeInfo;
}

BOOL CAuction::FillRegistSellItems(RegistSellInfo* pRegistSellInfo)
{
	BOOL bFill = FALSE;
	if (pRegistSellInfo != NULL)
	{
		int nCount = 0;
		for (int i = 0; i < m_nRegistDetailCount; i++)
		{
			if (m_aryRegistItemInfo[i].dwSellState == e_Auction_Item_Registered)
			{
				pRegistSellInfo->aryItems[nCount].dwCharNo = m_aryRegistItemInfo[i].dwCharNo;
				pRegistSellInfo->aryItems[nCount].dwItemNo = m_aryRegistItemInfo[i].dwItemNo;
				pRegistSellInfo->aryItems[nCount].dwSellPrice = m_aryRegistItemInfo[i].dwSellPrice;
				wcscpy(pRegistSellInfo->aryItems[nCount].szItemName, m_aryRegistItemInfo[i].szItemKrName);
				wcscpy(pRegistSellInfo->aryItems[nCount].szItemEnName, m_aryRegistItemInfo[i].szItemEnName);
				wcscpy(pRegistSellInfo->aryItems[nCount].szTypeName, m_aryRegistItemInfo[i].szTypeName);
				wcscpy(pRegistSellInfo->aryItems[nCount].szTypeEnName, m_aryRegistItemInfo[i].szTypeEnName);
				pRegistSellInfo->aryItems[nCount].dwLevel = m_aryRegistItemInfo[i].dwEquipLevel;
				pRegistSellInfo->aryItems[nCount].dwGrade = m_aryRegistItemInfo[i].dwItemGrade;
				pRegistSellInfo->aryItems[nCount].dwJob = m_aryRegistItemInfo[i].dwItemJob;
				pRegistSellInfo->aryItems[nCount].dwCreateTime = m_aryRegistItemInfo[i].dwCreateTime;
				pRegistSellInfo->aryItems[nCount].bRegistered = g_Auction.IsRegistSuccess(m_aryRegistItemInfo[i].dwCreateTime);
				if (g_bAutoTradeMode)
				{
					pRegistSellInfo->aryItems[nCount].nGameNoToBuy = g_Auction.GetGameNoToBuy(m_aryRegistItemInfo[i].dwItemNo);
				}
				else
					pRegistSellInfo->aryItems[nCount].nGameNoToBuy = -1;
				nCount++;
				bFill = TRUE;
			}
		}
		pRegistSellInfo->dwCount = nCount;
		pRegistSellInfo->dwEmulNo = g_nMyDeviceID;
	}
	return bFill;
}

PAuctionItem CAuction::GetCheapestDeatilInfo()
{
	PAuctionItem pCheapest = NULL;
	UINT_PTR qwMaxPrice = 100000000000;
	for (int i = 0; i < m_nSellDetailCount; i++)
	{
		PAuctionItem pTempInfo = &m_arySellItemInfo[i];
		if (pTempInfo->dwSellPrice < qwMaxPrice)
		{
			pCheapest = pTempInfo;
			qwMaxPrice = pTempInfo->dwSellPrice;
		}
	}

	return pCheapest;
}

PAuctionItem CAuction::GetDetailItemByItemID(UINT_PTR qwItemID)
{
	PAuctionItem pBuyItem = NULL;
	for (int i = 0; i < m_nSellDetailCount; i++)
	{
		PAuctionItem pTempInfo = &m_arySellItemInfo[i];
		if (pTempInfo->dwItemNo == qwItemID)
		{
			pBuyItem = pTempInfo;
			break;
		}
	}

	return pBuyItem;
}

void CAuction::SelectSellItemSummaryItem(DWORD dwCode)
{
	UINT_PTR dwMainCategoryInfo = FnCallwithoutParam(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_MAIN_GET_CATEGORYINFO));
	if (dwMainCategoryInfo)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_SELECT_ITEM), dwMainCategoryInfo, dwCode);
}

BOOL CAuction::IsWeaponEquip(WCHAR* szEquipEnName)
{
	BOOL bWeapon = FALSE;
	for (int i = 0; i < GD_AUCTION_WEAPON_SUB_CATEGORY_COUNT; i++)
	{
		if (wcscmp(szEquipEnName, g_aryAuctionWeaponSubCategoryName[i]) == 0)
		{
			bWeapon = TRUE;
			break;
		}
	}

	return bWeapon;
}

BOOL CAuction::IsArmorEquip(WCHAR* szEquipEnName)
{
	BOOL bArmor = FALSE;
	for (int i = 0; i < GD_AUCTION_ARMOR_SUB_CATEGORY_COUNT; i++)
	{
		if (wcscmp(szEquipEnName, g_aryAuctionArmorSubCategoryName[i]) == 0)
		{
			bArmor = TRUE;
			break;
		}
	}

	return bArmor;
}

BOOL CAuction::IsExpireItem(AuctionItem* pAuctionItem)
{
	BOOL bExpire = FALSE;

	if (pAuctionItem != NULL && pAuctionItem->dwCreateTime != 0)
	{
		DWORD dwCreateMonth = DateTime_get_Month(pAuctionItem->dwCreateTime);
		DWORD dwCreateDay = DateTime_get_Day(pAuctionItem->dwCreateTime);
		DWORD dwCreateHour = DateTime_get_Hour(pAuctionItem->dwCreateTime);
		DWORD dwCreateMinute = DateTime_get_Minute(pAuctionItem->dwCreateTime);
		DWORD dwCreateSecond = DateTime_get_Second(pAuctionItem->dwCreateTime);

		UINT_PTR dwCurUtcNow = DateTime_get_UtcNow();
		DWORD dwCurMonth = DateTime_get_Month(dwCurUtcNow);
		DWORD dwCurDay = DateTime_get_Day(dwCurUtcNow);
		DWORD dwCurHour = DateTime_get_Hour(dwCurUtcNow);
		DWORD dwCurMinute = DateTime_get_Minute(dwCurUtcNow);
		DWORD dwCurSecond = DateTime_get_Second(dwCurUtcNow);

		if (dwCreateMonth > dwCurMonth)
			dwCreateDay += dwCurDay;
		else if (dwCreateMonth < dwCurMonth)
			dwCurDay += dwCreateDay;

		DWORD dwFinishValue = (dwCreateDay + 1) * 24 * 3600 + dwCreateHour * 3600 + dwCreateMinute * 60 + dwCreateSecond;
		DWORD dwFinishValue2 = (dwCreateDay + 5) * 24 * 3600 + dwCreateHour * 3600 + dwCreateMinute * 60 + dwCreateSecond;
		DWORD dwCurValue = dwCurDay * 24 * 3600 + dwCurHour * 3600 + dwCurMinute * 60 + dwCurSecond;
		DWORD dwContinent = g_SettingInfo.GetMajor()->dwContinent;
		
		if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
			dwCurValue += 8 * 3600;
		else if (dwContinent == e_ContinentType_America)
			dwCurValue -= 8 * 3600; //dwCurValue -= 5 * 3600;
		else if (dwContinent == e_ContinentType_Europe)
			dwCurValue += 2 * 3600;
		DWORD dwRemainTime = dwFinishValue - dwCurValue;
		//XMsg(L"Continent<%d> Created Time [%d-%d %d:%d:%d] Current Time: [%d-%d %d:%d:%d] RemainTime:%d", dwContinent, dwCreateMonth, dwCreateDay, dwCreateHour, dwCreateMinute, dwCreateSecond, dwCurMonth, dwCurDay, dwCurHour, dwCurMinute, dwCurSecond, dwRemainTime);

		if (dwFinishValue2 > dwCurValue && dwCurValue > dwFinishValue)
			bExpire = TRUE;
	}

	return bExpire;
}

UINT_PTR CAuction::GetRegisteredSellItemInfo(int nIdx)
{
	UINT_PTR dwSlotInfo = 0;
	if (m_nRegistDetailCount > 0 && nIdx > -1 && nIdx < m_nRegistDetailCount)
	{
		BOOL bWithdrawItem = FALSE;
		UINT_PTR qwSell = 0;
		UINT_PTR dwFieldMain = GetAuctionRenewalField();
		if (dwFieldMain)
		{
			UINT_PTR dwMainCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_MAIN_GET_CONTROL), dwFieldMain);
			if (dwMainCtrl)
				qwSell = __QWORD(dwMainCtrl + OFFSET_AUCTION_SELL);
		}
		if (qwSell)
		{
			UINT_PTR dwSellList = __QWORD(qwSell + OFFSET_SELL_SELLLIST);
			if (dwSellList)
			{
				dwSlotInfo = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELLLIST_GET_ITEM), dwSellList, nIdx, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_ITEMLIST_GETITEM_INSATNCE)));
			}
		}
	}

	return dwSlotInfo;
}

BOOL CAuction::IsWithdrawItem(PAuctionItem pAuctionItem, int &nItemIdx)
{
	BOOL bWithdrawItem = FALSE;
	for (int i = 0; i < m_nRegistDetailCount; i++)
	{
		UINT_PTR dwSlotInfo = GetRegisteredSellItemInfo(i);

		XMsg(L"[CancelItem Check] [%d] -> [%llX]", i + 1, dwSlotInfo);
		if (dwSlotInfo)
		{
			UINT_PTR dwItemName = __DWORD(dwSlotInfo + OFFSET_AUCTION_ITEMNAME);
			if (dwItemName)
			{
				WCHAR wszItemName[MEDIUM_STRING_LEN] = { 0, };
				_CUIText_GetText(dwItemName, wszItemName);

				if (wcscmp(wszItemName, pAuctionItem->szItemKrName) == 0)
				{
					UINT_PTR dwWithdraw = __DWORD(dwSlotInfo + OFFSET_AUCTION_WITHDRAW);
					if (dwWithdraw)
						bWithdrawItem = GetGameObjectActiveSelf(dwWithdraw);
					if (bWithdrawItem)
					{
						nItemIdx = i;
						break;
					}
				}
			}
		}
	}

	return bWithdrawItem;
}

BOOL CAuction::IsRegistSuccess(UINT_PTR dwCreateTime)
{
	BOOL bSuccess = FALSE;

	if (dwCreateTime != 0)
	{
		DWORD dwCreateMonth = DateTime_get_Month(dwCreateTime);
		DWORD dwCreateDay = DateTime_get_Day(dwCreateTime);
		DWORD dwCreateHour = DateTime_get_Hour(dwCreateTime);
		DWORD dwCreateMinute = DateTime_get_Minute(dwCreateTime);
		DWORD dwCreateSecond = DateTime_get_Second(dwCreateTime);

		UINT_PTR dwCurUtcNow = DateTime_get_UtcNow();
		DWORD dwCurMonth = DateTime_get_Month(dwCurUtcNow);
		DWORD dwCurDay = DateTime_get_Day(dwCurUtcNow);
		DWORD dwCurHour = DateTime_get_Hour(dwCurUtcNow);
		DWORD dwCurMinute = DateTime_get_Minute(dwCurUtcNow);
		DWORD dwCurSecond = DateTime_get_Second(dwCurUtcNow);

		if (dwCreateMonth > dwCurMonth)
			dwCreateDay += dwCurDay;
		else if (dwCreateMonth < dwCurMonth)
			dwCurDay += dwCreateDay;
		DWORD dwCreateValue = dwCreateDay * 24 * 3600 + dwCreateHour * 3600 + dwCreateMinute * 60 + dwCreateSecond;
		DWORD dwCurValue = dwCurDay * 24 * 3600 + dwCurHour * 3600 + dwCurMinute * 60 + dwCurSecond;

		DWORD dwContinent = g_SettingInfo.GetMajor()->dwContinent;
		if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
			dwCurValue += 8 * 3600;
		else if (dwContinent == e_ContinentType_America)
			dwCurValue -= 8 * 3600; //dwCurValue -= 5 * 3600;
		else if (dwContinent == e_ContinentType_Europe)
			dwCurValue += 2 * 3600;

		XMsg(L"[Auction] Create Time [%02d-%02d %02d:%02d:%02d][%d], UTC Time [%02d-%02d %02d:%02d:%02d][%d], RemainToRegist:%d",
		dwCreateMonth, dwCreateDay, dwCreateHour, dwCreateMinute, dwCreateSecond, dwCreateValue,
		dwCurMonth, dwCurDay, dwCurHour, dwCurMinute, dwCurSecond, dwCurValue, dwCreateValue - dwCurValue);
		
		if (dwCurValue > dwCreateValue)
			bSuccess = TRUE;
	}

	return bSuccess;
}

int CAuction::GetAuctionTodayBuyCountLimit()
{
	int dwLimitCount = 0;
	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction)
		dwLimitCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_TODAY_BUYCOUNT_LIMIT), dwUserAuction);
	return dwLimitCount;
}

void CAuction::ResetAuctionTodayBuyCount()
{
	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SET_TODAY_BUYCOUNT), dwUserAuction, 0);
}

int CAuction::GetAuctionTodayBuyCount()
{
	int dwTodayCount = 0;
	UINT_PTR dwUserAuction = GetUserAuction();
	if (dwUserAuction)
		dwTodayCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_TODAY_BUYCOUNT), dwUserAuction);
	return dwTodayCount;
}

void CAuction::SelectMainCategory(E_Auction_MainCategory nMainCategory)
{
	UINT_PTR dwMainCategoryInfo = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_MAIN_GET_CATEGORYINFO));
	UINT_PTR dwMainCategoryStr = GString::CreateStringFromCharArray((WCHAR*)g_aryAuctionMainCategoryName[nMainCategory]);
	DEBUG_PRINT(dwMainCategoryStr);
	if(dwMainCategoryInfo && dwMainCategoryStr)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_SELECT_CATEGORY), dwMainCategoryInfo, dwMainCategoryStr);
}

void CAuction::SelectSubCategory(WCHAR* szSubCategoryName)
{
	UINT_PTR dwMainCategoryInfo = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_MAIN_GET_CATEGORYINFO));
	UINT_PTR dwEquipString = GString::CreateStringFromCharArray(szSubCategoryName);
	if (dwMainCategoryInfo)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CATEGORY_SELECT_SUB_CATEGORY), dwMainCategoryInfo, dwEquipString);
}

UINT_PTR CAuction::GetAuctionBuyCategory()
{
	UINT_PTR dwBuyCategory = 0;
	UINT_PTR dwAuctionRenewal = GetAuctionRenewalField();
	if (dwAuctionRenewal)
	{
		UINT_PTR dwBuy = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_MAIN_GET_BUY), dwAuctionRenewal);
		if (dwBuy)
			dwBuyCategory = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_BUY_GET_CATEGORY), dwBuy);
	}
	return dwBuyCategory;
}

BOOL CAuction::ShowOnlyExistItems(BOOL bShowOnlyExist)
{
	UINT_PTR dwBuyCategory = GetAuctionBuyCategory();
	if(dwBuyCategory)
	{
		BOOL bSelectNotExistItem = __DWORD(dwBuyCategory + OFFSET_SELECT_NOEXIST_ITEM);
		if (bShowOnlyExist == TRUE && bSelectNotExistItem == FALSE)
			return TRUE;
		if (bShowOnlyExist == FALSE && bSelectNotExistItem == TRUE)
			return TRUE;

		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SHOW_ONLY_EXIST_ITEMS));
	}
	return FALSE;
}

void CAuction::MoveNextSummaryPage(int nStartIdx)
{
	UINT_PTR dwBuyCategory = GetAuctionBuyCategory();
	if (dwBuyCategory)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_INIT_SUMMARY_ITEMLIST), dwBuyCategory, 0);
		__DWORD(dwBuyCategory + OFFSET_CATEGORY_STRAT_INDEX) = nStartIdx;
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_APPEND_ITEMLIST), dwBuyCategory);
	}
}

void CAuction::MoveNextDetailPage(int nStartIdx)
{
	UINT_PTR dwBuyCategory = GetAuctionBuyCategory();
	if (dwBuyCategory)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_INIT_DETAIL_LIST), dwBuyCategory);
		__DWORD(dwBuyCategory + OFFSET_DETAIL_START_IDX) = nStartIdx;
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_APPEND_DETAIL_LIST), dwBuyCategory);
	}
}

int CAuction::GetSellItemSummaryCount()
{
	return m_nSummaryCount;
}

int CAuction::RefreshSellItemSummary(BOOL bPrint)
{
	memset(m_arySummaryInfo, 0, sizeof(m_arySummaryInfo));
	m_nSummaryCount = 0;

	UINT_PTR dwUserAuction = GetUserAuction();
	DEBUG_PRINT(dwUserAuction);
	if (dwUserAuction != 0)
	{
		// Pending...
		/*
		UINT_PTR dwSummaryTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_SELL_ITEM_SUMMARY_TREE), dwUserAuction);
		DEBUG_PRINT(dwSummaryTree);
		if (dwSummaryTree != 0)
		{
			int nCount = Dictionary_Get_Count(dwSummaryTree);
			DEBUG_PRINT(nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR dwPtr = Dictionary_Get_Item3(dwSummaryTree, i);
				if(dwPtr == 0) continue;

				SummaryInfo* pSummary = &m_arySummaryInfo[m_nSummaryCount];
				pSummary->dwPtr = dwPtr;
				if (pSummary->dwPtr != 0)
				{
					pSummary->dwFlyweight = __DWORD(pSummary->dwPtr + 8); // CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SELL_ITEM_SUMMARY_GET_FLYWEIGHT), pSummary->dwPtr);
					if (pSummary->dwFlyweight != 0)
					{
						DWORD dwPoolFlyweight = __DWORD(pSummary->dwFlyweight + 0xC);
						pSummary->dwIndex = __DWORD(dwPoolFlyweight + 0xC);
						pSummary->dwLevel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_COMMON_GET_ITEM_LEVEL), pSummary->dwFlyweight);
						//DWORD dwBinaryFlyweight = __DWORD(pSummary->dwFlyweight + OFFSET_SUMMARY_PAIR);

						pSummary->dwGrade = CInven::GetEquipGrade(pSummary->dwFlyweight);

						pSummary->dwMinPrice = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SELL_ITEM_SUMMARY_GET_SELL_PRICE_MIN), pSummary->dwPtr);
						pSummary->dwMaxPrice = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SELL_ITEM_SUMMARY_GET_SELL_PRICE_MAX), pSummary->dwPtr);
						pSummary->dwCeilingPrice = __DWORD(__DWORD(dwPoolFlyweight + OFFSET_POTIENIAL_SCROLL) + OFFSET_CEILING_PRICE);	// 0x2C
						pSummary->dwDecliningPrice = __DWORD(__DWORD(dwPoolFlyweight + OFFSET_POTIENIAL_SCROLL) + OFFSET_DECLINE_PRICE);	// 0x30

						g_InvenInfo.GetItemName(pSummary->dwFlyweight, pSummary->szEnName, pSummary->szKrName);

						if (bPrint == TRUE)
						{
							XMsg(L"[Auction Summary] [%d], Value [%X], Flyweight [%X], Name [%s][%s], Index [%X], Level [%d], Grade [%d], Price[%llu][%llu][%d][%d]",
								m_nSummaryCount, pSummary->dwPtr, pSummary->dwFlyweight,
								pSummary->szEnName, pSummary->szKrName,
								pSummary->dwIndex, pSummary->dwLevel, pSummary->dwGrade,
								pSummary->dwMinPrice, pSummary->dwMaxPrice, pSummary->dwCeilingPrice, pSummary->dwDecliningPrice);
						}
						m_nSummaryCount++;
					}
				}
			}
		}
		*/
	}

	return m_nSummaryCount;
}

void CAuction::RefreshSellItemDetailInfo(BOOL bPrint)
{
	m_nSellDetailCount = 0;
	memset(m_arySellItemInfo, 0, sizeof(m_arySellItemInfo));

	UINT_PTR dwUserAuction = g_Auction.GetUserAuction();

	if (dwUserAuction != 0)
	{
		UINT_PTR dwSellItemDetailList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_GET_SELL_ITEM_DETAIL_LIST), dwUserAuction);
		if (dwSellItemDetailList != 0)
		{
			m_nSellDetailCount = List_Get_Count(dwSellItemDetailList);
			for (int i = 0; i < m_nSellDetailCount; i++)
			{
				UINT_PTR dwAuctionItem = List_Get_Item(dwSellItemDetailList, i);
				if (dwAuctionItem)
				{
					AuctionItemInfo(dwAuctionItem, &m_arySellItemInfo[i]);
					if (bPrint)
						XMsg(L"[AuctionItem] (%d) => (%X), AuctionNo:%llX, CharNo:%llX, ItemIndex:%X, SellPrice:%llX, CreateTime:%llX, UgradeLevel:%d, ItemNo:%llX", m_nSellDetailCount + 1, dwAuctionItem,
							m_arySellItemInfo[i].dwAuctionNo,
							m_arySellItemInfo[i].dwCharNo,
							m_arySellItemInfo[i].dwItemIndex,
							m_arySellItemInfo[i].dwSellPrice,
							m_arySellItemInfo[i].dwCreateTime,
							m_arySellItemInfo[i].nItemUpgradeLevel,
							m_arySellItemInfo[i].dwItemNo);
				}
			}
		}
	}
}

void CAuction::OpenFilterPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHANGE_FILTER_ON_UP));
}

UINT_PTR CAuction::GetFieldFilterPopup()
{
	return __Field(ADDR_FUNC_GET_AUCTION_RENEWAL_FILTERPOPUP);
}

void CAuction::SetAuctionPriceFilter(UINT_PTR qwStartPrice, UINT_PTR qwEndPrice)
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FILTERPOPUP_INIT_ALL));

	BYTE pSeleictPriceData[32] = { 0, };
	__DWORD((UINT_PTR)pSeleictPriceData + 0x10) = 2;
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_PRICE_SLIDER_HOVER), (UINT_PTR)pSeleictPriceData, 0, qwStartPrice);
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_PRICE_SLIDER_UP));

	__DWORD((UINT_PTR)pSeleictPriceData + 0x10) = 3;
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_PRICE_SLIDER_HOVER), (UINT_PTR)pSeleictPriceData, 0, qwEndPrice);
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_PRICE_SLIDER_UP));
}

void CAuction::SetGradeFilter(E_Equip_Grade nGrade)
{
	BYTE arySelectGradeData[32] = { 0, };
	if (nGrade == e_Equip_None)
		__DWORD((UINT_PTR)arySelectGradeData + 0x10) = 1;
	else
		__DWORD((UINT_PTR)arySelectGradeData + 0x10) = 0;

	UINT_PTR dwGradeStr = GString::CreateStringFromCharArray((WCHAR*)g_aryEquipGradeString[nGrade]);
	__QWORD((UINT_PTR)arySelectGradeData + 0x18) = dwGradeStr;

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_SELECT_GRADE_ON_UP), (UINT_PTR)arySelectGradeData);
}

void CAuction::ApplyNewFilter()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_APPLY_FILTER));
}

int CAuction::GetSellItemDetailCount()
{
	return m_nSellDetailCount;
}

PAuctionItem CAuction::GetSellItemDetailInfo(int nIdx)
{
	return &m_arySellItemInfo[nIdx];
}

BOOL CAuction::GetTradePermit()
{
	BOOL bPermit = FALSE;
	UINT_PTR dwEntityAccount = GetEntityAccount();
	if (dwEntityAccount)
		bPermit = (BOOL)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_TRADE_PERMIT), dwEntityAccount);
	
	if (bPermit == FALSE)
	{
		int nPoint = g_AutoDuty.GetCurMapleAdventurePoint();
		if (nPoint >= 1000 && nPoint < 10000)
			bPermit = TRUE;
	}
	return bPermit;
}