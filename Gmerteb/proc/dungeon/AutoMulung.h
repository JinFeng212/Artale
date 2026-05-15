#pragma once

#include "../../../common/define.h"

enum E_MulungDojo_Status
{
	EMDDS_Decide,
	EMDDS_OpenDungeon,
	EMDDS_EnterDungeon,
	EMDDS_Close,
	EMDDS_Exit,
};

class CAutoMulung
{
public:
	CAutoMulung();
	~CAutoMulung();

public:
	void InitStatus(BOOL bInitCount);
	void SetEnterCount(DWORD dwCount);
	BOOL IsEnterable(DWORD dwMulungCount);
	BOOL OnProc();

private:
	E_MulungDojo_Status	m_nStatus;
	DWORD m_dwEnterCount;
};

extern CAutoMulung g_AutoMulung;