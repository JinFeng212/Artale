#include "stdafx.h"
#include "general.h"
#include "dungeon.h"
#include "EvolvingSystem.h"
#include "Inven.h"
#include "core.h"

CEvolvingSystem g_EvolvingSystem;

CEvolvingSystem::CEvolvingSystem()
{
	m_nTicketType = e_Ticket_EvolvingSystem;
}

CEvolvingSystem::~CEvolvingSystem()
{
}

BOOL CEvolvingSystem::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwEvolvingField = GetEvolvingSystemField();
	if (dwEvolvingField != 0)
		bOpen = TRUE;

	return bOpen;
}

UINT_PTR CEvolvingSystem::GetEvolvingSystemEnterPopup()
{
	UINT_PTR dwEnterPopupCtrl = 0;

	UINT_PTR dwEnterPopup = __Field(ADDR_FUNC_FIELD_GET_EVOLSYSTEM_ENTERPOPUP);
	if (dwEnterPopup)
		dwEnterPopupCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EVOLSYSTEM_CTRL), dwEnterPopup);

	return dwEnterPopupCtrl;
}

BOOL CEvolvingSystem::IsInDungeon()
{
	BOOL bIsInDungeon = FALSE;
	UINT_PTR dwIsInEvolving = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_IS_IN_EVOLVING_SYSTEM));
	if (dwIsInEvolving != 0)
		bIsInDungeon = TRUE;
	return bIsInDungeon;
}

BOOL CEvolvingSystem::IsHuntFinish()
{
	BOOL bFinish = FALSE;

	UINT_PTR dwInterfaceField = __Field(ADDR_FUNC_EVOLVING_FIELD_GET_INTERFACE);
	if (dwInterfaceField != 0)
	{
		UINT_PTR dwInterfaceControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_SYSTEM_INTEFACE_GET_CONTROL), dwInterfaceField);
		if (dwInterfaceControl != 0)
		{
			UINT_PTR dwPopup1 = __QWORD(dwInterfaceControl + OFFSET_EVOLVING_INTERFACE_POPUP);
			UINT_PTR dwPopup2 = __QWORD(dwInterfaceControl + OFFSET_EVOLVING_FINAL_POPUP);
			UINT_PTR dwPopup3 = __QWORD(dwInterfaceControl + OFFSET_EVOLVING_GLOBALFINAL_POPUP);
			if ((dwPopup1 != 0 && GetGameCtrlActiveHierarchy(dwPopup1)) ||
				(dwPopup2 != 0 && GetGameCtrlActiveHierarchy(dwPopup2)) ||
				(dwPopup3 != 0 && GetGameCtrlActiveHierarchy(dwPopup3)))
			{
				bFinish = TRUE;
			}
		}
	}

	return bFinish;
}

void CEvolvingSystem::OpenDungeon()
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_OPEN_DUNGEON), 0, 0);
}

void CEvolvingSystem::OpenEnterPopup()
{
	UINT_PTR dwString = GString::CreateStringFromCharArray(L"BtnEnter");
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_OPEN_ENTERPOPUP), 0, dwString);
}

void CEvolvingSystem::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_EVOLVING_SYSTEM), 0);
}

void CEvolvingSystem::AutoSelectCore()
{
	UINT_PTR dwEvolvingField = GetEvolvingSystemField();
	if (dwEvolvingField != 0)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_CORE_AUTO_EQUIP), dwEvolvingField);
	}
}

void CEvolvingSystem::SelectCoreType(E_CoreType nCoreType)
{
	UINT_PTR dwEvolvingField = GetEvolvingSystemField();
	if (dwEvolvingField != 0)
	{
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_SELECT_CORE_TYPE), dwEvolvingField, nCoreType);
	}
}

void CEvolvingSystem::EnterDungeon(BOOL bExp, BOOL bCoin, BOOL bMonster, BOOL bBoss)
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_SYSTEM_ENTER));
}

void CEvolvingSystem::ExitDungeon()
{
	ExitDungeonEx();
}

UINT_PTR CEvolvingSystem::GetEvolvingSystemField()
{
	return __Field(ADDR_FUNC_EVOLVING_FIELD_GET_EVOLVING_SYSTEM);
}

UINT_PTR CEvolvingSystem::GetEvolvingSystemControl()
{
	UINT_PTR dwEvolvingControl = 0;
	UINT_PTR dwEvolvingField = GetEvolvingSystemField();
	if (dwEvolvingField != 0)
	{
		dwEvolvingControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_SYSTEM_GET_CONTROL), dwEvolvingField);
	}
	return dwEvolvingControl;
}

UINT_PTR CEvolvingSystem::GetEvolvingSystemSlotTree()
{
	UINT_PTR dwSlotTree = 0;
	UINT_PTR dwEvolvingControl = GetEvolvingSystemControl();
	if (dwEvolvingControl != 0)
	{
		dwSlotTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_SYSTEM_GET_SLOT_TREE), dwEvolvingControl);
	}
	return dwSlotTree;
}

UINT_PTR CEvolvingSystem::GetCoreInfo()
{
	// EvolvingSystem_SelectCoreType_m171939425
	UINT_PTR dwSlotTree = GetEvolvingSystemSlotTree();

	/*if (dwSlotTree != 0)
	{
		DWORD dwEnumerator[5];
		_Dictionary_GetEnumerator(dwSlotTree, dwEnumerator, 5);

		FuncParam2 fn_EnumeratorMoveNext = (FuncParam2)Ida2Real_MemoryAddr(ADDR_FUNC_EVOLVING_CORE_SLOT_MOVE_NEXT);
		DWORD dwEnumeratorMoveNextRuntimeMethod = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_EVOLVING_CORE_SLOT_MOVE_NEXT_RUNTIME_METHOD));
		while (fn_EnumeratorMoveNext((DWORD)dwEnumerator, dwEnumeratorMoveNextRuntimeMethod))
		{
			DWORD dwValue = dwEnumerator[4];
			XMsg(L"Value [%X]", dwValue);
		}
	}*/

	return 0;
}
