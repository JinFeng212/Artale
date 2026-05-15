#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "MTowerDungeon.h"
#include "core.h"


CMTowerDungeon g_MTowerDungeon;

CMTowerDungeon::CMTowerDungeon()
{
	m_nTicketType = e_Ticket_MTower;
}

CMTowerDungeon::~CMTowerDungeon()
{
}

BOOL CMTowerDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwMTowerField = GetMTowerDungeonField();
	if (dwMTowerField != 0)
		bOpen = TRUE;

	return bOpen;
}

void CMTowerDungeon::OpenDungeon()
{
	OpenContentsDungeon(ENUM_VALUE_MTOWER_CONTENTTYPE);
}

void CMTowerDungeon::EnterDungeon()
{
	SetClickButtonWithoutHandle();
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ENTER_MTOWER_DUNGEON));
}

BOOL CMTowerDungeon::IsInDungeon()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_MTOWER_INTERFACE);
}

BOOL CMTowerDungeon::IsEnterableState()
{
	BOOL bEnterable = FALSE;
	UINT_PTR dwMTowerField = GetMTowerDungeonField();
	if (dwMTowerField)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MTOWER_DUNGEON_CONTROL), dwMTowerField);
		if (dwCtrl)
		{
			UINT_PTR dwEnterBtn = __QWORD(dwCtrl + OFFSET_MTOWER_ENTER_BTN);
			if (dwEnterBtn)
				bEnterable = IsCUIButtonEnabled(dwEnterBtn);
		}
	}

	return bEnterable;
}

BOOL CMTowerDungeon::IsHuntFinish()
{
	BOOL bEnalbed = FALSE;
	UINT_PTR dwInterface = __Field(ADDR_FUNC_FIELD_GET_MTOWER_INTERFACE);

	if (dwInterface)
	{
		UINT_PTR dwControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MTOWERINTERFACE_CONTROL), dwInterface);

		if (dwControl)
		{
			UINT_PTR dwInterfaceClearPopup = __QWORD(dwControl + OFFSET_MTOWER_RESULTPOPUP);
			if (dwInterfaceClearPopup)
				bEnalbed = GetGameCtrlActiveHierarchy(dwInterfaceClearPopup);
		}
	}
	
	return bEnalbed;
}

void CMTowerDungeon::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MTOWER_DUNGEON), 0);
}

void CMTowerDungeon::Finish()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MTOWER_COMFIRM_RESULT_POPUP));
}

UINT_PTR CMTowerDungeon::GetMTowerDungeonField()
{
	return __Field(ADDR_FUNC_FIELD_GET_MTOWER_DUNGEON);
}
