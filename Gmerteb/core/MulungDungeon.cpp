#include "stdafx.h"
#include "general.h"
#include "dungeon.h"
#include "MulungDungeon.h"
#include "core.h"

CMulungDungeon g_MulungDungeon;

CMulungDungeon::CMulungDungeon()
{
	m_nTicketType = e_Ticket_MulungDojo;
}

CMulungDungeon::~CMulungDungeon()
{
}

BOOL CMulungDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwMulungField = GetMulungDojoField();
	if (dwMulungField == 0)
		dwMulungField = GetMulungDojoFieldNew();
	if (dwMulungField != 0)
		bOpen = TRUE;
	return bOpen;
}

void CMulungDungeon::CloseMulungDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_CLOSE_PANEL), 0);
}

BOOL CMulungDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;

	// MulungDojoPanel_IsActivePanel_m2488815765
	//DWORD dwMulungDojoPanel = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BASE_MODULE_INSTANCE), __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_BASE_MODULE_SIDE_CHANNEL)));
	UINT_PTR dwMulungDojoPanel = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAINHUDUI_GET_SIDEPANEL));
	if (dwMulungDojoPanel)
	{
		/*bInDungeon = (BOOL)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_PANEL_IS_ACTIVE), dwMulungDojoPanel);*/
		UINT_PTR dwMulungDojo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MULUNG_DOJO_PANEL), dwMulungDojoPanel);
		if (dwMulungDojo)
		{
			UINT_PTR dwGameObject = Component_Get_GameObject(dwMulungDojo);
			if (dwGameObject)
				bInDungeon = GetGameObjectActiveSelf(dwGameObject);
		}
	}

	return bInDungeon;
}

void CMulungDungeon::ExitMulungDungeon()
{
	UINT_PTR dwResultField = __Field(ADDR_FUNC_MULUNG_FIELD_GET_MULUNG_RESULT);
	if (dwResultField)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_GET_RESULT_CTRL), dwResultField);
		if (dwCtrl)
		{
			UINT_PTR dwExitBtn = __QWORD(dwCtrl + OFFSET_MULUNGDG_EXITBTN);
			if (dwExitBtn)
				CUIButtonTouch(dwExitBtn);
		}
	}
}

BOOL CMulungDungeon::IsHuntFinish()
{
	return __IsValidField(ADDR_FUNC_MULUNG_FIELD_GET_MULUNG_RESULT);
}

void CMulungDungeon::OpenDungeon()
{
	// GameThemaDungeon_OnMulungDojoOpen_m4084584840
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_OPEN_MULUNG_DOJO));
}

void CMulungDungeon::OpenMulungDojoEnterPopupNew()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNGDOJO_ENTERPOPUPNEW_OPEN), 0);
}

UINT_PTR CMulungDungeon::GetMulungDojoEnterPopupNew()
{
	return __Field(ADDR_FUNC_GET_MULUNGDOJO_ENTERPOPUPNEW);
}

void CMulungDungeon::EnterDungeon()
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNGDOJO_ENTERPOPUPNEW_START), 0, 0);
}

void CMulungDungeon::CloseResult()
{
	// MulungDojo_Release_m2213603996
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_RELEASE));
}

UINT_PTR CMulungDungeon::GetMulungDojoField()
{
	// Field_get_MulungDojo_m2656799305
	return __Field(ADDR_FUNC_MULUNG_FIELD_GET_MULUNGDOJO);
}

UINT_PTR CMulungDungeon::GetMulungDojoFieldNew()
{
	// Field_get_MulungDojo_m2656799305
	return __Field(ADDR_FUNC_MULUNG_FIELD_GET_NEW_MULUNGDOJO);
}

void CMulungDungeon::OnMaxTicket()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULUNG_DOJO_MAX_TICKET));
}