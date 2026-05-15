#include "stdafx.h"
#include "GameMap.h"
#include "general.h"
#include "Storage.h"
#include "GameActor.h"
#include "StarForce.h"
#include "Character.h"
#include "Quest.h"
#include "dungeon.h"
#include "../AutoEngine.h"
#include "core.h"
#include "../proc/SettingInfo.h"
#include "../proc/Schedule.h"
#include "Shop.h"
#include "Inven.h"
#include "../ComUIManager.h"

#define GD_STR_STORAGE_NPC_NAME		L"倉庫老闆"
#define GD_STR_STORAGE_NPC_NAME2	L"魔幻金先生"

CStorage g_Storage;

CStorage::CStorage()
{
	m_nStatus = e_Storage_None;
	m_nMoveNPCStatus = e_MNPC_Start;
	m_bStrageDeposited = FALSE;
	m_qwAmountToDeposit = 0;
	m_qwBonusToDeposit = 0;
}

CStorage::~CStorage()
{
}

void CStorage::SetStorageSaved(BOOL bSaved)
{
	m_bStrageDeposited = bSaved;
	if (bSaved == FALSE)
	{
		m_nStatus = e_Storage_None;
	}
}

UINT_PTR CStorage::GetStorageNPCNavigationListItem()
{
	UINT_PTR dwStorageNPC = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	DEBUG_PRINT(dwMapCtrl);
	do 
	{
		if (dwMapCtrl == 0)
			break;
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		DEBUG_PRINT(dwFieldMap);
		UINT_PTR dwNavigationList = __QWORD(dwFieldMap + OFFSET_NAVIGAION_LIST);	//  public CUIListNew NavigationList;
		DEBUG_PRINT(dwNavigationList);
		if (dwNavigationList == 0)
			break;
		int nCount = _CUIListNew_get_Count(dwNavigationList);
		DEBUG_PRINT(nCount);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwNavigationList, i);
			XMsg(L"List Item (%d) => (%X)", i + 1, dwListItem);
			if (dwListItem == 0) continue;
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
			DEBUG_PRINT(dwItem);
			if(dwItem == 0) continue;
			UINT_PTR dwNPCName = __QWORD(dwItem + OFFSET_NPC_NAME);	// public class NavigationListItem : UIListItem, public CUIText NpcSet_Name;
			DEBUG_PRINT(dwNPCName);
			if (dwNPCName == 0) continue;
			WCHAR wszNpcName[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwNPCName, wszNpcName);
			XMsg(L"NPC Name:%s", wszNpcName);
			if (wcsstr(wszNpcName, GD_STR_STORAGE_NPC_NAME) != NULL ||
				wcsstr(wszNpcName, GD_STR_STORAGE_NPC_NAME2) != NULL ||
				wcsstr(wszNpcName, L"風燈慶典金先生") != NULL ||
				wcsstr(wszNpcName, L"金先生") != NULL)
			{
				dwStorageNPC = dwItem;
				break;
			}
		}
	} while (FALSE);

	return dwStorageNPC;
}

UINT_PTR CStorage::GetFirstNPCNavigationListItem()
{
	UINT_PTR dwStorageNPC = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	DEBUG_PRINT(dwMapCtrl);
	do
	{
		if (dwMapCtrl == 0)
			break;
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		DEBUG_PRINT(dwFieldMap);
		UINT_PTR dwNavigationList = __QWORD(dwFieldMap + OFFSET_NAVIGAION_LIST);	//  public CUIListNew NavigationList;
		DEBUG_PRINT(dwNavigationList);
		if (dwNavigationList == 0)
			break;
		int nCount = _CUIListNew_get_Count(dwNavigationList);
		DEBUG_PRINT(nCount);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwNavigationList, i);
			XMsg(L"List Item (%d) => (%X)", i + 1, dwListItem);
			if (dwListItem == 0) continue;
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
			DEBUG_PRINT(dwItem);
			if (dwItem == 0) continue;
			UINT_PTR dwNPCLevel = __QWORD(dwItem + OFFSET_NPC_NAME + 8);	// NeedMakeOffset public class NavigationListItem : UIListItem, public CUIText NpcSet_Name;
			DEBUG_PRINT(dwNPCLevel);
			if (dwNPCLevel == 0) continue;
			WCHAR wszNPCLevel[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwNPCLevel, wszNPCLevel);
			XMsg(L"NPC Level:%s", wszNPCLevel);
			if (wcsstr(wszNPCLevel, L"Lv") == NULL)
			{
				dwStorageNPC = dwItem;
				break;
			}
		}
	} while (FALSE);

	return dwStorageNPC;
}

void CStorage::SetFirstNPCItem()
{
	UINT_PTR dwStorageNPC = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	DEBUG_PRINT(dwMapCtrl);
	do
	{
		if (dwMapCtrl == 0)
			break;
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		DEBUG_PRINT(dwFieldMap);
		UINT_PTR dwNavigationList = __QWORD(dwFieldMap + OFFSET_NAVIGAION_LIST);
		DEBUG_PRINT(dwNavigationList);
		if (dwNavigationList == 0)
			break;
		int nCount = _CUIListNew_get_Count(dwNavigationList);
		DEBUG_PRINT(nCount);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwNavigationList, i);
			XMsg(L"List Item (%d) => (%X)", i + 1, dwListItem);
			if (dwListItem == 0) continue;
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
			DEBUG_PRINT(dwItem);
			if (dwItem == 0) continue;
			UINT_PTR dwNPCLevel = __QWORD(dwItem + OFFSET_NPC_NAME + 8);	// NeedMakeOffset public class NavigationListItem : UIListItem, public CUIText NpcSet_Name;
			DEBUG_PRINT(dwNPCLevel);
			if (dwNPCLevel == 0) continue;
			WCHAR wszNPCLevel[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwNPCLevel, wszNPCLevel);
			XMsg(L"NPC Level:%s", wszNPCLevel);
			if (wcsstr(wszNPCLevel, L"Lv") == NULL)
			{
				SetSelectNPC(dwItem, TRUE);
				break;
			}
		}
	} while (FALSE);
}

void CStorage::SetStorageNPCItem()
{
	UINT_PTR dwStorageNPC = 0;
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	DEBUG_PRINT(dwMapCtrl);
	do
	{
		if (dwMapCtrl == 0)
			break;
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		DEBUG_PRINT(dwFieldMap);
		UINT_PTR dwNavigationList = __QWORD(dwFieldMap + OFFSET_NAVIGAION_LIST);
		DEBUG_PRINT(dwNavigationList);
		if (dwNavigationList == 0)
			break;
		int nCount = _CUIListNew_get_Count(dwNavigationList);
		DEBUG_PRINT(nCount);
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR dwListItem = _List_1_get_Item_FromCtrl(dwNavigationList, i);
			XMsg(L"List Item (%d) => (%X)", i + 1, dwListItem);
			if (dwListItem == 0) continue;
			UINT_PTR dwItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItem);
			DEBUG_PRINT(dwItem);
			if (dwItem == 0) continue;
			UINT_PTR dwNPCName = __QWORD(dwItem + OFFSET_NPC_NAME);	// public class NavigationListItem : UIListItem, public CUIText NpcSet_Name;
			DEBUG_PRINT(dwNPCName);
			if (dwNPCName == 0) continue;
			WCHAR wszNpcName[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwNPCName, wszNpcName);
			XMsg(L"NPC Name:%s", wszNpcName);
			if (wcsstr(wszNpcName, GD_STR_STORAGE_NPC_NAME) != NULL ||
				wcsstr(wszNpcName, GD_STR_STORAGE_NPC_NAME2) != NULL)
			{
				SetSelectNPC(dwItem, TRUE);
				break;
			}
		}
	} while (FALSE);
}

void CStorage::SetSelectNPC(UINT_PTR dwListItem, BOOL bActive)
{
	UINT_PTR dwButton = __QWORD(dwListItem + OFFSET_NAVIGATE_SELECT);
	if(dwButton)
		CUIButtonTouch(dwButton);
}

void CStorage::AutoMoveOnUp()
{
	UINT_PTR dwMapCtrl = g_GameMap.GetMapControl();
	DEBUG_PRINT(dwMapCtrl);
	if (dwMapCtrl != 0)
	{
		UINT_PTR dwFieldMap = __QWORD(dwMapCtrl + OFFSET_FIELD_MAP);
		DEBUG_PRINT(dwFieldMap);
		if (dwFieldMap)
		{
			UINT_PTR dwAutoMoveButton = __QWORD(dwFieldMap + OFFSET_AUTOMOVE_BTN);
			DEBUG_PRINT(dwAutoMoveButton);
			if (dwAutoMoveButton)
			{
				CUIButtonTouch(dwAutoMoveButton);
			}
		}
	}
}

void CStorage::MoveConfirmOnUp()
{
#if 0
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAPSETPOPUP_MOVE_ONUP), 0);
#else
	UINT_PTR qwField = __Field(ADDR_FUNC_WORLD_MAP_FIELD_GET_MAP_SET_POPUP);
	DEBUG_PRINT(qwField);
	if (qwField)
	{
		UINT_PTR qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAPSET_POPUP_GET_CTRL), qwField);
		DEBUG_PRINT(qwCtrl);
		if (qwCtrl)
		{
			UINT_PTR qwPossibleSet = __QWORD(qwCtrl + OFFSET_AUTOMOVE_SET);	// public MapSetPopup.PossibleSet AutoMoveSet;
			if (qwPossibleSet)
			{
				UINT_PTR qwBtn = __QWORD(qwPossibleSet + OFFSET_MOVESET_BTB);
				if(qwBtn)
					CUIButtonTouch(qwBtn);
			}
		}
	}
#endif
}

void CStorage::ContactStorageNPC(UINT_PTR dwNearestNPC)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_CONTACT_NPC), dwNearestNPC, 0);
}

UINT_PTR CStorage::FieldGetStorage()
{
	return __Field(ADDR_FUNC_STORAGE_FIELD_GET_STORAGE);
}

void CStorage::DepositMoneyOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_DEPOSIT_MONEY_ONUP));
}

void CStorage::DepositRedMesoOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_DEPOSIT_REDMESO_ONUP));
}

UINT_PTR CStorage::FieldGetStoragePopup()
{
	return __Field(ADDR_FUNC_FIELD_GET_STORAGE_POPUP);
}

UINT_PTR CStorage::GetStoragePopupCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwStoragePopup = FieldGetStoragePopup();
	if (dwStoragePopup)
	{
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_POPUP_GET_CTRL), dwStoragePopup);
	}

	return dwCtrl;
}

UINT_PTR CStorage::GetMoneyTransactionCtrl()
{
	UINT_PTR dwMoneyTransaction = 0;
	UINT_PTR dwCtrl = GetStoragePopupCtrl();
	if (dwCtrl)
	{
		dwMoneyTransaction = __QWORD(dwCtrl + OFFSET_MONEY_TRANSACTION); 
	}

	return dwMoneyTransaction;
}

void CStorage::SelectNumberButton(int nNumberCnt)
{
	UINT_PTR qwCtrl = GetMoneyTransactionCtrl();
	if (qwCtrl)
	{
		if (nNumberCnt == 0)
			nNumberCnt = 10;
		UINT_PTR qwBtn = __QWORD(qwCtrl + OFFSET_MONEY_NUMBTN + nNumberCnt * 8);
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}
}

QWORD CStorage::GetStorageDepositMoney()
{
	QWORD qwDepositMoney = 0;
	UINT_PTR dwMoneyTransaction = GetMoneyTransactionCtrl();
	if (dwMoneyTransaction)
	{
		UINT_PTR dwDepositMoney = __QWORD(dwMoneyTransaction + OFFSET_TRAN_MONEY_VALUE);
		if (dwDepositMoney)
		{
			WCHAR szDepositMoney[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(dwDepositMoney, szDepositMoney);
			CString strMoney = szDepositMoney;
			strMoney.Remove(L',');
			qwDepositMoney = wcstoul(strMoney.GetBuffer(), NULL, 10);
		}
	}
	return qwDepositMoney;
}

void CStorage::SetMaxDepositMoney()
{
	UINT_PTR dwMoneyTransaction = GetMoneyTransactionCtrl();
	if (dwMoneyTransaction)
	{
		UINT_PTR dwMaxBtn = __QWORD(dwMoneyTransaction + OFFSET_MONEY_MAXBTN);	// NeedMakeOffset public CUIButton MaxButton; -> public class MoneyTransaction : MonoBehaviour
		if (dwMaxBtn && GetGameCtrlActiveHierarchy(dwMaxBtn))
			CUIButtonTouch(dwMaxBtn);
	}
}

void CStorage::ConfirmDeposit()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_CONFIRM_DEPOSIT), 0);
}

void CStorage::SetCacheValue(QWORD qwValue)
{
	UINT_PTR dwStoragePopup = FieldGetStoragePopup();
	if (dwStoragePopup)
	{
		UINT_PTR dwCashValue = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_POPUP_GET_CASH_MONEY), dwStoragePopup);
		if (dwCashValue)
		{
			__QWORD(dwCashValue + 0x18) = qwValue; // public class StoragePopup.CacheValue -> private long longValue;
		}
	}
}

QWORD CStorage::GetStorageGoldMoney()
{
	QWORD qwGoldMoney = 0;

	UINT_PTR dwUser = GetEntityUserInfo();
	if (dwUser != 0)
	{
		UINT_PTR dwStorage = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_USE_GET_STORAGE), dwUser);
		if (dwStorage)
			qwGoldMoney = __QWORD(dwStorage + 0x18);	// public class Storage -> private long money;
	}

	return qwGoldMoney;
}

QWORD CStorage::GetStorageBonusGold()
{
	QWORD qwGoldMoney = 0;

	UINT_PTR dwUser = GetEntityUserInfo();
	if (dwUser != 0)
	{
		UINT_PTR dwStorage = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STORAGE_USE_GET_STORAGE), dwUser);
		if (dwStorage)
			qwGoldMoney = __QWORD(dwStorage + 0x20);	// public class Storage -> private long moneyBonus;
	}

	return qwGoldMoney;
}

void CStorage::CloseStorage()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_STORAGE_DIALOG));
}

void CStorage::StopMoveNPCProc()
{
	m_nMoveNPCStatus = e_MNPC_Start;
}

void CStorage::StartProc2()
{
	m_bStrageDeposited = FALSE;
	m_nStatus = e_Storage_None;
}

void CStorage::StartProc()
{
	m_nStatus = e_Storage_Check;
}

BOOL CStorage::OnProc()
{
	BOOL bRet = Proc_Return;
	static BOOL s_bIsNormalMeso = FALSE;
	static int s_nNumberIdx = 0;
	static int s_nNumberMaxCnt = 0;
	static __int64 s_qwMoneyToDeposit;
	static char szDepositStr[MEDIUM_STRING_LEN] = { 0, };
	static UINT_PTR s_dwRoadPoint = 0;

	switch (m_nStatus)
	{
	case e_Storage_None:
		return Proc_Continue;
	case e_Storage_Check:
	{
		srand(GetTickCount());
		if ((m_bStrageDeposited == FALSE && g_SettingInfo.IsExistSchedule(e_HuntArea_Deposit_Meso)))
		{
			if (g_Schedule.IsDepositMoneyNeeded(m_qwAmountToDeposit, m_qwBonusToDeposit))
			{
				XMsg(L"[Storage] Meso is more than limit, go to deposit");
				m_nStatus = e_Storage_Start;
				g_GameMap.ClearRoadPointBlacklist();
				break;
			}
		}

		XMsg(L"[Storage] No Need to Deposit");
		m_nStatus = e_Storage_Close;
	}
		break;
	case e_Storage_Start:
	{
		if (IsAutoPlaying() == TRUE)
		{
			XMsg(L"[Storage] Stop GamePlay1");
			StartAutoPlay(FALSE);
			CAutoEngine::SleepEngine(1000);
			break;
		}
		//if (g_GameMap.IsInMap((char*)"玩具城") == FALSE)
		if(g_GameMap.IsInTownMap() == FALSE)
		{
			//g_AutoWorldHunt.InitStatus();
			//g_AutoWorldHunt.SetMoveStorageTime(TRUE);
			XMsg(L"[Storage] Character is not wanjucheng town, start move");
			m_nStatus = e_Storage_OpenShop;
			g_ShopInfo.InitShopItem();
		}
		else
		{
			XMsg(L"[Storage] Character is in wanjucheng start deposit");
			m_nStatus = e_Storage_Open;
		}
	}
	break;
	case e_Storage_OpenShop:
	{
		if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"[Storage] Shop is opened");
			g_ShopInfo.RefreshProductList(TRUE);
			m_nStatus = e_Storage_BuySheet;
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Storage] Open shop");
			CAutoEngine::SleepEngine(3000);
			g_ShopInfo.OpenShop();
		}
	}
	break;
	case e_Storage_BuySheet:
	{
		XMsg(L"[Storage] Buy Return Sheet");
		g_ShopInfo.BuyReturnSheet(1);
		CAutoEngine::SleepEngine(1500);
		m_nStatus = e_Storage_UseSheet;
	}
	break;
	case e_Storage_UseSheet:
	{
		XMsg(L"[Storage] Use Return Sheet");
		g_InvenInfo.ReturnVillage();
		CAutoEngine::SleepEngine(4000);
		m_nStatus = e_Storage_CheckTownReturn;
	}
	break;
	case e_Storage_CheckTownReturn:
	{
		if (g_ShopInfo.IsOpenShop())
		{
			XMsg(L"[Storage] Close Shop");
			g_ShopInfo.CloseShop();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		if (g_GameMap.IsInTownMap() == TRUE)
		{
			_SendLog(L"在城市開始存倉");
			XMsg(L"[Storage] Go to start");
			m_nStatus = e_Storage_Start;
		}
		else
		{
			_SendLog(L"使用捲軸移動倉庫失敗");
			m_nStatus = e_Storage_Move;
		}
	}
	break;
	case e_Storage_Move:
	{
		/*if (g_GameMap.IsInMap((char*)"玩具城"))
		{
			XMsg(L"[Storage] Character arrived at wanjucheng");
			g_AutoWorldHunt.InitStatus();
			g_AutoWorldHunt.SetMoveStorageTime(FALSE);
			m_nStatus = e_Storage_Open;
		}
		else
		{
			XMsg(L"[Storage] Character is moving to wajucheng");
			g_AutoWorldHunt.OnProc();
		}*/
		if (g_GameMap.IsInTownMap())
		{
			XMsg(L"[Storage] Character arrived at Town");
			m_nStatus = e_Storage_Open;
		}
		else
		{
			if (g_GameMap.IsOpenWorldMap() == FALSE)
			{
				XMsg(L"[Storage] Open Map Window to Select Road");
				if (IsInAnyDungeon())
				{
					//_SendLog(L"確認角色位置(5)");
					g_Dungeon.ExitDungeonEx();
					break;
				}
				g_GameMap.OpenWorldMap();
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				XMsg(L"[Storage] Move to e_Storage_SelectTown");
				m_nStatus = e_Storage_SelectTown;
				_SendLog(L"开始移动仓库");
			}
			break;
		}
	}
	break;
	case e_Storage_SelectTown:
	{
		XMsg(L"[Storage] e_Storage_SelectTown");
		WCHAR szWorld[MEDIUM_STRING_LEN] = { 0, };
		UINT_PTR dwFlyweight = 0, dwDummy = 0;
		g_GameMap.GetRoadPoint(szWorld, s_dwRoadPoint, dwFlyweight, dwDummy);
		XMsg(L"[Storage] Town Road Flyweight:%llX", s_dwRoadPoint);
		if (s_dwRoadPoint != 0)
		{
			XMsg(L"[Storage] Select Road");
			_SendLog(L"選擇城市地圖");
			g_GameMap.SelectRoad(s_dwRoadPoint);
			m_nStatus = e_Storage_Open;
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[Storage] Not found Town, Move to next");
			_SendLog(L"找不到城市，選擇別的區");
			g_GameMap.SelectNextWorldGroupSet();
			CAutoEngine::SleepEngine(1500);
		}
	}
	break;
	case e_Storage_Open:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[Storage] Open World Map");
			_SendLog(L"打开地图");
			g_GameMap.OpenWorldMap(FALSE);
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[Storage] WorldMap is opened, go to select npc");
			m_nStatus = e_Storage_SelectNPC;
			_SendLog(L"移动选择仓库");
		}
	}
		break;
	case e_Storage_SelectNPC:
	{
		UINT_PTR dwStorageItem = GetStorageNPCNavigationListItem();
		if (dwStorageItem != 0)
		{
			_SendLog(L"找不仓库NPC");
			XMsg(L"[Storage] Select Storage NPC");
			if(g_GameMap.IsSelectetNavigationListItem(dwStorageItem))
				m_nStatus = e_Storage_AutoMove;
			else
				SetSelectNPC(dwStorageItem, TRUE);
				//SetStorageNPCItem();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Storage] Failed to select storage NPC");
			_SendLog(L"找不到仓库");
			m_nStatus = e_Storage_SelectTown;
			g_GameMap.AddRoadPointToBlacklist(s_dwRoadPoint);
		}
	}
		break;
	case e_Storage_AutoMove:
	{
		XMsg(L"[Storage] AutoMove to selected NPC");
		if(IsNowTopWidget(L"MapSetPopup(Clone)", NULL))
			m_nStatus = e_Storage_ConfirmMove;
		else
			AutoMoveOnUp();
		CAutoEngine::SleepEngine(1500);
	}
		break;
	case e_Storage_ConfirmMove:
	{
		if (IsNowTopWidget(L"MapSetPopup(Clone)", NULL))
			//if (g_GameMap.IsOpenWorldMap())
		{
			XMsg(L"[Storage] Confirm AutoMove");
			MoveConfirmOnUp();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Storage] Go to moving");
			m_nStatus = e_Storage_Moving;
		}
	}
		break;
	case e_Storage_Moving:
	{
		if (IsDirectMoving())
		{
			XMsg(L"[Storage] Moving to NPC...");
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Storage] Arrived At NPC");
			m_nStatus = e_Storage_ContactNPC;
		}
	}
		break;
	case e_Storage_ContactNPC:
	{
		if (FieldGetStorage())
		{
			XMsg(L"[Storage] Storage Opened");
			m_nStatus = e_Storage_Deposit;
			s_bIsNormalMeso = FALSE;
		}
		else
		{
			XMsg(L"[Storage] Contact Storage NPC");
			PGameActorInfo pNPCActor = g_GameActor.GetNearestNPCInfo(TRUE);
			if (pNPCActor != NULL)
			{
				XMsg(L"[Storage] Contact [%X]", pNPCActor->dwAgent);
				ContactStorageNPC(pNPCActor->dwAgent);
				CAutoEngine::SleepEngine(2000);
			}
			else
			{
				XMsg(L"[Storage] No Storage NPC Found");
				m_nStatus = e_Storage_Open;
			}
		}
	}
		break;
	case e_Storage_Deposit:
	{
		if (g_SettingInfo.GetAdditional()->bCheckStorageBonus == FALSE && s_bIsNormalMeso == FALSE)
		{
			s_bIsNormalMeso = TRUE;
			break;
		}
		if (g_SettingInfo.GetAdditional()->bCheckStorageStart == FALSE && s_bIsNormalMeso == TRUE)
		{
			m_nStatus = e_Storage_Close;
			break;
		}

		if (s_bIsNormalMeso == FALSE)
			s_qwMoneyToDeposit = m_qwBonusToDeposit;
		else
			s_qwMoneyToDeposit = m_qwAmountToDeposit;

		if (s_qwMoneyToDeposit <= 0)
		{
			XMsg(L"[Storage] No money to deposit(%d)", s_bIsNormalMeso);
			if (s_bIsNormalMeso == FALSE)
				s_bIsNormalMeso = TRUE;
			else
				m_nStatus = e_Storage_Close;
			break;
		}

		if (FieldGetStoragePopup())
		{
			XMsg(L"[Storage] Storage Popup opened, move to input(%lld)", s_qwMoneyToDeposit);
			s_nNumberIdx = 0;
			sprintf(szDepositStr, "%lld", s_qwMoneyToDeposit);
			s_nNumberMaxCnt = (int)strlen(szDepositStr);
			m_nStatus = e_Storage_InputMoney;
		}
		else
		{
			XMsg(L"[Storage] Open Deposit(%d)", s_bIsNormalMeso);
			if(s_bIsNormalMeso == FALSE)
				DepositRedMesoOnUp();
			else
				DepositMoneyOnUp();
			CAutoEngine::SleepEngine(3000);
		}
	}
		break;
	case e_Storage_InputMoney:
	{
		XMsg(L"[Storage] Cur Depsoit Money [%lld,%s]", g_Storage.GetStorageDepositMoney(), szDepositStr);
		//SetCacheValue(m_qwAmountToDeposit);
		if (g_Storage.GetStorageDepositMoney() == s_qwMoneyToDeposit)
		{
			XMsg(L"[Storage] Set Correctly");
			m_nStatus = e_Storage_ConfirmDeposit;
		}
		else
		{
			XMsg(L"[Storage] Push calc button (%d/%d)", s_nNumberIdx, s_nNumberMaxCnt);
			if (s_nNumberIdx < s_nNumberMaxCnt)
			{
				int nNum = (int)szDepositStr[s_nNumberIdx] - (int)'0';
				XMsg(L"Number:%d", nNum);
				SelectNumberButton(nNum);
				s_nNumberIdx++;
			}
			else
				XMsg(L"[Storage] Pushed all");
			//SetMaxDepositMoney();
		}
		CAutoEngine::SleepEngine(2000);
	}
		break;
	case e_Storage_ConfirmDeposit:
	{
		if (FieldGetStoragePopup())
		{
			XMsg(L"[Storage] Confirm Deposit");
			ConfirmDeposit();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[Storage] Deposited(%d)", s_bIsNormalMeso);
			if (s_bIsNormalMeso == FALSE)
			{
				m_nStatus = e_Storage_Deposit;
				s_bIsNormalMeso = TRUE;
			}
			else
				m_nStatus = e_Storage_Close;
		}
	}
		break;
	case e_Storage_Close:
	{
		if (g_Storage.FieldGetStorage())
		{
			XMsg(L"[Storage] Close Storage, Storage Money:%lld", GetStorageGoldMoney());
			//GetNetwork()->SendEventPacketToUI(e_SO_UI_StorageMoney, 0, GetStorageGoldMoney());
			CloseStorage();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		XMsg(L"[Storage] Finish deposit proc");
		g_GameMap.ClearRoadPointBlacklist();
		m_bStrageDeposited = TRUE;
		m_nStatus = e_Storage_None;
		g_nHuntStatus = e_HuntStatus_Decide;
	}
		break;
	default:
		break;
	}

	return bRet;
}

UINT_PTR GetMapSetPopup()
{
	return __Field(ADDR_FUNC_WORLD_MAP_FIELD_GET_MAP_SET_POPUP);
}

BOOL CStorage::OnMoveNpcProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nMoveNPCStatus)
	{
	case e_MNPC_None:
		bRet = Proc_Continue;
		break;
	case e_MNPC_Start:
	{
		XMsg(L"[MoveNPC] Open Map");
		m_nMoveNPCStatus = e_MNPC_Open;
	}
	break;
	case e_MNPC_Open:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[MoveNPC] Open World Map");
			g_GameMap.OpenWorldMap(FALSE);
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[MoveNPC] WorldMap is opened, go to select npc");
			m_nMoveNPCStatus = e_MNPC_SelectNPC;
		}
	}
	break;
	case e_MNPC_SelectNPC:
	{
		UINT_PTR dwStorageItem = GetFirstNPCNavigationListItem();
		if (dwStorageItem != 0)
		{
			XMsg(L"[MoveNPC] Select First None monster NPC");
			SetFirstNPCItem();
			CAutoEngine::SleepEngine(1000);
			m_nMoveNPCStatus = e_MNPC_AutoMove;
		}
		else
		{
			XMsg(L"[MoveNPC] Failed to select none monster NPC");
			m_nMoveNPCStatus = e_MNPC_Open;
		}
	}
	break;
	case e_MNPC_AutoMove:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[MoveNPC] World Map is closed");
			m_nMoveNPCStatus = e_MNPC_Open;
			break;
		}

		if (GetMapSetPopup() == 0)
		{
			XMsg(L"[MoveNPC] AutoMove to selected NPC");
			AutoMoveOnUp();
			CAutoEngine::SleepEngine(1500);
		}
		else
		{
			XMsg(L"[MoveNPC] MapSetPopup is opened");
			m_nMoveNPCStatus = e_MNPC_ConfirmMove;
		}
	}
	break;
	case e_MNPC_ConfirmMove:
	{
		if (GetMapSetPopup())
		{
			XMsg(L"[MoveNPC] Confirm AutoMove");
			MoveConfirmOnUp();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[MoveNPC] Go to moving");
			m_nMoveNPCStatus = e_MNPC_Moving;
		}
	}
	break;
	case e_MNPC_Moving:
	{
		if (IsDirectMoving())
		{
			XMsg(L"[MoveNPC] Moving to NPC...");
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[MoveNPC] Arrived At NPC");
			m_nMoveNPCStatus = e_MNPC_Close;
		}
	}
	break;
	case e_MNPC_Close:
	{
		if (g_Storage.FieldGetStorage())
		{
			XMsg(L"[MoveNPC] Close Storage");
			CloseStorage();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		XMsg(L"[MoveNPC] Finish deposit proc");
		m_nMoveNPCStatus = e_MNPC_Open;
	}
	break;
	default:
		break;
	}

	return bRet;
}

BOOL CStorage::IsMovingNPC()
{
	return m_nMoveNPCStatus >= e_MNPC_SelectNPC && m_nMoveNPCStatus <= e_MNPC_Moving;
}

BOOL CStorage::IsCircleStarted()
{
	return m_nMoveNPCStatus >= e_MNPC_Move && m_nMoveNPCStatus <= e_MNPC_Close;
}

BOOL CStorage::OnStarforce75Proc()
{
	static UINT_PTR dwMoveStartTime = 0;

	BOOL bRet = Proc_Return;
	if (g_StarForce.IsInStarForce(75) == FALSE)
		return Proc_Continue;
	if ((m_nMoveNPCStatus == e_MNPC_SelectMap ||
		m_nMoveNPCStatus == e_MNPC_SelectNPC ||
		m_nMoveNPCStatus == e_MNPC_AutoMove) && 
		g_GameMap.IsOpenWorldMap() == FALSE)
	{
		XMsg(L"[MoveNPC] World Map is closed");
		m_nMoveNPCStatus = e_MNPC_Open;
	}

	switch (m_nMoveNPCStatus)
	{
	case e_MNPC_None:
		bRet = Proc_Continue;
		break;
	case e_MNPC_Start:
	{
		XMsg(L"[MoveNPC] Open Map");
		m_nMoveNPCStatus = e_MNPC_Teleport;
	}
	break;
	case e_MNPC_Teleport:
	{
		XMsg(L"[MoveNPC] Teleport to corner");
		g_GameMap.MagicalTeleport(Vector2(150, 304));
		CAutoEngine::SleepEngine(200);
		m_nMoveNPCStatus = e_MNPC_QuestMove;
	}
	break;
	case e_MNPC_QuestMove:
	{
		/*QuestInfo* pFirstQuest = g_Quest.StartQuest();
		if (pFirstQuest)
		{
			XMsg(L"[MoveNPC] Move to npc using quest");
			dwMoveStartTime = GetTickCount64();
			CAutoEngine::SleepEngine(2000);
			m_nMoveNPCStatus = e_MNPC_Moving;
		}
		else*/
		{
			XMsg(L"[MoveNPC] No quest to use for npc move");
			m_nMoveNPCStatus = e_MNPC_Open;
		}
	}
	break;
	case e_MNPC_Open:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			XMsg(L"[MoveNPC] Open World Map");
			g_GameMap.OpenWorldMap(FALSE);
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[MoveNPC] WorldMap is opened, go to select npc");
			m_nMoveNPCStatus = e_MNPC_SelectMap;
		}
	}
	break;
	case e_MNPC_SelectMap:
	{
		UINT_PTR dwRoadPoint = g_GameMap.GetRoadPoint(L"龍森林1");
		if (dwRoadPoint != 0)
		{
			XMsg(L"[MoveNPC] Select NPC World Point");
			g_GameMap.SelectRoad(dwRoadPoint);
			m_nMoveNPCStatus = e_MNPC_SelectNPC;
			CAutoEngine::SleepEngine(600);
		}
		else
			XMsg(L"[MoveNPC] No found NPC world point");
	}
	break;
	case e_MNPC_SelectNPC:
	{
		UINT_PTR dwStorageItem = GetFirstNPCNavigationListItem();
		if (dwStorageItem != 0)
		{
			XMsg(L"[MoveNPC] Select First None monster NPC");
			SetFirstNPCItem();
			CAutoEngine::SleepEngine(600);
			m_nMoveNPCStatus = e_MNPC_AutoMove;
		}
		else
		{
			XMsg(L"[MoveNPC] Failed to select none monster NPC");
			m_nMoveNPCStatus = e_MNPC_Open;
		}
	}
	break;
	case e_MNPC_AutoMove:
	{
		if (GetMapSetPopup() == 0)
		{
			XMsg(L"[MoveNPC] AutoMove to selected NPC");
			AutoMoveOnUp();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[MoveNPC] MapSetPopup is opened");
			m_nMoveNPCStatus = e_MNPC_ConfirmMove;
		}
	}
	break;
	case e_MNPC_ConfirmMove:
	{
		if (GetMapSetPopup())
		{
			if (g_GameMap.IsOpenWorldMap() == FALSE)
			{
				XMsg(L"[MoveNPC] World Map is closed");
				m_nMoveNPCStatus = e_MNPC_Open;
				break;
			}

			XMsg(L"[MoveNPC] Confirm AutoMove");
			MoveConfirmOnUp();
			dwMoveStartTime = GetTickCount64();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			XMsg(L"[MoveNPC] Go to moving");
			m_nMoveNPCStatus = e_MNPC_Moving;
		}
	}
	break;
	case e_MNPC_Moving:
	{
		if (IsDirectMoving() || g_Quest._QuestPanel_IsFocusNavigation())
		{
			int xPos = g_Character.GetCharacterInfo()->stPosition.x;
			int yPos = g_Character.GetCharacterInfo()->stPosition.y;
			XMsg(L"[MoveNPC] Moving to NPC(%d, %d)...", xPos, yPos);
			if (GetTickCount64() - dwMoveStartTime > 15000 || yPos > 59 || (yPos == 59 && xPos >= 100))
			{
				if (g_Quest._QuestPanel_IsFocusNavigation())
				{
					XMsg(L"[MoveNPC] Stop Quest Navigation...");
					g_Quest.StopQuestNavigation();
				}
				else
				{
					XMsg(L"[MoveNPC] Cancel direct move...");
					DirectMoveCancel();
				}
				CAutoEngine::SleepEngine(1000);
			}
		}
		else
		{
			XMsg(L"[MoveNPC] Arrived At NPC");
			m_nMoveNPCStatus = e_MNPC_RandomTel1;
		}
	}
	break;
	case e_MNPC_RandomTel1:
	{
		PGameActorInfo pActor = g_GameActor.GetRandomPosition();
		if (pActor)
		{
			XMsg(L"[MoveNPC] Teleport to Random Position<1>");
			g_GameMap.MagicalTeleport(pActor->WalkerPos);
			CAutoEngine::SleepEngine(300);
		}
		m_nMoveNPCStatus = e_MNPC_RandomTel2;
	}
	break;
	case e_MNPC_RandomTel2:
	{
		PGameActorInfo pActor = g_GameActor.GetRandomPosition();
		if (pActor)
		{
			XMsg(L"[MoveNPC] Teleport to Random Position<2>");
			g_GameMap.MagicalTeleport(pActor->WalkerPos);
			CAutoEngine::SleepEngine(300);
		}
		m_nMoveNPCStatus = e_MNPC_Close;
	}
	break;
	case e_MNPC_Close:
	{
		if (g_Storage.FieldGetStorage())
		{
			XMsg(L"[MoveNPC] Close Storage");
			CloseStorage();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		XMsg(L"[MoveNPC] Finish deposit proc");
		m_nMoveNPCStatus = e_MNPC_Teleport;
	}
	break;
	default:
		break;
	}

	return bRet;
}