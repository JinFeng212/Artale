#include "stdafx.h"
#include "Character.h"
#include "general.h"
#include "gstring.h"
#include "../../common/globalvariable.h"
#include "GameMap.h"
#include "../core/GameActor.h"
#include "core.h"
#include "../data/data.h"
#include "GameLogin.h"
#include "../proc/SettingInfo.h"
#include "../ComUIManager.h"
#include "../AutoEngine.h"
#include "../proc/AutoLogin.h"

CCharacter g_Character;

CCharacter::CCharacter()
{
	m_bMovingLeft = FALSE;
	m_bMovingRight = FALSE;
	m_nChangeStatus = e_CCS_None;

	memset(&m_stCharacInfo, 0, sizeof(m_stCharacInfo));

	m_nLobbyCharacCnt = 0;
	memset(m_aryLobbyCharacData, 0, sizeof(m_aryLobbyCharacData));
}

CCharacter::~CCharacter()
{
}

UINT_PTR CCharacter::GetUserResult(UINT_PTR dwBattlerProperty)
{
	// User_get_Result_m26227290
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_USER_RESULT), dwBattlerProperty);
}

UINT_PTR CCharacter::GetPropertyBattler()
{
	UINT_PTR dwBattler = 0;
	UINT_PTR dwPropertyInfo = GetEntityUserProperty();
	if (dwPropertyInfo)
		dwBattler = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BATTLER), dwPropertyInfo);
	return dwBattler;
}

UINT_PTR CCharacter::GetActor(UINT_PTR dwUserProperty)
{
	// Property_get_Actor_m1057792115
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY_GET_ACTOR), dwUserProperty);
}

UINT_PTR CCharacter::GetMaxHp(UINT_PTR dwUserResult)
{
	//BattlerResult_get_MaxHealth64_m2371963050
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MAX_HEALTH), dwUserResult);
}

DWORD CCharacter::GetMaxMana(UINT_PTR dwUserResult)
{
	// BattlerResult_get_MaxMana_m184543215
	UINT_PTR qwMaxMPVal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MAX_MANA), dwUserResult);
	return (DWORD)qwMaxMPVal;
}

DWORD CCharacter::GetStarForce(UINT_PTR dwUserResult)
{
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_STAR_FORCE_COUNT), dwUserResult);
}

DWORD CCharacter::GetAraneForce(UINT_PTR dwUserResult)
{
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ARANE_FORCE_COUNT), dwUserResult);
}

DWORD CCharacter::GetActorMana(UINT_PTR dwActor)
{
	// Actor_get_Mana_m3171661227
	UINT_PTR qwMPVal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CUR_MANA), dwActor);
	return (DWORD)qwMPVal;
}

int CCharacter::GetCurLevel()
{
	return m_stCharacInfo.nLevel;
}

int CCharacter::GetCurSkillGrade()
{
	int nGrade = 0;
	if (m_stCharacInfo.nLevel >= 100)
		nGrade = 3;
	else if (m_stCharacInfo.nLevel >= 60)
		nGrade = 2;
	else if (m_stCharacInfo.nLevel >= 30)
		nGrade = 1;
	else
		nGrade = 0;
	return nGrade;
}

DWORD CCharacter::GetCurJob()
{
	return m_stCharacInfo.dwJob;
}

DWORD CCharacter::GetCharacBattlePoint()
{
	return m_stCharacInfo.dwBattlePoint;
}

int CCharacter::GetCharacStarForce()
{
	return (int)m_stCharacInfo.dwStarForce;
}

stCharacterInfo* CCharacter::GetCharacterInfo()
{
	return &m_stCharacInfo;
}

UINT_PTR CCharacter::GetPlayerInfo()
{
	UINT_PTR dwPlayerInfo = 0;
	UINT_PTR dwCharacProperty = GetEntityUserProperty();
	if (dwCharacProperty)
		dwPlayerInfo = GetPlayer(dwCharacProperty);

	return dwPlayerInfo;
}

UINT_PTR CCharacter::GetPlayerParty()
{
	// Player_get_Party_m3216147393
	UINT_PTR dwPartyInfo = 0;
	UINT_PTR dwPropertyPlayer = GetPlayerInfo();
	if (dwPropertyPlayer)
		dwPartyInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PLAYER_GET_PARTY), dwPropertyPlayer);

	return dwPartyInfo;
}

E_CharacterGender CCharacter::GetGender()
{
	DWORD dwGender = 0;

	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
	{
		UINT_PTR dwGenderInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_GENDER), dwPlayerInfo);
		if (dwGenderInfo)
		{
			dwGender = __WORD(dwGenderInfo + OFFSET_GENDER_INFO);
		}
	}

	return (E_CharacterGender)dwGender;
}

DWORD CCharacter::GetPlayerJob(UINT_PTR qwPlayerInfo)
{
	DWORD dwJob = 0;

	UINT_PTR dwLevelInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PLAYER_GET_LEVEL), qwPlayerInfo);
	if (dwLevelInfo)
	{
		UINT_PTR dwTempVal1 = __QWORD(dwLevelInfo + 0x10);	// public class JobLevel.BinaryFlyweight 
		if (dwTempVal1)
		{
			dwJob = __WORD(dwTempVal1 + OFFSET_JOB_INDEX_VALUE);
		}
	}

	return dwJob;
}

DWORD CCharacter::GetCharJob()
{
	DWORD dwJob = 0;
	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
		dwJob = GetPlayerJob(dwPlayerInfo);

	return dwJob;
}

UINT_PTR CCharacter::GetPlayerName(WCHAR* szName)
{
	UINT_PTR dwName = 0;

	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
	{
		dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_NAME), dwPlayerInfo);
		if (dwName != 0)
		{
			GString strName;
			strName.SetBuffer(dwName);
			strName.GetString(szName);
		}
	}

	return dwName;
}

DWORD CCharacter::_GetPlayerLevel(UINT_PTR dwPlayerInfo)
{
	DWORD dwLevel = 0;

	UINT_PTR dwLevelInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PLAYER_GET_LEVEL), dwPlayerInfo);
	if (dwLevelInfo)
	{
		UINT_PTR dwTempVal1 = __QWORD(dwLevelInfo + OFFSET_PLAYER_LEVEL_1);
		if (dwTempVal1)
		{
			dwLevel = __WORD(dwTempVal1 + OFFSET_LEVEL_INFO_OBJECT);
		}
	}

	return dwLevel;
}

UINT_PTR CCharacter::GetMyCharacterNo()
{
	UINT_PTR qwCharacNo = 0;
	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
		qwCharacNo = GetPlayerCharNo(dwPlayerInfo);
	return qwCharacNo;
}

QWORD CCharacter::GetCharacNo()
{
	return m_stCharacInfo.qwCharacNo;
}

DWORD CCharacter::GetPlayerLevel()
{
	DWORD dwLevel = 0;

	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
		dwLevel = _GetPlayerLevel(dwPlayerInfo);

	return dwLevel;
}

UINT_PTR CCharacter::GetPlayerExperience()
{
	UINT_PTR qwExp = 0;

	UINT_PTR dwPlayerProperty = GetPlayerInfo();
	if (dwPlayerProperty)
	{
		qwExp = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_EXPERIENCE), dwPlayerProperty);
	}

	return qwExp;
}

E_JobBranch_Type CCharacter::GetJobBranch()
{
	return m_stCharacInfo.nJobBranch;
}

BOOL CCharacter::RefreshCharacterInfo(BOOL bPrint/*=FALSE*/)
{
	BOOL bRet = FALSE;
	memset(&m_stCharacInfo, 0, sizeof(m_stCharacInfo));

	//XMsg(L"RefreshCharacterInfo========1");
	UINT_PTR dwCombatObject = GetPropertyBattler();
	//XMsg(L"RefreshCharacterInfo========2:%llX", dwCombatObject);

	if (dwCombatObject)
	{
		UINT_PTR dwUserResult = GetUserResult(dwCombatObject);
		//XMsg(L"RefreshCharacterInfo========3:%llX", dwUserResult);
		if (dwUserResult)
		{
			//XMsg(L"RefreshCharacterInfo========4");
			m_stCharacInfo.qwMaxHP = GetMaxHp(dwUserResult);
			//XMsg(L"RefreshCharacterInfo========5");
			m_stCharacInfo.dwMaxMP = GetMaxMana(dwUserResult);
			//XMsg(L"RefreshCharacterInfo========6");
			m_stCharacInfo.dwStarForce = GetStarForce(dwUserResult);
			m_stCharacInfo.dwAraneForce = GetAraneForce(dwUserResult);
			//XMsg(L"RefreshCharacterInfo========7");
			m_stCharacInfo.dwBattlePoint = GetBattlePoint(dwUserResult);
			//XMsg(L"RefreshCharacterInfo========8");
		}
	}

	//XMsg(L"RefreshCharacterInfo========9");
	UINT_PTR dwUserProperty = GetEntityUserProperty();
	//XMsg(L"RefreshCharacterInfo========10:%llX", dwUserProperty);
	if (dwUserProperty)
	{
		//XMsg(L"RefreshCharacterInfo========11");
		UINT_PTR dwActorProperty = GetActor(dwUserProperty);
		//XMsg(L"RefreshCharacterInfo========12:%llX", dwActorProperty);
		if (dwActorProperty)
		{
			//XMsg(L"RefreshCharacterInfo========13");
			m_stCharacInfo.qwCurHP = GetActorHealth64(dwActorProperty);
			//XMsg(L"RefreshCharacterInfo========14");
			m_stCharacInfo.dwCurMP = GetActorMana(dwActorProperty);
			//XMsg(L"RefreshCharacterInfo========15");
		}
	}

	//XMsg(L"RefreshCharacterInfo========16");
	m_stCharacInfo.nLevel = GetPlayerLevel();
	//XMsg(L"RefreshCharacterInfo========17");
	m_stCharacInfo.qwExperience = GetPlayerExperience();
	//XMsg(L"RefreshCharacterInfo========18");
	m_stCharacInfo.dwJob = GetCharJob();
	//XMsg(L"RefreshCharacterInfo========19");
	m_stCharacInfo.nJobBranch = GetJobBranchType((E_JobType)m_stCharacInfo.dwJob);
	//XMsg(L"RefreshCharacterInfo========20");
	m_stCharacInfo.qwAgent = GetPlayerAgent();
	//XMsg(L"RefreshCharacterInfo========21");
	m_stCharacInfo.stColliderSize = GetBoxColliderSize(m_stCharacInfo.qwAgent);
	//XMsg(L"RefreshCharacterInfo========22");
	m_stCharacInfo.qwActionNew = GetAgentActionNew(m_stCharacInfo.qwAgent);
	//XMsg(L"RefreshCharacterInfo========23");
	m_stCharacInfo.qwWalker = g_GameActor.GetAgentWalker(m_stCharacInfo.qwAgent);
	//XMsg(L"RefreshCharacterInfo========24");
	m_stCharacInfo.WalkerPos = g_GameActor.GetAgentWalkerPos(m_stCharacInfo.qwAgent);
	//XMsg(L"RefreshCharacterInfo========25");

	GetPlayerName(m_stCharacInfo.szName);
	//XMsg(L"RefreshCharacterInfo========26");

	if (m_stCharacInfo.qwMaxHP > 0)
		m_stCharacInfo.nHpPercent = (int)((UINT_PTR)m_stCharacInfo.qwCurHP * 100 / (UINT_PTR)m_stCharacInfo.qwMaxHP);
	else
		m_stCharacInfo.nHpPercent = 100;

	if (m_stCharacInfo.dwMaxMP > 0)
		m_stCharacInfo.nMpPercent = (int)((DWORD)m_stCharacInfo.dwCurMP * 100 / (DWORD)m_stCharacInfo.dwMaxMP);
	else
		m_stCharacInfo.nMpPercent = 100;
	//XMsg(L"RefreshCharacterInfo========27");

	m_stCharacInfo.stPosition = g_GameActor.GetAgentPos(m_stCharacInfo.qwAgent);
	m_stCharacInfo.qwCharacNo = GetMyCharacterNo();
	//XMsg(L"RefreshCharacterInfo========28");
	if (bPrint)
	{
		XMsg(L"[Character] Agent:%llX Action:%llX Walker:%llX Handle:%X", m_stCharacInfo.qwAgent, m_stCharacInfo.qwActionNew, m_stCharacInfo.qwWalker, GetCharacterHandle());
		XMsg(L"[Character] Job <%d>, Level <%d> Exp <%llu>", m_stCharacInfo.dwJob, m_stCharacInfo.nLevel, m_stCharacInfo.qwExperience);
		XMsg(L"[Character] HP => (%lld/%lld) Percent(%d%%)", m_stCharacInfo.qwCurHP, m_stCharacInfo.qwMaxHP, m_stCharacInfo.nHpPercent);
		XMsg(L"[Character] MP => (%d/%d) Percent(%d%%)", m_stCharacInfo.dwCurMP, m_stCharacInfo.dwMaxMP, m_stCharacInfo.nMpPercent);
		XMsg(L"[Character] Pos => (%d)(%d) WalkerPos => (%.2f, %.2f)", m_stCharacInfo.stPosition.x, m_stCharacInfo.stPosition.y, m_stCharacInfo.WalkerPos.x, m_stCharacInfo.WalkerPos.y);
		XMsg(L"[Character] BattlePoint => (%d)", m_stCharacInfo.dwBattlePoint);
		XMsg(L"[Character] ColliderSize:%.2f,%.2f", m_stCharacInfo.stColliderSize.x, m_stCharacInfo.stColliderSize.y);
		XMsg(L"[Character] Name => (%s)", m_stCharacInfo.szName);
		XMsg(L"[Character] CharacterNo => %llX", m_stCharacInfo.qwCharacNo);
		DWORD dwAutoPlayTime = GetAutoPlayTime();
		XMsg(L"AutoPlayTime:%d, IsFree:%d", dwAutoPlayTime, IsAutoPlayPopup_IsFreeTime());
	}
	RefreshAccountCharacter(bPrint);

	return IsValidInfo();
}

UINT_PTR CCharacter::GetActionNew()
{
	return m_stCharacInfo.qwActionNew;
}

int CCharacter::GetCurHpPer()
{
	return m_stCharacInfo.nHpPercent;
}

int CCharacter::GetCurMpPer()
{
	return m_stCharacInfo.nMpPercent;
}

UINT_PTR CCharacter::GetCurExperience()
{
	return m_stCharacInfo.qwExperience;
}

BOOL CCharacter::GetNPACode(WCHAR* szNPACode)
{
	BOOL bValid = FALSE;
	UINT_PTR dwInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FACADE_STATIC_GET_INSTANCE));
	if (dwInstance)
	{
		UINT_PTR dwFacade = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_FACADE), dwInstance);
		if (dwFacade)
		{
			UINT_PTR dwNPACode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FACADE_GET_NPACODE), dwFacade);

			GString strNPACode;
			strNPACode.SetBuffer(dwNPACode);
			strNPACode.GetString(szNPACode);
			XMsg(L"Character NPACode: [%s]", szNPACode);

			bValid = TRUE;
		}
	}

	return bValid;
}

BOOL CCharacter::GetAccountNpsn(WCHAR* szNPACode)
{
	BOOL bValid = FALSE;
	UINT_PTR dwInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FACADE_STATIC_GET_INSTANCE));
	if (dwInstance)
	{
		UINT_PTR dwFacade = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_FACADE), dwInstance);
		if (dwFacade)
		{
			UINT_PTR dwNPACode = __QWORD(dwFacade + 0x20);	// class Facade 

			GString strNPACode(dwNPACode);
			strNPACode.GetString(szNPACode);

			bValid = TRUE;
		}
	}

	return bValid;
}

GamePos CCharacter::GetPosition()
{
	return m_stCharacInfo.stPosition;
}

WCHAR* CCharacter::GetCurName()
{
	return m_stCharacInfo.szName;
}

CharacDirection CCharacter::GetDirection()
{
	Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
	if (!pCurCell) return e_Direct_None;
	if (pCurCell->IsLadder()) return e_Direct_Vertical;

	UINT_PTR dwPlayerAgent = GetPlayerAgent();
	if (dwPlayerAgent)
	{
		Action* pActionNew = (Action*)GetAgentActionNew(dwPlayerAgent);
		if (pActionNew)
			return (CharacDirection)pActionNew->get_LookDirection();
	}
	return e_Direct_None;
}

void CCharacter::TurnLeft()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_DOWN));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_HOVER));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_UP));
}

void TurnRight()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_DOWN));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_HOVER));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_UP));
}

BOOL CCharacter::SetDirection(CharacDirection eDirect)
{
	CharacDirection ePrevDirect = GetDirection();
	if (ePrevDirect == eDirect) return TRUE;
	if (ePrevDirect == e_Direct_Vertical || ePrevDirect == e_Direct_None) return FALSE;
	if (eDirect == e_Direct_Left)
	{
		XMsg(L"Set Direction Go Left");
		TurnLeft();
	}
	else
	{
		XMsg(L"Set Direction Go Right");
		TurnRight();
	}

	return TRUE;
}

BOOL CCharacter::IsJumping()
{
	UINT_PTR dwPlayerAgent = GetPlayerAgent();
	if (dwPlayerAgent)
	{
		Action* pActionNew = (Action*)GetAgentActionNew(dwPlayerAgent);
		if (pActionNew)
		{
			return pActionNew->get_IsJumping();
		}
	}
	return FALSE;
}

void CCharacter::GoLeft()
{
	XMsg(L"[Move] ================================= Start Move Left");
	if (g_Character.GetDirection() == e_Direct_Right)
	{
		XMsg(L"[Move] Turn left before move");
		TurnLeft();
	}

	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_DOWN));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_HOVER));

	g_dwMoveStartedType = 1;
	g_dwMoveStartedTime = GetTickCount64();
}

void CCharacter::GoRight()
{
	XMsg(L"[Move] ================================= Start Move Right");
	if (g_Character.GetDirection() == e_Direct_Left)
	{
		XMsg(L"[Move] Turn right before move");
		TurnRight();
	}
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_DOWN));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_HOVER));

	g_dwMoveStartedType = 2;
	g_dwMoveStartedTime = GetTickCount64();
}

void CCharacter::StopLeftRight(BOOL bRight/* = FALSE*/)
{
	if (bRight == FALSE)
	{
		m_bMovingLeft = FALSE;
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_UP));
	}
	else
	{
		m_bMovingRight = FALSE;
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_UP));
	}
}

void CCharacter::GoUp()
{
	UINT_PTR dwValue[3] = { 0 };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_UP_ON_DOWN), (UINT_PTR)dwValue);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_UP_ON_HOVER), (UINT_PTR)dwValue);
	g_dwTargetCellX = 0;
	g_dwMoveStartedType = 3;
	g_dwMoveStartedTime = GetTickCount64();
}

void CCharacter::GoDown()
{
	DWORD dwValue[3] = { 0 };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_DOWN), (UINT_PTR)dwValue);
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_HOVER));
	g_dwTargetCellX = 0;
	g_dwMoveStartedType = 4;
	g_dwMoveStartedTime = GetTickCount64();
}

void CCharacter::StopUpDown()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_UP_ON_UP));
}

void CCharacter::Jump()
{
	static UINT_PTR dwPrevTime = 0;
	UINT_PTR dwCurTime = GetTickCount64();

	if (dwCurTime - dwPrevTime < 500)
		return;

	dwPrevTime = dwCurTime;

	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_JUMP_ON_DOWN));
}

void CCharacter::FallDown()
{
	static UINT_PTR dwPrevTime = 0;
	UINT_PTR dwCurTime = GetTickCount64();

	if (dwCurTime - dwPrevTime < 500)
		return;

	dwPrevTime = dwCurTime;

	UINT_PTR dwValue[3] = { 0 };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_DOWN), (UINT_PTR)dwValue);
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_JUMP_ON_DOWN));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_UP));
}

BOOL CCharacter::GoToLineCell(Cell* pToCell)
{
	if (!pToCell) return FALSE;
	Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
	if (!pCurCell) return FALSE;
	CharacDirection eDirect = pCurCell->GetLineDirection(pToCell);
	XMsg(L"======== Direction:%d, IsLadder:%d (%d, %d) -> (%d, %d) ", eDirect, pCurCell->IsLadder(), pCurCell->get_CellX(), pCurCell->get_CellY(), pToCell->get_CellX(), pToCell->get_CellY());
	if (pCurCell->IsLadder())
	{
		if (pToCell->get_CellY() > pCurCell->get_CellY())
		{
			XMsg(L"[GoToLineCell] ======== Go down along the ladder");
			GoDown();
		}
		else
		{
			XMsg(L"[GoToLineCell] ======== Go up along the ladder");
			GoDown();
		}
	}

	BOOL bRet = FALSE;
	if (eDirect == e_Direct_Left)
	{
		XMsg(L"[GoToLineCell] ======== Go Left");
		g_dwTargetCellX = pToCell->get_CellX();
		GoLeft();
		bRet = TRUE;
	}
	else if (eDirect == e_Direct_Right)
	{
		XMsg(L"[GoToLineCell] ======== Go right");
		g_dwTargetCellX = pToCell->get_CellX();
		GoRight();
		bRet = FALSE;
	}
	else
	{
		GoUp();
		XMsg(L"Moving Error.Go up or down");
	}
	return bRet;
}

BOOL CCharacter::GoToForword()
{
	BOOL bRet = FALSE;
	CharacDirection eDirect = GetDirection();
	if (eDirect == e_Direct_Left)
	{
		XMsg(L"[GoToForward] Set Direction Go Left");
		GoLeft();
		bRet = TRUE;
	}
	else if (eDirect == e_Direct_Right)
	{
		XMsg(L"[GoToForward] Set Direction Go Right");
		GoRight();
		bRet = FALSE;
	}
	else
	{
		XMsg(L"GoToForword : Error Move");
	}
	return bRet;
}

BOOL CCharacter::IsValidInfo()
{
	BOOL bValid = TRUE;

	if (m_stCharacInfo.nLevel == 0 &&
		m_stCharacInfo.qwCurHP == 0 && m_stCharacInfo.dwCurMP == 0 &&
		m_stCharacInfo.stPosition.x == 0 && m_stCharacInfo.stPosition.y == 0 &&
		wcslen(m_stCharacInfo.szName) == 0)
	{
		bValid = FALSE;
	}

	return bValid;
}

BOOL CCharacter::IsDungeonPartyLeader()
{
	BOOL bLeader = FALSE;
	UINT_PTR dwPropertyPlayer = GetPlayerInfo();
	if (dwPropertyPlayer)
	{
		UINT_PTR dwDungeonParty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DUNGEON_PARTY), dwPropertyPlayer);
		if (dwDungeonParty)
		{
			UINT_PTR dwGroupInfo = __QWORD(dwDungeonParty + OFFSET_DUNGEONPARTY_GROUP);
			if (dwGroupInfo)
			{
				UINT_PTR qwLeaderNo = __QWORD(dwGroupInfo + OFFSET_LREADER_NO);
				if (qwLeaderNo == GetMyCharacterNo())
					bLeader = TRUE;
			}
		}
	}
	return bLeader;
}

void CCharacter::PigRideLeave()
{
	XMsg(L"[Pig] ---------------------------------- Pig Ride Enter O..O <<----------------------------------");
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_RIDE_LEAVE_SEND), 1, 0);
	XMsg(L"[Pig] ---------------------------------- Pig Ride Leave O..O >>----------------------------------");
}

void CCharacter::GetPlayerMemo(char* szMemo)
{
	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
	{
		UINT_PTR dwMemoInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PLAYER_GET_MEMO), dwPlayerInfo);
		GString strMemo;
		strMemo.SetBuffer(dwMemoInfo);
		strMemo.GetAnsiString(szMemo);
	}
}

BOOL CCharacter::IsPlayerMemoValid()
{
	BOOL bValid = FALSE;

	char szMemo[MAX_STRING_LEN] = { 0, };
	GetPlayerMemo(szMemo);
	if (strstr(szMemo, "  ") != NULL)
	{
		int nCount = sizeof(g_aryMemoSampleString) / MEDIUM_STRING_LEN;
		for (int i = 0; i < nCount; i++)
		{
			if (strcmp(szMemo, g_aryMemoSampleString[i]) == 0)
			{
				bValid = TRUE;
				break;
			}
		}
	}
	return bValid;
}

void CCharacter::SetPlayerMemo(char* szMemo)
{
	UINT_PTR dwPlayerInfo = GetPlayerInfo();
	if (dwPlayerInfo)
	{
		UINT_PTR dwMemoStr = GString::CreateStringFromCharArray((WCHAR*)szMemo);
		if (dwMemoStr)
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PLAYER_SET_MEMO), dwPlayerInfo, dwMemoStr);
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QA_REGISTMEMO_SEND), dwMemoStr);
	}
}

DWORD CCharacter::GetCharacterHandle()
{
	DWORD dwHandle = 0;
	UINT_PTR dwEntityUser = GetEntityUserInfo();

	if (dwEntityUser != 0)
	{
		dwHandle = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_AGENT_GET_HANDLE), dwEntityUser);
	}

	return dwHandle;
}

DWORD CCharacter::GetCharacterTerrainIndex()
{
	DWORD dwTerrainIdx = 0;

	UINT_PTR dwPlayerAgent = GetPlayerAgent();
	if (dwPlayerAgent)
		dwTerrainIdx = (DWORD)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_TERRAIN_INDEX), 0, dwPlayerAgent);

	return dwTerrainIdx;
}

UINT_PTR CCharacter::GetGuildNo()
{
	UINT_PTR qwNo = 0;
	UINT_PTR dwGuild = GetGuilderGuild();
	if (dwGuild)
	{
		qwNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GUILD_NO), dwGuild);
	}

	return qwNo;
}

Vector2 CCharacter::GetNearestPortalPos(int nPosY, DWORD& dwWarpIndex)
{
	Vector2 stPos;
	stPos.y = (float)nPosY;

	do 
	{
		UINT_PTR dwFieldWorld = __Field(ADDR_FUNC_FIELD_GET_WORLD);
		DEBUG_PRINT(dwFieldWorld);
		if (dwFieldWorld == 0) break;
		UINT_PTR dwResult = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_GET_FLYWEIGHT_2), dwFieldWorld);
		DEBUG_PRINT(dwResult);
		if (dwResult == 0) break;
		UINT_PTR dwList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_WARP_LIST), dwResult);
		DEBUG_PRINT(dwList);
		if (dwList == 0) break;
		int nCount = mmList_Get_Count(dwList);
		DEBUG_PRINT(nCount);
		if (nCount == 0) break;
		for (int i = 0; i < nCount; i++)
		{
			UINT_PTR Warp_BinaryFlyweight = mmList_Get_Item(dwList, i);
			if(Warp_BinaryFlyweight == 0) continue;
			dwWarpIndex = __WORD(Warp_BinaryFlyweight + 0x18);
			XMsg(L"%d -> %X,%llX", i, dwWarpIndex, Warp_BinaryFlyweight);
			UINT_PTR dwPlace = __QWORD(Warp_BinaryFlyweight + OFFSET_FROM_PLACE);
			DEBUG_PRINT(dwPlace);
			if (dwPlace)
			{
				stPos.x = (float)__DWORD(dwPlace + 0x2C);
				break;
			}
		}
	} while (FALSE);

	return stPos;
}

void CCharacter::RefreshAccountCharacter(BOOL bPrint/*=FALSE*/)
{
	if (m_nLobbyCharacCnt == 0)
	{
		m_nLobbyCharacCnt = 0;
		memset(m_aryLobbyCharacData, 0, sizeof(m_aryLobbyCharacData));
		UINT_PTR dwAccount = GetEntityAccount();
		if (dwAccount != 0)
		{
			UINT_PTR qwDict = __QWORD(dwAccount + 0x10);
			int nCount = Dictionary_Get_Count(qwDict);
			if (bPrint)
				XMsg(L"Lobby user Count:%d", nCount);
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR qwValue = Dictionary_Get_Item(qwDict, i);
				if (qwValue == 0) continue;
				CharacLobbyData* pData = &m_aryLobbyCharacData[i];
				UINT_PTR qwLobbyUser = __QWORD(qwValue + 0x20);
				if (qwLobbyUser)
				{
					g_GameLogin.GetCharacNameFromData(qwLobbyUser, pData->wszName);
					//XMsg(L"Name(%d)->%s,%s,%d", i, pData->wszName, m_stCharacInfo.szName, i);
					if (wcscmp(pData->wszName, m_stCharacInfo.szName) == 0)
						m_nCurOrderNo = i;
					UINT_PTR qwPlayer = g_GameLogin.GetPlayerPropertyInfo(qwLobbyUser);
					if (qwPlayer)
					{
						pData->nLevel = _GetPlayerLevel(qwPlayer);
						pData->dwJob = GetPlayerJob(qwPlayer);
					}
				}
				m_nLobbyCharacCnt++;
			}
		}
	}
	else
	{
		for (int i = 0; i < m_nLobbyCharacCnt; i++)
		{
			CharacLobbyData* pData = &m_aryLobbyCharacData[i];
			if (wcscmp(pData->wszName, m_stCharacInfo.szName) == 0)
			{
				m_nCurOrderNo = i;
				break;
			}
		}
	}

	if (bPrint)
	{
		XMsg(L"=============Cur Character OrderNo:%d", m_nCurOrderNo);
		for (int i = 0; i < m_nLobbyCharacCnt; i++)
		{
			CharacLobbyData* pData = &m_aryLobbyCharacData[i];
			XMsg(L"LobbyUser (%d)->%s, Level:%d,Job:%d", i, pData->wszName, pData->nLevel, pData->dwJob);
		}
	}
	//XMsg(L"CharacterSlotNo:%d", m_stCharacInfo.nCurOrderNo);
}

//====================================== CharacterChangePopup

UINT_PTR GetCharacterChangePopup()
{
	UINT_PTR qwCtrl = 0;
	UINT_PTR qwField = __Field(ADDR_FUNC_FIELD_GET_CHANGECHARC_POPUP);
	if (qwField)
		qwCtrl = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_AOBJECTCONTROL_GET_INST), qwField, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CHARAC_CHANGEPOPUP_CTRL)));

	return qwCtrl;
}

BOOL GetChangePopupSelectedCharac(WCHAR* wszCurName)
{
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwCurData = __QWORD(qwCtrl + OFFSET_ACCOUNT_SELECTDATA);
		if (qwCurData)
		{
			UINT_PTR qwLobbyUser = __QWORD(qwCurData + 0x20);
			if (qwLobbyUser)
			{
				g_GameLogin.GetCharacNameFromData(qwLobbyUser, wszCurName);
				return TRUE;
			}
		}
	}
	
	return FALSE;
}

BOOL SelectChangePopupCharac(int nCharcIndex)
{
	WCHAR wszCurName[MEDIUM_STRING_LEN] = { 0, };
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwList = __QWORD(qwCtrl + OFFSET_CHARACTER_INFOVIEW);
		if (qwList)
		{
			GetChangePopupSelectedCharac(wszCurName);
			int nCount = List_Get_Count(qwList);
			if (nCharcIndex >= nCount)
				return FALSE;
			UINT_PTR qwItem = List_Get_Item(qwList, nCharcIndex);
			if (qwItem)
			{
				WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
				_CUIText_GetText(__QWORD(qwItem + OFFSET_CHANGEPOPUP_NAME), wszName);
				if (wcscmp(wszName, wszCurName) == 0)
					return TRUE;
				UINT_PTR qwButton = __QWORD(qwItem + OFFSET_CHANGEPOPUP_BUTTON);
				if (qwButton)
					CUIButtonTouch(qwButton);
			}
		}
	}

	return FALSE;
}

BOOL SelectUnOverCharacter(BOOL& bAllOver)
{
	g_SettingInfo.LoadGameData();
			
	WCHAR wszCurName[MEDIUM_STRING_LEN] = { 0, };
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		GetChangePopupSelectedCharac(wszCurName);
		XMsg(L"CurSelected Name:%s", wszCurName);

		UINT_PTR qwList = __QWORD(qwCtrl + OFFSET_CHARACTER_INFOVIEW);
		if (qwList)
		{
			int nCount = List_Get_Count(qwList);

			int nRangeVal = g_SettingInfo.GetMajor()->dwChangeCharacterRange;
			if (nRangeVal > nCount)
				nRangeVal = nCount;
			nRangeVal += g_SettingInfo.GetMajor()->dwCharacter;

			PRotAccData pAccData = NULL;
			if (g_nUseRotateMode != 0)
				pAccData = g_SettingInfo.GetRotateAccountData(g_wszCurAccountName);

			for (int j = g_SettingInfo.GetMajor()->dwCharacter;j < nRangeVal; j++)
			{
				int i = j;
				if (i >= nCount)
					i -= nCount;

				UINT_PTR qwItem = List_Get_Item(qwList, i);
				if (qwItem)
				{
					WCHAR wszName[MEDIUM_STRING_LEN] = { 0, };
					_CUIText_GetText(__QWORD(qwItem + OFFSET_CHANGEPOPUP_NAME), wszName);
					XMsg(L"LobbyCharacter (%d)->(%s)", i + 1, wszName);
					if (g_nUseRotateMode != 0)
					{
						if (pAccData == NULL || pAccData->aryEndAutoPlay[i] == FALSE)
						{
							XMsg(L"[Rotate] Unplayed character no:%d", i);
							if (wcscmp(wszName, wszCurName) == 0)
							{
								XMsg(L"[Rotate] UnPlayed Character selected:%s", wszName);
								return TRUE;
							}
							else
							{
								UINT_PTR qwButton = __QWORD(qwItem + OFFSET_CHANGEPOPUP_BUTTON);
								if (qwButton)
								{
									XMsg(L"Select UnOver Character:%s", wszName);
									CUIButtonTouch(qwButton);
									return FALSE;
								}
							}
						}
					}
					else if(g_SettingInfo.IsGameOverCharacter(wszName) == FALSE)
					{
						if (wcscmp(wszName, wszCurName) == 0)
						{
							XMsg(L"UnOver Character selected:%s", wszName);
							return TRUE;
						}
						UINT_PTR qwButton = __QWORD(qwItem + OFFSET_CHANGEPOPUP_BUTTON);
						if (qwButton)
						{
							XMsg(L"Select UnOver Character:%s", wszName);
							CUIButtonTouch(qwButton);
							return FALSE;
						}
					}
				}
			}
		}
	}

	bAllOver = TRUE;
	return FALSE;
}

BOOL OpenCharacterChangePopup()
{
	if ((CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARAC_CHANGEPOPUP_CANOPEN)) & 0xFF) == 1)
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_CHARAC_CHANGEPOUP));
		return TRUE;
	}
	return FALSE;
}

void ChangeCharacter()
{
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwChangeBtn = __QWORD(qwCtrl + OFFSET_CHANGEPOPUP_CHANGE);
		if (qwChangeBtn)
			CUIButtonTouch(qwChangeBtn);
	}
}

void GotoLobbyScreen()
{
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwChangeBtn = __QWORD(qwCtrl + OFFSET_CHANGEPOPUP_MOVE);
		if (qwChangeBtn)
			CUIButtonTouch(qwChangeBtn);
	}
}

void CloseCharacterChangePopup()
{
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwChangeBtn = __QWORD(qwCtrl + OFFSET_CHANGEPOPUP_CANCEL);
		if (qwChangeBtn)
			CUIButtonTouch(qwChangeBtn);
	}
}

BOOL CCharacter::OnChangeCharacterProc()
{
	if (g_bCheckMailExist == TRUE)
		return Proc_Continue;

	if (m_nChangeStatus >= e_CCS_Open && m_nChangeStatus <= e_CCS_Change && g_GameLogin.IsOpenTouchStart() == TRUE)
	{
		_SendLog(L"進入游戲(變更中)");
		g_GameLogin.LoginToGameByTouch();
		_SleepEngine(3000);
		return Proc_Return;
	}

	switch (m_nChangeStatus)
	{
	case e_CCS_None:
		return Proc_Continue;
	case e_CCS_Open:
	{
		if (GetCharacterChangePopup())
		{
			XMsg(L"[CHANGE] CharacterChangePopup Opened");
			m_nChangeStatus = e_CCS_Refresh;
			_SleepEngine(2000);
		}
		else
		{
			_SendLog(L"打開角色變更");
			XMsg(L"[CHANGE] Try to Open CharacterChangePopup");
			if (OpenCharacterChangePopup() == FALSE)
			{
				_SendLog(L"打開角色變更失敗");
			}
			_SleepEngine(6000);
		}
	}
	break;
	case e_CCS_Refresh:
	{
		RefreshCharacterExSlot(TRUE);
		_SendLog(L"[角色變更] 在綫角色號:%d,%s", m_nCurOrderNo + 1, GetCharacterInfo()->szName);

		if (g_bReturnMainCharcTime == FALSE)
		{
			g_SettingInfo.LoadGameData();
			if (g_nUseRotateMode != 0)
			{
				PRotAccData pAccData = g_SettingInfo.GetRotateAccountData(g_wszCurAccountName);
				if (pAccData)
				{
					pAccData->aryEndAutoPlay[m_nCurOrderNo] = TRUE;
				}
				g_SettingInfo.SaveGameData();
			}
			else
				g_SettingInfo.AddGameOverCharacter(GetCharacterInfo()->szName);
		}

		m_nChangeStatus = e_CCS_Select;
		_SleepEngine(1000);
	}
	break;
	case e_CCS_Select:
	{
		g_bReturnMainCharcTime = FALSE;

		BOOL bAllOver = FALSE;
		XMsg(L"[CHANGE] Try to Select Unover Character");
		if (SelectUnOverCharacter(bAllOver))
		{
			XMsg(L"[CHANGE] Unover Character Selected");
			m_nChangeStatus = e_CCS_Change;
		}

		if (bAllOver == TRUE)
		{
			_SendLog(L"<<<< 角色跑完 >>>>(%d/%d)", g_Character.m_nLobbyCharacCnt, g_SettingInfo.GetMajor()->dwChangeCharacterRange);
			if (g_nUseRotateMode != 0)
			{
				PRotAccData pAccData = g_SettingInfo.GetRotateAccountData(g_wszCurAccountName);
				if (pAccData)
				{
					pAccData->qwAutoExpireTime = 0;
					pAccData->nLastConCharacIdx = 0;
					pAccData->bEndAccount = TRUE;
				}
				g_SettingInfo.SaveGameData();
				g_ComUIManager.SendDStringPacket(e_SO_UI_ExitGame_OfflineHunt, g_Character.m_nCurOrderNo, g_wszCurAccountName);
				_SendLog(L"倫號跑完[%s]", g_wszCurAccountName);
				break;
			}


			if (g_Character.m_nLobbyCharacCnt < 7 && g_SettingInfo.GetMajor()->dwChangeCharacterRange > g_Character.m_nLobbyCharacCnt)
			{
				_SendLog(L"【移動到創建角色(%d/%d)】", g_Character.m_nLobbyCharacCnt, g_SettingInfo.GetMajor()->dwChangeCharacterRange);
				m_nChangeStatus = e_CCS_Logout;
				break;
			}

			if (g_SettingInfo.GetSchedule()->bDisconnectAfterFinish || g_bUseKeepEmul)
			{
				if (g_SettingInfo.GetSchedule()->dwReconnectTime == 0)
					g_SettingInfo.GetSchedule()->dwReconnectTime = 5;
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_ExitGame_No_AutoHunt_Time, g_SettingInfo.GetSchedule()->dwReconnectTime);
				m_nChangeStatus = e_CCS_None;
				break;
			}
			else
			{
				m_nChangeStatus = e_CCS_Close;
			}
		}

		_SleepEngine(2000);
	}
	break;
	case e_CCS_Logout:
	{
		XMsg(L"[CHANGE] Go to Lobby Screen");
		GotoLobbyScreen();
		g_bLoginedToGame = FALSE;
		m_nChangeStatus = e_CCS_None;
		_SleepEngine(7000);
		g_AutoLogin.SleepLogin(7000);
		g_AutoLogin.SetCharacSelectSatus();
	}
	break;
	case e_CCS_Change:
	{
		if (GetCharacterChangePopup())
		{
			XMsg(L"[CHANGE] Change Character");
			ChangeCharacter();
			_SleepEngine(10000);
		}
		else
		{
			g_AutoLogin.InitNewCharacter();
			XMsg(L"[CHANGE] Finished");
			m_nChangeStatus = e_CCS_None;
		}
	}
	break;
	case e_CCS_Close:
	{
		if (GetCharacterChangePopup())
		{
			XMsg(L"[CHANGE] Close Character Change");
			CloseCharacterChangePopup();
			_SleepEngine(2000);
		}
		else
			m_nChangeStatus = e_CCS_None;
	}
	break;
	}

	return Proc_Return;
}

void CCharacter::StartChangeCharacter()
{
	m_nChangeStatus = e_CCS_Open;
}



TCHAR g_aryCharacterJobString[e_JobType_Num][MEDIUM_STRING_LEN] =
{
	_T("无"),
	_T("黑騎士"),	// e_JobType_DarkKnight
	_T("箭神"),		// e_JobType_BowMaster
	_T("夜使者"),	// e_JobType_NightLord
	_T("主教"),		// e_JobType_Bishop
	_T("槍神"),		// e_JobType_Corsair
	_T("聖魂劍士"),	// e_JobType_DawnWarrior
	_T("破風使者"),	// e_JobType_WindArcher
	_T("暗夜行者"),	// e_JobType_NightWalker
	_T("烈焰巫師"),	// e_JobType_BlazeWizard
	_T("閃雷悍將"),	// e_JobType_ThunderBreaker
	_T("狂狼勇士"),	// e_JobType_Aran
	_T("精靈遊俠"),	// e_JobType_Mercedes
	_T("龍魔導士"),	// e_JobType_Evan
	_T("夜光"),		// e_JobType_Luminous
	_T("英雄"),		// e_JobType_Hero
	_T("神射手"),	// e_JobType_Marksman
	_T("暗影神偷"),	// e_JobType_Shadower
	_T("聖騎士"),	// e_JobType_Paladin
	_T("大魔導士(冰,雷)"),	// e_JobType_ArchMage
	_T("拳霸"),		// e_JobType_buccaneer
	_T("幻影俠盜"),	// e_JobType_Phantom
	_T("隱月"),		// e_JobType_EunWol
	_T("炼狱巫师"),	// e_JobType_BattleMage
	_T("機甲戰神"),	// e_JobType_Mechanic
	_T("狂豹獵人"),	// e_JobType_WildHunter
	_T("大魔导士(火,毒)"),	// e_JobType_ArchMage_Fire
	_T("惡魔殺手"),	// e_JobType_DemonSlayer
	_T("惡魔復仇者"),	// e_JobType_DemonAvenger
	_T("傑諾"),		// e_JobType_Xenon
	_T("重砲指揮官"),		// e_JobType_Cannoneer
	_T("凱撒"),		// e_JobType_Kaiser
	_T("天使破壞者"), // e_JobType_AngelicBuster
	_T("開拓者"),		// e_JobType_PathFinder
	_T("影武者"),		// e_JobType_DualBlade
	_T("凱內西斯"),		// e_JobType_Kinesis
	_T("爆拳槍神"),		// e_JobType_Blaster
	_T("亞克"),		// e_JobType_Ark
	_T("施亞"),		// e_JobType_SiaAstelle
	_T("虎影"),		// e_JobType_Hoyoung
	_T("陰陽師"),		// e_JobType_Kanna
	_T("劍豪"),		// e_JobType_Hayato
	_T("琳恩"),		// e_JobType_Kanna
	_T("葉裡"),		// e_JobType_Kanna
	_T("艾伊爾"),		// e_JobType_Lel
	_T("凱殷"),		// e_JobType_Kain
};

DWORD GetJobFromString(WCHAR* wszJobString)
{
	DWORD dwJob = 1;
	for (int i = 1; i < e_JobType_Num; i++)
	{
		if (wcscmp(g_aryCharacterJobString[i], wszJobString) == 0)
		{
			if (i == 38)
				dwJob = e_JobType_SiaAstelle;
			else if (i == 39)
				dwJob = e_JobType_Hoyoung;
			else if (i == 40)
				dwJob = e_JobType_Kanna;
			else if (i == 41)
				dwJob = e_JobType_Hayato;
			else if (i == 42)
				dwJob = e_JobType_Lynn;
			else if (i == 43)
				dwJob = e_JobType_Erel;
			else if (i == 44)
				dwJob = e_JobType_Lel;
			else if (i == 45)
				dwJob = e_JobType_Kain;
			else
				dwJob = i;
		}
	}

	return dwJob;
}

void CCharacter::RefreshCharacterExSlot(BOOL bPrint/*=FALSE*/)
{
	m_nLobbyCharacCnt = 0;
	memset(m_aryLobbyCharacData, 0, sizeof(m_aryLobbyCharacData));
	UINT_PTR qwCtrl = GetCharacterChangePopup();
	if (qwCtrl)
	{
		UINT_PTR qwList = __QWORD(qwCtrl + OFFSET_CHANGEPOPUP_LIST);
		if (qwList)
		{
			int nCount = List_Get_Count(qwList);
			m_nLobbyCharacCnt = nCount;
			for (int i = 0; i < nCount; i++)
			{
				UINT_PTR qwItem = List_Get_Item(qwList, i);
				if (qwItem)
				{
					_CUIText_GetText(__QWORD(qwItem + 0x48), m_aryLobbyCharacData[i].wszName);
					if (wcscmp(m_aryLobbyCharacData[i].wszName, m_stCharacInfo.szName) == 0)
					{
						m_nCurOrderNo = i;
						if (bPrint)
							XMsg(L"Cur Character OrderNo:%d", m_nCurOrderNo);
					}
					WCHAR wszJobStr[MAX_STRING_LEN] = { 0, };
					_CUIText_GetText(__QWORD(qwItem + 0x40), wszJobStr);
					WCHAR wszLevelStr[MAX_STRING_LEN] = { 0, };
					_CUIText_GetText(__QWORD(qwItem + 0x50), wszLevelStr);

					m_aryLobbyCharacData[i].nLevel = wcstoul((WCHAR*)wszLevelStr + 3, NULL, 10);
					m_aryLobbyCharacData[i].dwJob = GetJobFromString(wszJobStr);
					if(bPrint)
						XMsg(L"Character(%d)->Name:%s,Level:%d,Job:%d", i, m_aryLobbyCharacData[i].wszName, m_aryLobbyCharacData[i].nLevel, m_aryLobbyCharacData[i].dwJob);
				}
			}
		}
	}
}