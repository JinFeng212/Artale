#pragma once
#include "../../common/define.h"

enum E_FOOTSTEP_STATUS
{
	e_FootStep_Wait,
	e_FootStep_Open,
	e_FootStep_RecvAll,
	e_FootStep_RecvFootStep,
	e_FootStep_CloseRewardPopup,
	e_FootStep_Finish
};

class CReward
{
public:
	CReward();
	~CReward();

public:
	BOOL IsExistRestReward();
	BOOL RecvNewRestReward();
	void OpenCombinedDuty(int nTaskType, int nEventType, int nDutyType, int bIsReserve);
	void OpenMapleMPassDuty(BOOL bPlus);
	void CloseCombinedDuty();
	BOOL IsCombinedDutyPopupShow();
	void RecvRestReward(DWORD dwType);

	void SelectCombinedDutyTab(int nTabIndex);
	BOOL IsExistConnectionReward();
	void RecvConnectionReward();
	BOOL IsAllMapleMPassAllRewarded();
	void RecvAllMpaleMPassReward();
	BOOL OnRecvMapleMPassRewardProc();

	void OpenFootStepMissionPopup();
	void RecvAllCompetedFootStepReward();
	void RecvFootStepRewardByStep();
	BOOL RecvFootStepRewardProc();

	void RecvAllIceAndBurnMission();
	UINT_PTR GetDutyMajorTab();
	BOOL RecvIceAndBurnMissionProc();
private:
	E_FOOTSTEP_STATUS	m_nFootStepStatus;
	BOOL				m_bCheckedOnce;

	E_FOOTSTEP_STATUS	m_nIceAndBurnStatus;
};

extern CReward g_Reward;