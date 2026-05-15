#pragma once
#include "../../common/define.h"

#define LD_STR_DUTY_HUNT_TYPE	L"KillMonster"

typedef struct _stDutyInfo
{
	UINT_PTR dwPtr;
	DWORD dwId;
	UINT_PTR dwFlyweight;
	DWORD dwTarget;
	DWORD dwProcess;
	DWORD bEventReceived;
	WCHAR szType[MEDIUM_STRING_LEN];	// "KillMonster"이면 사냥을 요구하는 임무이다.
	WCHAR szEnTargetMapName[LONG_STRING_LEN];
} DutyInfo, *PDutyInfo;

class CDuty
{
public:
	CDuty();
	~CDuty();

public:
	UINT_PTR GetUserDuty();
	void RefreshDutyInfo(BOOL bPrint);
	void RefreshDailyDuty(BOOL bPrint);
	void RefreshDailyContent(BOOL bPrint);
	void RefreshWeeklyContent(BOOL bPrint);
	void RefreshArchieveDuty(BOOL bPrint);
	void RefreshDailyHunt(BOOL bPrint);
	void RefreshEventDuty(BOOL bPrint);
	void RefreshActiveWeeklyMission(BOOL bPrint);
	void RefreshFootStepDuty(BOOL bPrint);
	void RefreshIceAndBurnMissionDuty(BOOL bPrint);
	void RefreshBoostDuty(BOOL bPrint);

	DutyInfo* GetRecvDutyInfo();
	void GetDutyItemInfo(UINT_PTR dwPtr, UINT_PTR& dwFlyweight, DWORD& dwTarget, DWORD& dwProcess, WCHAR* szType);
	DutyInfo* GetRecvDailyDuty();
	DutyInfo* GetRecvDailyContent();
	DutyInfo* GetRecvWeeklyDuty();
	DutyInfo* GetRecvWeeklyActiveMission();
	DutyInfo* GetRecvArchieveDuty();
	BOOL IsExistDailyHuntProcess();
	DutyInfo* GetRecvDailyHunt();
	DutyInfo* GetRecvBoostDuty();
	PDutyInfo GetRecvEventDuty();

	PDutyInfo GetCollectEquipWeeklyDuty(WCHAR* wszWeeklyDutyType);

	UINT_PTR ReceiveDuty(DutyInfo* pDutyInfo);
	UINT_PTR ReceiveBuyDuty(DutyInfo* pDutyInfo);
	UINT_PTR ReceiveEventDuty(DutyInfo* pDutyInfo);
	void SendEventDuty(DWORD dwDutyID);
	BOOL CheckEventReward();

	int GetRecvableEventRewardCnt();
	BOOL IsDailyHuntDuty(DutyInfo* pDutyInfo);
	BOOL IsExistDailyHunt();
	DutyInfo* FindDailyHunt();
	BOOL IsFinishCurDailyHunt();
	UINT_PTR GotoDailyDutyHuntArea(DWORD dwDutyId);
	void InitDutyHuntStatus();

	UINT_PTR GetMapleAdventureField();
	void OpenMapleAdventurePopup();
	void CloseMapleAdventurePopup();
	BOOL IsMapleAdventureEnabled();
	BOOL IsMapleAdventureVisible();
	DWORD GetMapleAdventureWaitPoint();
	DWORD GetMapleAdventurePoint();
	void RefreshMapleAdventureData();
	void CalcMapleAdventurePoint();
	void RecvAllMapleAdventureReward();

	int GetCompletedFootStepMissionCount();

	BOOL IsIceAndBurnMissionDuty(DWORD dwDutyID);
	int GetCompletedIceAndBurnMissionCount();
	void OpenBoostDutyMission();
	void CloseBoostDutyMission();
	BOOL IsBoostDutyMissionOpened();
	BOOL IsMeBoostDutyCharac();
	UINT_PTR GetBoostDutyMission();
	void OpenBoostDutySelectPopup();
	UINT_PTR GetBoostDutySelectPopup();
	void SelectBoostDutyCharac();
	BOOL IsBoostDutyMissionAvailable();
	BOOL IsBoostDutyRecvAvailable();
	BOOL RecvBoostDutyChapterReward();
	BOOL IsHasNewAttendance();
	void SelectAttendanceTab();
	BOOL ConfirmRewardItemResultPopup();
	BOOL GetBonusReward();
private:
	int		m_dwDailyDutyCount;
	DutyInfo	m_aryDailyDutyInfo[MAX_DUTY_COUNT];
	int		m_dwDailyContentCount;
	DutyInfo	m_aryDailyContentInfo[MAX_DUTY_COUNT];
	int		m_dwWeeklyDutyCount;
	DutyInfo	m_aryWeeklyDutyInfo[MAX_DUTY_COUNT];
	int		m_dwWeeklyActiveMissionCount;
	DutyInfo	m_aryWeeklyActiveMissionInfo[MAX_DUTY_COUNT];
	int		m_dwArchieveDutyCount;
	DutyInfo	m_aryArchieveDutyInfo[MAX_DUTY_COUNT];
	int		m_dwDailyHuntCount;
	DutyInfo	m_aryDailyHuntInfo[MAX_DUTY_COUNT];
	int		m_dwEventDutyCount;
	DutyInfo	m_aryEventDutyInfo[MAX_DUTY_COUNT];
	int		m_dwFootStepDutyCount;
	DutyInfo	m_aryFootStepDutyInfo[MAX_DUTY_COUNT];
	int		m_dwIceAndBurnMissionCount;
	DutyInfo	m_aryIceAndBurnMissionDutyInfo[MAX_DUTY_COUNT];
	int		m_dwBoostDutyCount;
	DutyInfo	m_aryBoostDutyInfo[MAX_DUTY_COUNT];

	DWORD		m_dwCurDailyHuntIndex;
	DWORD		m_dwCurDailyHuntId;
};

extern CDuty g_Duty;
