#include "stdafx.h"
#include "general.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "MonsterPark.h"
#include "core.h"


CMonsterPark g_MonsterPark;

CMonsterPark::CMonsterPark()
{
	m_nTicketType = e_Ticket_MonsterParkDungeon;
}

CMonsterPark::~CMonsterPark()
{
}

UINT_PTR GetMonsterParkEnterCtrl()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_DUNGEON_OBJECT));
	UINT_PTR dwMonsterParkCtrl = 0;
	UINT_PTR dwMonsterParkObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_DUNGEON_OBJECT));
	DEBUG_PRINT(dwMonsterParkObject);
	if (dwMonsterParkObject)
	{
		UINT_PTR dwMonsterPark = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwMonsterParkObject);
		DEBUG_PRINT(dwMonsterPark);
		if (dwMonsterPark != 0)
			dwMonsterParkCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_GET_CONTROL), dwMonsterPark);
	}

	return dwMonsterParkCtrl;
}

BOOL CMonsterPark::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwMonsterPark = GetMonsterParkEnterCtrl();
	if (dwMonsterPark != 0)
		bOpen = TRUE;

	return bOpen;
}

void CMonsterPark::OpenDungeon()
{
	//OpenContentsDungeon(ENUM_VALUE_MONSTERPARK_CONTENTTYPE);
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MONSTERPARK_DUNGEON));
	// or public class MonsterParkDungeonFunc, void Open
}

void CMonsterPark::CloseDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MONSTERPARK_DUNGEON), 0);
}

void CMonsterPark::EnterDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTERPARK_ENTER_DUNGEON), 1);
}

void CMonsterPark::SelectDungeonLevel(int nIndex)
{
	UINT_PTR dwCtrl = GetMonsterParkEnterCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwList = __QWORD(dwCtrl + OFFSET_MONSTERPARK_LIST);
		if (dwList)
		{
			int nCount = _CUIListNew_get_Count(dwList);
			if (nIndex < nCount)
			{
				UINT_PTR dwItem = _CUIListNew_get_ListItem(dwList, nIndex);
				if (dwItem)
				{
					UINT_PTR dwButton = __QWORD(dwItem + OFFSET_MONSTERDG_SELECT);
					if (dwButton)
					{
						CUIButtonTouch(dwButton);
					}
				}
			}
		}
	}
}

BOOL CMonsterPark::IsInDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_INTERFACE_OBJECT));
	UINT_PTR dwInterface = 0;
	UINT_PTR dwMonsterParkInterfaceObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_INTERFACE_OBJECT));
	if (dwMonsterParkInterfaceObject)
		dwInterface = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwMonsterParkInterfaceObject);
	return dwInterface != 0;
}

UINT_PTR CMonsterPark::GetEnterPopup()
{
	UINT_PTR dwEnterPopup = 0;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_ENTERPOPUP_OBJECT));
	UINT_PTR dwEnterPopupObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_ENTERPOPUP_OBJECT));
	DEBUG_PRINT(dwEnterPopupObject);
	if(dwEnterPopupObject)
		dwEnterPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwEnterPopupObject);

	return dwEnterPopup;
}

void CMonsterPark::ConfirmEnterDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTERPARK_CONFIRM_ENTER));
}

BOOL CMonsterPark::IsEnterableState()
{
	BOOL bEnterable = FALSE;
	UINT_PTR dwCtrl = GetMonsterParkEnterCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwEnterBtn = __QWORD(dwCtrl + OFFSET_MPARK_ENTERBTN);
		if (dwEnterBtn)
			bEnterable = IsCUIButtonEnabled(dwEnterBtn);
	}

	return bEnterable;
}

BOOL CMonsterPark::IsHuntFinish()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_RESULTPOPUP_OBJECT));
	UINT_PTR dwResultPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTERPARK_RESULTPOPUP_OBJECT)));
	return dwResultPopup != 0;
}

void CMonsterPark::Finish()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTERPARK_RESULPOPUP_ONEXIT));
}