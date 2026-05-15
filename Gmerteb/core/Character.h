#pragma once
#include "../../common/define.h"
#include "../../common/struct.h"
#include "Cell.h"

enum E_ChangeCharacter_Status
{
	e_CCS_None,
	e_CCS_Open,
	e_CCS_Select,
	e_CCS_Refresh,
	e_CCS_Change,
	e_CCS_Logout,
	e_CCS_Close,
};

class CCharacter
{
public:
	CCharacter();
	~CCharacter();

	UINT_PTR GetPropertyBattler();
	UINT_PTR GetPlayerExperience();
	UINT_PTR GetPlayerInfo();
	UINT_PTR GetPlayerParty();

	UINT_PTR GetUserResult(UINT_PTR dwBattlerProperty);
	UINT_PTR GetActor(UINT_PTR dwUserProperty);
	UINT_PTR GetMaxHp(UINT_PTR dwUserResult);
	DWORD GetMaxMana(UINT_PTR dwUserResult);
	DWORD GetStarForce(UINT_PTR dwUserResult);
	DWORD GetAraneForce(UINT_PTR dwUserResult);
	DWORD GetActorMana(UINT_PTR dwActor);
	int GetCurLevel();
	int GetCurSkillGrade();
	DWORD GetCurJob();
	E_JobBranch_Type GetJobBranch();
	DWORD GetCharacBattlePoint();
	int GetCharacStarForce();
	_stCharacterInfo* GetCharacterInfo();
	E_CharacterGender GetGender();
	DWORD GetPlayerJob(UINT_PTR qwPlayerInfo);
	DWORD GetCharJob();
	UINT_PTR GetPlayerName(WCHAR* szName);
	DWORD _GetPlayerLevel(UINT_PTR dwPlayerInfo);
	UINT_PTR GetMyCharacterNo();
	QWORD GetCharacNo();
	DWORD GetPlayerLevel();
	BOOL RefreshCharacterInfo(BOOL bPrint = FALSE);
	UINT_PTR GetActionNew();
	int GetCurHpPer();
	int GetCurMpPer();
	UINT_PTR GetCurExperience();
	GamePos GetPosition();
	WCHAR* GetCurName();
	BOOL GetNPACode(WCHAR* szNPACode);

	BOOL GetAccountNpsn(WCHAR* szNPACode);

	CharacDirection GetDirection();
	void TurnLeft();
	BOOL SetDirection(CharacDirection eDirect);

	BOOL IsJumping();

	void GoLeft();
	void GoRight();
	void StopLeftRight(BOOL bRight = FALSE);
	void GoUp();
	void GoDown();
	void StopUpDown();
	void Jump();
	void FallDown();

	BOOL GoToLineCell(Cell* pToCell);
	BOOL GoToForword();

	//BOOL SkipSystemTutorial();

	BOOL IsValidInfo();

	BOOL IsDungeonPartyLeader();
	void PigRideLeave();
	void GetPlayerMemo(char* szMemo);
	BOOL IsPlayerMemoValid();
	void SetPlayerMemo(char* szMemo);
	DWORD GetCharacterHandle();
	DWORD GetCharacterTerrainIndex();
	UINT_PTR GetGuildNo();
	Vector2 GetNearestPortalPos(int nPosY, DWORD& dwWarpIndex);
	void RefreshAccountCharacter(BOOL bPrint = FALSE);
	BOOL OnChangeCharacterProc();
	void StartChangeCharacter();

	void RefreshCharacterExSlot(BOOL bPrint = FALSE);


	int			m_nLobbyCharacCnt;
	CharacLobbyData	m_aryLobbyCharacData[MAX_CHARACTER_SLOT_COUNT];
	int			m_nCurOrderNo;
private:
	_stCharacterInfo m_stCharacInfo;

	BOOL m_bMovingLeft;
	BOOL m_bMovingRight;

	E_ChangeCharacter_Status m_nChangeStatus;

};

extern CCharacter g_Character;
