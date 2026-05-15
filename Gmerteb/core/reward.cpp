#include "stdafx.h"
#include "reward.h"
#include "../AutoEngine.h"
#include "Character.h"
#include "AdventureYard.h"
#include "general.h"
#include "Duty.h"
#include "core.h"
#include "asmfunc.h"
#include "MiniDungeon.h"

#define LD_CONNECTION_TIME_REWARD_COUNT		4

CReward g_Reward;

CReward::CReward()
{
	m_nFootStepStatus = e_FootStep_Wait;
	m_bCheckedOnce = FALSE;
	m_nIceAndBurnStatus = e_FootStep_Wait;
}

CReward::~CReward()
{
}

BOOL CReward::IsExistRestReward()
{
	BOOL bExist = FALSE;

#if 0
	UINT_PTR dwCheck = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_REST_TIME_REWARD_CHECK_REWARD));
#else
	UINT_PTR dwCheck = CallNoParamFunc(Ida2Real_MemoryAddr(0x4AAD400));
#endif
	if ((dwCheck & 0xFF) == 1)
		bExist = TRUE;

	return bExist;
}

UINT_PTR GetRestTimeRenewalPopupCtrl()
{
	UINT_PTR qwCtrl = 0;

	UINT_PTR qwVal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(0xA8AED30)));
	if (qwVal)
		qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(0x4AAF910), qwVal);
	
	return qwCtrl;
}

BOOL CReward::RecvNewRestReward()
{
	UINT_PTR qwCtrl = GetRestTimeRenewalPopupCtrl();
	if (qwCtrl)
	{
		UINT_PTR qwList = __QWORD(qwCtrl + 0xF8); // public CUIListGrid SlotList; -> public class RestTimeRenewalPopup : IControl
		if (qwList)
		{
			int nCount = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUILIST_BASE_GET_COUNT), qwList);
			XMsg(L"RestTimeReward Count:%d", nCount);
			for (int i = 0;i < nCount; i++)
			{
				UINT_PTR qwSlotInfo = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELLLIST_GET_ITEM), qwList, i, __QWORD(Ida2Real_MemoryAddr(0xA908FE0)));
				if (qwSlotInfo == NULL) continue;
				UINT_PTR qwRewardBtn = __QWORD(qwSlotInfo + 0xF0); // public CUIButton FreeRewardButton; -> public class SlotListItem : CUILayoutElement
				UINT_PTR qwRemainTimeBtn = __QWORD(qwSlotInfo + 0x110);
				if (qwRemainTimeBtn && GetGameObjectActiveInHierarchy(qwRemainTimeBtn))
				{
					XMsg(L"RemainTime Object is active, skip:%d", i);
					continue;
				}

				if (qwRewardBtn && CUIButton_Is_Active(qwRewardBtn))
				{
					XMsg(L"Recv New RestTime reward:%d", i);
					CUIButtonTouch(qwRewardBtn);
					return TRUE;
				}
			}
		}
	}

	return FALSE;
}



void CReward::OpenCombinedDuty(int nTaskType, int nEventType, int nDutyType, int bIsReserve)
{

	CallParam8Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY), 0, nTaskType, nEventType, nDutyType, bIsReserve, 0, 1, -1);
}

void CReward::OpenMapleMPassDuty(BOOL bPlus)
{
	if (bPlus)
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MAPLEMPASS_PLUS_POPUP));
	else
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MAPLEMPASS_POPUP));
}

void CReward::CloseCombinedDuty()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_COMBINED_DUTY));
}

BOOL CReward::IsCombinedDutyPopupShow()
{
	BOOL bShow = FALSE;
	UINT_PTR dwCombinedDuty = __Field(ADDR_FUNC_FIELD_GET_COMBINED_DUTY);
	if (dwCombinedDuty)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FIELD_GET_COMBINEDDUTY_CTRL), dwCombinedDuty);
		if (dwCtrl)
			bShow = TRUE;
	}
	return bShow;
}

void CReward::RecvRestReward(DWORD dwType)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_REST_TIME_REWARD_RECV_SEND), dwType, 0);
}

void CReward::SelectCombinedDutyTab(int nTabIndex)
{
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_COMBINED_DUTY_CHANGE_TAB), 0, nTabIndex, -1);
}

BOOL CReward::IsExistConnectionReward()
{
	BOOL bExist = FALSE;
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount != 0)
	{
		UINT_PTR dwAccountTimeReward = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_ACCOUNT_TIME_REWARD), dwAccount);
		if (dwAccountTimeReward != 0)
		{
			UINT_PTR dwConnectionTime = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_TIME_REWARD_GET_CONNECTION_TIME), dwAccountTimeReward);
			
			if (dwConnectionTime != 0)
			{
				for (int i = 1; i <= LD_CONNECTION_TIME_REWARD_COUNT; i++)
				{
					UINT_PTR dwIsRecv = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONNECTION_TIME_IS_REWARD_RECEIVE), dwConnectionTime, i);
					if (dwIsRecv == 0)
					{
						bExist = TRUE;
						break;
					}
				}
			}
		}
	}
	return bExist;
}

void CReward::RecvConnectionReward()
{
	int nCount = 0;
	UINT_PTR dwAccount = GetEntityAccount();
	DEBUG_PRINT(dwAccount);
	if (dwAccount != 0)
	{
		UINT_PTR dwAccountTimeReward = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_ACCOUNT_TIME_REWARD), dwAccount);
		DEBUG_PRINT(dwAccountTimeReward);
		if (dwAccountTimeReward != 0)
		{
			UINT_PTR dwConnectionTime = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_TIME_REWARD_GET_CONNECTION_TIME), dwAccountTimeReward);
			DEBUG_PRINT(dwConnectionTime);
			if (dwConnectionTime != 0)
			{
				UINT_PTR dwRecvList = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CONNECTION_TIME_RECV_LIST_NEW_OBJECT)));
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONNECTION_TIME_RECV_LIST_CONSTRUCTOR), dwRecvList, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CONNECTION_TIME_RECV_LIST_CONSTRUCTOR)));
				UINT_PTR dwListAddObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_CONNECTION_TIME_RECV_LIST_ADD));
				XMsg(L"====RECV CONNECTION REWARD====1");
				for (int i = 1; i <= LD_CONNECTION_TIME_REWARD_COUNT; i++)
				{
					UINT_PTR dwIsRecv = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONNECTION_TIME_IS_REWARD_RECEIVE), dwConnectionTime, i);
					if (dwIsRecv == 0)
					{
						CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONNECTION_TIME_RECV_LIST_ADD), dwRecvList, i, dwListAddObject);
						nCount++;
					}
				}
				XMsg(L"====RECV CONNECTION REWARD====2");

				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONNECTION_TIME_REWARD_RECV_SEND), dwRecvList, TRUE);
				XMsg(L"====RECV CONNECTION REWARD====3");
			}
		}
	}
}

BOOL CReward::IsAllMapleMPassAllRewarded()
{
	return (BOOL)(CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_IS_MAPLEMPASS_ALL_REWARDED), 2, 0, 1) & 0xFF);
}

void CReward::RecvAllMpaleMPassReward()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ALL_MAPLEMPASS_REWARD));
}

BOOL IsMapleMPassEnabled()
{
	return (BOOL)(CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENTDUTY_CAN_MAPLEM_PASS), 0, 1) & 0xFF);
}

BOOL HasAnyReward(BOOL bPlus)
{
	if(bPlus)
		return (BOOL)(CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAPLEM_CHECK_REWARD)) & 0xFF);
	else
		return (BOOL)(CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAPLMPLUS_CHECK_REWARD)) & 0xFF);
}

BOOL CReward::OnRecvMapleMPassRewardProc()
{
	if (g_AdventureYard.IsInDungeon() == FALSE && g_MiniDungeon.IsInDungeon() == FALSE)
	{
		if (IsInAnyDungeon())
			return Proc_Continue;
	}
	static UINT_PTR s_dwLastCheckTime = 0;
	static BOOL bRecvedAll = FALSE;

	if (bRecvedAll == TRUE)
	{
		if (IsCombinedDutyPopupShow())
		{
			XMsg(L"[MapleMPass Reward] Close Duty Popup");
			CloseCombinedDuty();
			CAutoEngine::SleepEngine(1000);
			g_bCheckMailExist = TRUE;
			s_dwLastCheckTime = GetTickCount64();

			return Proc_Return;
		}

		bRecvedAll = FALSE;
	}

	BOOL bNewSeasonExist = HasAnyReward(FALSE);
	BOOL bPlus = HasAnyReward(TRUE);
	//XMsg(L"Status:%d,%d(%d)", bNewSeasonExist, bPlus, (GetTickCount64() - s_dwLastCheckTime) / 1000);
	if ((bNewSeasonExist || bPlus) && GetTickCount64() - s_dwLastCheckTime >= 30 * 1000)
	{
		//if (GetTickCount64() - s_dwLastCheckTime > s_dwWaitTime)
		//{
			//if (IsAllMapleMPassAllRewarded() == FALSE)
		{
			if (IsCombinedDutyPopupShow())
			{
				XMsg(L"[MapleMPass Reward] Receive all MapleMPass reward");
				RecvAllMpaleMPassReward();
				bRecvedAll = TRUE;
				CAutoEngine::SleepEngine(2000);

				//s_dwLastCheckTime = 0;
				//s_dwWaitTime = 0;
				return Proc_Return;
			}
			else
			{
				XMsg(L"[MapleMPass Reward] Open Combined Duty");
				if(bNewSeasonExist)
					OpenMapleMPassDuty(FALSE);
				else
					OpenMapleMPassDuty(TRUE);

				//s_dwLastCheckTime = 1;
				//s_dwWaitTime = 1;
				CAutoEngine::SleepEngine(5000);
				return Proc_Return;
			}
		}
	}

	return Proc_Continue;
}

void CReward::OpenFootStepMissionPopup()
{
	FnCallwith11Param(1, 0x85, 0xB, 0, 0, 1, 0, 0, 0, -1, 0, Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY));		// public enum CombinedDutyPopup.EEventType
}

void CReward::RecvAllCompetedFootStepReward()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FOOTSTEP_REWARD_PROGRESS_ALL));
}

int g_aryFootStepReardStep[] = {3, 6, 10, 14, 18, 22, 25};
void CReward::RecvFootStepRewardByStep()
{
	int nCount = g_Duty.GetCompletedFootStepMissionCount();
	for (int i = 0; i < sizeof(g_aryFootStepReardStep) / sizeof(int); i++)
	{
		if (g_aryFootStepReardStep[i] > nCount)
			break;

		XMsg(L"[FootStep] Recv foot step by step[%d]", g_aryFootStepReardStep[i]);
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FOOTSTEP_RECEIVE_REWARD), g_aryFootStepReardStep[i]);
	}
}

BOOL CReward::RecvFootStepRewardProc()
{
	BOOL bRet = Proc_Return;

	if (g_Character.GetCurJob() != e_JobType_Cannoneer)
		return Proc_Continue;

	static UINT_PTR s_dwFootStepCheckTime = 0;
	static UINT_PTR s_dwFootStepWaitTime = 0;
	static UINT_PTR s_dwPrevCompletedCount = 0;

	switch (m_nFootStepStatus)
	{
	case e_FootStep_Wait:
	{
		if (s_dwFootStepWaitTime == 0)
		{
			srand(GetTickCount());
			s_dwFootStepWaitTime = rand() % (60 * 5) * 1000;
			XMsg(L"[FootStep] Wait %d mins and %d sec to next check", (s_dwFootStepWaitTime / 1000) / 60, (s_dwFootStepWaitTime / 1000) % 60);
			s_dwFootStepCheckTime = GetTickCount64();
		}

		if (GetTickCount64() - s_dwFootStepCheckTime > s_dwFootStepWaitTime)
		{
			static BOOL bSelectCharacter = FALSE;
			if (bSelectCharacter == FALSE)
			{
				QWORD qwMyCharacterNo = g_Character.GetMyCharacterNo();
				if (qwMyCharacterNo)
				{
					XMsg(L"[FootStepMission] Select character no [%llX]", qwMyCharacterNo);
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GROWTH_FOOTSTEP_MISSION_EVENT_CHARACTER), qwMyCharacterNo);
				}

				bSelectCharacter = TRUE;
				CAutoEngine::SleepEngine(1500);
				break;
			}

			XMsg(L"[FootStep] Check footstep avaialbe");
			g_Duty.RefreshFootStepDuty(TRUE);
			int nCompletedCnt = g_Duty.GetCompletedFootStepMissionCount();
			if (m_bCheckedOnce == FALSE || (nCompletedCnt > 0 && nCompletedCnt != s_dwPrevCompletedCount))
			{
				XMsg(L"[FootStep] Move to open FootStep Popup[%d][%d]", s_dwPrevCompletedCount, nCompletedCnt);
				m_bCheckedOnce = TRUE;
				m_nFootStepStatus = e_FootStep_Open;
			}
			else
				m_nFootStepStatus = e_FootStep_Finish;
			break;
		}

		bRet = Proc_Continue;
	}
	break;
	case e_FootStep_Open:
	{
		XMsg(L"[FootStep] e_FootStep_Open");
		if (IsCombinedDutyPopupShow())
		{
			XMsg(L"[FootStep] Move to recv all reward");
			m_nFootStepStatus = e_FootStep_RecvAll;
		}
		else
		{
			XMsg(L"[FootStep] Open footstep popup");
			OpenFootStepMissionPopup();
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case e_FootStep_RecvAll:
	{
		XMsg(L"[FootStep] e_FootStep_RecvAll");
		RecvAllCompetedFootStepReward();
		m_nFootStepStatus = e_FootStep_RecvFootStep;
		CAutoEngine::SleepEngine(1000);
	}
	break;
	case e_FootStep_RecvFootStep:
	{
		XMsg(L"[FootStep] e_FootStep_RecvFootStep");
		RecvFootStepRewardByStep();
		m_nFootStepStatus = e_FootStep_CloseRewardPopup;
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case e_FootStep_CloseRewardPopup:
	{
		XMsg(L"[FootStep] e_FootStep_CloseRewardPopup");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_SIMPLE_ITEMRESULT_POPUP));
		CAutoEngine::SleepEngine(500);
		m_nFootStepStatus = e_FootStep_Finish;
	}
	break;
	case e_FootStep_Finish:
	{
		XMsg(L"[FootStep] e_FootStep_Finish");
		if (IsCombinedDutyPopupShow())
		{
			XMsg(L"[FootStep] Close combiend duty");
			CloseCombinedDuty();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		XMsg(L"[FootStep] Move to wait status");
		s_dwFootStepWaitTime = 0;
		s_dwFootStepCheckTime = GetTickCount64();
		m_nFootStepStatus = e_FootStep_Wait;
		s_dwPrevCompletedCount = g_Duty.GetCompletedFootStepMissionCount();
	}
	break;
	default:
		break;
	}

	return bRet;
}

void CReward::RecvAllIceAndBurnMission()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_ICEANDBURN_OBJECT));
	UINT_PTR dwIceAndBurnMission = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_ICEANDBURN_OBJECT)));
	if (dwIceAndBurnMission)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_INSTANCE), dwIceAndBurnMission);
		if (dwCtrl)
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_RECV_ALL_ICEANDBURN_DUTY), dwCtrl);
	}
}

UINT_PTR CReward::GetDutyMajorTab()
{
	UINT_PTR qwTab = 0;
	UINT_PTR dwCombinedDuty = __Field(ADDR_FUNC_FIELD_GET_COMBINED_DUTY);
	if (dwCombinedDuty)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FIELD_GET_COMBINEDDUTY_CTRL), dwCombinedDuty);
		if (dwCtrl)
		{
			qwTab = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EVENTDUTY_TAB), dwCtrl, 1); // public enum CombinedDutyPopup.EEventType
		}
	}

	return qwTab;
}

BOOL CReward::RecvIceAndBurnMissionProc()
{
	BOOL bRet = Proc_Return;

	static UINT_PTR s_dwFootStepCheckTime = 0;
	static UINT_PTR s_dwFootStepWaitTime = 0;
	static UINT_PTR s_dwPrevCompletedCount = 0;

	switch (m_nIceAndBurnStatus)
	{
	case e_FootStep_Wait:
	{
		if (s_dwFootStepWaitTime == 0)
		{
			srand(GetTickCount());
			s_dwFootStepWaitTime = (rand() % (60 * 3) + 120) * 1000;
			XMsg(L"[IceAndBurn] Wait %d mins and %d sec to next check", (s_dwFootStepWaitTime / 1000) / 60, (s_dwFootStepWaitTime / 1000) % 60);
			s_dwFootStepCheckTime = GetTickCount64();
		}

		if (GetTickCount64() - s_dwFootStepCheckTime > s_dwFootStepWaitTime)
		{
			XMsg(L"[IceAndBurn] Check IceAndBurn avaialbe");
			int nCompletedCnt = g_Duty.GetCompletedIceAndBurnMissionCount();
			if (nCompletedCnt > 0 && nCompletedCnt != s_dwPrevCompletedCount)
			{
				XMsg(L"[IceAndBurn] Move to open FootStep Popup[%d][%d]", s_dwPrevCompletedCount, nCompletedCnt);
				m_nIceAndBurnStatus = e_FootStep_Open;
				break;
			}
			else
				m_nIceAndBurnStatus = e_FootStep_Finish;
		}

		bRet = Proc_Continue;
	}
	break;
	case e_FootStep_Open:
	{
		XMsg(L"[IceAndBurn] e_FootStep_Open");
		if (IsCombinedDutyPopupShow())
		{
			XMsg(L"[IceAndBurn] Move to recv all reward");
			m_nIceAndBurnStatus = e_FootStep_RecvAll;
		}
		else
		{
			XMsg(L"[IceAndBurn] Open footstep popup");
			FnCallwith11Param(1, 0xC7, 0xE, 0, 0, 1, 0, 0, 0, -1, 0, Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY));
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case e_FootStep_RecvAll:
	{
		XMsg(L"[IceAndBurn] e_IceAndBurn_RecvAll");
		RecvAllIceAndBurnMission();
		m_nIceAndBurnStatus = e_FootStep_Finish;
		CAutoEngine::SleepEngine(3000);
	}
	break;
	case e_FootStep_Finish:
	{
		XMsg(L"[IceAndBurn] e_FootStep_Finish");
		if (IsCombinedDutyPopupShow())
		{
			XMsg(L"[IceAndBurn] Close combiend duty");
			CloseCombinedDuty();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		XMsg(L"[IceAndBurn] Move to wait status");
		s_dwFootStepWaitTime = 0;
		s_dwFootStepCheckTime = GetTickCount64();
		m_nIceAndBurnStatus = e_FootStep_Wait;
		s_dwPrevCompletedCount = g_Duty.GetCompletedIceAndBurnMissionCount();
	}
	break;
	default:
		break;
	}

	return bRet;
}