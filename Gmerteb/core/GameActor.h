#pragma once
#include "../../common/define.h"
#include "../../common/struct.h"
#include "Cell.h"


enum Object_Type
{
	OT_User = 0,
	OT_Monster = 1,
	OT_Stuff = 2,
	OT_NPC = 3,
	OT_Pet = 4,
	OT_Totem = 5,
	OT_Servant = 6,
	OT_LobbyUser = 7,
	OT_MagicDebris = 8,
};

typedef struct _stGameActorInfo
{
	DWORD	dwHandle;
	UINT_PTR	dwIAgent;
	UINT_PTR	dwAgent;
	UINT_PTR	dwProperty;
	UINT_PTR	dwPlayer;
	DWORD	dwType;
	int		nCurHP;
	int		nCurMP;
	DWORD	dwSpeed;
	UINT_PTR	dwCell;
	_stGamePos pos;
	Vector2	WalkerPos;
	UINT_PTR	dwWalker;
	QWORD	dwCharNo;
	WCHAR szName[MEDIUM_STRING_LEN];
	BOOL	bIsStorage;
	Vector2 stStuffSize;
	BOOL IsMonster()
	{
		return dwType == OT_Monster;
	}
	BOOL IsUser()
	{
		return dwType == OT_User;
	}
} GameActorInfo, *PGameActorInfo;

class CGameActor
{
public:
	CGameActor();
	~CGameActor();

public:
	DWORD	RefreshActor(BOOL bPrint);
	int	GetActorCount();
	int	GetNPCCount();
	int	GetMonsterCount();
	int	GetStuffCount();
	int	GetUserCount();
	PGameActorInfo GetGameActorInfo(int nIdx);
	PGameActorInfo GetMonsterInfo(int nIdx);
	PGameActorInfo GetStuffInfo(int nIdx);
	PGameActorInfo GetUserInfo(int nIdx);
	QWORD GetActorCharacNoFromName(WCHAR* wszName);
	BOOL IsInTown();
	Vector2 GetOtherFloorMonsterPos(BOOL bDown = FALSE);
	PGameActorInfo GetTopNPCActorInfo();
	BOOL	IsMonster(UINT_PTR dwIAgent);
	BOOL	IsStuff(UINT_PTR dwIAgent);
	BOOL	IsUser(UINT_PTR dwIAgent);
	BOOL	IsNPC(UINT_PTR dwIAgent);
	UINT_PTR	GetMonsterAgent(UINT_PTR dwIAgent);
	GamePos	GetAgentPos(UINT_PTR dwAgent);
	UINT_PTR GetAgentWalker(UINT_PTR dwAgent);
	Vector2 GetAgentWalkerPos(UINT_PTR dwAgent);
	int GetAroundMonsterCount(Cell* pCurSell, int nDistance);
	void SuckAllMonster();
	PGameActorInfo GetRandomPosition();
	PGameActorInfo GetMonsterCrowdedPosition(BOOL bLeaveHere = FALSE);
	PGameActorInfo GetNearestNPCInfo(BOOL bStorage = FALSE);
private:
	int m_dwActorCount;
	GameActorInfo m_aryActorInfo[MAX_GAME_OBJECT_COUNT];

	int m_dwNPCCount;
	GameActorInfo m_aryNPCInfo[MAX_MAP_NPC_COUNT];
};

extern CGameActor g_GameActor;

