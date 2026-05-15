#include "stdafx.h"
#include "general.h"
#include "MonsterDungeon.h"
#include "core.h"

CMonsterDungeon g_MonsterDungeon;

CMonsterDungeon::CMonsterDungeon()
{
	m_nTicketType = e_Ticket_MonHunt;
}

CMonsterDungeon::~CMonsterDungeon()
{

}

BOOL CMonsterDungeon::IsOpenEnterWindow()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwMonHuntField = GetMonHuntField();
	if (dwMonHuntField != 0)
		bOpen = TRUE;
	return bOpen;
}

BOOL CMonsterDungeon::IsInDungeon()
{
	BOOL bInDungeon = FALSE;
	UINT_PTR dwMonHuntInterfaceField = GetMonHuntInterfaceField();
	if (dwMonHuntInterfaceField != 0)
		bInDungeon = TRUE;
	return bInDungeon;
}

BOOL CMonsterDungeon::IsHuntFinish()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwCtrl = GetMonHuntInterfaceControl();
	if (dwCtrl)
	{
		UINT_PTR dwBattleReport = __QWORD(dwCtrl + OFFSET_BATTLER_REPORT);
		if (dwBattleReport)
			bVisible = GetGameCtrlActiveHierarchy(dwBattleReport);
	}
	return bVisible;
}

void CMonsterDungeon::OpenDungeon()
{
	// GameThemaDungeon_OnMonHuntOpen_m3731480525
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_ON_MONHUNT_OPEN));
}

void CMonsterDungeon::CloseDungeon()
{
	// MonHuntFunc_Close_m4037464931
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_MONHUNT_FUNC_CLOSE));
}

// 몬스터사냥단 대기방안에 입장하는 함수
void CMonsterDungeon::EnterWaitRoom()
{
	// MonHuntBtn_Enter_m492985534
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_ENTER_WAIT_ROOM));
}

void CMonsterDungeon::CloseResult()
{
	// MonHuntFunc_CloseBattleReport_m4278813078
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_CLOSE_BATTLE_REPORT));
}

void CMonsterDungeon::ExitDungeon()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_CLOSE_BATTLE_REPORT), 1);
}

UINT_PTR CMonsterDungeon::GetMonHuntField()
{
	// Field_get_MonHunt_m1500578498
	return __Field(ADDR_FUNC_MONSTER_FIELD_GET_MONHUNT);
}

UINT_PTR CMonsterDungeon::GetMonHuntInterfaceField()
{
	// Field_get_MonHuntInterface_m1469624441
	return __Field(ADDR_FUNC_MONSTER_FIELD_GET_MONHUNT_INTERFACE);
}

UINT_PTR CMonsterDungeon::GetMonHuntInterfaceControl()
{
	// MonHuntInterface_get_Control_m48958360
	UINT_PTR dwMonHuntCtrl = 0;
	UINT_PTR dwMonInterface = GetMonHuntInterfaceField();
	if (dwMonInterface)
		dwMonHuntCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MONSTER_GET_MONHUNT_INTERFACE_CONTROL), dwMonInterface);
	return dwMonHuntCtrl;
}