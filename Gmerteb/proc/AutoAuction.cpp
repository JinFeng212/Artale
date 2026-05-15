#include"stdafx.h"
#include "AutoAuction.h"
#include "../core/Inven.h"
#include "../core/Shop.h"
#include "SettingInfo.h"
#include "AutoInit.h"
#include "../core/Character.h"
#include "../core/general.h"
#include "../AutoEngine.h"
#include "../ComUIManager.h"
#include "../data/data.h"

CAutoAuction g_AutoAuction;

CAutoAuction::CAutoAuction()
{
	InitStatus();
}

CAutoAuction::~CAutoAuction()
{
}

void CAutoAuction::InitStatus()
{
	m_nSellerStatus = e_SellerStatus_Decide;
	m_nNextSellerStatus = e_SellerStatus_Decide;
	m_bSellerFirst = TRUE;
	m_dwSellerRefreshTime = 0;
	m_nBuyerStatus = e_BuyerStatus_Init;
	m_nNextBuyerStatus = e_BuyerStatus_Init;
	m_pBuyItem = NULL;
	m_pSummary = NULL;
	m_pBuyerAuctionItem = NULL;
	m_dwBuyerRefreshTime = 0;
	m_dwLastItemDecliningPrice = 0;
	m_qwLastBuyedItemNo = 0;
	m_nDetailStartIndex = 0;

	m_nAuctionCheckType = e_Check_Unique_Weapon;
	m_nSubCategoryCount = 0;
	m_nCurSubCategoryIdx = 0;
	memset(&m_stPrevFirstSummaryInfo, 0, sizeof(m_stPrevFirstSummaryInfo));
	m_pAutoTradeInfo = NULL;
}

BOOL CAutoAuction::IsAuctionBuyable()
{
	BOOL bBuyable = TRUE;
	if (g_SettingInfo.GetAuction()->bStopAuctionByLimit)
	{
		int nLimitCount = g_Auction.GetAuctionTodayBuyCountLimit();
		int nBuyCount = g_Auction.GetAuctionTodayBuyCount();
		XMsg(L"[Auction] Auction buyable state %d/%d", nBuyCount, nLimitCount);
		if (nLimitCount > 0)
		{
			if (nLimitCount - nBuyCount < (int)g_SettingInfo.GetAuction()->dwBuyCountLimit)
			{
				XMsg(L"[Auction] Auction is not usable!!! Auction Buy State => %d/%d, RemainCount: %d, SettedCount: %d", nBuyCount, nLimitCount, nLimitCount - nBuyCount, g_SettingInfo.GetAuction()->dwBuyCountLimit);
				bBuyable = FALSE;
			}
		}
		else
			bBuyable = FALSE;
	}
	//DEBUG_PRINT(bBuyable);
	return bBuyable;
}

BOOL CAutoAuction::OnProc()
{
	BOOL bRet = Proc_Continue;

	if (IsUseAuction() == TRUE)
	{
		if (IsSeller() == TRUE)
		{
			bRet = OnSellerProc();
		}
		else if (IsBuyer() == TRUE)
		{
			bRet = OnBuyerProc();
		}
	}

	return bRet;
}

BOOL CloseAuctionPopup()
{

	static UINT_PTR s_dwOpenAuctionRegistPopup = 0;
	static UINT_PTR s_dwOpenBuyCompletePopup = 0;
	static UINT_PTR s_dwOpenAuctionNoticePopup = 0;
	if (g_Auction.IsOpenAuctionRegistPopup() == TRUE)
	{
		if (s_dwOpenAuctionRegistPopup == 0)
			s_dwOpenAuctionRegistPopup = GetTickCount64();
		if (GetTickCount64() - s_dwOpenAuctionRegistPopup > 1500)
		{
			XMsg(L"[AuctionPopup] Regist popup is opened");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_REGIST_POPUP_SUBMIT));
			s_dwOpenAuctionRegistPopup = 0;
			return TRUE;
		}
	}

	if (g_Auction.IsOpenBuyCompletePopup() == TRUE)
	{
		if (s_dwOpenBuyCompletePopup == 0)
			s_dwOpenBuyCompletePopup = GetTickCount64();
		if (GetTickCount64() - s_dwOpenBuyCompletePopup > 1500)
		{
			XMsg(L"[AuctionPopup] Buy Complete popup is opened");
			//CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BUY_COMPLETE_POPUP_SUBMIT), 0);
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BUY_COMPLETE_POPUP_SUBMIT));
			s_dwOpenBuyCompletePopup = 0;
			return TRUE;
		}
	}

	if (g_Auction.IsOpenAuctionNoticePopup() == TRUE)
	{
		if (s_dwOpenAuctionNoticePopup == 0)
			s_dwOpenAuctionNoticePopup = GetTickCount64();
		if (GetTickCount64() - s_dwOpenAuctionNoticePopup > 1500)
		{
			XMsg(L"[AuctionPopup] Auction Notice popup is opened");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUCTION_NOTICE_POPUP_CONFIRM));
			s_dwOpenAuctionNoticePopup = 0;
			return TRUE;
		}
	}
	return FALSE;
}

// 돈 모으는 계정 장비판매 프로크, 장비들을 거래소에 올린다
BOOL CAutoAuction::OnSellerProc()
{
	BOOL bRet = Proc_Continue;
	static UINT_PTR dwBuyEquipStartTime = 0;

	if (CloseAuctionPopup() == TRUE)
	{
		CAutoEngine::SleepEngine(1500);
		return Proc_Return;
	}

	switch (m_nSellerStatus)
	{
	case e_SellerStatus_Decide:
	{
		//XMsg(L"[AuctionTLog] <1> %d,%d", g_Auction.GetTradeSellItemCount(), g_Auction.GetTradeSellItemSpaceSize());
		if (g_Auction.GetTradeSellItemCount() == 0 && m_bSellerFirst == TRUE)
		{
			m_nSellerStatus = e_SellerStatus_Request;
			bRet = Proc_Return;
		}
		else if (GetTickCount64() - m_dwSellerRefreshTime > 60 * 1000) // 판매자갱신시간이 60초이상이라면 다시 얻오본다.
		{
			m_nSellerStatus = e_SellerStatus_GetInfo;
			bRet = Proc_Return;
		}
		else if (g_Auction.FindRecvMoneyItem() != NULL)	// 판매된 아이템이 있다면 머니를 받는다
		{
			m_nSellerStatus = e_SellerStatus_OpenAuction;
			m_nNextSellerStatus = e_SellerStatus_RecvMoney;
			bRet = Proc_Return;
		}
		else if (g_Auction.FindCancelDealItem() != NULL) // 판매시간이 지난 아이템들은 회수한다.
		{
			m_nSellerStatus = e_SellerStatus_OpenAuction;
			m_nNextSellerStatus = e_SellerStatus_CancelDeal;
			bRet = Proc_Return;
		}
		else if ((g_bAutoTradeMode == FALSE || g_Auction.GetUnregisteredTradeInfo() != NULL)
			 && g_Auction.GetTradeSellItemCount() < g_Auction.GetTradeSellItemSpaceSize())	// 거래소등록 빈슬롯이 있다면 거래소 올리는 검사 진행
		{
			if (g_bAutoTradeMode)
			{
				m_pAutoTradeInfo = g_Auction.GetUnregisteredTradeInfo();
				XMsg(L"[AutoTrade] Start register trade item, GameNo:%d Money:%lld", m_pAutoTradeInfo->nGameNo, m_pAutoTradeInfo->qwGameMoney);
			}

			if (g_InvenInfo.GetTradeItemNo() != 0)	// 거래소에 올릴 장비가 있다면 거래소에 올린다.
			{
				m_nSellerStatus = e_SellerStatus_OpenAuction;
				m_nNextSellerStatus = e_SellerStatus_Regist;
				bRet = Proc_Return;
			}
			else
			{
				// 거래소에 올릴 장비가 없는 경우 거래소에서 사는 프로크를 진행한다.
				//XMsg(L"[AuctionSell] Elapsed time from buyed equip time: %ds", (GetTickCount64() - dwBuyEquipStartTime) / 1000);
				if (g_Character.GetCurLevel() > 35)
				{
					if (g_Auction.GetAuctionTodayBuyCountLimit() == 0)
					{
						/*XMsg(L"[Auctionsell] ######################## Today buy count limit is Zero, Reset Game Info ########################");
						m_dwSellerRefreshTime = GetTickCount64();*/
						break;
					}

					if (IsAuctionBuyable() == TRUE &&
						GetTickCount64() - dwBuyEquipStartTime > 2 * 60 * 1000
						&& g_SettingInfo.GetAuction()->bBuyEquipWhenHaveNone == 1
						&& g_InvenInfo.GetGameMoneyNormal() > g_SettingInfo.GetAuction()->dwBuyForSellMinPrice
						&& IsSellerNotBuying() == TRUE)
					{
						XMsg(L"[AuctionSell] Start search equip to sell");
						m_nSellerStatus = e_SellerStatus_BuyEquip;
						dwBuyEquipStartTime = GetTickCount64();
						m_nBuyerStatus = e_BuyerStatus_Init;
						bRet = Proc_Return;
						break;
					}
				}
			}
		}

		break;
	}
	case e_SellerStatus_Close:
	{
		XMsg(L"[Auctionsell] e_SellerStatus_Close");
		if (g_Auction.IsOpenAuction() == TRUE)
		{
			XMsg(L"[auctionsell] Close auction");
			g_Auction.CloseAuction();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			m_nSellerStatus = e_SellerStatus_Decide;
		}
		break;
	}
	case e_SellerStatus_BuyEquip:
	{
		BOOL bTimeExpired = FALSE;
		BOOL bRet = Proc_Return;
		if (GetTickCount64() - dwBuyEquipStartTime < 3 * 60 * 1000)
		{
			bRet = OnSellerBuyProc();
		}
		else // 3분동안 지정한 가격보다 작은 아이템을 찾지 못하면 구매프로크를 끝낸다
		{
			bTimeExpired = TRUE;
			m_nBuyerStatus = e_BuyerStatus_Init;
		}

		if (bTimeExpired || (g_InvenInfo.GetTradeItemNo() != 0 && bRet == Proc_Continue))	// 만일 거래할 아이템을 구매했거나 3분동안 헤멘 상태이라면 구매를 끝낸다.
		{
			XMsg(L"[AuctionSell] Trade item buy proc finish");

			m_nSellerStatus = e_SellerStatus_OpenAuction;
			m_nNextSellerStatus = e_SellerStatus_Decide;
		}
		break;
	}
	case e_SellerStatus_Request:
	{
		XMsg(L"[AuctionSell] e_SellerStatus_Request");
		// 거래소에 잇는 아이템을 얻기 위한 초기함수
		g_Auction.SearchRegistItems();
		CAutoEngine::SleepEngine(1000);
		m_bSellerFirst = FALSE;
		m_nSellerStatus = e_SellerStatus_GetInfo;
		bRet = Proc_Return;
		break;
	}
	case e_SellerStatus_GetInfo:
	{
		XMsg(L"[AuctionSell] e_SellerStatus_GetInfo");
		// 거래소에 잇는 아이템목록을 얻는 함수
		g_Auction.GetRegistItemDetail(TRUE);
		CAutoEngine::SleepEngine(1000);
		m_dwSellerRefreshTime = GetTickCount64();
		m_nSellerStatus = e_SellerStatus_Send;
		bRet = Proc_Return;
		break;
	}
	case e_SellerStatus_CancelDeal:
	{
		// 판매시간이 지난 등록된 아이템을 회수한다
		XMsg(L"[AuctionSell] e_SellerStatus_CancelDeal");
		AuctionItem* pCancelInfo = g_Auction.FindCancelDealItem();
		if (pCancelInfo != NULL && pCancelInfo->dwItemNo > 0)
		{
			XMsg(L"[AuctionSell] Cancel expired item [%llX]", pCancelInfo->dwItemNo);
			int nCancelIdx = 0;
			if (g_Auction.IsWithdrawItem(pCancelInfo, nCancelIdx) == TRUE)
			{
				XMsg(L"[AuctionSell] It is correct expired item [%llX]", pCancelInfo->dwItemNo);
#if 1
				g_ComUIManager.SendAuctionItemRegistLog(pCancelInfo->szItemKrName, pCancelInfo->szItemEnName, IsBuyer(), 2, pCancelInfo->dwSellPrice);
#endif
				g_Auction.CancelDeal(pCancelInfo, nCancelIdx);
				CAutoEngine::SleepEngine(2000);
				m_nSellerStatus = e_SellerStatus_CloseFunctionPopup;
				bRet = Proc_Return;
			}
		}
		else
		{
			m_nSellerStatus = e_SellerStatus_Close;
		}
		break;
	}
	case e_SellerStatus_CloseFunctionPopup:
	{
		XMsg(L"[AuctionSell] e_SellerStatus_CloseFunctionPopup");
		if (g_Auction.GetSellRegistFunctionPopup())
		{
			XMsg(L"[AuctionSell] Close Function popup after cancel");
			g_Auction.CloseAuctionFunctionPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[AuctionSell] Move to get info after cancel");
			m_nSellerStatus = e_SellerStatus_GetInfo;
		}
		break;
	}
	case e_SellerStatus_RecvMoney:
	{
		// 팔린 장비의 머니를 받는다
		g_Auction.GetRegistItemDetail(TRUE);
		XMsg(L"[AuctionSell] e_SellerStatus_RecvMoney");
		AuctionItem* pRecvInfo = g_Auction.FindRecvMoneyItem();
		if (pRecvInfo != NULL)
		{
#if 1
			g_ComUIManager.SendAuctionItemRegistLog(pRecvInfo->szItemKrName, pRecvInfo->szItemEnName, IsBuyer(), 3, pRecvInfo->dwSellPrice);
#endif
			XMsg(L"[AuctionSell] Recieve saled item");
			g_Auction.ReceiveMoney(pRecvInfo);
			g_Auction.RemoveAutoTradeInfo(pRecvInfo->dwItemNo);
			CAutoEngine::SleepEngine(2000);
			m_nSellerStatus = e_SellerStatus_GetInfo;
			bRet = Proc_Return;
		}
		else
		{
			m_nSellerStatus = e_SellerStatus_Close;
		}
		break;
	}
	case e_SellerStatus_OpenAuction:
	{
		if (g_Auction.IsOpenAuction() == FALSE)
		{
			XMsg(L"[AuctionSell] e_SellerStatus_OpenAuction, Open auction");
			g_Auction.OpenAuction();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_Auction.GetSelectedTab() != e_Auction_Tab_Sell) // 판매 탭을 선택한다.
		{
			XMsg(L"[AuctionSell] e_SellerStatus_Request, Select sell list tab");
			g_Auction.SelectTab(e_Auction_Tab_Sell);
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			XMsg(L"[AuctionSell] Opened Auction, next status(%d)", m_nNextSellerStatus);
			m_nSellerStatus = m_nNextSellerStatus;
			m_nNextSellerStatus = e_SellerStatus_Decide;
			CAutoEngine::SleepEngine(2000);
		}
		break;
	}
	case e_SellerStatus_Regist:
	{
		// 장비를 거래소에 등록한다.
		XMsg(L"[AuctionSell] e_SellerStatus_Regist");
		ItemInfo stItemInfo;
		memset(&stItemInfo, 0, sizeof(ItemInfo));
		QWORD qwItemNo = g_InvenInfo.GetTradeItemNo(&stItemInfo);

		QWORD dwMinPrice = g_SettingInfo.GetAuction()->dwGoodsMinPrice;
		QWORD dwMaxPrice = g_SettingInfo.GetAuction()->dwGoodsMaxPrice;
		
		if (g_bAutoTradeMode)
		{

			if (m_pAutoTradeInfo->qwGameMoney > 30000 * 10000)
			{
				dwMaxPrice = 30000 * 10000 - 100 * 10000;
				dwMinPrice = 30000 * 10000 - 150 * 10000;
			}
			else
			{
				dwMaxPrice = m_pAutoTradeInfo->qwGameMoney - 100 * 10000;
				dwMinPrice = m_pAutoTradeInfo->qwGameMoney - 150 * 10000;
			}
			m_pAutoTradeInfo->qwItemNo = qwItemNo;
		}
		if (qwItemNo != 0 && dwMinPrice > 0 && dwMaxPrice > 0)
		{
			_stItemInfo* pItemInfo = g_InvenInfo.GetItemInfoByItemNo(qwItemNo);
			if (pItemInfo && pItemInfo->bIsLocked == TRUE)
			{
				XMsg(L"[AuctionSell] Unlock Item first");
				g_InvenInfo.UnlockItem(qwItemNo);
				break;
			}

			QWORD dwPrice = dwMinPrice;
			if (dwMaxPrice > dwMinPrice)
				dwPrice += rand() % (dwMaxPrice - dwMinPrice);

			CAutoEngine::SleepEngine(2000);

			static UINT_PTR dwPrevItemNo = 0;
			if (dwPrevItemNo == qwItemNo) // 어떤 리유로 인해 같은 장비를 계속 올리려고 하는 오유를 처리하기 위한 코드
			{
				XMsg(L"[AuctionSell] Unexpected duplicated register");
				m_nSellerStatus = e_SellerStatus_Close;
			}
			else
			{
				/*if (g_Auction.GetSellRegistFunctionPopup() == 0)
				{
					XMsg(L"[AuctionSell] Open SellRegist Popup(FunctionPopup) first");
					g_Auction.OpenSellRegistPopup(stItemInfo.dwFlyweight, stItemInfo.dwPtr);
					CAutoEngine::SleepEngine(1000);
					break;
				}*/

				g_Auction.RegistrationSalseItem(qwItemNo, 1, dwPrice);
				dwPrevItemNo = qwItemNo;
				XMsg(L"[AuctionSell] Move to getinfo after regist");
#if 1
				_stItemInfo* pItemInfo = g_InvenInfo.GetItemInfoByItemNo(qwItemNo);
				if (pItemInfo)
					g_ComUIManager.SendAuctionItemRegistLog(pItemInfo->szKrName, pItemInfo->szEnName, IsBuyer(), 1, dwPrice);
#endif
			}
			m_nSellerStatus = e_SellerStatus_GetInfo;
			bRet = Proc_Return;
		}
		else
		{
			m_nSellerStatus = e_SellerStatus_Close;
		}
		break;
	}
	case e_SellerStatus_Send:
	{
		XMsg(L"[AuctionSell] e_SellerStatus_Send");
		RegistSellInfo stRegistSellInfo;
		memset(&stRegistSellInfo, 0, sizeof(stRegistSellInfo));
		g_Auction.FillRegistSellItems(&stRegistSellInfo);
		g_ComUIManager.SendRegistSellInfo(&stRegistSellInfo);
		CAutoEngine::SleepEngine(1000);
		m_nSellerStatus = e_SellerStatus_Close;
		bRet = Proc_Return;
		break;
	}
	default:
		break;
	}

	return bRet;
}

void GetWeaponEnNameFromTW(WCHAR* wszItemName, WCHAR* szEquipType)
{
	for (int i = 0; i < GD_AUCTION_WEAPON_SUB_CATEGORY_COUNT; i++)
	{
		if (wcscmp(wszItemName, g_aryAuctionWeaponSubCategoryTWName[i]) == 0)
		{
			wcscpy(szEquipType, g_aryAuctionWeaponSubCategoryName[i]);
			break;
		}
	}
}

void CAutoAuction::GetEquipEnType(WCHAR* szEquipType)
{
	XMsg(L"[AuctionBuy] Equip Item EnType (%s)", szEquipType);
	if (wcscmp(m_pBuyItem->szTypeEnName, L"Weapon") == 0)
	{
		XMsg(L"[AuctionBuy] WeaponType TW Name : %s", m_pBuyItem->szTypeName);

		GetWeaponEnNameFromTW(m_pBuyItem->szTypeName, szEquipType);
		XMsg(L"[AuctionBuy] Extracted weapon English name (%s)", szEquipType);
	}
}

BOOL CAutoAuction::IsBuyerRegist()
{
	BOOL bRegist = FALSE;
	PAuctionSetting pAuctionSetting = g_SettingInfo.GetAuction();
	if (pAuctionSetting->bRegistBuyedItemFixedPrice)
	{
		if (pAuctionSetting->dwBuyedItemRegistMaxPrice >= pAuctionSetting->dwBuyedItemRegistMinPrice && pAuctionSetting->dwBuyedItemRegistMaxPrice > 50 * 10000)
		{
			bRegist = TRUE;
		}
	}
	return bRegist;
}

// 돈을 넘겨주는 계정들이 돈 모으는 계정이 올린 장비들을 사는 프로크
BOOL CAutoAuction::OnBuyerProc()
{
	BOOL bRet = Proc_Return;

	XMsg(L"============== BuyerStatus [%d]", m_nBuyerStatus);

	// 거래소창이 켜져있어야 할 상태인데 꺼져있다면 초기상태로 되돌린다
	if (m_nBuyerStatus != e_BuyerStatus_Init &&
		m_nBuyerStatus != e_BuyerStatus_Close &&
		m_nBuyerStatus != e_BuyerStatus_ClosePopup &&
		m_nBuyerStatus != e_BuyerStatus_Open &&
		m_nBuyerStatus != e_BuyerStatus_SellDecide &&
		m_nBuyerStatus != e_BuyerStatus_Request &&
		m_nBuyerStatus != e_BuyerStatus_GetInfo &&
		m_nBuyerStatus != e_BuyerStatus_CancelDeal &&
		m_nBuyerStatus != e_BuyerStatus_RecvMoney &&
		m_nBuyerStatus != e_BuyerStatus_Regist &&
		m_nBuyerStatus != e_BuyerStatus_Decide)
	{
		if (g_Auction.IsOpenAuction() == FALSE)
		{
			XMsg(L"[AuctionBuy] Auction is closed when must be opened");
			m_nBuyerStatus = e_BuyerStatus_Close;
		}
	}

	if (CloseAuctionPopup() == TRUE)
	{
		CAutoEngine::SleepEngine(1500);
		return Proc_Return;
	}

	//XMsg(L"[AuctionBuy] Status => %d", m_nBuyerStatus);
	switch (m_nBuyerStatus)
	{
	case e_BuyerStatus_Init:
	{
		bRet = Proc_Continue;
		if (GetTickCount64() - m_dwBuyerRefreshTime > 2 * 60 * 1000)
		{
			XMsg(L"[AuctionBuy] Start buy logic, check item to sell first");
			m_nNextBuyerStatus = e_BuyerStatus_Init;
			m_nBuyerStatus = e_BuyerStatus_Request;
			bRet = Proc_Return;
		}
		break;
	}
	case e_BuyerStatus_SellDecide:
	{
		if (g_Auction.GetTradeSellItemCount() == 0 && m_bSellerFirst == TRUE)
		{
			XMsg(L"[AuctionBuy] Trade sell item survey list");
			m_nBuyerStatus = e_BuyerStatus_Request;
		}
		else if (g_Auction.FindRecvMoneyItem() != NULL)
		{
			XMsg(L"[AuctionBuy] Exist item to recv money");
			m_nBuyerStatus = e_BuyerStatus_Open;
			m_nNextBuyerStatus = e_BuyerStatus_RecvMoney;
		}
		else if (/*m_qwLastBuyedItemNo > 0 && m_dwLastItemDecliningPrice > 0*/
			IsBuyerRegist() && 
			g_Auction.GetTradeSellItemCount() < g_Auction.GetTradeSellItemSpaceSize() &&
			g_InvenInfo.GetTradeItemNo() != 0)	
		{
			m_qwLastBuyedItemNo = g_InvenInfo.GetTradeItemNo();
			PAuctionSetting pAuctionSetting = g_SettingInfo.GetAuction();
			DWORD dwDiff = pAuctionSetting->dwBuyedItemRegistMaxPrice - pAuctionSetting->dwBuyedItemRegistMinPrice;
			if ((int)dwDiff > 0)
				dwDiff = rand() % dwDiff;
			else
				dwDiff = 0;
			m_dwLastItemDecliningPrice = pAuctionSetting->dwBuyedItemRegistMinPrice + dwDiff;
			PItemInfo pItemInfo = g_InvenInfo.GetItemInfoByItemNo(m_qwLastBuyedItemNo);
			if (pItemInfo)
			{

				XMsg(L"[AuctionBuy] Go to regist buyed item,ItemNo (%llX) Price (%X)", m_qwLastBuyedItemNo, m_dwLastItemDecliningPrice);
				m_nBuyerStatus = e_BuyerStatus_Open;
				m_nNextBuyerStatus = e_BuyerStatus_Regist;
			}
			else
			{
				XMsg(L"[AuctionBuy] Go to buy auction item");
				m_qwLastBuyedItemNo = 0;
				m_dwLastItemDecliningPrice = 0;
				m_nBuyerStatus = e_BuyerStatus_Decide;
			}
		}
		else if (g_Auction.FindCancelDealItem() != NULL)	// 판매기간이 지난 아이템이 있다면 회수한다.
		{
			XMsg(L"[AuctionBuy] Exist cancel deal item");
			m_nBuyerStatus = e_BuyerStatus_Open;
			m_nNextBuyerStatus = e_BuyerStatus_CancelDeal;
		}
		else // 거래소에서 구매가능한 회수가 하루10번인데 아직 구매할 회수가 있다면 구매를 시작한다
		{
			if (g_Character.GetCurLevel() > 35)
			{
				if (g_Auction.GetAuctionTodayBuyCountLimit() == 0)
				{
					//XMsg(L"[AuctionBuy] ######################## Today buy count limit is Zero, Reset Game Info ########################");
					//m_dwBuyerRefreshTime = GetTickCount64();
					//g_AutoInit.ResetInit(FALSE);
					break;
				}

				XMsg(L"[AuctionBuy] No item to sell, go to buy");
				if (IsAuctionBuyable() == TRUE)
					m_nBuyerStatus = e_BuyerStatus_Decide;
				else
					m_nBuyerStatus = e_BuyerStatus_Close;
			}
		}
		break;
	}
	case e_BuyerStatus_Request:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_Request");
		g_Auction.SearchRegistItems();
		CAutoEngine::SleepEngine(1000);
		m_bSellerFirst = FALSE;
		m_nBuyerStatus = e_BuyerStatus_GetInfo;
		break;
	}
	case e_BuyerStatus_GetInfo:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_GetInfo, buyer registed items");
		g_Auction.GetRegistItemDetail(TRUE);
		CAutoEngine::SleepEngine(1000);
		if(m_nNextBuyerStatus != e_BuyerStatus_Init)
			m_nBuyerStatus = e_BuyerStatus_Close;
		else
			m_nBuyerStatus = e_BuyerStatus_SellDecide;
		break;
	}
	case e_BuyerStatus_CancelDeal:
	{
		// 판매기간이 지난 장비 회수
		XMsg(L"[AuctionBuy] e_BuyerStatus_CancelDeal");
		AuctionItem* pCancelInfo = g_Auction.FindCancelDealItem();
		if (pCancelInfo != NULL)
		{
			XMsg(L"[AuctionBuy] Cancel expired item [%llX]", pCancelInfo->dwItemNo);
			int nCancelIdx = 0;
			if (g_Auction.IsWithdrawItem(pCancelInfo, nCancelIdx) == TRUE)
			{
				XMsg(L"[AuctionSell] It is correct cancel item [%llX]", pCancelInfo->dwItemNo);
#if 1
				g_ComUIManager.SendAuctionItemRegistLog(pCancelInfo->szItemKrName, pCancelInfo->szItemEnName, IsBuyer(), 2, pCancelInfo->dwSellPrice);
#endif
				g_Auction.CancelDeal(pCancelInfo, nCancelIdx);
// 				m_qwLastBuyedItemNo = pCancelInfo->dwItemNo;
// 				m_dwLastItemDecliningPrice = pCancelInfo->dwSellPrice;
				CAutoEngine::SleepEngine(2000);
				m_nBuyerStatus = e_BuyerStatus_CloseCancelPopup;
			}
		}
		else
		{
			m_nBuyerStatus = e_BuyerStatus_Close;
		}
		break;
	}
	case e_BuyerStatus_CloseCancelPopup:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_CloseCancelPopup");
		if (g_Auction.GetSellRegistFunctionPopup())
		{
			XMsg(L"[AuctionBuy] Close Function popup after cancel");
			g_Auction.CloseAuctionFunctionPopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[AuctionBuy] Move to get info after cancel");
			m_nBuyerStatus = e_BuyerStatus_GetInfo;
		}
		break;
	}
	case e_BuyerStatus_RecvMoney:
	{
		// 판매된 아이템 머니 받기
		XMsg(L"[AuctionBuy] e_BuyerStatus_RecvMoney");
		g_Auction.GetRegistItemDetail(TRUE);
		AuctionItem* pRecvInfo = g_Auction.FindRecvMoneyItem();
		if (pRecvInfo != NULL)
		{
			XMsg(L"[AuctionBuy] Recv money, buyed item sold out");
			g_Auction.ReceiveMoney(pRecvInfo);
			CAutoEngine::SleepEngine(2000);
			m_nBuyerStatus = e_BuyerStatus_GetInfo;
		}
		else
		{
			m_nBuyerStatus = e_BuyerStatus_Close;
		}
		break;
	}
	case e_BuyerStatus_Regist:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_Regist");
/*
		DWORD dwMin = g_SettingInfo.GetAuction()->dwBuyedItemRegistMinPrice;
		DWORD dwMax = g_SettingInfo.GetAuction()->dwBuyedItemRegistMaxPrice;
		if (g_SettingInfo.GetAuction()->bRegistBuyedItemFixedPrice)
			m_dwLastItemDecliningPrice = dwMin + rand() % (dwMax - dwMin);*/
		if (m_qwLastBuyedItemNo > 0 && m_dwLastItemDecliningPrice > 0)
		{
			XMsg(L"[AuctionBuy] Regist buyed item [%lld] price [%d]", m_qwLastBuyedItemNo, m_dwLastItemDecliningPrice);

			_stItemInfo* pItemInfo = g_InvenInfo.GetItemInfoByItemNo(m_qwLastBuyedItemNo);
			if (pItemInfo && pItemInfo->bIsLocked == TRUE)
			{
				XMsg(L"[AuctionBuy] Unlock Item first");
				g_InvenInfo.UnlockItem(m_qwLastBuyedItemNo);
				break;
			}

#if 1
			g_ComUIManager.SendAuctionItemRegistLog(pItemInfo->szKrName, pItemInfo->szEnName, IsBuyer(), 1, m_dwLastItemDecliningPrice);
#endif
			if (g_Auction.GetSellRegistFunctionPopup() == 0)
			{
				XMsg(L"[AuctionBuy] Open SellRegist Popup(FunctionPopup) first");
				g_Auction.OpenSellRegistPopup(pItemInfo->qwFlyweight,  pItemInfo->qwPtr);
				CAutoEngine::SleepEngine(3000);
				break;
			}

			g_Auction.RegistrationSalseItem(m_qwLastBuyedItemNo, 1, m_dwLastItemDecliningPrice);
			CAutoEngine::SleepEngine(1000);
			m_nBuyerStatus = e_BuyerStatus_GetInfo;
		}
		else
		{
			m_nBuyerStatus = e_BuyerStatus_Close;
		}
		break;
	}
	case e_BuyerStatus_Decide:
	{
		// 돈 모으는 계정이 보내온 판매장비목록에서 제대로 등록된 장비가 있다면 구매한다
		int nBuyItemCount = g_SettingInfo.GetRegistSellItemCount();
		DEBUG_PRINT(nBuyItemCount);
		if (nBuyItemCount > 0)
		{
			QWORD qwMoney = g_InvenInfo.GetGameMoneyNormal();
			BOOL bBreak = FALSE;
			for (int i = 0; i < nBuyItemCount; i++)
			{
				RegistSellItem* pBuyItem = g_SettingInfo.GetRegistSellItem(i);
				XMsg(L"[AuctionBuy] GameNo To buy:%d, My Device No:%d", pBuyItem->nGameNoToBuy, g_nMyDeviceID);
				if(g_bAutoTradeMode == TRUE && pBuyItem->nGameNoToBuy != g_nMyDeviceID)
					continue;

				g_ComUIManager.SendAuctionItemRegistLog(pBuyItem->szItemName, pBuyItem->szItemEnName, g_Auction.IsRegistSuccess(pBuyItem->dwCreateTime), 5, qwMoney - pBuyItem->dwSellPrice);
				XMsg(L"%d => (%lld, %lld) (%lld, %lld) (%d)", i + 1, qwMoney, g_SettingInfo.GetAuction()->dwLimitMoney, qwMoney, pBuyItem->dwSellPrice, g_Auction.IsRegistSuccess(pBuyItem->dwCreateTime));
				if ((g_bAutoTradeMode == TRUE || qwMoney > g_SettingInfo.GetAuction()->dwLimitMoney) && 
					qwMoney > pBuyItem->dwSellPrice && 
					/*g_Auction.IsRegistSuccess(pBuyItem->dwCreateTime) == TRUE*/
					pBuyItem->bRegistered == TRUE)
				{
					m_pBuyItem = pBuyItem;
					m_nBuyerStatus = e_BuyerStatus_Open;
					m_nNextBuyerStatus = e_BuyerStatus_Init;
					bBreak = TRUE;
					break;
				}
			}
			if (bBreak == TRUE)
				break;
		}
		m_nBuyerStatus = e_BuyerStatus_Close;
		break;
	}
	case e_BuyerStatus_Open:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_Open");
		int nTab = e_Auction_Tab_Buy;
		if (m_nNextBuyerStatus != e_BuyerStatus_Init)
			nTab = e_Auction_Tab_Sell;
		if (g_Auction.IsOpenAuction() == FALSE)
		{
			XMsg(L"[AuctionBuy] e_BuyerStatus_Open");
			g_Auction.OpenAuction();
			CAutoEngine::SleepEngine(3000);
		}
		else if (g_Auction.GetSelectedTab() != nTab)
		{
			XMsg(L"[AuctionBuy] e_BuyerStatus_Open, select tab (%d)", nTab);
			g_Auction.SelectTab(nTab);
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			if (m_nNextBuyerStatus != e_BuyerStatus_Init)
			{
				m_nBuyerStatus = m_nNextBuyerStatus;
				CAutoEngine::SleepEngine(2000);
			}
			else if (m_pBuyItem != NULL)
			{
				m_nBuyerStatus = e_BuyerStatus_SelectMainCategory;
				CAutoEngine::SleepEngine(2000);
			}
			else
				m_nBuyerStatus = e_BuyerStatus_Close;
		}
		break;
	}
	case e_BuyerStatus_SelectMainCategory:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_SelectMainCategory");
		WCHAR szEquipType[MEDIUM_STRING_LEN] = { 0, };
		GetEquipEnType(szEquipType);

		if (!szEquipType[0])
		{
			XMsg(L"[AuctionBuy] <e_BuyerStatus_SelectMainCategory> Equip Type is empty, finish buying");
			m_nBuyerStatus = e_BuyerStatus_Close;
			break;
		}

		E_Auction_MainCategory nMainCategory = e_AuctionMain_Category_Weapon;

		if(g_Auction.IsWeaponEquip(szEquipType) == TRUE)
			nMainCategory = e_AuctionMain_Category_Weapon;
		else if(g_Auction.IsArmorEquip(szEquipType) == TRUE)
			nMainCategory = e_AuctionMain_Category_Amor;
		else
		{
			XMsg(L"[AuctionBuy] ERROR ################## Unknown Equip Type(%s)", szEquipType);
			CAutoEngine::SleepEngine(2000);
			m_nBuyerStatus = e_BuyerStatus_Close;
			break;
		}
		XMsg(L"[AuctionBuy] Select Main Category (%d)", nMainCategory);
		g_Auction.SelectMainCategory(nMainCategory);
		m_nBuyerStatus = e_BuyerStatus_SetFilter;
		CAutoEngine::SleepEngine(2000);

		break;
	}
	case e_BuyerStatus_SetFilter:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_SetFilter");

		if (g_Auction.GetFieldFilterPopup() == 0)
		{
			XMsg(L"[AuctionBuy] Open filter popup");
			g_Auction.OpenFilterPopup();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		m_nBuyerStatus = e_BuyerStatus_ApplyFilter;
		CAutoEngine::SleepEngine(1000);

		XMsg(L"[AuctionBuy] Set filter-> Price(%lld), Grade(%d)", m_pBuyItem->dwSellPrice, m_pBuyItem->dwGrade);
		//g_Auction.SetAuctionPriceFilter((m_pBuyItem->dwSellPrice * 8) / 10, (m_pBuyItem->dwSellPrice * 11) / 10);
		QWORD qwMinPrice = m_pBuyItem->dwSellPrice - (100 * 10000);
		if (m_pBuyItem->dwSellPrice < 100 * 10000)
			qwMinPrice = 0;
		QWORD qwMaxPrice = m_pBuyItem->dwSellPrice + (100 * 10000);
		g_Auction.SetAuctionPriceFilter(qwMinPrice, qwMaxPrice);
		g_Auction.SetGradeFilter((E_Equip_Grade)m_pBuyItem->dwGrade);

		break;
	}
	case e_BuyerStatus_ApplyFilter:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_ApplyFilter");

		if (g_Auction.GetFieldFilterPopup() == 0)
		{
			if (g_Auction.ShowOnlyExistItems(FALSE) == TRUE)
			{
				XMsg(L"[AuctionBuy] move to e_BuyerStatus_SelectSubCategory");
				m_nBuyerStatus = e_BuyerStatus_SelectSubCategory;
			}
			else
			{
				XMsg(L"[AuctionBuy] Set to All items");
				CAutoEngine::SleepEngine(2000);
			}
			break;
		}

		g_Auction.ApplyNewFilter();
		XMsg(L"[AuctionBuy] Apply new filter");
		CAutoEngine::SleepEngine(2000);

		break;
	}
	case e_BuyerStatus_SelectSubCategory:
	{
		WCHAR szEquipType[MEDIUM_STRING_LEN] = { 0, };
		GetEquipEnType(szEquipType);
		BOOL bIsWeapon = g_Auction.IsWeaponEquip(szEquipType);
		BOOL bIsArmor = g_Auction.IsArmorEquip(szEquipType);

		if (!szEquipType[0])
		{
			XMsg(L"[AuctionBuy] <e_BuyerStatus_SelectSubCategory> Equip Type is Empty, Finish buying");
			m_nBuyerStatus = e_BuyerStatus_Close;
			break;
		}

		m_nBuyerStatus = e_BuyerStatus_GetSummaryInfo;
		memset(&m_stPrevFirstSummaryInfo, 0, sizeof(m_stPrevFirstSummaryInfo));
		m_nSubCategoryCount = 0;
		CAutoEngine::SleepEngine(3000);

		XMsg(L"[AuctionBuy] Select sub category (%s), IsWeapon:(%d), IsArmor:(%d)", szEquipType, bIsWeapon, bIsArmor);
		g_Auction.SelectSubCategory(szEquipType);

		break;
	}
	case e_BuyerStatus_GetSummaryInfo:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_GetSummaryInfo");

		g_Auction.RefreshSellItemSummary(TRUE);

		if (g_Auction.GetSellItemSummaryCount() == 0)
		{
			XMsg(L"[AuctionBuy] Summary list is empty, finish");
			m_nBuyerStatus = e_BuyerStatus_Close;
			break;
		}

		XMsg(L"[AuctionBuy] Check BuyItem Exist In Current Summary List, Grade(%d)", m_pBuyItem->dwGrade);
		m_nCurSubCategoryIdx = g_Auction.GetSellItemSummaryIdx(m_pBuyItem);
		if (m_nCurSubCategoryIdx > -1)
		{
			XMsg(L"[AuctionBuy] move to e_BuyerStatus_SelectSummaryItem");
			m_nBuyerStatus = e_BuyerStatus_SelectSummaryItem;
		}
		else
		{
			PSummaryInfo pFirstSummaryInfo = g_Auction.GetSummaryInfo(0);
			if (m_stPrevFirstSummaryInfo.dwIndex > 0 && m_stPrevFirstSummaryInfo.dwIndex == pFirstSummaryInfo->dwIndex)
			{
				XMsg(L"[AuctionBuy] Reached to last page, finish");
				m_nBuyerStatus = e_BuyerStatus_Close;
				break;
			}

			memcpy(&m_stPrevFirstSummaryInfo, pFirstSummaryInfo, sizeof(m_stPrevFirstSummaryInfo));

			XMsg(L"[AuctionBuy] No item in this list, move next page");
			m_nSubCategoryCount += g_Auction.GetSummaryCount();
			g_Auction.MoveNextSummaryPage(m_nSubCategoryCount);
		}
		break;
	}
	case e_BuyerStatus_SelectSummaryItem:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_SelectSummaryItem");

		XMsg(L"[AuctionBuy] Selected summary Item(%d)", m_nCurSubCategoryIdx);
		PSummaryInfo pSummaryInfo = g_Auction.GetSellItemSummaryInfo(m_nCurSubCategoryIdx);
		if (pSummaryInfo == NULL || pSummaryInfo->dwIndex == 0)
		{
			XMsg(L"[AuctionBuy] Summary Item Info NULL ERROR ###################");
			m_nBuyerStatus = e_BuyerStatus_Close;
			break;
		}
		DEBUG_PRINT(pSummaryInfo->dwIndex);
		g_Auction.SelectSellItemSummaryItem(pSummaryInfo->dwIndex);
		m_nBuyerStatus = e_BuyerStatus_GetDetailInfo;
		m_nDetailStartIndex = 0;
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case e_BuyerStatus_GetDetailInfo:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_GetDetailInfo");

		g_Auction.RefreshSellItemDetailInfo(TRUE);

		PAuctionItem pAuctionItem = NULL;
		if (g_Auction.GetSellItemDetailCount() > 0)
		{
			XMsg(L"[AuctionBuy] Item AuctionNo to buy [%llX]", m_pBuyItem->dwItemNo);
			pAuctionItem = g_Auction.GetDetailItemByItemID(m_pBuyItem->dwItemNo);
			if (pAuctionItem)
			{
				XMsg(L"[AuctionBuy] Item Price(%lld/%lld)", pAuctionItem->dwSellPrice, g_InvenInfo.GetGameMoneyNormal());
				if (g_InvenInfo.GetGameMoneyNormal() > pAuctionItem->dwSellPrice)
				{
					XMsg(L"[AuctionBuy] Purchase Item, Price:%lld", pAuctionItem->dwSellPrice);
					g_Auction.PurchaseItem(pAuctionItem);
					CAutoEngine::SleepEngine(2000);
					m_nBuyerStatus = e_BuyerStatus_ClosePopup;
				}
				else
				{
					XMsg(L"[AuctionBuy] MoneyLack can not buy item");
					m_nBuyerStatus = e_BuyerStatus_ClosePopup;
				}
				break;
			}
		}

		if (pAuctionItem == NULL)
		{
			XMsg(L"[AuctionBuy] No Item found");
			if (g_Auction.GetSellItemDetailCount() >= 10)
			{
				m_nDetailStartIndex += g_Auction.GetSellItemDetailCount();
				XMsg(L"[AuctionBuy] Move detail start index (%d)", m_nDetailStartIndex);
				g_Auction.MoveNextDetailPage(m_nDetailStartIndex);
				CAutoEngine::SleepEngine(1500);
			}
			else
			{
				XMsg(L"[AuctionBuy] Item does not exist, finish buying");
				m_nBuyerStatus = e_BuyerStatus_Close;
			}
		}

		break;
	}
	case e_BuyerStatus_ClosePopup:
	{
		// 정확히 구매했다는 팝업을 꺼버린다
		if (g_Auction.IsOpenBuyCompletePopup() == TRUE)
		{
			g_Auction.CloseBuyCompletePopup();
			CAutoEngine::SleepEngine(1000);
		}
		XMsg(L"[AuctionBuy] Close Auction ========9=======");
		m_nBuyerStatus = e_BuyerStatus_Close;
		bRet = Proc_Continue;
		break;
	}
	case e_BuyerStatus_Close:
	{
		XMsg(L"[AuctionBuy] e_BuyerStatus_Close");
		if (g_Auction.IsOpenAuction() == TRUE)
		{
			XMsg(L"[AuctionSell] Close Auction 444");
			g_Auction.CloseAuction();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			m_nBuyerStatus = e_BuyerStatus_Init;
			m_nNextBuyerStatus = e_BuyerStatus_Init;
			m_dwBuyerRefreshTime = GetTickCount64();
		}
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoAuction::IsSellerNotBuying()
{
	return m_nBuyerStatus == e_BuyerStatus_Init;
}

// 판매계정 즉 돈을 모으는 계정이 거래소에 올릴 장비가 없는 경우 거래소에서 유저가 설정한 금액한도에서 장비를 구매한다
BOOL CAutoAuction::OnSellerBuyProc()
{
	BOOL bRet = Proc_Return;

	if (g_SettingInfo.GetAuction()->bBuyEquipWhenHaveNone == FALSE || g_InvenInfo.GetGameMoneyNormal() < g_SettingInfo.GetAuction()->dwBuyForSellMinPrice)
	{
		m_nBuyerStatus = e_BuyerStatus_Close;
		return bRet;
	}

	if (m_nBuyerStatus != e_BuyerStatus_Init &&
		m_nBuyerStatus != e_BuyerStatus_Close &&
		m_nBuyerStatus != e_BuyerStatus_ClosePopup &&
		m_nBuyerStatus != e_BuyerStatus_Open)
	{
		if (g_Auction.IsOpenAuction() == FALSE)
		{
			XMsg(L"[AuctionBuy2] Auction is not opened");
			m_nBuyerStatus = e_BuyerStatus_Close;
		}
	}

	switch (m_nBuyerStatus)
	{
	case e_BuyerStatus_Init:
	{
		bRet = Proc_Continue;
		// 마지막으로 체크한 시간으로부터 5분이 지나면 다시 체크
		if (GetTickCount64() - m_dwBuyerRefreshTime > 5 * 60 * 1000)
		{
			if (g_InvenInfo.GetGameMoneyNormal() > g_SettingInfo.GetAuction()->dwBuyForSellMinPrice)
			{
				XMsg(L"[AuctionBuy2] Start search equip");
				m_nBuyerStatus = e_BuyerStatus_Open;
				m_nAuctionCheckType = e_Check_Unique_Weapon;
				m_nCurSubCategoryIdx = 0;
				m_nSubCategoryCount = 0;
				bRet = Proc_Return;
				break;
			}
		}

		break;
	}
	case e_BuyerStatus_Open:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_Open");
		if (g_Auction.IsOpenAuction() == FALSE)
		{
			g_Auction.OpenAuction();
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			if (g_Auction.GetSelectedTab() != e_Auction_Tab_Buy)
			{
				XMsg(L"[AuctionBuy2] Select buy tab");
				g_Auction.SelectTab(e_Auction_Tab_Buy);
				CAutoEngine::SleepEngine(2000);
			}
			else
			{
				XMsg(L"[AuctionBuy2] Move to e_BuyerStatus_SelectMainCategory (Weapon)");
				m_nBuyerStatus = e_BuyerStatus_SelectMainCategory;
				m_nAuctionCheckType = e_Check_Unique_Weapon;
			}
		}
		break;
	}
	case e_BuyerStatus_SelectMainCategory:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_SelectMainCategory, CategoryType:%d", m_nAuctionCheckType);
		if (m_nAuctionCheckType == e_Check_Unique_Weapon/* || m_nAuctionCheckType == e_Check_Epic_SubWeapon*/)
			g_Auction.SelectMainCategory(e_AuctionMain_Category_Weapon);
		else
			g_Auction.SelectMainCategory(e_AuctionMain_Category_Amor);
		XMsg(L"[AuctionBuy2] e_BuyerStatus_SelectMainCategory, Move to set filter");
		m_nBuyerStatus = e_BuyerStatus_SetFilter;

		break;
	}
	case e_BuyerStatus_SetFilter:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_SetFilter");

		if (g_Auction.GetFieldFilterPopup() == 0)
		{
			XMsg(L"[AuctionBuy2] Open filter popup(Weapon)");
			g_Auction.OpenFilterPopup();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		XMsg(L"[AuctionBuy2] Set grade filter and Price(%lld)", g_SettingInfo.GetAuction()->dwBuyForSellMinPrice);
		g_Auction.SetAuctionPriceFilter(0, g_SettingInfo.GetAuction()->dwBuyForSellMinPrice);
		XMsg(L"[AuctionBuy2] Set grade");

		m_nBuyerStatus = e_BuyerStatus_ApplyFilter;
		CAutoEngine::SleepEngine(1000);

		if (m_nAuctionCheckType == e_Check_Unique_Weapon || m_nAuctionCheckType == e_Check_Unique_Armor)
			g_Auction.SetGradeFilter(e_Equip_Unique);
		else
			g_Auction.SetGradeFilter(e_Equip_Epic);

		break;
	}
	case e_BuyerStatus_ApplyFilter:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_ApplyFilter");

		if (g_Auction.GetFieldFilterPopup() == 0)
		{
			if (g_Auction.ShowOnlyExistItems(TRUE) == TRUE)
			{
				XMsg(L"[AuctionBuy2] move to e_BuyerStatus_SelectSubCategory");
				if (m_nAuctionCheckType == e_Check_Unique_Weapon)
					m_nSubCategoryCount = GD_AUCTION_WEAPON_SUB_CATEGORY_COUNT;
				else if (m_nAuctionCheckType == e_Check_Unique_Armor)
					m_nSubCategoryCount = GD_AUCTION_ARMOR_SUB_CATEGORY_COUNT;
				else
					m_nSubCategoryCount = 1;
				m_nCurSubCategoryIdx = 0;
				m_nBuyerStatus = e_BuyerStatus_SelectSubCategory;
			}
			else
			{
				XMsg(L"[AuctionBuy2] Set to show only exist items");
				CAutoEngine::SleepEngine(2000);
			}
			break;
		}

		g_Auction.ApplyNewFilter();
		XMsg(L"[AuctionBuy2] Apply new filter");
		CAutoEngine::SleepEngine(2000);

		break;
	}
	case e_BuyerStatus_SelectSubCategory:
	{
		if (m_nCurSubCategoryIdx >= m_nSubCategoryCount)
		{
			XMsg(L"[AuctionBuy2] Iterated all sub category(%d/%d)(%d)", m_nCurSubCategoryIdx, m_nSubCategoryCount, m_nAuctionCheckType);
			m_nAuctionCheckType = (E_AuctionCheckType)((int)m_nAuctionCheckType + 1);
			if (m_nAuctionCheckType == e_AuctionCheckType_Num)
			{
				XMsg(L"[AuctionBuy2] Iterated all category, Finish buying");
				m_nBuyerStatus = e_BuyerStatus_Close;
				break;
			}

			XMsg(L"[AuctionBuy2] Move to next Main Category(%d)", m_nAuctionCheckType);
			m_nBuyerStatus = e_BuyerStatus_SelectMainCategory;
			break;
		}


		m_nBuyerStatus = e_BuyerStatus_GetSummaryInfo;
		CAutoEngine::SleepEngine(3000);

		XMsg(L"[AuctionBuy2] Select sub category(%d/%d)", m_nCurSubCategoryIdx, m_nSubCategoryCount);
		if (m_nAuctionCheckType == e_Check_Unique_Weapon)
			g_Auction.SelectSubCategory(g_aryAuctionWeaponSubCategoryName[m_nCurSubCategoryIdx]);
		/*else if(m_nAuctionCheckType == e_Check_Epic_SubWeapon)
			g_Auction.SelectSubCategory((char*)"SubWeapon");*/
		else
			g_Auction.SelectSubCategory(g_aryAuctionArmorSubCategoryName[m_nCurSubCategoryIdx]);

		break;
	}
	case e_BuyerStatus_GetSummaryInfo:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_GetSummaryInfo");

		g_Auction.RefreshSellItemSummary(TRUE);
 
		int nCount = g_Auction.GetSellItemSummaryCount();
		if (nCount > 0)
		{
			XMsg(L"[AuctionBuy2] move to e_BuyerStatus_GetDetailInfo");
			PSummaryInfo pSummaryInfo = g_Auction.GetSellItemSummaryInfo(0);
			if (pSummaryInfo == NULL || pSummaryInfo->dwIndex == 0)
			{
				XMsg(L"[AuctionBuy2] ERROR SummaryInfo is Invalid ##################");
				break;
			}
			DEBUG_PRINT(pSummaryInfo->dwIndex);
			g_Auction.SelectSellItemSummaryItem(pSummaryInfo->dwIndex);
			CAutoEngine::SleepEngine(2000);
			m_nBuyerStatus = e_BuyerStatus_GetDetailInfo;
		}
		else
		{
			m_nCurSubCategoryIdx++;
			XMsg(L"[AuctionBuy2] Move to the other sub category(%d/%d)", m_nCurSubCategoryIdx, m_nSubCategoryCount);
			m_nBuyerStatus = e_BuyerStatus_SelectSubCategory;
		}
		break;
	}
	case e_BuyerStatus_GetDetailInfo:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_GetDetailInfo");

		g_Auction.RefreshSellItemDetailInfo(TRUE);
		if (g_Auction.GetSellItemDetailCount() > 0)
		{
			PAuctionItem pAuctionItem = g_Auction.GetCheapestDeatilInfo();
			if (pAuctionItem)
			{
				XMsg(L"[AuctionBuy2] Item Price(%lld/%lld)", pAuctionItem->dwSellPrice, g_InvenInfo.GetGameMoneyNormal());
				if (g_InvenInfo.GetGameMoneyNormal() > pAuctionItem->dwSellPrice)
				{
					XMsg(L"[AuctionBuy2] Purchase Item, Price:%lld", pAuctionItem->dwSellPrice);
					g_Auction.PurchaseItem(pAuctionItem);
					m_nBuyerStatus = e_BuyerStatus_ClosePopup;
					CAutoEngine::SleepEngine(3000);
				}
			}
		}
		else
		{
			m_nCurSubCategoryIdx++;
			XMsg(L"[AuctionBuy2] No detail Item, Move to the other sub category(%d/%d)", m_nCurSubCategoryIdx, m_nSubCategoryCount);
			m_nBuyerStatus = e_BuyerStatus_SelectSubCategory;
		}

		break;
	}
	case e_BuyerStatus_ClosePopup:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_ClosePopup");
		if (g_Auction.IsOpenBuyCompletePopup() == TRUE)
		{
			XMsg(L"[AuctionBuy2] Close buy complete popup");
			g_Auction.CloseBuyCompletePopup();
			CAutoEngine::SleepEngine(1000);
		}
		else
			m_nBuyerStatus = e_BuyerStatus_Close;
		break;
	}
	case e_BuyerStatus_Close:
	{
		XMsg(L"[AuctionBuy2] e_BuyerStatus_Close");
		if (g_Auction.IsOpenAuction() == TRUE)
		{
			XMsg(L"[AuctionBuy2] Close Auction 555");
			g_Auction.CloseAuction();
			CAutoEngine::SleepEngine(1000);
			m_dwBuyerRefreshTime = GetTickCount64();
		}
		else
		{
			m_nBuyerStatus = e_BuyerStatus_Init;
		}
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoAuction::IsUseAuction()
{
	BOOL bUse = FALSE;
	
	if (g_bAutoTradeMode && g_Auction.GetTradePermit())
	{
		bUse = TRUE;
	}
	else if (g_bUseAuctionGlobal == TRUE)
	{
		AuctionSetting* pAuctionSetting = g_SettingInfo.GetAuction();
		if (pAuctionSetting->bUse == 1 && g_Auction.GetTradePermit())
		{
			bUse = TRUE;
		}
	}
	return bUse;
}

BOOL CAutoAuction::IsSeller()
{
	BOOL bSeller = FALSE;
	AuctionSetting* pAuctionSetting = g_SettingInfo.GetAuction();
	if (pAuctionSetting->bActionType == 0)
	{
		bSeller = TRUE;
	}
	return bSeller;
}

BOOL CAutoAuction::IsBuyer()
{
	BOOL bBuyer = FALSE;
	AuctionSetting* pAuctionSetting = g_SettingInfo.GetAuction();
	if (pAuctionSetting->bActionType == 1)
	{
		bBuyer = TRUE;
	}
	return bBuyer;
}

E_TradeItemType CAutoAuction::GetTradeItemType(RegistSellItem* pBuyItem)
{
	E_TradeItemType nItemType = e_TradeItemType_Equip;

	if (pBuyItem != NULL)
	{
		if (wcscmp(pBuyItem->szTypeName, L"指輪") == 0 ||
			wcscmp(pBuyItem->szTypeName, L"ペンダント") == 0 ||
			wcscmp(pBuyItem->szTypeName, L"イヤリング") == 0)
		{
			nItemType = e_TradeItemType_Accessory;
		}
		else if (pBuyItem->dwLevel == 0 || pBuyItem->dwJob == 0)
		{
			nItemType = e_TradeItemType_Coordinate;
		}
	}
	return nItemType;
}
