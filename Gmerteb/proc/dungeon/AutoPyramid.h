#pragma once

#include "../../../common/define.h"

enum E_Net_Pyramid_Status
{
	ENPS_Decide,
	ENPS_OpenDungeon,
	ENPS_EnterWaitRoom,
	ENPS_EnterDungeon,
	ENPS_Finish,
	ENPS_Close
};

class CAutoPyramid
{
public:
	CAutoPyramid();
	~CAutoPyramid();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwPyramidCount);
	BOOL OnProc();

private:
	E_Net_Pyramid_Status m_nStatus;
	DWORD m_dwEnterCount;
	BOOL m_bEnterDungeon;
};

extern CAutoPyramid g_AutoPyramid;