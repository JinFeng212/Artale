#pragma once
#include "../../common/define.h"

class CSchedule
{
public:
	CSchedule();
	~CSchedule();

public:
	BOOL IsDepositMoneyNeeded(__int64& qwMoneyToDeposit, __int64& qwBonusToDeposit);
	BOOL IsStartableHunt(E_HuntArea nHuntArea);
	BOOL IsFinishHuntArea(E_HuntArea nHuntArea);
	E_HuntStatus GetHuntStatus(BOOL bCheckLevelArea = FALSE);

};

extern CSchedule g_Schedule;
