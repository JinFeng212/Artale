#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "CookingDungeon.h"
#include "core.h"


CCookingDungeon g_CookingDungeon;

CCookingDungeon::CCookingDungeon()
{
	m_nTicketType = e_Ticket_CookingDungeon;
}

CCookingDungeon::~CCookingDungeon()
{
}

BOOL CCookingDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwCookingField = GetCookingDungeonCtrl();
	if (dwCookingField != 0)
		bOpen = TRUE;

	return bOpen;
}

void CCookingDungeon::OpenDungeon(int nCookingIdx)
{
	// public void OnCookingDungeonOpen(int flyweightIndex, int killCount, int saltCount)
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_OPEN), 0, nCookingIdx, 0, 0);
}

void CCookingDungeon::SelectCookingArrowBtnOnUp()
{
	UINT_PTR dwCtrl = GetCookingDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwRight = __QWORD(dwCtrl + OFFSET_COOK_ARROW_UP);
		if (dwRight)
			CUIButtonTouch(dwRight);
	}
}

void CCookingDungeon::SelectCookingArrowLeftBtnOnUp()
{
	UINT_PTR dwCtrl = GetCookingDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwRight = __QWORD(dwCtrl + OFFSET_COOK_ARROW_LEFT);
		if (dwRight)
			CUIButtonTouch(dwRight);
	}
}

void CCookingDungeon::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_CLOSE), 0);
}

void CCookingDungeon::EnterDungeon()
{
	//SetClickButtonWithoutHandle();
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ENTER_COOKING_DUNGEON), 0);
}

BOOL CCookingDungeon::IsInDungeon()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_COOKING_DUNGEON_INTERFACE);
}

BOOL CCookingDungeon::IsHuntFinish()
{
	BOOL bEnalbed = FALSE;
	UINT_PTR dwInterface = __Field(ADDR_FUNC_FIELD_GET_COOKING_DUNGEON_INTERFACE);

	if (dwInterface)
	{
		UINT_PTR dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_INTERFACE_GET_CONTROL), dwInterface);

		if (dwControl)
		{
			UINT_PTR dwInterfaceClearPopup = __QWORD(dwControl + OFFSET_INTERFACE_CLEAR_POPUP);
			if (dwInterfaceClearPopup)
			{
				//UINT_PTR qwExitBtn = __QWORD(dwInterfaceClearPopup + 0x38);
				if (dwInterfaceClearPopup && GetGameCtrlActiveHierarchy(dwInterfaceClearPopup))
					bEnalbed = TRUE;
			}
		}
	}
	
	return bEnalbed;
}

void CCookingDungeon::Finish()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_RETURN), 0);
}

UINT_PTR CCookingDungeon::GetCookingDungeonField()
{
	return __Field(ADDR_FUNC_FIELD_GET_COOKING_DUNGEON);
}

UINT_PTR CCookingDungeon::GetCookingDungeonCtrl()
{
	UINT_PTR dwCtrl = 0;

	UINT_PTR dwCookingDGField = GetCookingDungeonField();
	if (dwCookingDGField)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COOKING_DUNGEON_CTRL), dwCookingDGField);

	return dwCtrl;
}

void CCookingDungeon::OpenCookingDungeon()
{
	OpenContentsDungeon(ENUM_VALUE_COOKING_CONTENTTYPE);
}

void CCookingDungeon::SetToggleCooking()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_TOGGLE));
}

void CCookingDungeon::SelectCookngredient(int nIdx)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_INGREDIENT_COOK), nIdx);
}

BOOL CCookingDungeon::IsCookingRewardAvailable()
{
	BOOL bAvailabe = FALSE;

	UINT_PTR dwCtrl = GetCookingDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwRewardBtn = __QWORD(dwCtrl + OFFSET_COOKDG_CREATEBTN);
		if (dwRewardBtn)
			bAvailabe = CUIButton_Is_Active(dwRewardBtn);
	}

	return bAvailabe;
}

void CCookingDungeon::OpenReselectPopup()
{
	UINT_PTR dwCtrl = GetCookingDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwRewardBtn = __QWORD(dwCtrl + OFFSET_COOKDG_RESELECT);
		if (dwRewardBtn)
			CUIButtonTouch(dwRewardBtn);
	}
}

void CCookingDungeon::SelectCookingInfo(int nCookIndex)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_COOKING_INFO), nCookIndex);
}

void CCookingDungeon::ConfirmReselectCook()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_RESELECT_COOK_ONUP));
}

int CCookingDungeon::GetCurrentCookIndex()
{
	int nCookIdx = -1;
	UINT_PTR dwCtrl = GetCookingDungeonCtrl();
	if (dwCtrl)
		nCookIdx = __DWORD(dwCtrl + OFFSET_COOKDG_CURCOOK_IDX);
	return nCookIdx;
}

void CCookingDungeon::AcceptReward()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_GET_REWARD));
}

UINT_PTR CCookingDungeon::GetDeungeonInterfaceCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwInterface = __Field(ADDR_FUNC_FIELD_GET_COOKING_DUNGEON_INTERFACE);
	if (dwInterface)
	{
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_COOKING_DUNGEON_INTERFACE_GET_CONTROL), dwInterface);
	}

	return dwCtrl;
}

BOOL CCookingDungeon::IsSelectCookingVisible()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwCtrl = GetDeungeonInterfaceCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwPopup = __QWORD(dwCtrl + OFFSET_SELCOOK_POPUP);
		if (dwPopup)
		{
			UINT_PTR dwOK = __QWORD(dwPopup + OFFSET_SELCOOK_OKBTN);
			if (dwOK)
				bVisible = GetGameCtrlActiveHierarchy(dwOK);
		}
	}

	return bVisible;
}

BOOL CCookingDungeon::SelectInterfaceCooking()
{
	BOOL bRet = FALSE;
	UINT_PTR dwCtrl = GetDeungeonInterfaceCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwPopup = __QWORD(dwCtrl + OFFSET_SELCOOK_POPUP);
		if (dwPopup)
		{
			UINT_PTR dwList = __QWORD(dwPopup + OFFSET_IGRE_LIST);
			if (dwList)
			{
				for (int i = 0; i < 5; i++)
				{
					UINT_PTR dwIngredient = __QWORD(dwList + 8 * i + OFFSET_CHARACTER_DATA_OFFSET);
					if (dwIngredient)
					{
						UINT_PTR dwText = __QWORD(dwIngredient + 0x10); // public class Ingredients 
						if (dwText)
						{
							WCHAR wszText[MEDIUM_STRING_LEN] = { 0, };
							_CUIText_GetText(dwText, wszText);
							XMsg(L"CookingName:%s", wszText);
							if (wcsstr(wszText, L"綠水靈") != NULL || wcsstr(wszText, L"櫻桃口味珍奶") != NULL || wcsstr(wszText, L"方塊水壺") != NULL || wcsstr(wszText, L"方塊水靈") != NULL)
							{
								XMsg(L"Select Cooking");
								UINT_PTR dwBtn = __QWORD(dwIngredient + 0x28);
								if (dwBtn)
								{
									CUIButtonTouch(dwBtn);
									bRet = TRUE;
									break;
								}
							}
						}
					}
				}

			}
		}
	}

	return bRet;
}

void CCookingDungeon::ConfirmSelectCooking()
{
	UINT_PTR dwCtrl = GetDeungeonInterfaceCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwPopup = __QWORD(dwCtrl + OFFSET_SELCOOK_POPUP);
		if (dwPopup)
		{
			UINT_PTR dwBtnOK = __QWORD(dwPopup + OFFSET_SELCOOK_OKBTN);
			if (dwBtnOK)
				CUIButtonTouch(dwBtnOK);
		}
	}
}