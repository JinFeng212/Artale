#include "stdafx.h"
#include "general.h"
#include "../proc/SettingInfo.h"
#include "Character.h"
#include "Inven.h"
#include "dungeon.h"
#include "AdventureYard.h"
#include "core.h"


CAdventureYard g_AdventureYard;

CAdventureYard::CAdventureYard()
{
}

CAdventureYard::~CAdventureYard()
{
}

UINT_PTR CAdventureYard::GetAdventureYardField()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_ADVENTURE_FIELD_INSTANCE));
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_ADVENTURE_FIELD_INSTANCE)));	// A2C008C
}

BOOL CAdventureYard::IsInDungeon()
{
	return CDungeon::GetDungeonType() == 115;
}

UINT_PTR CAdventureYard::GetAdventureYardCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwInterface = GetAdventureYardField();
	if(dwInterface)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ADVENTURE_YARD_CTRL), dwInterface);

	return dwCtrl;
}

BOOL CAdventureYard::IsOpenEnterWindow()
{
	if (IsNowTopWidget(L"AdventureYard(Clone)", L"Btn_Back"))
		return TRUE;

	return FALSE;
}

void CAdventureYard::CloseEnterWindow()
{
	UINT_PTR qwBackBtn = 0;
	if (IsNowTopWidget(L"AdventureYard(Clone)", L"Btn_Back", FALSE, &qwBackBtn))
	{
		if(qwBackBtn != 0)
			CUIButtonTouch(qwBackBtn);
	}
}

void CAdventureYard::OpenDungeon()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_ADVENTURE_YARD));
}

void CAdventureYard::EnterDungeon()
{
	UINT_PTR dwCtrl = GetAdventureYardCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwEnterBtn = __QWORD(dwCtrl + OFFSET_YARD_ENTERBTN);
		if (dwEnterBtn)
			CUIButtonTouch(dwEnterBtn);
	}
}

void CAdventureYard::Finish()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ADVENTURE_YARD_FINISH));
	//OnWorld();
}