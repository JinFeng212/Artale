#include "stdafx.h"
#include "../core/general.h"
#include "../core/Inven.h"
#include "JewelCombine.h"
#include "../core/core.h"
#include "../ComUIManager.h"
#include "../AutoEngine.h"

CJewelCombine g_JewelCombine;

CJewelCombine::CJewelCombine()
{
	m_nCombineStatus = EJCS_None;
	m_bCombineFinished = FALSE;
	m_nTabTryIndex = 0;
}

CJewelCombine::~CJewelCombine()
{
}

void CJewelCombine::StartProc()
{
	m_nTabTryIndex = 0;
	m_nCombineStatus = EJCS_Start;
	m_bCombineFinished = FALSE;
}


void OpenJewelRenewal()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_JEWEL_RENEWAL));
}

void CloseJewelRenewal()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_JEWEL_RENEWAL));
}

UINT_PTR CJewelCombine::GetFieldJewelRenewal()
{
	return __Field(ADDR_FUNC_FIELD_GET_JEWEL_RENEWAL);
}

UINT_PTR CJewelCombine::GetJewelRenewalCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwField = GetFieldJewelRenewal();
	if (dwField)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_JEWEL_RENEWAL_CONTROL), dwField);

	return dwCtrl;
}

UINT_PTR CJewelCombine::GetJewelRenewal()
{
	UINT_PTR dwJewelRenewal = 0;
	UINT_PTR dwField = GetFieldJewelRenewal();
	if (dwField)
		dwJewelRenewal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_JEWEL_RENEWAL), dwField);

	return dwJewelRenewal;
}

UINT_PTR CJewelCombine::GetJewelCombineRenewal()
{
	UINT_PTR dwCombine = 0;
	UINT_PTR dwJewel = GetJewelRenewal();
	if (dwJewel)
		dwCombine = __QWORD(dwJewel + OFFSET_JEWEL_RENEWAL);

	return dwCombine;
}

int CJewelCombine::GetJewelRenewalTabIndex()
{
	int nTabIndex = 0;
	UINT_PTR dwJewelRenewal = GetJewelRenewal();
	if (dwJewelRenewal)
	{
		UINT_PTR dwTab = __QWORD(dwJewelRenewal + OFFSET_JEWEL_TAB);
		if (dwTab)
			nTabIndex = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUITAB_GET_SELECT_INDEX), dwTab);
	}

	return nTabIndex;
}

BOOL CJewelCombine::SelectCombineTab(int nCount)
{
	BOOL bRet = FALSE;

#if 0
	int nYPos = 50 + 30 * nCount;
	DWORD dwData = nYPos + (20 << 16);
	XMsg(L"Request Touch (%d) => (20, %d)", nCount, nYPos);
	g_ComUIManager.SendEventPacketToUI(e_SO_UI_InputTap_Request, dwData);
#endif
	UINT_PTR dwJewelRenewal = GetJewelRenewal();
	DEBUG_PRINT(dwJewelRenewal);
	if (dwJewelRenewal)
	{
		UINT_PTR dwTab = __QWORD(dwJewelRenewal + OFFSET_JEWEL_TAB);
		DEBUG_PRINT(dwTab);
		if (dwTab)
		{
			//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_JEWEL_SELECT_TAB), dwTab, 1);
			UINT_PTR qwBtnList = __QWORD(dwTab + OFFSET_CUITAB_BTNLIST);
			DEBUG_PRINT(qwBtnList);
			if (qwBtnList)
			{
				UINT_PTR qwBtnObject = __QWORD(qwBtnList + 8 * nCount + 0x20);
				DEBUG_PRINT(qwBtnObject);
				if (qwBtnObject)
				{
					UINT_PTR qwBtn = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_GET_GAMECOMPONENT), qwBtnObject, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CUIBUTTON_GETCOMPONENT)));
					DEBUG_PRINT(qwBtn);
					if (qwBtn)
						CUIButtonTouch(qwBtn);
				}
			}
		}
	}

	return bRet;
}

UINT_PTR CJewelCombine::GetRegisteredItem(int nIdx)
{
	UINT_PTR dwRegisteredItem = 0;
	UINT_PTR dwJewel = GetJewelCombineRenewal();
	if (dwJewel)
		dwRegisteredItem = __QWORD(dwJewel + OFFSET_JEWEL_SLOTITEM + 8 * nIdx);
	return dwRegisteredItem;
}

QWORD CJewelCombine::GetCombineMethoAmount()
{
	QWORD qwAmount = 0;
	UINT_PTR qwJewel = GetJewelCombineRenewal();
	if (qwJewel)
	{
		UINT_PTR qwText = __QWORD(qwJewel + OFFSET_JEWELCOMBINE_METHO);
		if (qwText)
		{
			WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
			_CUIText_GetText(qwText, wszName);
			if (wszName[0])
			{
				CString strName = wszName;
				strName.Remove(L',');
				return wcstoull(strName.GetBuffer(), NULL, 10);
			}
		}
	}

	return 0;
}

int CJewelCombine::GetRegisteredCount()
{
	int nCnt = 0;
	for (int i = 0; i < 3; i++)
	{
		UINT_PTR dwItem = GetRegisteredItem(i);
		if(dwItem)
			nCnt++;
	}

	return nCnt;
}

int CJewelCombine::GetRegisteredJewelCount(PItemInfo pItemInfo)
{
	int nCnt = 0;
	for (int i = 0; i < 3; i++)
	{
		UINT_PTR dwItem = GetRegisteredItem(i);
		if (dwItem == pItemInfo->qwPtr)
			nCnt++;
	}

	return nCnt;
}

int CJewelCombine::GetEqualJewelCount(PItemInfo pItemInfo)
{
	int nCount = 0;
	for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
	{
		PItemInfo pInfo = g_InvenInfo.GetItemInfo(i);
		if (pInfo->bIsJewel == FALSE) continue;
		if (pInfo->dwJewelColor != pItemInfo->dwJewelColor) continue;
		if (pInfo->dwJewelGrade != pItemInfo->dwJewelGrade) continue;
		nCount += pItemInfo->dwCount;
	}

	return nCount;
}

int CJewelCombine::GetEmptyJewelSlotIdx()
{
	int nIdx = -1;
	for (int i = 0; i < 3; i++)
	{
		UINT_PTR dwItem = GetRegisteredItem(i);
		if (dwItem == 0)
		{
			nIdx = i;
			break;
		}
	}

	return nIdx;
}

PItemInfo CJewelCombine::GetRegisterableItem(BOOL bUnOpenCheck/*=FALSE*/)
{
	PItemInfo pRegisterItem = NULL;
	PItemInfo pSlotInfo = NULL;

	if (bUnOpenCheck == FALSE)
	{
		UINT_PTR dwPtr = GetRegisteredItem(0);
		if (dwPtr)
			pSlotInfo = g_InvenInfo.GetItemInfoByPtr(dwPtr);
	}

	if (pSlotInfo)
	{
		for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
		{
			PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
			if(pItemInfo->bIsJewel == FALSE) continue;
			if(GetRegisteredJewelCount(pItemInfo) >= (int)pItemInfo->dwCount) continue;
			if (pItemInfo->dwJewelGrade != pSlotInfo->dwJewelGrade) continue;
			if (pItemInfo->dwJewelColor != pSlotInfo->dwJewelColor) continue;
			if (wcsstr(pItemInfo->szKrName, L"萬能珠寶") != NULL) continue;
			pRegisterItem = pItemInfo;
			break;
		}
	}
	else
	{
		for (int i = 0; i < g_InvenInfo.GetItemCount(); i++)
		{
			PItemInfo pItemInfo = g_InvenInfo.GetItemInfo(i);
			if (pItemInfo->bIsJewel)
			{
				if (wcsstr(pItemInfo->szKrName, L"萬能珠寶") != NULL) continue;
				int nCount = GetEqualJewelCount(pItemInfo);
				if (nCount >= 3)
				{
					pRegisterItem = pItemInfo;
					break;
				}
			}
		}
	}

	return pRegisterItem;
}

void CJewelCombine::SelectSlotCombine(UINT_PTR dwBagSlot, PItemInfo pItemInfo)
{
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_SLOT_COMBINE), 1, dwBagSlot, pItemInfo->qwPtr, 0);
}

void CJewelCombine::JewelCombineOnUp()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_JEWEL_COMBINE_ONUP));
}

UINT_PTR CJewelCombine::GetJewelCombineResultPopup()
{
	return __Field(ADDR_FUNC_GET_JEWEL_COMBINE_RESULT_POPUP);
}

void CJewelCombine::CloseCombineResultPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_COMBINE_RESULT_POPUP));
}

UINT_PTR CJewelCombine::GetBagSlotRenewal(PItemInfo pItemInfo)
{
	UINT_PTR dwSlot = 0;
	UINT_PTR dwBagRenewal = g_InvenInfo.FieldGetBagRenewal();
	DEBUG_PRINT(dwBagRenewal);
	if (dwBagRenewal)
	{
		UINT_PTR dwBagCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BAG_RENEWAL_CTRL), dwBagRenewal);
		DEBUG_PRINT(dwBagCtrl);
		if (dwBagCtrl)
		{
			UINT_PTR dwList = __QWORD(dwBagCtrl + OFFSET_BAG_ITEMLIST);
			DEBUG_PRINT(dwList);
			if (dwList)
			{
				int nCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUILIST_BASE_GET_COUNT), dwList);
				DEBUG_PRINT(nCount);
				for (int i = 0; i < nCount; i++)
				{
					UINT_PTR dwListItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_BAGRENEWAL_GET_LISTITEM), dwBagCtrl, i);
					XMsg(L"--------------- BagSlotItem (%d) => [%X]", i + 1, dwListItem);
					if (dwListItem)
					{
						UINT_PTR dwItemSlot = __QWORD(dwListItem + OFFSET_BAG_RENEWAL_SLOT);
						DEBUG_PRINT(dwItemSlot);
						if (dwItemSlot)
						{
							UINT_PTR dwItemPtr = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ITEM_FEATURE_FROM_SLOT), dwItemSlot);
							if (dwItemPtr == pItemInfo->qwPtr)
							{
								dwSlot = dwListItem;
								break;
							}
						}
					}
				}
			}
		}
	}

	return dwSlot;
}

BOOL CJewelCombine::OnCombineProc()
{
	BOOL bRet = Proc_Return;

	static QWORD s_qwMoneyLackTick = 0;
	switch (m_nCombineStatus)
	{
	case EJCS_None:
		return Proc_Continue;
		break;
	case EJCS_Start:
	{
		if (s_qwMoneyLackTick > 0)
		{
			if(GetTickCount64() - s_qwMoneyLackTick > 30 * 60 * 1000)
				s_qwMoneyLackTick = 0;
			return Proc_Continue;
		}

		if (m_bCombineFinished == TRUE || GetRegisterableItem(TRUE) == NULL)
		{
			XMsg(L"[Jewel] Jewel combine already completed");
			m_nCombineStatus = EJCS_None;
			m_bCombineFinished = TRUE;
			g_nHuntStatus = e_HuntStatus_Decide;
			break;
		}

		XMsg(L"[Jewel] Registerable Jewel exist, start");
		m_nCombineStatus = EJCS_Open;
		break;
	}
	case EJCS_Open:
	{
		if (GetJewelRenewal())
		{
			XMsg(L"[Jewel] Jewel Field opened, move to select tab");
			m_nCombineStatus = EJCS_SelectTab;
			m_nTabTryIndex = 0;
			_SleepEngine(1000);
		}
		else
		{
			XMsg(L"[Jewel] Try to open jewel");
			OpenJewelRenewal();
			_SleepEngine(3000);
		}
	}
		break;
	case EJCS_SelectTab:
	{
		if (GetJewelRenewalTabIndex() == 1)
		{
			XMsg(L"[Jewel] Jewel Tab selected");
			m_nCombineStatus = EJCS_Register;
		}
		else
		{
			if (m_nTabTryIndex > 30)
			{
				XMsg(L"[Jewel] failed to select tab, finish");
				m_nCombineStatus = EJCS_CloseResult;
			}
			else
			{
				XMsg(L"[Jewel] Try to select Jewel Tab [%d]", m_nTabTryIndex);
				SelectCombineTab(m_nTabTryIndex);
			}
			m_nTabTryIndex++;
		}
		CAutoEngine::SleepEngine(2000);
	}
	break;
	case EJCS_Register:
	{
		if (GetRegisteredCount() == 3)
		{
			XMsg(L"[Jewel] All slot are registered");
			m_nCombineStatus = EJCS_Combine;
		}
		else
		{
			PItemInfo pItemInfo = GetRegisterableItem();
			if (pItemInfo == NULL)
			{
				XMsg(L"[Jewel] No jewel to register");
				m_nCombineStatus = EJCS_CloseResult;
				break;
			}
			int nEmptySlotIdx = GetEmptyJewelSlotIdx();
			if (nEmptySlotIdx > -1)
			{
				XMsg(L"[Jewel] Try to register jewel item (%d) -> (%llX)", nEmptySlotIdx, pItemInfo->qwPtr);
				UINT_PTR dwBagSlot = GetBagSlotRenewal(pItemInfo);
				if (dwBagSlot)
				{
					XMsg(L"[Jewel] BagSlot found for item [%llX] => [%llX]", pItemInfo->qwPtr, dwBagSlot);
					SelectSlotCombine(dwBagSlot, pItemInfo);
				}
				else
				{
					XMsg(L"[Jewel] No Bag Slot found for item");
					m_nCombineStatus = EJCS_CloseResult;
					break;
				}
			}
		}
		CAutoEngine::SleepEngine(2000);
	}
		break;
	case EJCS_Combine:
	{
		if (GetJewelCombineResultPopup())
		{
			XMsg(L"[Jewel] Result Popup displayed");
			m_nCombineStatus = EJCS_CloseResult;
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (GetRegisteredCount() == 3)
		{
			XMsg(L"[Jewel] All jewel are registered");
			if (g_InvenInfo.GetGameMoney() < GetCombineMethoAmount())
			{
				XMsg(L"[Jewel] Money is not enough(%lld/%lld)", g_InvenInfo.GetGameMoney(), GetCombineMethoAmount());
				s_qwMoneyLackTick = GetTickCount64();
				m_nCombineStatus = EJCS_CloseResult;
				break;
			}

			JewelCombineOnUp();
			CAutoEngine::SleepEngine(6000);
		}
		else
		{
			XMsg(L"[Jewel] No jewel registered");
			m_nCombineStatus = EJCS_CloseResult;
		}
	}
		break;
	case EJCS_CloseResult:
	{
		if (s_qwMoneyLackTick == 0)
		{
			if (GetRegisterableItem(TRUE))
			{
				XMsg(L"[Jewel] Jewel combinable exist,retry");
				m_nCombineStatus = EJCS_Start;
				break;
			}
		}

		if (GetJewelCombineResultPopup())
		{
			XMsg(L"[Jewel] Close Combine Result popup");
			CloseCombineResultPopup();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (GetFieldJewelRenewal())
		{
			XMsg(L"[Jewel] Close Combine Field");
			CloseJewelRenewal();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		XMsg(L"[JewelCombine] Jewel combine finisehd");
		g_nHuntStatus = e_HuntStatus_Decide;
		m_bCombineFinished = TRUE;
		m_nCombineStatus = EJCS_None;
	}
		break;
	default:
		break;
	}

	return bRet;
}