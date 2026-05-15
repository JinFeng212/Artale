#pragma once

#include "../../../common/define.h"

enum E_GuildLadder_Status
{
	EGLS_Decide,
	EGLS_Open,
	EGLS_Join,
	EGLS_SelAllList,
	EGLS_QuickJoin,
	EGLS_ConfirmJoin,
	EGLS_Finish,
};

class CAutoGuild
{
public:
	CAutoGuild();
	~CAutoGuild();

public:
	void InitStatus();
	BOOL OnProc();
	BOOL IsEnterable() { return m_bEnterDungeon == FALSE; }
	BOOL IsTimeAvailable();
	void SetEnterable(BOOL bEntered) { m_bEnterDungeon = bEntered; }
private:
	BOOL m_bEnterDungeon;
	BOOL m_bTryedOnceEnterGuild;
	E_GuildLadder_Status m_nStatus;
	int m_nJoinTryCount;
};

extern CAutoGuild g_AutoGuild;