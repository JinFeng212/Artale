#pragma once

#include "../../common/define.h"
#include "../core/Duty.h"

enum E_AUTO_DUTY_STATUS
{
	e_AutoDuty_Init,
	e_AutoDuty_Move,
	e_AutoDuty_CheckArrive,
	e_AutoDuty_Hunt,
	e_AutoDuty_Num,
};

enum E_MAPLE_ADVENTURE_STATUS
{
	EMAS_Wait,
	EMAS_Watch,
	EMAS_OpenMenu,
	EMAS_CloseMenu,
	EMAS_Open,
	EMAS_Calc,
	EMAS_RecvAll,
	EMAS_Close
};

enum E_MAIL_RECV_STATUS
{
	EMRS_Watch,
	EMRS_Open,
	EMRS_Accept_Account,
	EMRS_ChangeTab,
	EMRS_Accept_User,
	EMRS_ChangeTab2,
	EMRS_Accept_Share,
	EMRS_Finish
};

enum E_EVENT_FREE_PASS
{
	EEFP_None,
	EEFP_Check,
	EEFP_OpenUI,
	EEFP_FreePass,
	EEFP_Close
};

enum E_GUILD_ATTEND_STATUS
{
	EGAS_None,
	EGAS_Check,
	EGAS_OpenMenu,
	EGAS_Join,
	EGAS_SelAllList,
	EGAS_QuickJoin,
	EGAS_ConfirmJoin,
	EGAS_Open,
	EGAS_Attend,
	EGAS_OpenContent,
	EGAS_CheckPopup,
	EGAS_Finish
};

enum E_ATTENDANCE_STATUS
{
	EAST_None,
	EAST_Open,
	EAST_GetReward,
	EAST_Close
};

class CAutoDuty
{
public:
	CAutoDuty();
	~CAutoDuty();

public:
	void InitStatus();
	BOOL IsExistHunt();
	BOOL IsArrivedInDailyHuntArea();
	BOOL OnProc();

	BOOL OnMapleAdventureProc();
	void StartMapleAdventureProc();
	DWORD GetCurMapleAdventurePoint() { return m_dwCurMapleAdventurePoint; }
	BOOL OnAcceptMailProc();
	BOOL OnEventFreePassProc();
	void StartGuildAttendance();
	BOOL IsAttendingGuild();
	BOOL GuidAttendanceProc();
	BOOL OnAttendanceProc();
private:
	E_AUTO_DUTY_STATUS m_nStatus;
	DutyInfo*	m_pCurDuty;

	E_MAPLE_ADVENTURE_STATUS m_nMapleAdventureStatus;
	DWORD	m_dwCurMapleAdventurePoint;

	E_MAIL_RECV_STATUS m_nMailAcceptStatus;
	DWORD	m_dwWaitTimeBe4Adventure;

	E_EVENT_FREE_PASS m_nFreePassStatus;
	QWORD m_dwCheckAdventureTime;

	E_GUILD_ATTEND_STATUS m_nGuildAttendStatus;
	int					m_nAgitIndex;

	E_ATTENDANCE_STATUS m_nAttendanceStatus;
};

extern CAutoDuty g_AutoDuty;