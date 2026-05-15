#pragma once

#include "../../../common/define.h"

enum E_DimensionInvade_Status
{
	EDIS_Decide,
	EDIS_MultiUseTicket,
	EDIS_Finish,
};

class CAutoDimension
{
public:
	CAutoDimension();
	~CAutoDimension();

public:
	void InitStatus();
	BOOL IsEnterable(DWORD dwDimensionCount);

	void SetEnteredDungeon(int nCount);
	BOOL OnProc();

private:
	E_DimensionInvade_Status m_nStatus;
	DWORD m_dwEnterCount;
};

extern CAutoDimension g_AutoDimension;