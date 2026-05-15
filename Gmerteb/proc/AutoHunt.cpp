#include "stdafx.h"
#include <stdlib.h>
#include <inttypes.h>
#include <math.h>
#include "AutoHunt.h"
#include "SettingInfo.h"
#include "AutoSkill.h"
#include "../core/general.h"
#include "../core/GameActor.h"
#include "../core/Character.h"
#include "../core/GameMap.h"
#include "../core/Skill.h"
#include "../core/Quest.h"
#include "../core/Storage.h"
#include "../core/EpisodeDungeon.h"
#include "../core/MiniDungeon.h"
#include "../core/ExpTimeDungeon.h"
#include "../AutoEngine.h"
#include "AutoLogin.h"
#include "AutoParty.h"
#include "../core/core.h"
#include "../core/asmfunc.h"
#include "../ComUIManager.h"

CAutoHunt g_AutoHunt;

CAutoHunt::CAutoHunt()
{
	m_bStart = FALSE;
	m_eStatus = e_AutoHuntStatus_None;
	m_ePrevStatus = e_AutoHuntStatus_None;
	m_eHuntType = e_HuntType_None;
	m_pNextCell = NULL;
	m_pPrevCell = NULL;
	m_pCurNode = NULL;
	m_dwDelayTime = 0;
	m_dwStartHuntTime = 0;
	m_dwGameAutoTime = 0;
	m_bLeaveHere = FALSE;
	m_dwMagicTeleportDelayTime = 0;
	m_dwMagicTeleportInterval = 0;
	m_pTargetCell = NULL;
}

CAutoHunt::~CAutoHunt()
{
}

void CAutoHunt::Start(E_HuntType eHuntType, BOOL bTelNoChange/*=FALSE*/)
{
	if (m_bStart == FALSE)
	{
		m_bStart = TRUE;
		m_eStatus = e_AutoHuntStatus_Init;
		m_eHuntType = eHuntType;
		m_pNextCell = NULL;
		m_pPrevCell = NULL;
		m_pCurNode = NULL;
		m_dwDelayTime = GetTickCount64();

		if (m_eHuntType == e_HuntType_Paid || m_eHuntType == e_HuntType_Self || m_eHuntType == e_HuntType_Mix || m_eHuntType == e_HuntType_Convert)
		{
			if (g_SettingInfo.GetHunt()->dwAutoHuntType == e_AutoHuntType_Game)
			{
				m_eHuntType = e_HuntType_Free;
			}
			else if (g_SettingInfo.GetHunt()->dwAutoHuntType == e_AutoHuntType_Self)
			{
				m_eHuntType = e_HuntType_Self;
			}
			else if (g_SettingInfo.GetHunt()->dwAutoHuntType == e_AutoHuntType_Mix || g_SettingInfo.GetHunt()->dwAutoHuntType == e_AutoHuntType_Toggle)
			{
				m_eHuntType = e_HuntType_Mix;
				m_dwStartHuntTime = GetTickCount64();
				m_dwGameAutoTime = 0;
			}
			else if (g_SettingInfo.GetHunt()->dwAutoHuntType == e_AutoHuntType_Convert)
			{
				m_eHuntType = e_HuntType_Convert;
			}
			else
				m_eHuntType = e_HuntType_Free;
		}
	}
}

void CAutoHunt::Stop(BOOL bNoStopGameAuto/*=FALSE*/)
{
	XMsg(L"[AutoHunt] Stop Hunt enter");
	m_bStart = FALSE;
	g_Skill.StopPreviousSkill();

	if (bNoStopGameAuto == FALSE)
	{
		if (IsAutoPlaying() == TRUE)
		{
			XMsg(L"[AutoHunt] Stop Hunt <<<<1>>>>");
			StartAutoPlay(FALSE);
			XMsg(L"[AutoHunt] Stop Hunt <<<<2>>>>");
			SleepAutoHunt(1000);
		}
	}
	XMsg(L"[AutoHunt] Stop Hunt <<<<3>>>>");

	m_eStatus = e_AutoHuntStatus_None;
}

BOOL CAutoHunt::IsStart()
{
	return m_bStart;
}

int s_nMixHuntType = 0;	// 0:GameAuto, 1:ManualHunt, 2:Sleep

BOOL CAutoHunt::OnProc()
{
	//XMsg(L"PartyAutoPlay:%d g_nPartyAutoplayGameCount:%d/%d Status:%d AutoPlaying:%d HuntType:%d", g_bUsePartyAutoPlay, g_nPartyAutoplayGameCount, g_nMyDeviceID, g_nHuntStatus, IsAutoPlaying(), m_eHuntType);

	BOOL bRet = Proc_Continue;
	if (m_bStart == TRUE)
	{
		UINT_PTR dwCurTime = GetTickCount64();
		if (dwCurTime < m_dwDelayTime)
			return bRet;

		if ((IsNoHuntState() || s_nMixHuntType == 2) && IsAutoPlaying() == FALSE)
		{
			if (g_SettingInfo.GetWorldHunt()->bUseNoHuntTeleport)
			{
				int nFrom = g_SettingInfo.GetWorldHunt()->dwNoHuntTelportTimeFrom;
				int nTo = g_SettingInfo.GetWorldHunt()->dwNoHuntTelportTimeTo;
				if (nFrom == 0)
					nFrom = 30;
				if (nTo < nFrom)
					nTo = nFrom;
				static UINT_PTR dwPrevTeleporTime = GetTickCount64();
				static UINT_PTR s_dwTeleportInterval = 0;
				if (s_dwTeleportInterval == 0)
				{
					if (nFrom == nTo)
						s_dwTeleportInterval = nFrom;
					else
						s_dwTeleportInterval = nFrom + rand() % (nTo - nFrom);
				}
				if (GetTickCount64() - dwPrevTeleporTime > s_dwTeleportInterval)
				{
					PGameActorInfo pActorInfo = g_GameActor.GetMonsterCrowdedPosition(TRUE);
					if (pActorInfo)
					{
						XMsg(L"[MagicalHunt] ============ Use No Hunt Magical teleport(%f, %f) TimeElapsed %ds ============", pActorInfo->WalkerPos.x, pActorInfo->WalkerPos.y, s_dwTeleportInterval);
						g_GameMap.MagicalTeleport(pActorInfo->WalkerPos);
						//CAutoEngine::SleepEngine(500);
					}
					dwPrevTeleporTime = GetTickCount64();
					s_dwTeleportInterval = 0;
				}
			}
		}

		XMsg(L"Current Hunt Type:%d", m_eHuntType);
		if (g_Character.GetCurHpPer() > 0)
		{
			if (m_eHuntType == e_HuntType_Free)
			{
				bRet = OnFreeHuntProc();
			}
			else if (m_eHuntType == e_HuntType_Paid)
			{
				bRet = OnPaidHuntProc();
			}
			else if (m_eHuntType == e_HuntType_Self)
			{
				bRet = OnSelfHuntProc();
			}
			else if (m_eHuntType == e_HuntType_Mix)
			{
				bRet = OnMixHuntProc();
				if (g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce)
				{
					if (g_SettingInfo.GetAdditional()->bUse75StarforceStationHunt)
						g_Storage.OnStarforce75Proc();
					else if (g_SettingInfo.GetAdditional()->bUseStationHunt)
						g_Storage.OnMoveNpcProc();
				}
			}
			else if (m_eHuntType == e_HuntType_Convert)
			{
				bRet = OnConvertHuntProc();
				if (g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce)
				{
					if (g_SettingInfo.GetAdditional()->bUse75StarforceStationHunt)
						g_Storage.OnStarforce75Proc();
					else if (g_SettingInfo.GetAdditional()->bUseStationHunt)
						g_Storage.OnMoveNpcProc();
				}
			}
			else if (m_eHuntType == e_HuntType_Circle)
			{
				if (IsAutoPlayAvailable() == TRUE && GetAutoPlayTime() > 0)
				{
					_SendLog(L"轉換爲AUTO狩獵");
					m_eHuntType = e_HuntType_Free;
				}
				/*else if ((g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce)/ * &&
					(IsAutoPlaying() == FALSE/ * || IsDirectMoving() == TRUE* /)* /)
				{
					if (g_SettingInfo.GetAdditional()->bUse75StarforceStationHunt)
						g_Storage.OnStarforce75Proc();
					else if (g_SettingInfo.GetAdditional()->bUseStationHunt)
						g_Storage.OnMoveNpcProc();
				}*/
			}
		}

		XMsg(L"IsToPlay:%d Status:%d MoveNPCStatus:%d", IsAutoPlaying(), g_nHuntStatus, g_Storage.GetCurMoveNPCStatus());
			if (g_SettingInfo.GetMajor()->bUseMagicTeleportAutoplay &&
			IsAutoPlaying() &&
			m_eHuntType != e_HuntType_Circle &&
			(g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce || g_nHuntStatus == e_HuntStatus_Mini))
		{
			bRet = OnSelfMagicalTeleportHunt();
		}

		if (g_bUsePartyAutoPlay && g_nPartyAutoplayGameCount != 0 && IsToPartyAutoPlay() == FALSE &&
			(g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce) &&
			IsAutoPlaying() == TRUE && m_eHuntType != e_HuntType_Circle)
		{
			_SendLog(L"停止AUTO掛機(組隊AUTO)");
			XMsg(L"Stop Game Play<2>");
			StartAutoPlay(FALSE);
		}
	}

	g_bAntiAttackMonster = g_SettingInfo.GetMajor()->bMatchless;

	if(IsInAnyDungeon() == FALSE)
		bRet = OnPickItemProc();

	return bRet;
}

BOOL CAutoHunt::OnFreeHuntProc()
{
	BOOL bRet = Proc_Continue;

	XMsg(L"[FreeHunt] Auto Available:%d, AutoTime:%d, IsInDungeon:%d", IsAutoPlayAvailable(), GetAutoPlayTime(), (IsInAnyDungeon() && g_MiniDungeon.IsInDungeon()));
	if ((IsAutoPlayAvailable() == TRUE && GetAutoPlayTime() > 0) || 
		(IsInAnyDungeon() && g_MiniDungeon.IsInDungeon() == FALSE && g_ExpTimeDungeon.IsInDungeon() == FALSE))
	{
		XMsg(L"[FreeHunt] Is Auto Playing:%d", IsAutoPlaying());
		/*static QWORD s_dwPrevForceAutoTick = GetTickCount64();
		static QWORD s_dwForceAutoInterval = 200 + rand() % 220;

		if (GetTickCount64() - s_dwPrevForceAutoTick > s_dwForceAutoInterval * 1000)
		{
			s_dwPrevForceAutoTick = GetTickCount64();
			s_dwForceAutoInterval = 200 + rand() % 220;
			XMsg(L"Stop Game Play<3>");
			StartAutoPlay(FALSE);
		}*/

		if (IsAutoPlaying() == FALSE)
		{
			XMsg(L"[AutoHunt] Game Auto Play Start<1>");
			g_Storage.StopMoveNPCProc();
			StartAutoPlay(TRUE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
		//m_eHuntType = e_HuntType_None;
	}
	else if (g_bUsePartyAutoPlay == TRUE)// (g_SettingInfo.GetAdditional()->bUseStationHunt || g_SettingInfo.GetAdditional()->bUse75StarforceStationHunt)
	{
		m_eHuntType = e_HuntType_Circle;
	}
	else if(!(IsInAnyDungeon() && g_MiniDungeon.IsInDungeon() == FALSE && g_ExpTimeDungeon.IsInDungeon() == FALSE))
	{
		m_eHuntType = e_HuntType_Self;
	}

	return bRet;
}

BOOL CAutoHunt::OnPaidHuntProc()
{
	BOOL bRet = Proc_Continue;

	if (IsAutoPlayAvailable() == TRUE && GetAutoPlayTime() > 0)
	{
		if(IsAutoPlaying() == FALSE)
		{
			XMsg(L"[AutoHunt] Game Auto Play Start<2>");
			StartAutoPlay(TRUE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
	}
	else
	{
		bRet = OnSelfHuntProc();
		//m_eHuntType = e_HuntType_Self;
	}

	return bRet;
}

Cell* CAutoHunt::GetNearMonsterLineCell(Cell* pCurCell)
{
	if (!pCurCell)
	{
		pCurCell = (Cell*)g_GameMap.GetCurCell();
	}
	if (!pCurCell)
	{
		XMsg(L"-------Cur Cell is Nulll");
		return NULL;
	}
	_stLandSegment stSection = pCurCell->GetLandSegment();
	if (stSection.IsInvalid()) return NULL;
	_stGamePos curPos = pCurCell->GetCellIndex();

	if (curPos.IsInvalid()) return NULL;

	int nMonsterCount = g_GameActor.GetMonsterCount();
	int nActorCount = g_GameActor.GetActorCount();
	int nMin = 10000;
	Cell* pResult = NULL;

	if (nMonsterCount > 0)
	{
		for (int i = 0; i < nActorCount; i++)
		{
			PGameActorInfo pInfo = g_GameActor.GetMonsterInfo(i);
			if (pInfo == NULL) continue;
			if(pInfo->dwType != OT_Monster) continue;
			if (!pInfo) continue;
			if (!pInfo->dwCell) continue;
			if (!pInfo->nCurHP) continue;
			if (curPos.y != pInfo->pos.y) continue;
			// XMsg(L"Monster[%d][%d, %d]", i, pInfo->pos.x, pInfo->pos.y);
			//if (pInfo->pos.x < stSection.nStartX || pInfo->pos.x > stSection.nEndX) continue;

			int nAbs = abs(pInfo->pos.x - curPos.x);
			if (nAbs < nMin)
			{
				nMin = nAbs;
				pResult = (Cell*)pInfo->dwCell;
			}
		}
	}
	if(pResult)
		XMsg(L"Found Line monster, dist:%d", nMin);
	else
		XMsg(L"######## Line monster not found ########");
	return pResult;
}

Cell* CAutoHunt::GetNearMonsterCell(UINT_PTR& dwWalker, Cell* pCurCell /*= NULL*/)
{
	if (!pCurCell)
	{
		pCurCell = (Cell*)g_GameMap.GetCurCell();
	}
	if (!pCurCell)
	{
		return NULL;
	}
	_stGamePos curPos = pCurCell->GetCellIndex();
	if (curPos.IsInvalid()) return NULL;

	int nMonsterCount = g_GameActor.GetMonsterCount();

	DEBUG_PRINT(nMonsterCount);

	int nActorCount = g_GameActor.GetActorCount();
	int nMin = 10000;
	Cell* pResult = NULL;

	if (nMonsterCount > 0)
	{
		for (int i = 0; i < nActorCount; i++)
		{
			PGameActorInfo pInfo = g_GameActor.GetMonsterInfo(i);
			if (!pInfo) continue;
			if (!pInfo->dwCell) continue;
			if (!pInfo->nCurHP) continue;
			Cell* pCell = (Cell*)pInfo->dwCell;
			int nAbs = pCurCell->GetDistance(pCell);
			if (nAbs < nMin)
			{
				nMin = nAbs;
				dwWalker = pInfo->dwWalker;
				pResult = (Cell*)pInfo->dwCell;
			}
		}
	}
	DEBUG_PRINT(pResult);
	return pResult;
}

int CAutoHunt::GetLineDistance(Cell* pToCell)
{
	int nResult = 100000;
	if (!pToCell) return nResult;
	_stGamePos curPos = g_Character.GetPosition();
	_stGamePos pos = pToCell->GetCellIndex();
	if (pos.IsInvalid() || curPos.IsInvalid()) return nResult;
	return abs(pos.x - curPos.x);
}

void CAutoHunt::MoveUp(BOOL bDown/*=FALSE*/)
{
	BOOL bUseMagicalMove = g_SettingInfo.GetMajor()->bUseMagicalMove;
	if (bUseMagicalMove && g_SettingInfo.GetMajor()->bMagicalMoveOnlyUpDown)
	{
		Vector2 monsterPos = g_GameActor.GetOtherFloorMonsterPos(bDown);
		m_dwMagicTeleportDelayTime = 0;
		m_dwMagicTeleportInterval = 0;
		g_GameMap.MagicalTeleport(monsterPos);
	}
	else
	{
		if (bDown == TRUE)
			g_Character.GoDown();
		else
			g_Character.GoUp();
	}
}

BOOL CAutoHunt::ControlMove(Cell* pFrom, Cell* pTo)
{
	if (!pFrom || !pTo) return FALSE;

	int x = pFrom->get_CellX();
	int y = pFrom->get_CellY();
	int xx = pTo->get_CellX();
	int yy = pTo->get_CellY();
	XMsg(L"[ControlMove] (%d,%d) -> (%d,%d)", x, y, xx, yy);

	if (y == yy)
	{
		if (pFrom->Right() == pTo)
		{
			XMsg(L"[ControlMove] Go right");
			g_dwTargetCellX = xx;
			g_Character.GoRight();
		}
		else if (pFrom->Left() == pTo)
		{
			XMsg(L"[ControlMove] Go Left");
			g_dwTargetCellX = xx;
			g_Character.GoLeft();
		}
		else
		{
			g_Character.GoToLineCell(pTo);
			_stLandSegment stSegment = pFrom->GetLandSegment();
			if (!stSegment.IsInvalid())
			{
				int nToX = pTo->get_CellX();
				if (nToX < stSegment.nStartX || nToX > stSegment.nEndX)
				{
					g_Character.Jump();
				}
			}
		}
		return TRUE;
	}
	if (x == xx)
	{
		if (pFrom->Up() == pTo)
		{
			if (pFrom->IsLadder())
			{
				MoveUp();
				XMsg(L"[ControlMove] Go up follow ladder");
				CAutoEngine::SleepEngine(1500);
			}
			else
			{
				XMsg(L"[ControlMove] Jump<0>");
				g_Character.Jump();
			}
		}
		else if (pFrom->Down() == pTo)
		{
			if (pTo->IsLand())
			{
				XMsg(L"[ControlMove] Fall down<2>");
				g_Character.FallDown();
			}
			else
			{
				XMsg(L"[ControlMove] Must Move down,but move up ladder");
				MoveUp();
			}
		}
		else if (yy > y)
		{
			if (pFrom->IsLadder())
			{
				XMsg(L"[ControlMove] Go up follow ladder<5>");
				MoveUp();
			}
			else
			{
				XMsg(L"[ControlMove] Jump<3>");
				g_Character.Jump();
			}
		}
		else if (yy < y)
		{
			if (pFrom->IsLadder())
			{
				XMsg(L"[ControlMove] Must Go down, but follow up ladder<3>");
				MoveUp();
			}
			else
			{
				XMsg(L"[ControlMove] Fall Down<6>");
				g_Character.FallDown();
			}
		}
		else
		{
			XMsg(L"[ControlMove] Current pos");
		}
		return TRUE;
	}
	int nDist = pFrom->GetDistance(pTo);
	if (nDist == 1)
	{
		if (pFrom->IsLadder())
		{
			if (yy > y)
			{
				XMsg(L"[ControlMove] Go up follow ladder<4>");
				MoveUp();
			}
			else
			{
				XMsg(L"[ControlMove] Go down follow ladder");
				MoveUp(TRUE);
			}
		}
		else
		{
			g_Character.GoToLineCell(pTo);
		}
		return TRUE;
	}
	if (xx > x && yy > y)
	{
		XMsg(L"[ControlMove] go right<1>");
		g_dwTargetCellX = 30000;
		g_Character.GoRight();
		g_Character.Jump();
	}
	else if (xx > x && yy < y)
	{
		g_dwTargetCellX = 30000;
		XMsg(L"[ControlMove] go right<2>");
		g_Character.GoRight();
		g_Character.Jump();
	}
	else if (xx < x && yy > y)
	{
		XMsg(L"[ControlMove] go left<1>");
		g_dwTargetCellX = 30000;
		g_Character.GoLeft();
		g_Character.Jump();
	}
	else if (xx < x && yy < y)
	{
		XMsg(L"[ControlMove] go left<2>");
		g_dwTargetCellX = 30000;
		g_Character.GoLeft();
		g_Character.Jump();
	}
	else
	{
		XMsg(L"[AutoHunt] Error, unknown position");
	}
	XMsg(L"[ControlMove] Finish");
	return TRUE;
}

void CAutoHunt::SleepAutoHunt(DWORD dwDelay)
{
	if (GetTickCount64() + dwDelay > m_dwDelayTime)
		m_dwDelayTime = GetTickCount64() + dwDelay;
	// XMsg(L"[AutoHunt] Sleep Auto Hunt. [%d][%u]", dwDelay, m_dwDelayTime);
}

// Magical Teleport Hunt
BOOL CAutoHunt::OnSelfMagicalTeleportHunt()
{
	if (IsDirectMoving() || g_GameMap.IsOpenWorldMap())
		return Proc_Continue;
	XMsg(L"OnSelfMagicalTeleportHunt(%d)", m_eStatus);
	static QWORD s_dwPrevMagicalMoveTime = 0;
	switch (m_eStatus)
	{
	case e_AutoHuntStatus_None:
		break;
	case e_AutoHuntStatus_Init:
	{
		m_eStatus = e_AutoHuntStatus_LineHunt;
		break;
	}
	case e_AutoHuntStatus_MovePosition:
	{
		if (m_dwMagicTeleportDelayTime == 0)
			m_dwMagicTeleportDelayTime = GetTickCount64();
		if (m_dwMagicTeleportInterval == 0)
		{
#if 1
			if (g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime == g_SettingInfo.GetMajor()->dwMagicTeleportWaitTimeTo)
				m_dwMagicTeleportInterval = g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime;
			else
				m_dwMagicTeleportInterval = g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime + rand() % (g_SettingInfo.GetMajor()->dwMagicTeleportWaitTimeTo - g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime);
#else
			m_dwMagicTeleportInterval = 6000 + rand() % 4000;
#endif
			XMsg(L"[MagicalTeleport] Wait %dms after teleport", m_dwMagicTeleportInterval);
		}

		if (GetTickCount64() - m_dwMagicTeleportDelayTime < m_dwMagicTeleportInterval)
		{
			return Proc_Return;
		}

		PGameActorInfo pActorInfo = NULL;
		if (m_bLeaveHere)
			pActorInfo = g_GameActor.GetMonsterCrowdedPosition(TRUE);
		else
		{
			pActorInfo = g_GameActor.GetMonsterCrowdedPosition(g_SettingInfo.GetMajor()->bUseRandomMagicTele);
		}
		if (pActorInfo)
		{
			XMsg(L"[MagicalHunt] **** Use Magical teleport(%f, %f) ****", pActorInfo->WalkerPos.x, pActorInfo->WalkerPos.y);
			if(IsAutoPlaying())
				g_GameMap.MagicalTeleportEx(pActorInfo);
			else
				g_GameMap.MagicalTeleport(pActorInfo->WalkerPos);
			m_dwMagicTeleportDelayTime = 0;
			m_dwMagicTeleportInterval = 0;
			s_dwPrevMagicalMoveTime = GetTickCount64();
			//CAutoEngine::SleepEngine(200);
			m_eStatus = e_AutoHuntStatus_LineHunt;
			m_bLeaveHere = FALSE;
		}
		else
		{
			XMsg(L"[MagicalHunt] **** No actor to move, cannot use magical teleport ****");
		}
		break;
	}
	case e_AutoHuntStatus_LineHunt:
	{
		// 제일 가까운 몬스터를 공격한다
		Cell* pTargetCell = GetNearMonsterLineCell();

		if (pTargetCell == NULL)
		{
			if (GetTickCount64() - s_dwPrevMagicalMoveTime > 300)
			{
				XMsg(L"[MagicalHunt] No monster around me");
				m_eStatus = e_AutoHuntStatus_MovePosition;
			}
		}
		else
		{
			Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
			int nDistance = pCurCell->GetDistance(pTargetCell);
			int nMobCount = g_GameActor.GetAroundMonsterCount(pCurCell, 15);

			int nLimitMobCount = 10;

			if (pCurCell && nDistance > 1 && g_GameActor.GetAroundMonsterCount(pCurCell, 15) < nLimitMobCount && GetTickCount64() - s_dwPrevMagicalMoveTime > 300)
			{
				XMsg(L"[MagicalHunt] Nearest monster is too far(%d)", nDistance);
				m_eStatus = e_AutoHuntStatus_MovePosition;
				break;
			}

			if (g_GameMap.IsTrialCaveMap())
			{
				XMsg(L"[MagicalHunt] <TrialCave> Charcter Current Cell Pos (%d, %d)", pCurCell->get_CellX(), pCurCell->get_CellY());
				if (pCurCell && GetTickCount64() - s_dwPrevMagicalMoveTime > 300 && pCurCell->get_CellY() < 21)
				{
					XMsg(L"[MagicalHunt] ================ Character fall in TrialCave Trap (%d)", pCurCell->get_CellY());
					m_bLeaveHere = TRUE;
					m_eStatus = e_AutoHuntStatus_MovePosition;
					break;
				}
			}

			if (IsAutoPlaying() == FALSE && g_SettingInfo.GetAdditional()->bUseStationHunt == FALSE)
			{
				int nLimitDist = g_SettingInfo.GetHunt()->dwAccessDistance;
				if (nLimitDist < 6)
					nLimitDist = 6;
				if (GetLineDistance(pTargetCell) > nLimitDist)
				{
					g_Character.GoToLineCell(pTargetCell);
				}
				else
				{
					g_Character.StopLeftRight();
					CharacDirection eToDirection = pCurCell->GetLineDirection(pTargetCell);
					if (g_Character.SetDirection(eToDirection) == TRUE)
					{
						// 몬스터의 방향으로 돌아섰다면 공격스킬 사용
						if (g_AutoSkill.UseAttackSkill() == Proc_Return)
						{
							if (g_SettingInfo.GetMajor()->bUseMagicalMove &&
								g_SettingInfo.GetMajor()->bMagicalMoveOnlyUpDown == FALSE &&
								g_Character.GetCurJob() == e_JobType_Marksman)
							{
								XMsg(L"[MagicalHunt] Marksman move after skill use");
								m_bLeaveHere = TRUE;
								m_eStatus = e_AutoHuntStatus_MovePosition;
							}
							//CAutoEngine::SleepEngine(300);
						}
					}
					else
					{
						XMsg(L"[MagicalHunt] Error, Character Direction");
					}
				}
			}
		}
		break;
	}
	default:
		break;
	}
	return Proc_Return;
}

Cell* CAutoHunt::GetNextCellToMove(Node** pNode)
{
	Node* pTempNode = m_pCurNode;
	while (pTempNode != NULL)
	{
		if (pTempNode->cell() == NULL)
		{
			XMsg(L"[ManualHunt] @@@@ No Path Node Cell");
			break;
		}
		XMsg(L"[ManualHunt] @@@@ Path Node Cell:(%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY());
		Node* pNext = pTempNode->next();
		if (pNext == NULL)
		{
			XMsg(L"[ManualHunt] @@@@ Next node is null");
			break;
		}

		if (pTempNode->cell()->get_CellY() == pNext->cell()->get_CellY())
		{
			XMsg(L"[ManualHunt] @@@@ Next node has same Y pos (%d,%d) <-> (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY(), pNext->cell()->get_CellX(), pNext->cell()->get_CellY());
			if (pTempNode->cell()->get_CellX() != pNext->cell()->get_CellX())
			{
				XMsg(L"[ManualHunt] @@@@ Move to diff X pos (%d,%d) <-> (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY(), pNext->cell()->get_CellX(), pNext->cell()->get_CellY());
			}
		}

		if (pTempNode->cell()->get_CellY() != pNext->cell()->get_CellY())
		{
			XMsg(L"[ManualHunt] @@@@ Next node has different Y pos (%d,%d) <-> (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY(), pNext->cell()->get_CellX(), pNext->cell()->get_CellY());
			if (pTempNode == m_pCurNode)
			{
				XMsg(L"[ManualHunt] @@@@ Move to diff Y pos (%d,%d) <-> (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY(), pNext->cell()->get_CellX(), pNext->cell()->get_CellY());
				pTempNode = pNext;
			}

			Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
			if (pCurCell->IsLadder() == TRUE && pTempNode->cell()->IsLadder())
			{
				XMsg(L"[ManualHunt] @@@@ Node is ladder node (%d,%d) Find last ladder node", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY());
				Node* pLadderNext = pTempNode->next();
				while (pTempNode->next() != NULL)
				{
					if (pLadderNext->cell()->IsLadder() == FALSE)
					{
						XMsg(L"[ManualHunt] @@@@ Found last ladder node (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY());
						break;
					}
					pTempNode = pLadderNext;
					pLadderNext = pTempNode->next();
					XMsg(L"[ManualHunt] @@@@ Finding last ladder node (%d,%d) -> (%d,%d)", pTempNode->cell()->get_CellX(), pTempNode->cell()->get_CellY(), pLadderNext->cell()->get_CellX(), pLadderNext->cell()->get_CellY());
				}
			}
			break;
		}
		
		pTempNode = pNext;
	}

	Cell* pCell = NULL;
	if (pTempNode)
	{
		pCell = pTempNode->cell();
		*pNode = pTempNode;
	}
	else
		*pNode = m_pCurNode;
	return pCell;
}

BOOL CAutoHunt::OnSelfHuntProc()
{
	if (g_dwMoveStartedTime > 0)
		return Proc_Continue;

	static QWORD s_dwPrepareMoveStartTime = 0;
	static QWORD s_dwFindMonsterStartTime = 0;
	static DWORD s_dwPrevHuntYPos = 0;

	BOOL bRet = Proc_Continue;
	if (IsNoHuntState())
		return Proc_Continue;

	static BOOL bMagicalState = FALSE;
	if (m_eStatus == e_AutoHuntStatus_None) return Proc_Continue;

	// 순간이동사냥을 선택했고 주변에 파티원외의 유저가 없다면 순간이동사냥을 진행한다
	if (g_SettingInfo.GetMajor()->bUseMagicalMove &&
		g_SettingInfo.GetMajor()->bMagicalMoveOnlyUpDown == FALSE &&
		(g_SettingInfo.GetMajor()->bTeleportNoCheckUser == TRUE || g_AutoParty.IsStrangerExistAround() == FALSE) )
	{
		if (bMagicalState == FALSE)
		{
			XMsg(L"[MagicalHunt] State change from normal hunt, initialize status");
			m_eStatus = e_AutoHuntStatus_Init;
		}
		bMagicalState = TRUE;
		return OnSelfMagicalTeleportHunt();
	}
	// Commented for debug
	if (bMagicalState == TRUE)
	{
		XMsg(L"[AutoHunt] State change from Magical hunt, initialize status");
		bMagicalState = e_AutoHuntStatus_Init;
	}

	bMagicalState = FALSE;

	Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
	if (!pCurCell)
	{
		XMsg(L"[AutoHunt] Error!. Character Cell !!!");
		return bRet;
	}
	_stGamePos curPos = pCurCell->GetCellIndex();
	if (curPos.IsInvalid())
	{
		XMsg(L"[AutoHunt] Error!. Character Cell Position!!!");
		return bRet;
	}

	if (g_Character.IsJumping())
	{
		XMsg(L"Character is Jumping now");
		return Proc_Return;
	}

	if (m_eStatus == e_AutoHuntStatus_MovePosition)
	{
		if (m_ePrevStatus != e_AutoHuntStatus_MovePosition)
			s_dwPrepareMoveStartTime = GetTickCount64();
	}
	else
		s_dwPrepareMoveStartTime = 0;

	switch (m_eStatus)
	{
	case e_AutoHuntStatus_None:
		break;
	case e_AutoHuntStatus_Init:
	{
		m_eStatus = e_AutoHuntStatus_LineHunt;
		break;
	}
	case e_AutoHuntStatus_LineHunt:
	{		
		g_AutoSkill.RefreshAttackSkillState();

		XMsg(L"[AutoHunt] e_AutoHuntStatus_LineHunt");
		Cell* pTargetCell = GetNearMonsterLineCell();
		if (pTargetCell == NULL)
		{
			m_eStatus = e_AutoHuntStatus_MovePosition;
		}
		else
		{
			int nDistance = g_SettingInfo.GetHunt()->dwAccessDistance;
			if (nDistance < 6)
				nDistance = 6;
			int nMonsterDist = GetLineDistance(pTargetCell);
			XMsg(L"[AutoHunt] Monster distance(%d/%d)", nMonsterDist, nDistance);
			if (nMonsterDist > nDistance)
			{
				XMsg(L"[AutoHunt] Go to line cell");
				g_Character.GoToLineCell(pTargetCell);
			}
			else
			{
				//g_Character.StopLeftRight();
				CharacDirection eToDirection = pCurCell->GetLineDirection(pTargetCell);
				XMsg(L"[AutoHunt] Character direction:%d", eToDirection);
				if (eToDirection == e_Direct_None || g_Character.SetDirection(eToDirection) == TRUE)
				{
					XMsg(L"Use Skill");
					s_dwPrevHuntYPos = pCurCell->get_CellY();
					if (g_AutoSkill.UseAttackSkill() == Proc_Return)
							CAutoEngine::SleepEngine(200);
				}
				else
				{
					XMsg(L"[AutoHunt] Error, Character Direction");
				}
			}
		}
		break;
	}
	case e_AutoHuntStatus_MovePosition:
	{
		if (s_dwPrepareMoveStartTime > 0 && GetTickCount64() - s_dwPrepareMoveStartTime > 5000)
		{
			XMsg(L"[AutoHunt] It's taken too much time on prepare, go to hunt");
			m_eStatus = e_AutoHuntStatus_LineHunt;
			break;
		}

		UINT_PTR dwWalker = 0;
		XMsg(L"[AutoHunt] e_AutoHuntStatus_MovePosition");
		m_pTargetCell = GetNearMonsterCell(dwWalker);
		if (m_pTargetCell)
		{
			XMsg(L"[AutoHunt] e_AutoHuntStatus_MovePosition, Cur(%d,%d) Target(%d,%d)", pCurCell->get_CellX(), pCurCell->get_CellY(), m_pTargetCell->get_CellX(), m_pTargetCell->get_CellY());

			g_dwTargetWalker = dwWalker;
			m_pCurNode = pCurCell->FindPath(m_pTargetCell);
			XMsg(L"[AutoHunt] e_AutoHuntStatus_MovePosition <3>");
			if (m_pCurNode)
			{
				m_pNextCell = NULL;
				m_pPrevCell = NULL;
				XMsg(L"[AutoHunt] Change to <e_AutoHuntStatus_Move> status");
				m_eStatus = e_AutoHuntStatus_Move;
				s_dwFindMonsterStartTime = GetTickCount64();
				break;
			}
			else
			{
				//g_Character.StopLeftRight();
				if(rand() % 2 == 0)
					g_Character.GoLeft();
				else
					g_Character.GoRight();
				XMsg(L"[AutoHunt] No Exist Path, Wander");
				g_dwTargetCellX = 0;
			}
		}
		else
		{
			g_Character.StopLeftRight();
			XMsg(L"[AutoHunt] No exist monster");
		}

		/*
		if (pCurCell->IsBlockLeft())
		{
			g_Character.GoRight();
		}
		else if (pCurCell->IsBlockRight())
		{
			g_Character.GoLeft();
		}
		else
		{
			g_Character.GoToForword();
		}
		*/
		break;
	}
	case e_AutoHuntStatus_Move:
	{
		XMsg(L"[AutoHunt] e_AutoHuntStatus_Move");

		if (pCurCell->IsLadder())
		{
			XMsg(L"[AutoHunt] Character is on ladder, go up(7)");
			g_Character.GoUp();
		}
		/*if (GetTickCount64() - s_dwFindMonsterStartTime > 6000 || (pCurCell->get_CellY() == m_pTargetCell->get_CellY() && abs(pCurCell->get_CellX() - m_pTargetCell->get_CellX()) < 3))
		{
			s_dwFindMonsterStartTime = GetTickCount64();*/
		if (pCurCell->get_CellY() != s_dwPrevHuntYPos && pCurCell->IsLadder() == FALSE)
		{
			Cell* pNearMonster = GetNearMonsterLineCell();
			if (pNearMonster)
			{
				XMsg(L"[AutoHunt] Find Monster on other line. Goto Hunting");
				m_eStatus = e_AutoHuntStatus_LineHunt;
				break;
			}
		}
		/*}*/
		if (m_pTargetCell->get_CellX() == pCurCell->get_CellX() && m_pTargetCell->get_CellY() == pCurCell->get_CellY())
		{
			XMsg(L"[AutoHunt] Arrived target pos, go to line hunt");
			m_eStatus = e_AutoHuntStatus_LineHunt;
			break;
		}

		if (!m_pCurNode)
		{
			XMsg(L"[AutoHunt] Path is finish");
			m_eStatus = e_AutoHuntStatus_MovePosition;
			break;
		}

		if (!m_pNextCell)
		{
			XMsg(L"[AutoHunt] Next Cell is null");
			m_pNextCell = GetNextCellToMove(&m_pCurNode);
			m_pPrevCell = pCurCell;
		}
		if (!m_pNextCell)
		{
			XMsg(L"[AutoHunt] Error! No Cell in Path");
			m_eStatus = e_AutoHuntStatus_MovePosition;
			break;
		}
		int nDist = pCurCell->GetDistance(m_pNextCell);

		if (nDist < 1)
		{
			XMsg(L"[AutoHunt] Success Move cell. Next");
			//g_Character.StopLeftRight();
			//g_Character.StopUpDown();
			m_pNextCell = NULL;
			break;
		}
		else if (nDist > 100)
		{
			XMsg(L"[AutoHunt] Next is too far");
			m_eStatus = e_AutoHuntStatus_MovePosition;
			break;
		}

		if (g_SettingInfo.GetMajor()->bUseMagicalMove)
		{
			if (m_dwMagicTeleportDelayTime == 0)
				m_dwMagicTeleportDelayTime = GetTickCount64();
			if (m_dwMagicTeleportInterval == 0)
			{
#if 1
				if (g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime == g_SettingInfo.GetMajor()->dwMagicTeleportWaitTimeTo)
					m_dwMagicTeleportInterval = g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime;
				else
					m_dwMagicTeleportInterval = g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime + rand() % (g_SettingInfo.GetMajor()->dwMagicTeleportWaitTimeTo - g_SettingInfo.GetMajor()->dwMagicTeleportWaitTime);
#else
				m_dwMagicTeleportInterval = 6000 + rand() % 4000;
#endif
				XMsg(L"[MagicalTeleport] Wait %dms after teleport", m_dwMagicTeleportInterval);
			}

			if (GetTickCount64() - m_dwMagicTeleportDelayTime < m_dwMagicTeleportInterval)
				return Proc_Return;
		}
		//////////////////////////////////////////////////////////////////////////
		// 이 부분이 자동사냥에서 오유가 나오는것을 례외처리한것인데....
		/*Cell* pUpCell = pCurCell->Up();
		if (pUpCell && pUpCell->IsLadder() && pCurCell->IsLadder() && m_pNextCell != NULL && !m_pNextCell->IsLadder())
		{
			XMsg(L"[AutoHunt] Error Exception");
			g_Character.GoUp();
			break;
		}*/
		//
		//////////////////////////////////////////////////////////////////////////
		/*Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();

		static DWORD dwLastLadderTime = 0;
		static DWORD dwGoUpTime = 0;
		if (pCurCell)
		{
			if (pCurCell->IsLadder())
			{
				if (dwLastLadderTime == 0)
					dwLastLadderTime = GetTickCount64();
				if (GetTickCount64() - dwLastLadderTime > 8 * 1000)
				{
					XMsg(L"[AutoHunt] Delay too much times on ladder, Go up along ladder!!!");
					if (GetTickCount64() - dwLastLadderTime < 14 * 1000)
					{
						dwGoUpTime = GetTickCount64();
						MoveUp();
					}
					else
						dwLastLadderTime = 0;
				}
			}
			else
			{
				if (dwGoUpTime > 0)
				{
					if (GetTickCount64() - dwGoUpTime > 3 * 1000)
					{
						XMsg(L"[AutoHunt] Go on going up along ladder!!!");
						MoveUp();
						dwGoUpTime = 0;
					}
				}
				dwLastLadderTime = 0;
			}
		}
		else
			dwLastLadderTime = 0;*/

		ControlMove(pCurCell, m_pNextCell);
		XMsg(L"[AutoHunt] e_AutoHuntStatus_Move Finish");
		break;
	}
	default:
		break;
	}
	m_ePrevStatus = m_eStatus;

	return bRet;
}

BOOL PickAllItem()
{
	BOOL bRet = FALSE;

	int nStuffCount = g_GameActor.GetStuffCount();
	XMsg(L"[Pick Stuff] ================================ Pick All Item ========= Count [%d]", nStuffCount);
	if (nStuffCount > 0)
	{
		int nActorCount = g_GameActor.GetActorCount();
		for (int i = 0; i < nActorCount; i++)
		{
			PGameActorInfo pInfo = g_GameActor.GetStuffInfo(i);
			if (pInfo == NULL)	continue;
			//XMsg(L"[Pick Stuff] Info [%X]", pInfo->dwHandle);

			UINT_PTR dwPickerHandle = g_Character.GetCharacterHandle();
			stCharacterInfo* pCharacInfo = g_Character.GetCharacterInfo();
			DWORD dwPickerTerrainIdx = g_Character.GetCharacterTerrainIndex();
			DWORD dwStuffterrainIdx = (DWORD)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_TERRAIN_INDEX), 0, pInfo->dwAgent);
			/*XMsg(L"[PICK] Handle:%X, Type:%X, PickerHandle:%X, PickerPosX:%f, PickerTerrain:%X, PickerSize:%f,%f, StuffPos:%f, StuffTerrain:%X, StuffSize:%f,%f",
				pInfo->dwHandle,
				2,
				dwPickerHandle,
				pCharacInfo->WalkerPos.x,
				dwPickerTerrainIdx,
				pCharacInfo->stColliderSize.x,
				pCharacInfo->stColliderSize.y,
				pInfo->WalkerPos.x,
				dwStuffterrainIdx,
				pInfo->stStuffSize.x,
				pInfo->stStuffSize.y);*/
			FnCallwith13Param(pInfo->dwHandle, 2, dwPickerHandle, (UINT_PTR)pCharacInfo->WalkerPos.x, (UINT_PTR)pCharacInfo->WalkerPos.y, dwPickerTerrainIdx, 0x2C, 0x36, (UINT_PTR)pInfo->WalkerPos.x, (UINT_PTR)pInfo->WalkerPos.y, dwStuffterrainIdx, (UINT_PTR)pInfo->stStuffSize.x, (UINT_PTR)pInfo->stStuffSize.y, Ida2Real_MemoryAddr(ADDR_FUNC_PICK_STUFF_SEND));
		}
		bRet = TRUE;
	}

	return bRet;
}

BOOL CAutoHunt::OnPickItemProc()
{
	BOOL bRet = FALSE;

#if 1
	if (g_SettingInfo.GetMajor()->bPickAllItem == 1)
	{
		static QWORD dwPrevTime = 0;
		if (GetTickCount64() - dwPrevTime < 3000)
			return bRet;

		dwPrevTime = GetTickCount64();
		bRet = PickAllItem();
	}
	else if(g_SettingInfo.GetMajor()->bPickAll5SecFadai && g_bWorldHuntNoSkill == TRUE)
	{
		static QWORD dwPrevPickTime = GetTickCount64();
		if (GetTickCount64() - dwPrevPickTime > 55 * 1000)
		{
			bRet = PickAllItem();
			if (GetTickCount64() - dwPrevPickTime >= 60 * 1000)
				dwPrevPickTime = GetTickCount64();
		}
	}
#endif
	return bRet;
}

BOOL CAutoHunt::OnConvertHuntProc()
{
	if (g_Character.GetCurLevel() <= (int)g_SettingInfo.GetHunt()->dwConvertAutoLevel || IsAutoPlayAvailable() == FALSE || GetAutoPlayTime() == 0)
	{
		if (IsAutoPlaying())
		{
			XMsg(L"[ConvertHunt] Stop playing game auto hunt");
			StartAutoPlay(FALSE);
			return Proc_Return;
		}
		return OnSelfHuntProc();
	}
	else
	{
		if (IsAutoPlaying() == FALSE)
		{
			XMsg(L"[ConvertHunt] Start playing game auto hunt");
			StartAutoPlay(TRUE);
		}
		return Proc_Return;
	}

	return Proc_Continue;
}

DWORD s_dwMixHuntTime = 0;
QWORD s_dwMixHuntStartTime = 0;

BOOL CAutoHunt::OnMixHuntProc()
{
#if 0
	BOOL bRet = Proc_Continue;

	int nHuntTimePerHour = (GetTickCount64() - m_dwStartHuntTime) % (1000 * 60 * 60);

	if (nHuntTimePerHour > 1000 * 60 * 59 || m_dwGameAutoTime == 0)
		m_dwGameAutoTime = (rand() % 10 + 10) * 1000 * 60;	// 10~20분사이의 랜드값 ms

	XMsg(L"MixHuntProc[%d][%d], [%d][%d], [%d][%d]", g_Character.GetCurLevel(), g_SettingInfo.GetHunt()->dwGameAutoLevel, nHuntTimePerHour, m_dwGameAutoTime, IsAutoPlayAvailable(), GetAutoPlayTime());
	if (g_Character.GetCurLevel() >= g_SettingInfo.GetHunt()->dwGameAutoLevel &&
		nHuntTimePerHour < m_dwGameAutoTime &&
		IsAutoPlayAvailable() == TRUE &&
		GetAutoPlayTime() > 0)
	{
		if (IsAutoPlaying() == FALSE)
		{
			XMsg(L"[AutoHunt] Game Auto Play Start<3>");
			StartAutoPlay(TRUE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
	}
	else
	{
		if (IsAutoPlaying() == TRUE)
		{
			StartAutoPlay(FALSE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
		else
		{
			bRet = OnSelfHuntProc();
		}
	}

	return bRet;
#else
	BOOL bRet = Proc_Continue;

	BOOL bAutoPlayAvailable = g_Character.GetCurLevel() >= (int)g_SettingInfo.GetHunt()->dwGameAutoLevel && IsAutoPlayAvailable() == TRUE && GetAutoPlayTime() > 0;

	if (bAutoPlayAvailable == FALSE)
	{
		//XMsg(L"[MIXHUNT] Game AutoPlay Unable, Do manual Hunting");
		s_nMixHuntType = 1;
	}
	else
	{
		if (g_SettingInfo.GetHunt()->dwAutoHuntType != e_AutoHuntType_Toggle)
		{
			//XMsg(L"[MIXHUNT] No Use Toggle hunt<%d>", bAutoPlayAvailable);
			if (bAutoPlayAvailable)
				s_nMixHuntType = 0;
			else
				s_nMixHuntType = 1;
		}
		else
		{
			if (s_dwMixHuntStartTime > 0 && GetTickCount64() - s_dwMixHuntStartTime < s_dwMixHuntTime)
			{
				XMsg(L"[MIXHUNT] Keep hunting <%d>...", s_nMixHuntType);
			}
			else
			{
				int nMinute = 0;
				if (s_nMixHuntType != 0)
				{
					srand(GetTickCount());
					s_nMixHuntType = 0;
					int nMin = g_SettingInfo.GetAdditional()->dwToggleAutoHuntMin;
					int nMax = g_SettingInfo.GetAdditional()->dwToggleAutoHuntMax;
					int nDiff = nMax - nMin;
					if (nDiff <= 0)
						nMinute = nMin;
					else
						nMinute = nMin + rand() % (nMax - nMin);
					if (nMinute == 0)
						nMinute = 3;
					XMsg(L"[MIXHUNT] Toggle to Game AutoPlay, Type:<%d> Time:<%dmin>", s_nMixHuntType, nMinute);
				}
				else
				{
					int nHuntType = 0;
					if (g_SettingInfo.GetAdditional()->bUseToggleHuntSleep && g_SettingInfo.GetAdditional()->bUseToggleHuntManual)
					{
						srand(GetTickCount());
						int nRand = rand() % 3;
						if (nRand == 0)
							nHuntType = 0;
						else if (nRand == 1)
							nHuntType = 1;
						else
							nHuntType = 2;
					}
					else if (g_SettingInfo.GetAdditional()->bUseToggleHuntSleep)
					{
						nHuntType = 1;
					}
					else
					{
						nHuntType = 0;
					}

					if (nHuntType == 1)
					{
						s_nMixHuntType = 2;
						nMinute = g_SettingInfo.GetAdditional()->dwToggleSleepTime;
						XMsg(L"[MIXHUNT] Toggle to Sleep Mode, Time:<%dmin>", nMinute);
					}
					else if (nHuntType == 0)
					{
						s_nMixHuntType = 1;
						nMinute = g_SettingInfo.GetAdditional()->dwToggleManualTime;
						XMsg(L"[MIXHUNT] Toggle to Manual Hunt Mode, Time:<%dmin>", nMinute);
					}
					else
						s_nMixHuntType = 0;
				}

				s_dwMixHuntStartTime = GetTickCount64();
				s_dwMixHuntTime = nMinute * 1000;
			}
		}
	}

	//XMsg(L"MixHuntProc[%d][%d], [%d][%d]", g_Character.GetCurLevel(), g_SettingInfo.GetHunt()->dwGameAutoLevel, IsAutoPlayAvailable(), GetAutoPlayTime());
	if (s_nMixHuntType == 0)
	{
		if (IsAutoPlaying() == FALSE)
		{
			XMsg(L"[AutoHunt] Game Auto Play Start<4>");
			StartAutoPlay(TRUE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
	}
	else if(s_nMixHuntType == 1)
	{
		if (IsAutoPlaying() == TRUE)
		{
			XMsg(L"Stop Game Play<4>");
			StartAutoPlay(FALSE);
			SleepAutoHunt(1000);
			bRet = Proc_Return;
		}
		else
		{
			bRet = OnSelfHuntProc();
		}
	}
	else
	{
		if (IsAutoPlaying() == TRUE)
		{
			XMsg(L"Stop Game Play<4>");
			StartAutoPlay(FALSE);
			SleepAutoHunt(1000);
		}
		XMsg(L"[AutoHunt] Sleeping...");
		bRet = Proc_Return;
	}

	return bRet;
#endif
}


// 탐험대던전에서 사용하는 
BOOL CAutoHunt::OnEpisodeDungeonHuntProc()
{
	static QWORD s_dwPrevMagicalMoveTime = 0;
	static QWORD s_dwLastHuntTime = 0;

	if (m_eStatus != e_AutoHuntStatus_LineHunt && m_eStatus != e_AutoHuntStatus_MovePosition)
		m_eStatus = e_AutoHuntStatus_MovePosition;
	if (m_eStatus != e_AutoHuntStatus_LineHunt)
		s_dwLastHuntTime = 0;
	switch (m_eStatus)
	{
	case e_AutoHuntStatus_MovePosition:
	{
		// 몬스터가 제일 많은 곳으로 이동한다
		if (m_dwMagicTeleportDelayTime == 0)
			m_dwMagicTeleportDelayTime = GetTickCount64();

		if (GetTickCount64() - m_dwMagicTeleportDelayTime < 500)
		{
			return Proc_Return;
		}

		_stGameActorInfo* pActorInfo = g_GameActor.GetMonsterCrowdedPosition(g_SettingInfo.GetMajor()->bUseRandomMagicTele);
		if (pActorInfo)
		{
			XMsg(L"[MagicalHunt] **** Use Magical teleport(%f, %f) ****", pActorInfo->WalkerPos.x, pActorInfo->WalkerPos.y);
			g_GameMap.MagicalTeleport(pActorInfo->WalkerPos);
			m_dwMagicTeleportDelayTime = 0;
			s_dwPrevMagicalMoveTime = GetTickCount64();
			CAutoEngine::SleepEngine(100);
			m_eStatus = e_AutoHuntStatus_LineHunt;
			m_bLeaveHere = FALSE;
		}
		else
		{
			XMsg(L"[MagicalHunt] **** No actor to move, cannot use magical teleport ****");
		}
		break;
	}
	case e_AutoHuntStatus_LineHunt:
	{
		if (s_dwLastHuntTime == 0)
			s_dwLastHuntTime = GetTickCount64();

		Cell* pTargetCell = GetNearMonsterLineCell();

		if (pTargetCell == NULL)
		{
			if (GetTickCount64() - s_dwPrevMagicalMoveTime > 1000)
			{
				XMsg(L"[MagicalHunt] No monster around me");
				m_eStatus = e_AutoHuntStatus_MovePosition;
			}
		}
		else
		{
			Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
			int nDistance = pCurCell->GetDistance(pTargetCell);
			int nMobCount = g_GameActor.GetAroundMonsterCount(pCurCell, 3);
			XMsg(L"[MagicalHunt] Nearest monster count(%d)", nMobCount);
			// 만일 공격해야 할 몬스터가 10걸음 밖에 있거나 15걸음안에 몬스터가 한명밖에 없다면 몬스터가 뭉쳐있는곳을 다시 찾는다.

			if ((pCurCell && nDistance > 10 && nMobCount < 1 && GetTickCount64() - s_dwPrevMagicalMoveTime > 1000) ||
				GetTickCount64() - s_dwLastHuntTime > 10 * 1000)
			{
				XMsg(L"[MagicalHunt] Nearest monster is too far(%d)", nDistance);
				m_eStatus = e_AutoHuntStatus_MovePosition;
				break;
			}

			if (g_GameMap.IsTrialCaveMap())
			{
				XMsg(L"[MagicalHunt] <TrialCave> Charcter Current Cell Pos (%d, %d)", pCurCell->get_CellX(), pCurCell->get_CellY());
				if (pCurCell && GetTickCount64() - s_dwPrevMagicalMoveTime > 1000 && pCurCell->get_CellY() < 21)
				{
					XMsg(L"[MagicalHunt] ================ Character fall in TrialCave Trap (%d)", pCurCell->get_CellY());
					m_bLeaveHere = TRUE;
					m_eStatus = e_AutoHuntStatus_MovePosition;
					break;
				}
			}

			/*if (GetLineDistance(pTargetCell) > 6)
			{
				XMsg(L"[MagicalHunt] move to monster");
				g_Character.GoToLineCell(pTargetCell);
			}
			else
			{*/
				g_Character.StopLeftRight();
				CharacDirection eToDirection = pCurCell->GetLineDirection(pTargetCell);
				if (g_Character.SetDirection(eToDirection) == TRUE)
				{
					XMsg(L"[MagicalHunt] Turn direction to monster");
						// 몬스터의 방향으로 돌아섰다면 공격스킬 사용
					if (g_AutoSkill.UseRandomSlotSkillInEpisodeDG() == Proc_Return)
					{
						XMsg(L"[MagicalHunt] Random slot skill used");
						CAutoEngine::SleepEngine(300);
					}
				}
				else
				{
					XMsg(L"[MagicalHunt] Error, Character Direction");
				}
			/*}*/
		}
		break;
	}
	default:
		break;
	}
	return Proc_Return;
}