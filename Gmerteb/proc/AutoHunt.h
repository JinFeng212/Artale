#pragma once
#include "../../common/define.h"
#include "../core/Cell.h"

enum E_AutoHuntStatus
{
	e_AutoHuntStatus_None,
	e_AutoHuntStatus_Init,
	e_AutoHuntStatus_LineHunt,
	e_AutoHuntStatus_MovePosition,
	e_AutoHuntStatus_Move,
	e_AutoHuntStatus_ToLadder,
	e_AutoHuntStatus_Climb,
	e_AutoHuntStatus_Drop,
};

enum E_HuntType
{
	e_HuntType_None,
	e_HuntType_Free,
	e_HuntType_Paid,
	e_HuntType_Self,
	e_HuntType_Mix,
	e_HuntType_Convert,
	e_HuntType_Circle,
};

class CAutoHunt
{
public:
	CAutoHunt();
	~CAutoHunt();

public:
	void Start(E_HuntType eHuntType, BOOL bTelNoChange = FALSE);
	void Stop(BOOL bNoStopGameAuto = FALSE);
	BOOL IsStart();

	BOOL OnProc();
	BOOL OnFreeHuntProc();
	BOOL OnPaidHuntProc();
	BOOL OnSelfHuntProc();
	BOOL OnPickItemProc();
	BOOL OnConvertHuntProc();
	BOOL OnMixHuntProc();

	BOOL OnEpisodeDungeonHuntProc();
	Cell* GetNearMonsterLineCell(Cell* pCurCell = NULL);
	int GetLineDistance(Cell* pToCell);
private:
	Cell* GetNearMonsterCell(UINT_PTR& dwWalker, Cell* pCurCell = NULL);
	void MoveUp(BOOL bDown = FALSE);
	BOOL ControlMove(Cell* pFrom, Cell* pTo);
	void SleepAutoHunt(DWORD dwDelay);
	BOOL OnSelfMagicalTeleportHunt();

	Cell* GetNextCellToMove(Node** pNode);
private:
	BOOL				m_bStart;
	BOOL				m_bLeaveHere;
	E_AutoHuntStatus	m_eStatus;
	E_AutoHuntStatus	m_ePrevStatus;

	E_HuntType			m_eHuntType;
	Cell*				m_pNextCell;
	Cell*				m_pPrevCell;
	Node*				m_pCurNode;
	UINT_PTR				m_dwDelayTime;

	UINT_PTR			m_dwStartHuntTime;
	UINT_PTR			m_dwGameAutoTime;

	UINT_PTR			m_dwMagicTeleportDelayTime;
	DWORD				m_dwMagicTeleportInterval;
	Cell				*m_pTargetCell;
};

extern CAutoHunt g_AutoHunt;

