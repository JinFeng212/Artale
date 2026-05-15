#pragma once
#include "../../common/define.h"
#include "../../common/addrpatch.h"
#include "../../common/struct.h"
#include "../func.h"
#include "general.h"

#define LD_MAX_MAP_WIDTH	1024
#define LD_MAX_MAP_HEIGHT	1024

enum Cell_Type // TypeDefIndex: 16971
{
	Cell_Blank = 0,
	Cell_Land = 1,
	Cell_Slope = 2,
	Cell_Vertical = 3,
	Cell_Block = 4,
};

enum CharacDirection
{
	e_Direct_Left = 0,
	e_Direct_Right = 1,
	e_Direct_Vertical = 2,
	e_Direct_None = 3,
};

struct _stLandSegment
{
	int nStartX;
	int nEndX;
	int nSize;
	int nY;
	void Init()
	{
		nSize = 0;
		nStartX = 0;
		nEndX = 0;
		nY = 0;
	}
	BOOL IsInvalid()
	{
		if (!nY && !nSize) return TRUE;
		return FALSE;
	}
};

class Cell;
class Node // TypeDefIndex: 14277
{
public:
	Cell* cell()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return (Cell*)__QWORD(dwThis + 0x10);
	}
	Node* prev()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return (Node*)__QWORD(dwThis + 0x18);
	}
	Node* next()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return (Node*)__QWORD(dwThis + 0x20);
	}
};


class Cell // TypeDefIndex: 16970
{
public:
	Cell_Type	get_Type(); // Cell_get_Type_m1239116936
	short	get_CellX(); // Cell_get_CellX_m417725509
	short	get_CellY(); // Cell_get_CellY_m417725510
	short	get_Offset();// Cell_get_Offset_m1742436519
	DWORD	get_Terrain(); // Cell_get_Terrain_m2162483960
	int		get_X(); // Cell_get_X_m3080265579
	int		get_Y(); // Cell_get_Y_m3080265580
	Cell*	get_Up(); // Cell_get_Up_m920254977
	Cell*	get_Down(); // Cell_get_Down_m432482679
	Cell*	get_Prev(); // Cell_get_Prev_m1680241938
	Cell*	get_Next(); // Cell_get_Next_m300013211
	bool	get_DownJump(); // Cell_get_DownJump_m325029525
	Cell*	GetPrevCell(int moveCount); // Cell_GetPrevCell_m537078130
	Cell*	GetNextCell(int moveCount); // Cell_GetNextCell_m3623321913

	BOOL	CanMove(Cell* toCell);//PathFinding_CanMove_m4267199541
	Node*	FindPath(Cell* toCell);//PathFinding_Find_m971829980
	Cell* GetCellByPos(int nX, int nY);
	Cell* GetCellByIndex(int cellX, int cellY);

	void	PrintInfo(const char* szDesc);

	Cell*	Up();
	Cell*	Down();
	Cell*	Left();
	Cell*	Right();
	BOOL	IsUnderLadder();
	BOOL	IsUpJumpable();
	BOOL	IsDownJumpable();
	BOOL	IsNeedLeftJump();
	BOOL	IsNeedRightJump();
	BOOL	IsBlockLeft();
	BOOL	IsBlockRight();
	BOOL	IsEmptyLeft();
	BOOL	IsEmptyRight();

	BOOL	IsNeedLeftJumpLast();
	BOOL	IsNeedRightJumpLast();

	_stLandSegment GetLandSegment();
	Cell*	GetNearLadderCell();
	BOOL	IsSlope();
	BOOL	IsLand();
	BOOL	IsLadder();
	BOOL	IsBlocked();
	GamePos GetCellIndex();
	CharacDirection GetLineDirection(Cell* toCell);

	int		GetDistance(Cell* pToCell);
};

class Action
{
public:
	UINT_PTR get_Walker()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_WALKER), dwThis);
	}
	bool get_IsDead()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_IS_DEAD), dwThis);
	}
	bool get_BaseDirection()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_BASE_DIRECTION), dwThis);
	}
	bool get_LookDirection()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_LOOK_DIRECTION), dwThis);
	}
	bool get_IsRide()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_IS_RIDE), dwThis);
	}
	bool get_IsFly()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_IS_FLY), dwThis);
	}
	bool get_IsJumping()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_IS_JUMPING), dwThis);
	}
	bool get_IsMove()
	{
		UINT_PTR dwThis = (UINT_PTR)this;
		return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_IS_MOVE), dwThis);
	}
};