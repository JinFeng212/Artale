#include "stdafx.h"
#include "general.h"
#include "DimensionInvade.h"
#include "core.h"

CDimensionInvade g_DimensionInvade;

CDimensionInvade::CDimensionInvade()
{
	m_nTicketType = e_Ticket_DimensionInvade;
}

CDimensionInvade::~CDimensionInvade()
{
}

BOOL CDimensionInvade::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwEnterField = GetDimensionInvadeEnterField();
	if (dwEnterField != 0)
		bOpen = TRUE;
	return bOpen;
}

UINT_PTR CDimensionInvade::GetDimensionInvadeEnterField()
{
	return __Field(ADDR_FUNC_FIELD_GET_DIMENSION_INVADE);
}

UINT_PTR CDimensionInvade::GetInterfaceField()
{
	return __Field(ADDR_FUNC_DIMENSION_GET_INTERFACE);
}

UINT_PTR CDimensionInvade::GetInterfaceControl()
{
	UINT_PTR dwDimensionCtrl = 0;
	UINT_PTR dwInterfaceCtrl = GetInterfaceField();
	if (dwInterfaceCtrl)
		dwDimensionCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_INTERFACE_CONTROL), dwInterfaceCtrl);
	return dwDimensionCtrl;
}

BOOL CDimensionInvade::IsInDungeon()
{
	BOOL bInDungeon = FALSE;
	//DWORD dwDimensionInterface = GetInterfaceField();
	UINT_PTR dwDimensionInterface = GetInterfaceControl();
	if (dwDimensionInterface != 0)
		bInDungeon = TRUE;
	return bInDungeon;
}

BOOL CDimensionInvade::IsHuntFinish()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwCtrl = GetInterfaceControl();
	if (dwCtrl)
	{
		UINT_PTR dwResultPopup = __QWORD(dwCtrl + OFFSET_INVADE_RESULT_POPUP);
		if (dwResultPopup)
		{
			UINT_PTR dwExitBtn = __QWORD(dwResultPopup + OFFSET_DIMENSION_EXITBTN);
			if(dwExitBtn)
				bVisible = GetGameCtrlActiveHierarchy(dwExitBtn);
		}
	}
	return bVisible;
}

void CDimensionInvade::OpenDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_DIMENSION_INVADE_FUNC));
}

void CDimensionInvade::CloseDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_DIMENSION_INVADE));
}

void CDimensionInvade::ExitDungeon(BOOL bOnResult/*=FALSE*/)
{
	UINT_PTR dwResultPopup = 0;
	UINT_PTR dwCtrl = GetInterfaceControl();
	if (dwCtrl)
	{
		dwResultPopup = __QWORD(dwCtrl + OFFSET_INVADE_RESULT_POPUP);
		DEBUG_PRINT(dwResultPopup);
	}

	if (dwResultPopup)
	{
		UINT_PTR dwExitBtn = __QWORD(dwResultPopup + OFFSET_DIMENSION_EXITBTN);
		DEBUG_PRINT(dwExitBtn);
		if (dwExitBtn)
			CUIButtonTouch(dwExitBtn);
	}
	else
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DIMENSION_INVADE_EXIT), 0);
}

void CDimensionInvade::OnQuickEnter()
{
	UINT_PTR dwField = GetDimensionInvadeEnterField();
	if (dwField)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DIMENSION_INVADE_CONTROL), dwField);
		if (dwCtrl)
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DIMENSION_QUICK_ENTER), dwCtrl);
	}
}

void CDimensionInvade::CloseResult()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_DIMENSION_RESULT_POPUP));
}