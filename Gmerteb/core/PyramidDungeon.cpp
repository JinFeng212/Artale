#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "PyramidDungeon.h"
#include "core.h"


CPyramidDungeon g_PyramidDungeon;

CPyramidDungeon::CPyramidDungeon()
{
	m_nTicketType = e_Ticket_NetPyramid;
}

CPyramidDungeon::~CPyramidDungeon()
{
}

BOOL CPyramidDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwField = GetNetPyramidField();
	if (dwField != 0)
		bOpen = TRUE;
	return bOpen;
}

BOOL CPyramidDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;

	UINT_PTR dwPanelField = GetNetPyramidPanelField();
	if (dwPanelField != 0)
		bInDungeon = TRUE;

	return bInDungeon;
}

BOOL CPyramidDungeon::IsHuntFinish()
{
	BOOL bFinish = FALSE;
	UINT_PTR dwResultField = GetResultPopupField();
	if (dwResultField != 0)
		bFinish = TRUE;
	return bFinish;
}

void CPyramidDungeon::OpenDungeon()
{
	// GameThemaDungeon_OnNetPyramidOpen_m1334850849
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_ON_NET_PYRAMID_OPEN));
}

void CPyramidDungeon::CloseDungeon()
{
	// NetPyramid_Close_m98502222
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_CLOSE), 0);
}

BOOL CPyramidDungeon::SelectDifficulty(E_NetPyramid_Difficulty nDifficulty)
{
	BOOL bSelect = FALSE;
	UINT_PTR dwPyramidField = GetNetPyramidField();
	if (dwPyramidField)
	{
		DWORD dwModeIndex = __DWORD(dwPyramidField + OFFSET_PYRAMID_DIFFICULTY);
		if (dwModeIndex != (int)nDifficulty)
		{
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_SET_MODE), nDifficulty);
		}
		bSelect = TRUE;
	}

	return bSelect;
}

void CPyramidDungeon::EnterWaitRoom()
{
	// QuickEnter_OnUp_m2887859356
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_QUICK_ENTER_ON_UP));
}

// 네트의 피라미드 파티장일때 인원이 모이면 시작하는 함수이다
void CPyramidDungeon::EnterDungeon()
{
	// QA_Start_Send_m3464685629
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_START_SEND));
}

void CPyramidDungeon::Finish()
{
	// Exit_OnExit_m3783751030
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_EXIT_ON_EXIT), 0);
}

UINT_PTR CPyramidDungeon::GetNetPyramidField()
{
	// Field_get_NetPyramid_m1883836399
	return __Field(ADDR_FUNC_PYRAMID_FIELD_GET_NETPYRAMID);
}

UINT_PTR CPyramidDungeon::GetNetPyramidControl()
{
	UINT_PTR dwControl = 0;
	UINT_PTR dwPyramidField = GetNetPyramidField();
	if (dwPyramidField)
	{
		dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PYRAMID_NETPYRAMID_GET_CONTROL), dwPyramidField);
	}
	return dwControl;
}

UINT_PTR CPyramidDungeon::GetNetPyramidPanelField()
{
	// Field_get_NetPyramidPanel_m2162866140
	return __Field(ADDR_FUNC_PYRAMID_FIELD_GET_NETPYRAMID_PANEL);
}

UINT_PTR CPyramidDungeon::GetResultPopupField()
{
	// Field_get_NetPyramidResultPopup_m350338292
	return __Field(ADDR_FUNC_PYRAMID_FIELD_GET_RESULT_POPUP);
}