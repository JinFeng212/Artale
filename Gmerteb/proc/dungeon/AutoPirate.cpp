#include "stdafx.h"
#include "../../core/PirateDungeon.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameMap.h"
#include "../../core/Character.h"
#include "../../core/GameActor.h"
#include "../SettingInfo.h"
#include "../Schedule.h"
#include "../AutoHunt.h"
#include "AutoPirate.h"
#include "../../AutoEngine.h"
#include "../../core/GameActor.h"
#include "../AutoMap.h"

#define REPEAT_COUNT	5

CAutoPirate g_AutoPirate;

CAutoPirate::CAutoPirate()
{
	InitStatus(TRUE);
}

CAutoPirate::~CAutoPirate()
{
}

void CAutoPirate::InitStatus(BOOL bInitCount)
{
	m_nStatus = EQDS_Decide;
	if (bInitCount == TRUE)
		m_dwEnterCount = 0;
	m_bEnterDungeon = FALSE;
	m_dwRepeatCount = 0;
}

void CAutoPirate::SetEnterCount(DWORD dwCount)
{
	m_dwEnterCount = dwCount;
}

BOOL CAutoPirate::IsEnterable(DWORD dwPirateCount)
{
	BOOL bIsEnter = FALSE;

	if (dwPirateCount == e_DungeonEnterType_One)
	{
		if (m_dwEnterCount < 1 && g_PirateDugeon.GetTicketCount() > 0)
		{
			XMsg(L"[Pirate Dungeon] Pirate dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwPirateCount == e_DungeonEnterType_Free)
	{
		if (g_PirateDugeon.GetFreeTicketCount() > 0)
		{
			XMsg(L"[Pirate Dungeon] Pirate dungeon Enterable");
			bIsEnter = TRUE;
		}
	}
	else if (dwPirateCount == e_DungeonEnterType_All)
	{
		if (g_PirateDugeon.GetTicketCount() > 0)
		{
			XMsg(L"[Pirate Dungeon] Pirate dungeon Enterable");
			bIsEnter = TRUE;
		}
	}

	return bIsEnter;
}

BOOL CAutoPirate::OnProc()
{
	BOOL bRet = Proc_Continue;

	return bRet;
}
