#pragma once

#include "../../../common/define.h"

enum E_EvolvingSystem_Status
{
	EESS_Decide,
	EESS_OpenDungeon,
	EESS_EnterDungeon,
	EESS_Close,
	EESS_Exit,
};

class CAutoEvolving
{
public:
	CAutoEvolving();
	~CAutoEvolving();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwEvolvingCount);
	BOOL OnProc();

private:
	E_EvolvingSystem_Status	m_nStatus;
	DWORD m_dwEnterCount;
};

extern CAutoEvolving g_AutoEvolving;