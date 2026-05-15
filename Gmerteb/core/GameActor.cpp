#include "stdafx.h"
#include "GameActor.h"
#include "general.h"
#include "core.h"
#include "cell.h"
#include "Character.h"
#include "GameMap.h"
#include "EpisodeDungeon.h"

CGameActor g_GameActor;

CGameActor::CGameActor()
{
	m_dwActorCount = 0;
	memset(m_aryActorInfo, 0, sizeof(m_aryActorInfo));

	m_dwNPCCount = 0;
	memset(m_aryNPCInfo, 0, sizeof(m_aryNPCInfo));
}

CGameActor::~CGameActor()
{

}

BOOL CheckNPCType(UINT_PTR dwIAgent, UINT_PTR qwTypeInfo)
{
	if (!dwIAgent) return FALSE;
	UINT_PTR qwTypeInfoVal = __QWORD(qwTypeInfo);
	UINT_PTR v30 = __BYTE(qwTypeInfoVal + 0x130);

	UINT_PTR dwIAgentVal = __QWORD(dwIAgent);
	if (dwIAgentVal)
	{
		if (__BYTE(dwIAgentVal + 0x130) >= v30
			&& __QWORD(__QWORD(dwIAgentVal + 0xC8) + 8 * v30 - 8) == qwTypeInfoVal)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CGameActor::IsMonster(UINT_PTR dwIAgent)
{
	BOOL bRet = CheckNPCType(dwIAgent, Ida2Real_MemoryAddr(ADDR_GLOBAL_MONSTER_INTERFACE_INDEX));
	return bRet;
}

BOOL CGameActor::IsStuff(UINT_PTR dwIAgent)
{
	BOOL bRet = CheckNPCType(dwIAgent, Ida2Real_MemoryAddr(ADDR_GLOBAL_STUFF_INTERFACE_INDEX));
	return bRet;
}

BOOL CGameActor::IsUser(UINT_PTR dwIAgent)
{
	BOOL bRet = CheckNPCType(dwIAgent, Ida2Real_MemoryAddr(ADDR_GLOBAL_USER_INTERFACE_INDEX));
	return bRet;
}

BOOL CGameActor::IsNPC(UINT_PTR dwIAgent)
{
	BOOL bRet = CheckNPCType(dwIAgent, Ida2Real_MemoryAddr(ADDR_GLOBAL_NPC_INTERFACE_INDEX));
	return bRet;
}

GamePos CGameActor::GetAgentPos(UINT_PTR dwAgent)
{
	GamePos pos; pos.x = 0; pos.y = 0;
	Cell* pCell = (Cell*)GetAgentCell(dwAgent);
	if (pCell != 0)
	{
		pos.x = pCell->get_CellX();
		pos.y = pCell->get_CellY();
	}
	return pos;
}

UINT_PTR CGameActor::GetAgentWalker(UINT_PTR dwAgent)
{
	UINT_PTR dwWalker = 0;

	Vector2 stVector;
	stVector.init();
	if (dwAgent)
	{
		Action* actionNew = (Action*)GetAgentActionNew(dwAgent);
		if (actionNew)
			dwWalker = actionNew->get_Walker();
	}

	return dwWalker;
}

Vector2 CGameActor::GetAgentWalkerPos(UINT_PTR dwAgent)
{
	Vector2 stVector;
	stVector.init();
	if (dwAgent)
	{
		Action* actionNew = (Action*)GetAgentActionNew(dwAgent);
		if (actionNew)
		{
			UINT_PTR dwWalker = actionNew->get_Walker();
			if (dwWalker)
				stVector = getWalkerAbsolute(dwWalker);
		}
	}
	return stVector;
}

int CGameActor::GetAroundMonsterCount(Cell* pCurCell, int nDistance)
{
	int nAroundMobCnt = 0;
	if (!pCurCell) return nAroundMobCnt;
	_stGamePos curPos = pCurCell->GetCellIndex();
	if (curPos.IsInvalid()) return 0;

	int nMonsterCount = g_GameActor.GetMonsterCount();

	int nActorCount = g_GameActor.GetActorCount();
	if (nMonsterCount > 0 && nActorCount > 0)
	{
		for (int i = 0; i < nActorCount; i++)
		{
			PGameActorInfo pInfo = g_GameActor.GetMonsterInfo(i);
			if (!pInfo) continue;
			if (!pInfo->dwCell) continue;
			if (!pInfo->nCurHP) continue;
			Cell* pCell = (Cell*)pInfo->dwCell;
			if (pCurCell->get_Y() != pCell->get_Y()) continue;
			int nAbs = abs(pCurCell->get_X() - pCell->get_X());//pCurCell->GetDistance(pCell);
			if (nAbs < nDistance)
				nAroundMobCnt++;
		}
	}
	return nAroundMobCnt;
}

void CGameActor::SuckAllMonster()
{
	_stGamePos curPos = g_Character.GetPosition();
	if (curPos.IsInvalid()) return;

	int nActorCount = g_GameActor.GetActorCount();
	for (int i = 0; i < nActorCount; i++)
	{
		PGameActorInfo pInfo = g_GameActor.GetGameActorInfo(i);
		if (!pInfo) continue;
		if (!pInfo->dwCell) continue;
		if (!pInfo->nCurHP) continue;
		if(pInfo->dwType != OT_Monster)
			continue;
		SetAgentCell(pInfo->dwAgent, g_GameMap.GetCurCell());
		UINT_PTR dwWalker = GetAgentWalker(pInfo->dwAgent);
		SetWalkerAbsolute(dwWalker, g_Character.GetCharacterInfo()->WalkerPos);
	}
}

PGameActorInfo CGameActor::GetRandomPosition()
{
	int nRandNum = 0;
	if (m_dwActorCount > 0)
		nRandNum = rand() % m_dwActorCount;

	PGameActorInfo pAcotrInfo = NULL;
	_stGamePos curPos = g_Character.GetPosition();
	for (int i = 0; i < m_dwActorCount; i++)
	{
		PGameActorInfo pTempInfo = GetGameActorInfo(i);
		if (pTempInfo == NULL) continue;
		Cell* pCurCell = (Cell*)pTempInfo->dwCell;
		if (pCurCell == NULL) continue;
		GamePos stPos = pCurCell->GetCellIndex();
		int nDistance = abs(stPos.x - curPos.x);
		if (nDistance < 7) continue;
		if (i < nRandNum) continue;
		pAcotrInfo = pTempInfo;
		break;
	}
	return pAcotrInfo;
}

PGameActorInfo CGameActor::GetMonsterCrowdedPosition(BOOL bLeaveHere/*=FALSE*/)
{
	int nRandNum = 0;
	if(m_dwActorCount > 0)
		nRandNum = rand() % m_dwActorCount;

	PGameActorInfo pAcotrInfo = NULL;
	int nMaxCnt = 0;
	_stGamePos curPos = g_Character.GetPosition();
	for (int i = 0; i < m_dwActorCount; i++)
	{
		PGameActorInfo pTempInfo = GetGameActorInfo(i);
		if (pTempInfo == NULL) continue;
		if (pTempInfo->IsMonster() == FALSE) continue;
		if (pTempInfo->nCurHP == 0) continue;
		Cell* pCurCell = (Cell*)pTempInfo->dwCell;
		if (pCurCell == NULL) continue;
		if (g_GameMap.IsTrialCaveMap() && pCurCell->get_CellY() < 21) continue;
		if (bLeaveHere)
		{
			GamePos stPos = pCurCell->GetCellIndex();
			int nDistance = abs(stPos.x - curPos.x);
			DEBUG_PRINT(nDistance);
			if (nDistance < 7) continue;
			if(i < nRandNum) continue;
			pAcotrInfo = pTempInfo;
			break;
		}
		
		int nMobCnt = GetAroundMonsterCount(pCurCell, 15);
		if (nMobCnt > nMaxCnt)
		{
			nMaxCnt = nMobCnt;
			pAcotrInfo = pTempInfo;
		}
	}
	DEBUG_PRINT(nMaxCnt);
	return pAcotrInfo;
}

BOOL IsNPCMonster(PGameActorInfo pInfo)
{
	if (g_EpisodeDungeon.IsInDungeon())
	{
		if((pInfo->pos.x == 97 && pInfo->pos.y == 25) ||
			(pInfo->pos.x == 361 && pInfo->pos.y == 35) ||
			(pInfo->pos.x == 243 && pInfo->pos.y == 31) ||
			(pInfo->pos.x == 453 && pInfo->pos.y == 15) ||
			(pInfo->pos.x == 447 && pInfo->pos.y == 15) ||
			// 2-2
			(pInfo->pos.x == 89 && pInfo->pos.y == 23) ||
			(pInfo->pos.x == 447 && pInfo->pos.y == 49))
		return TRUE;

		if (pInfo->dwSpeed == 0)
			return TRUE;
	}

	return FALSE;
}

DWORD CGameActor::RefreshActor(BOOL bPrint)
{
	m_dwActorCount = 0;
	memset(m_aryActorInfo, 0, sizeof(m_aryActorInfo));
	m_dwNPCCount = 0;

	memset(m_aryNPCInfo, 0, sizeof(m_aryNPCInfo));
	// SN_EnterAction_Execute_m410478317, Monster_get_Handle_m1422543962
	// XMsg(L"[NPC] ==============000==================");
	UINT_PTR dwObjectContainer = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_STAIC_GET_CONTAINER));
	// XMsg(L"[NPC] ==============0001==================:%llX", dwObjectContainer);


	if (dwObjectContainer != 0)
	{
		UINT_PTR dwEnumerator[128] = { 0 };
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_CONTAINER_GET_ENUMERATOR), (UINT_PTR)dwEnumerator, dwObjectContainer);

		UINT_PTR dwRuntimeMethod = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_OBJECT_ENUMERATOR_MOVE_NEXT_RUNTIME_METHOD));
		// XMsg(L"[NPC] ==============001==================:%llX", dwRuntimeMethod);
		if (dwRuntimeMethod != 0)
		{
			while (1)
			{
				// XMsg(L"[NPC] ==============XXXXX0==================:%d", m_dwActorCount);
				BOOL bRetMoveNext = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SKILL_DICTIONARY_MOVE_NEXT), (UINT_PTR)dwEnumerator, dwRuntimeMethod) & 0xFF;
				// XMsg(L"[NPC] ==============XXXXX1==================:%llX", bRetMoveNext);
				if (bRetMoveNext == FALSE)
					break;
				// XMsg(L"[NPC] ==============XXXXX2==================:%llX", bRetMoveNext);
				if (m_dwActorCount < MAX_GAME_OBJECT_COUNT)
				{
					DWORD dwHandle = (DWORD)dwEnumerator[2];	// __QWORD((DWORD)dwEnumerator + 0x0C)
					UINT_PTR dwIAgent = dwEnumerator[3];

					if (dwIAgent == 0 || dwHandle == 0)
						continue;

					_stGameActorInfo* pInfo = &m_aryActorInfo[m_dwActorCount];

					// XMsg(L"[NPC] ==============002==================");
					if (IsNPC(dwIAgent))
					{
						_stGameActorInfo* pInfo = &m_aryNPCInfo[m_dwNPCCount];

						pInfo->dwIAgent = dwIAgent;
						pInfo->dwHandle = dwHandle;
						pInfo->dwType = OT_NPC;
						UINT_PTR dwProperty = __QWORD(dwIAgent + 0x18);
						pInfo->dwProperty = dwProperty;
						pInfo->bIsStorage = FALSE;
						// XMsg(L"[NPC] ==============1===================");
						if (dwProperty)
						{
							// XMsg(L"[NPC] ==============2===================");
							UINT_PTR dwDummy = __QWORD(dwProperty + 0x38);
							// XMsg(L"[NPC] ==============3===================");
							if (dwDummy)
							{
								// XMsg(L"[NPC] ==============4===================");
								UINT_PTR dwDummyFlyweight = __QWORD(dwDummy + 0x10);
								// XMsg(L"[NPC] ==============5===================");
								if (dwDummyFlyweight)
								{
									// XMsg(L"[NPC] ==============6===================");
									UINT_PTR dwNPCFlyweight = __QWORD(dwDummyFlyweight + OFFSET_NPC_BYNARFLY);
									// XMsg(L"[NPC] ==============7===================");
									if (dwNPCFlyweight && __BYTE(dwNPCFlyweight + 0x18))
										pInfo->bIsStorage = TRUE;
								}
							}
						}
						/*pInfo->dwPlayer = GetPlayer(dwProperty);
						GetPlayerName(pInfo->dwPlayer, pInfo->szName);*/
						// XMsg(L"[NPC] ==============8===================");
						pInfo->dwAgent = __QWORD(dwIAgent + 0x20);	// User_get_Pair_m3750409441 
						// XMsg(L"[NPC] ==============9===================");
						pInfo->WalkerPos = GetAgentWalkerPos(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============10===================");
						pInfo->pos = GetAgentPos(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============11===================");
						pInfo->dwCell = GetAgentCell(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============12===================");

						m_dwNPCCount++;
					}
					else if (IsMonster(dwIAgent))
					{
						pInfo->dwIAgent = dwIAgent;
						pInfo->dwHandle = dwHandle;
						pInfo->dwType = OT_Monster;
						UINT_PTR dwProperty = __QWORD(dwIAgent + 0x18);
						// XMsg(L"[NPC] ==============13===================");
						if (dwProperty)
						{
							UINT_PTR dwActorProperty = GetActor(dwProperty);
							// XMsg(L"[NPC] ==============14===================");

							if (dwActorProperty)
							{
								// XMsg(L"[NPC] ==============15===================");
								UINT_PTR dwActorFlyweight = __QWORD(dwActorProperty + 0x10);	// public class Actor, private Actor.BinaryFlyweight <Flyweight>k__BackingField;
								// XMsg(L"[NPC] ==============16===================");
								if (dwActorFlyweight)
									pInfo->dwSpeed = __DWORD(dwActorFlyweight + OFFSET_ACTOR_SPEED);	// public class Actor.BinaryFlyweight, public int Speed;

								// XMsg(L"[NPC] ==============17===================");
								pInfo->nCurHP = (int)GetActorHealth64(dwActorProperty);
								// XMsg(L"[NPC] ==============18==================");
								pInfo->nCurMP = GetActorMana(dwActorProperty);
								// XMsg(L"[NPC] ==============19==================");
							}
						}

						// XMsg(L"[NPC] ==============20==================");
						pInfo->dwProperty = dwProperty;
						pInfo->dwPlayer = GetPlayer(dwProperty);
						// XMsg(L"[NPC] ==============21==================");
						pInfo->dwAgent = __QWORD(dwIAgent + 0x20);	//Monster_get_Pair_m898952371 
						pInfo->pos = GetAgentPos(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============22==================");

						if (IsNPCMonster(pInfo) == TRUE)
						{
							memset(pInfo, 0, sizeof(_stGameActorInfo));
							continue;
						}
						pInfo->dwCell = GetAgentCell(pInfo->dwAgent);
						pInfo->WalkerPos = GetAgentWalkerPos(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============23==================");

						pInfo->dwWalker = GetAgentWalker(pInfo->dwAgent);
						m_dwActorCount++;
					}
					else if (IsStuff(dwIAgent))
					{
						// XMsg(L"[NPC] ==============24==================");
						pInfo->dwIAgent = dwIAgent;
						pInfo->dwHandle = dwHandle;
						pInfo->dwType = OT_Stuff;
						UINT_PTR dwProperty = __QWORD(dwIAgent + 0x18);
						if (dwProperty)
						{
							UINT_PTR dwActorProperty = GetActor(dwProperty);
							if (dwActorProperty)
							{
								pInfo->nCurHP = (int)GetActorHealth64(dwActorProperty);
							}
						}
						// XMsg(L"[NPC] ==============25==================");
						pInfo->dwProperty = dwProperty;
						pInfo->dwPlayer = GetPlayer(dwProperty);
						GetPlayerName(pInfo->dwPlayer, pInfo->szName);
						pInfo->dwAgent = __QWORD(dwIAgent + 0x20);	// Stuff_get_Pair_m2343529326 
						pInfo->pos = GetAgentPos(pInfo->dwAgent);
						pInfo->WalkerPos = GetAgentWalkerPos(pInfo->dwAgent);
						pInfo->dwCell = GetAgentCell(pInfo->dwAgent);
						pInfo->stStuffSize = GetBoxColliderSize(pInfo->dwAgent);
						// XMsg(L"[NPC] ==============26==================");
						m_dwActorCount++;
					}
					else if (IsUser(dwIAgent))
					{
						pInfo->dwIAgent = dwIAgent;
						pInfo->dwHandle = dwHandle;
						pInfo->dwType = OT_User;
						UINT_PTR dwProperty = __QWORD(dwIAgent + 0x18);
						if (dwProperty)
						{
							UINT_PTR dwActorProperty = GetActor(dwProperty);
							if (dwActorProperty)
							{
								pInfo->nCurHP = (int)GetActorHealth64(dwActorProperty);
							}
						}
						pInfo->dwProperty = dwProperty;
						pInfo->dwPlayer = GetPlayer(dwProperty);
						pInfo->dwCharNo = GetPlayerCharNo(pInfo->dwPlayer);
						GetPlayerName(pInfo->dwPlayer, pInfo->szName);
						pInfo->dwAgent = __QWORD(dwIAgent + 0x20);	// User_get_Pair_m3750409441 
						pInfo->WalkerPos = GetAgentWalkerPos(pInfo->dwAgent);
						pInfo->pos = GetAgentPos(pInfo->dwAgent);
						pInfo->dwCell = GetAgentCell(pInfo->dwAgent);
						m_dwActorCount++;
					}
				}
			}
		}
	}

	if (bPrint == TRUE)
	{
		XMsg(L"[Game Actor] ======================== Count = %d ========================", m_dwActorCount);

		for (int i = 0; i < m_dwActorCount; i++)
		{
			XMsg(L"[Game Actor] IAgent [%llX], Agent [%llX], Property [%llX] Player [%llX], Handle:[%X], Type [%d], HP [%X] MP [%X], Speed [%d], Cell [%llX], Pos [%d][%d], Name [%s] , CharacNo [%lld], Walker [%llX] WalkerPos(%f, %f)",
				m_aryActorInfo[i].dwIAgent, m_aryActorInfo[i].dwAgent, m_aryActorInfo[i].dwProperty, m_aryActorInfo[i].dwPlayer, m_aryActorInfo[i].dwHandle,
				m_aryActorInfo[i].dwType, m_aryActorInfo[i].nCurHP, m_aryActorInfo[i].nCurMP, m_aryActorInfo[i].dwSpeed, m_aryActorInfo[i].dwCell, m_aryActorInfo[i].pos.x, m_aryActorInfo[i].pos.y, m_aryActorInfo[i].szName, m_aryActorInfo[i].dwCharNo, m_aryActorInfo[i].dwWalker, m_aryActorInfo[i].WalkerPos.x, m_aryActorInfo[i].WalkerPos.y);
		}

		XMsg(L"[Game Actor] ======================== NPC Count = %d ========================", m_dwNPCCount);

		for (int i = 0; i < m_dwNPCCount; i++)
		{
			XMsg(L"[NPC Info] Storage:%d, IAgent [%llX], Agent [%llX], Property [%llX], Player [%llX], Type [%d], HP [%X], Cell [%llX], Pos [%d][%d], Name [%s] , CharacNo [%lld], WalkerPos(%f, %f)",
				m_aryNPCInfo[i].bIsStorage, m_aryNPCInfo[i].dwIAgent, m_aryNPCInfo[i].dwAgent, m_aryNPCInfo[i].dwProperty, m_aryNPCInfo[i].dwPlayer,
				m_aryNPCInfo[i].dwType, m_aryNPCInfo[i].nCurHP, m_aryNPCInfo[i].dwCell, m_aryNPCInfo[i].pos.x, m_aryNPCInfo[i].pos.y, m_aryNPCInfo[i].szName, m_aryNPCInfo[i].dwCharNo, m_aryNPCInfo[i].WalkerPos.x, m_aryNPCInfo[i].WalkerPos.y);
		}
	}

	return m_dwActorCount;
}

int CGameActor::GetActorCount()
{
	return m_dwActorCount;
}

int CGameActor::GetNPCCount()
{
	return m_dwNPCCount;
}

int CGameActor::GetMonsterCount()
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwActorCount; dwIndex++)
	{
		if (m_aryActorInfo[dwIndex].dwType == OT_Monster)
			dwCount++;
	}
	return dwCount;
}

int CGameActor::GetStuffCount()
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwActorCount; dwIndex++)
	{
		if (m_aryActorInfo[dwIndex].dwType == OT_Stuff)
			dwCount++;
	}
	return dwCount;
}

int CGameActor::GetUserCount()
{
	int dwCount = 0;
	for (int dwIndex = 0; dwIndex < m_dwActorCount; dwIndex++)
	{
		if (m_aryActorInfo[dwIndex].dwType == OT_User)
			dwCount++;
	}
	return dwCount;
}

PGameActorInfo CGameActor::GetGameActorInfo(int nIdx)
{
	if (nIdx < 0 || nIdx > m_dwActorCount) return NULL;
	return &m_aryActorInfo[nIdx];
}

PGameActorInfo CGameActor::GetMonsterInfo(int nIdx)
{
	PGameActorInfo pInfo = NULL;
	if (nIdx >= 0 && nIdx < m_dwActorCount)
	{
		if (m_aryActorInfo[nIdx].dwType == OT_Monster)
			pInfo = &m_aryActorInfo[nIdx];
	}
	return pInfo;
}

PGameActorInfo CGameActor::GetStuffInfo(int nIdx)
{
	PGameActorInfo pInfo = NULL;
	if (nIdx >= 0 && nIdx < m_dwActorCount)
	{
		if (m_aryActorInfo[nIdx].dwType == OT_Stuff)
			pInfo = &m_aryActorInfo[nIdx];
	}
	return pInfo;
}

PGameActorInfo CGameActor::GetUserInfo(int nIdx)
{
	PGameActorInfo pInfo = NULL;
	if (nIdx >= 0 && nIdx < m_dwActorCount)
	{
		if (m_aryActorInfo[nIdx].dwType == OT_User)
			pInfo = &m_aryActorInfo[nIdx];
	}
	return pInfo;
}

QWORD CGameActor::GetActorCharacNoFromName(WCHAR* wszName)
{
	QWORD qwCharacNo = 0;
	for (int i = 0; i < GetActorCount(); i++)
	{
		//if (m_aryActorInfo[i].dwType != OT_User) continue;
		XMsg(L"Name To Find: [%s] Acter Name [%s]", wszName, m_aryActorInfo[i].szName);

		if (wcsstr(wszName, m_aryActorInfo[i].szName) != NULL)
		{
			XMsg(L"[Actor] Found character, characno [%lld]", m_aryActorInfo[i].dwCharNo);
			qwCharacNo = m_aryActorInfo[i].dwCharNo;
			break;
		}
	}
	return qwCharacNo;
}

BOOL CGameActor::IsInTown()
{
	// Commented for debug
	XMsg(L"IsInTown Entered");
	if (GetMonsterCount() > 0)
		return FALSE;
	return TRUE;
}

PGameActorInfo CGameActor::GetNearestNPCInfo(BOOL bStorage/*=FALSE*/)
{
	PGameActorInfo pNPCInfo = NULL;
#if 1
	int nMinDistance = 10000;
	for (int i = 0; i < m_dwNPCCount; i++)
	{
		PGameActorInfo pActor = &m_aryNPCInfo[i];
		if(pActor == NULL) continue;
		if(pActor->dwIAgent == 0) continue;
		if(g_Character.GetPosition().y != pActor->pos.y) continue;
		if (bStorage)
		{
			if (pActor->bIsStorage)
			{
				pNPCInfo = pActor;
				break;
			}
		}
		else
		{
			int nDistance = abs(g_Character.GetPosition().x - pActor->pos.x);
			if (nMinDistance > nDistance)
			{
				nMinDistance = nDistance;
				pNPCInfo = pActor;
			}
		}
	}
#else
	pNPCInfo = &m_aryNPCInfo[0];
#endif

	return pNPCInfo;
}

Vector2 CGameActor::GetOtherFloorMonsterPos(BOOL bDown/*=FALSE*/)
{
	stCharacterInfo* pCharacInfo = g_Character.GetCharacterInfo();
	Vector2 stVectorPos;
	stVectorPos.init();
	int nMin = 10000;
	for (int i = 0; i < m_dwActorCount; i++)
	{
		PGameActorInfo pGameActor = GetGameActorInfo(i);
		if (bDown == TRUE)
		{
			if (pCharacInfo->WalkerPos.y >= pGameActor->WalkerPos.y) 
				continue;
		}
		else
		{
			if (pCharacInfo->WalkerPos.y <= pGameActor->WalkerPos.y)
				continue;
		}
		int nDistance = (int)(pCharacInfo->WalkerPos.x - pGameActor->WalkerPos.x);
		if (nDistance < nMin)
		{
			stVectorPos = pGameActor->WalkerPos;
			nMin = nDistance;
		}
	}
	return stVectorPos;
}

PGameActorInfo CGameActor::GetTopNPCActorInfo()
{
	PGameActorInfo pTopActor = NULL;
	int nMin = 0;
	for (int i = 0; i < m_dwNPCCount; i++)
	{
		PGameActorInfo pGameActor = &m_aryNPCInfo[i];
		if (pGameActor->pos.y > nMin)
		{
			nMin = pGameActor->pos.y;
			pTopActor = pGameActor;
		}
	}

	return pTopActor;
}