#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "ExpTimeDungeon.h"
#include "core.h"


CExpTimeDungeon g_ExpTimeDungeon;

CExpTimeDungeon::CExpTimeDungeon()
{
	m_nTicketType = e_Ticket_None;
}

CExpTimeDungeon::~CExpTimeDungeon()
{
}

BOOL CExpTimeDungeon::IsRemainTimeExist()
{
	BOOL bRet = FALSE;

	QWORD qwTime = 0;
	QWORD qwFreeTime = 0;
	QWORD qwPaidTime = 0;
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_GET_REMAIN_TIME), (UINT_PTR)&qwTime, (UINT_PTR)&qwFreeTime, (UINT_PTR)&qwPaidTime);
	if (qwFreeTime + qwPaidTime > 0)
		bRet = TRUE;

	return bRet;
}

UINT_PTR GetExpTimeDungeonCtrl()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_EXPTIMEDG_INSTANCE_OBJECT));
	UINT_PTR dwExpDGCtrl = 0;
	UINT_PTR dwExpTimeDGInstance = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EXPTIMEDG_INSTANCE_OBJECT));
	DEBUG_PRINT(dwExpTimeDGInstance);
	if (dwExpTimeDGInstance)
	{
		UINT_PTR dwExpDG = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwExpTimeDGInstance);
		if (dwExpDG != 0)
			dwExpDGCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_GET_ENTER_CTRL), dwExpDG);
	}

	return dwExpDGCtrl;
}

BOOL CExpTimeDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwExpDG = GetExpTimeDungeonCtrl();
	if (dwExpDG != 0)
		bOpen = TRUE;

	return bOpen;
}

void CExpTimeDungeon::OpenDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_OPEN_EXPTIME_DUNGEON));
}

void CExpTimeDungeon::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_CLOSE_DUNGEON), 0);
}

void CExpTimeDungeon::EnterDungeon()
{
	UINT_PTR dwCtrl = GetExpTimeDungeonCtrl();
	if(dwCtrl)
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_ENTER_DUNGEON), dwCtrl);
}

UINT_PTR CExpTimeDungeon::GetExpTimeDGInterfaceCtrl()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_EXPTIMEDG_INTEFACE_OBJECT));

	UINT_PTR dwInterfaceCtrl = 0;
	UINT_PTR dwExpDGParkInterfaceObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EXPTIMEDG_INTEFACE_OBJECT));
	if (dwExpDGParkInterfaceObject)
	{
		UINT_PTR dwInterface = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwExpDGParkInterfaceObject);
		if (dwInterface)
			dwInterfaceCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPTIMEDG_GET_INTERFACE_CTRL), dwInterface);
	}

	return dwInterfaceCtrl;
}

BOOL CExpTimeDungeon::IsInDungeon()
{
	UINT_PTR dwInterfaceCtrl = GetExpTimeDGInterfaceCtrl();
	return dwInterfaceCtrl != 0;
}

BOOL CExpTimeDungeon::IsEnterableState()
{
	BOOL bEnterable = FALSE;
	UINT_PTR dwCtrl = GetExpTimeDungeonCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwEnterBtn = __QWORD(dwCtrl + OFFSET_EXPDG_ENTERBTN);
		if (dwEnterBtn)
			bEnterable = IsCUIButtonEnabled(dwEnterBtn);
	}

	return bEnterable;
}

BOOL CExpTimeDungeon::IsHuntFinish()
{
	BOOL bRet = FALSE;

	UINT_PTR dwCtrl = GetExpTimeDGInterfaceCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwBackBtn = __QWORD(dwCtrl + OFFSET_EXPDG_BACK);
		if (dwBackBtn && GetGameObjectActiveSelf(dwBackBtn))
			bRet = TRUE;
	}

	return bRet;
}

void CExpTimeDungeon::Finish()
{
	UINT_PTR dwCtrl = GetExpTimeDGInterfaceCtrl();
	if(dwCtrl)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXPDG_EXIT_DUNGEON), dwCtrl, 0);
}