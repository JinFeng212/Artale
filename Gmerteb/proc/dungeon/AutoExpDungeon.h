#pragma once

#include "../../../common/define.h"

enum E_EXPTIME_DUNGEON_STATUS
{
	EXPDS_Decide,
	EXPDS_OpenMini,
	EXPDS_ClickEnter,
	EXPDS_Hunt,
	EXPDS_Exit,
	EXPDS_Num,
};

class CAutoExpTimeDG
{
public:
	CAutoExpTimeDG();
	~CAutoExpTimeDG();

public:
	void InitStatus(BOOL bInitCount);
	BOOL IsEnterable();
	BOOL OnProc();
private:
	E_EXPTIME_DUNGEON_STATUS	m_nStatus;
	DWORD	m_bExpTimeDGClosed;
};

extern CAutoExpTimeDG g_AutoExpTimeDG;