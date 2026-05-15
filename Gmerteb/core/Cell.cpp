#include "stdafx.h"
#include "GameActor.h"
#include "general.h"
#include <inttypes.h>
#include <math.h>
#include "../../common/define.h"
#include "Cell.h"

Cell_Type Cell::get_Type() // Cell_get_Type_m1239116936
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell_Type)__DWORD(dwThis + 0x10);
}

short Cell::get_CellX() // Cell_get_CellX_m417725509
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __WORD(dwThis + 0x14);
}

short Cell::get_CellY() // Cell_get_CellY_m417725510
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __WORD(dwThis + 0x16);
}

short Cell::get_Offset() // Cell_get_Offset_m1742436519
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __WORD(dwThis + 0x18);
}

DWORD Cell::get_Terrain() // Cell_get_Terrain_m2162483960
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __DWORD(dwThis + 0x20);
}

int Cell::get_X() // Cell_get_X_m3080265579
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __DWORD(dwThis + 0x2C);
}

int Cell::get_Y() // Cell_get_Y_m3080265580
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return __DWORD(dwThis + 0x30);
}

Cell* Cell::get_Up() // Cell_get_Up_m920254977
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)__QWORD(dwThis + 0x38);
}

Cell* Cell::get_Down() // Cell_get_Down_m432482679
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)__QWORD(dwThis + 0x40);
}

Cell* Cell::get_Prev() // Cell_get_Prev_m1680241938
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)__QWORD(dwThis + 0x48);
}

Cell* Cell::get_Next() // Cell_get_Next_m300013211
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)__QWORD(dwThis + 0x50);
}

bool Cell::get_DownJump() // Cell_get_DownJump_m325029525
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (bool)__BYTE(dwThis + 0x58);
}

Cell* Cell::GetPrevCell(int moveCount) // Cell_GetPrevCell_m537078130
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CELL_PREV_CELL), dwThis, moveCount);
}

Cell* Cell::GetNextCell(int moveCount) // Cell_GetNextCell_m3623321913
{
	UINT_PTR dwThis = (UINT_PTR)this;
	return (Cell*)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CELL_NEXT_CELL), dwThis, moveCount);
}

BOOL Cell::CanMove(Cell* toCell)//PathFinding_CanMove_m4267199541
{
	if (!toCell) return FALSE;
	UINT_PTR dwThis = (UINT_PTR)this;
	return (BOOL)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CELL_CAN_MOVE), dwThis, (UINT_PTR)toCell);
}

Node* Cell::FindPath(Cell* toCell)
{
	if (!toCell) return NULL;
	UINT_PTR dwThis = (UINT_PTR)this;
	Node* pNode = (Node*)CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CELL_FIND_PATH), dwThis, (UINT_PTR)toCell);
	return pNode;
}

Cell* Cell::GetCellByPos(int nX, int nY)
{
	float x = (float)nX;
	float y = (float)nY;
	return (Cell*)CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CELL_BY_POS), (UINT_PTR)this, __QWORD(&x), __QWORD(&y));
}

void Cell::PrintInfo(const char* szDesc)
{
	if (szDesc) XMsg(L"=================%s===================", szDesc);
	XMsg(L"CellX=[%d], CellY=[%d], Offset=[%d], X=[%d], Y=[%d]",
		(int)this->get_CellX(),
		(int)this->get_CellY(),
		(int)this->get_Offset(),
		this->get_X(),
		this->get_Y()
	);
}

Cell* Cell::Up()
{
	int x = this->get_CellX();
	int y = this->get_CellY();
	return GetCellByIndex(x, y + 1);
}

Cell* Cell::Down()
{
	int x = this->get_CellX();
	int y = this->get_CellY();
	if (y < 1) return NULL;
	return GetCellByIndex(x, y - 1);
}

Cell* Cell::Left()
{
	int x = this->get_CellX();
	int y = this->get_CellY();
	if (x < 1) return NULL;
	return GetCellByIndex(x - 1, y);
}

Cell* Cell::Right()
{
	int x = this->get_CellX();
	int y = this->get_CellY();
	return GetCellByIndex(x + 1, y);
}

BOOL Cell::IsUnderLadder()
{
	BOOL bRet = FALSE;
	if (!IsLand()) return FALSE;

	int x = this->get_CellX();
	int y = this->get_CellY();
	for (int i = 1 ; i < 6 ; i++)
	{
		int yy = y + i;
		if (yy >= LD_MAX_MAP_HEIGHT) break;
		Cell* pCell = GetCellByIndex(x, yy);
		if (!pCell) continue;
		if (pCell->IsLadder())
		{
			bRet = TRUE;
			break;
		}
	}
	return bRet;
}


Cell* Cell::GetCellByIndex(int cellX, int cellY)
{
	int nX = cellX * 16;
	int nY = cellY * 16;
	return GetCellByPos(nX, nY);
}

BOOL Cell::IsNeedLeftJump()
{
	Cell* pLeft = this->Left();
	if (!pLeft) return FALSE;
	if (!pLeft->IsBlocked()) return FALSE;
	int x = pLeft->get_CellX();
	int y = pLeft->get_CellY();
	for (int i = 1; i < 5; i++)
	{
		Cell* pCheck = GetCellByIndex(x, y + i);
		if (!pCheck) return FALSE;
		if (pCheck->IsLand()) return TRUE;
	}
	return FALSE;
}

BOOL Cell::IsNeedRightJump()
{
	Cell* pRight = this->Right();
	if (!pRight) return FALSE;
	if (pRight->IsBlocked()) return FALSE;
	int x = pRight->get_CellX();
	int y = pRight->get_CellY();
	for (int i = 1; i < 5; i++)
	{
		Cell* pCheck = GetCellByIndex(x, y + i);
		if (!pCheck) return FALSE;
		if (pCheck->IsLand()) return TRUE;
	}
	return FALSE;
}

BOOL Cell::IsBlockLeft()
{
	Cell* pLeft = this->Left();
	if (!pLeft) return FALSE;
	if (pLeft->IsBlocked()) return TRUE;
	return FALSE;
}

BOOL Cell::IsBlockRight()
{
	Cell* pRight = this->Right();
	if (!pRight) return FALSE;
	if (pRight->IsBlocked()) return TRUE;
	return FALSE;
}

BOOL Cell::IsEmptyLeft()
{
	Cell* pLeft = this->Left();
	if (!pLeft) return TRUE;
	return FALSE;
}

BOOL Cell::IsEmptyRight()
{
	Cell* pRight = this->Right();
	if (!pRight) return TRUE;
	return FALSE;
}

_stLandSegment Cell::GetLandSegment()
{
	int x = this->get_CellX();
	int y = this->get_CellY();
	_stLandSegment stSegment;
	stSegment.Init();
	BOOL bSetLeft = FALSE;
	BOOL bSetRight = FALSE;
	for (int i = 1; i < LD_MAX_MAP_WIDTH; i++)
	{
		int nLeft = x - i;
		if (nLeft < 1) break;
		Cell* pCell = GetCellByIndex(nLeft, y);
		if (!pCell || !pCell->IsLand())
		{
			stSegment.nStartX = nLeft + 1;
			bSetLeft = TRUE;
			break;
		}
	}
	for (int i = 1; i < LD_MAX_MAP_WIDTH; i++)
	{
		int nRight = x + i;
		if (nRight >= LD_MAX_MAP_WIDTH) break;
		Cell* pCell = GetCellByIndex(nRight, y);
		if (!pCell || !pCell->IsLand())
		{
			stSegment.nEndX = nRight - 1;
			bSetRight = TRUE;
			break;
		}
	}
	stSegment.nSize = stSegment.nEndX - stSegment.nStartX + 1;
	stSegment.nY = y;
	return stSegment;
}

BOOL Cell::IsDownJumpable()
{
	return this->get_DownJump();
}

BOOL Cell::IsSlope()
{
	if (IsLadder()) return FALSE;
	_stLandSegment stSection = this->GetLandSegment();
	if (stSection.IsInvalid()) return FALSE;
	if (stSection.nSize > 0 && stSection.nSize < 4) return TRUE;
	return FALSE;
}

BOOL Cell::IsLand()
{
	return this->get_Type() == Cell_Land;
}

BOOL Cell::IsLadder()
{
	return this->get_Type() == Cell_Vertical;
}

BOOL Cell::IsBlocked()
{
	return this->get_Type() == Cell_Block;
}

GamePos Cell::GetCellIndex()
{
	GamePos pos;
	pos.x = get_CellX();
	pos.y = get_CellY();
	return pos;
}

BOOL Cell::IsUpJumpable()
{
	Cell* pUpCell = this->get_Up();
	if (!pUpCell) return FALSE;
	if (pUpCell->get_CellY() - this->get_CellY() < 6) return TRUE;
	return FALSE;
}

CharacDirection Cell::GetLineDirection(Cell* toCell)
{
	if (!toCell) return e_Direct_None;
	_stGamePos curPos = this->GetCellIndex();
	_stGamePos toPos = toCell->GetCellIndex();
	if (curPos.IsInvalid() || toPos.IsInvalid()) return e_Direct_None;
	if (curPos.x == toPos.x) return e_Direct_None;
	if (curPos.x < toPos.x) return e_Direct_Right;
	else return e_Direct_Left;
}

Cell* Cell::GetNearLadderCell()
{
	if (IsUnderLadder()) return this;
	int x = this->get_CellX();
	int y = this->get_CellY();
	for (int i = 1; i < LD_MAX_MAP_WIDTH; i++)
	{
		int nLeft = x - i;
		if (nLeft < 1) break;
		Cell* pCell = GetCellByIndex(nLeft, y);
		if (!pCell || !pCell->IsLand())
		{
			break;
		}
		if (pCell->IsUnderLadder())
		{
			return pCell;
		}
	}
	for (int i = 1; i < LD_MAX_MAP_WIDTH; i++)
	{
		int nRight = x + i;
		if (nRight >= LD_MAX_MAP_WIDTH) break;
		Cell* pCell = GetCellByIndex(nRight, y);
		if (!pCell || !pCell->IsLand())
		{
			break;
		}
		if (pCell->IsUnderLadder())
		{
			return pCell;
		}
	}
	return NULL;
}

BOOL Cell::IsNeedLeftJumpLast()
{
	_stLandSegment stSegment = GetLandSegment();
	if (stSegment.IsInvalid())
	{
		return FALSE;
	}
	int y = get_CellY();
	Cell* pLeft = GetCellByIndex(stSegment.nStartX, y);
	if (pLeft)
	{
		if (pLeft->IsNeedLeftJump()) return TRUE;
	}
	return FALSE;
}

BOOL Cell::IsNeedRightJumpLast()
{
	_stLandSegment stSegment = GetLandSegment();
	if (stSegment.IsInvalid())
	{
		return FALSE;
	}
	int y = get_CellY();
	Cell* pRight = GetCellByIndex(stSegment.nEndX, y);
	if (pRight)
	{
		if (pRight->IsNeedRightJump()) return TRUE;
	}
	return FALSE;
}

int Cell::GetDistance(Cell* pToCell)
{
	int nResult = 100000;
	if (!pToCell) return nResult;
	_stGamePos curPos = this->GetCellIndex();
	_stGamePos pos = pToCell->GetCellIndex();
	if (pos.IsInvalid() || curPos.IsInvalid()) return nResult;
	return (int)sqrt((pos.x - curPos.x) * (pos.x - curPos.x) + (pos.y - curPos.y) * (pos.y - curPos.y));
}

