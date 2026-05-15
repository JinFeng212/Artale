#include "stdafx.h"
#include "Violetta.h"
#include "../core/general.h"
#include "../AutoEngine.h"
#include "SettingInfo.h"
#include "../core/core.h"

CVioletta g_Violetta;

CVioletta::CVioletta()
{
}

CVioletta::~CVioletta()
{
}

UINT_PTR CVioletta::GetViolettaTPlay()
{
	UINT_PTR dwTPlay = 0;
	
	UINT_PTR dwViolettaManager = GetViolettaManager();
	if (dwViolettaManager)
		dwTPlay = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_VIOLETTA_TPLY), dwViolettaManager);

	return dwTPlay;
}

BOOL CVioletta::IsViolettaActive()
{
	BOOL bIsAvtive = FALSE;

	UINT_PTR dwVielettaTPlay = GetViolettaTPlay();
	if (dwVielettaTPlay)
		bIsAvtive = __BYTE(dwVielettaTPlay + 0x10); // public class ViolettaManager.TPlay -> public bool Active;

	return bIsAvtive;
}

BOOL CVioletta::IsAnswerActivated()
{
	BOOL bActivated = FALSE;

	UINT_PTR dwMainPopup = GetViolettaMainPopup();
	if (dwMainPopup)
	{
		UINT_PTR dwTweenScale = __QWORD(dwMainPopup + OFFSET_VIOETTA_ANSWER_STATE);
		if (dwTweenScale)
			bActivated = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BEHAVIOR_GET_ENABLED), dwTweenScale) & 0xFF;
	}

	return bActivated;
}

int CVioletta::GetPhaseIndex()
{
	int nIdx = -1;

	UINT_PTR dwVielettaTPlay = GetViolettaTPlay();
	if (dwVielettaTPlay)
		nIdx = __DWORD(dwVielettaTPlay + 0x14);	// public class ViolettaManager.TPlay -> public int PhaseIndex;

	return nIdx;
}

void CVioletta::AnswerVieletta()
{
	UINT_PTR dwMainPopup = GetViolettaMainPopup();
	UINT_PTR dwVielettaTPlay = GetViolettaTPlay();
	if (dwMainPopup && dwVielettaTPlay)
	{
		UINT_PTR dwList = __QWORD(dwMainPopup + OFFSET_SELECT_BUTTONS);
		DEBUG_PRINT(dwList);
		if (dwList)
		{
			int dwCount = List_Get_Count(dwList);
			XMsg(L"Answer Button Count:%d", dwCount);

			int* aryAnswer = (int*)(__QWORD(dwVielettaTPlay + 0x18) + 0x20);	// public class ViolettaManager.TPlay		public int[] AnswerArray;
			XMsg(L"Answer(%d:%d:%d:%d)", aryAnswer[0], aryAnswer[1], aryAnswer[2], aryAnswer[3]);
			int nPhaseIdx = GetPhaseIndex();
			if (nPhaseIdx > -1 && nPhaseIdx < 4)
			{
				XMsg(L"Answer Violetta, nPhaseIdx:%d, Value:%d ", nPhaseIdx, aryAnswer[nPhaseIdx]);
				DWORD dwIdx = aryAnswer[nPhaseIdx] - 1;
				UINT_PTR dwBtn = List_Get_Item(dwList, dwIdx);
				DEBUG_PRINT(dwBtn);
				if (dwBtn)
					CUIButtonTouch(dwBtn);
			}
		}
	}
}

BOOL CVioletta::OnProc()
{
	if (IsViolettaActive() == FALSE)
		return Proc_Continue;

	if (IsViolettaSuccess() == TRUE)
	{
		XMsg(L"[Vieletta] *********************** Violetta Successed ***********************");
		//ScreenTouch(486, 397);
		CloseViolettaSuccess();
		g_bStopAutoHuntAfterVioletta = TRUE;
		CAutoEngine::SleepEngine(2000);
		return Proc_Return;
	}
	else if (IsViolettaFail() == TRUE)
	{
		XMsg(L"[Vieletta] ####################### Violetta Failed #######################");
		//ScreenTouch(486, 397);
		CloseViolettaFail();
		return Proc_Return;
	}

	static BOOL bPrevActiavate = FALSE;
	static QWORD dwActivateTick = 0;
	static DWORD dwInterval = 0;
	if (dwInterval == 0)
		dwInterval = 100 + rand() % 500;
	if (bPrevActiavate == FALSE && IsAnswerActivated())
	{
		XMsg(L"[Vieletta] ####################### Violetta Answer activated,wait %dms #######################", dwInterval);
		dwActivateTick = GetTickCount64();
	}
	bPrevActiavate = IsAnswerActivated();
	if (dwActivateTick > 0 && GetTickCount64() - dwActivateTick > dwInterval)
	{
		XMsg(L"[Vieletta] ####################### Answer Violetta,Step:%d #######################", GetPhaseIndex());
		AnswerVieletta();
		dwActivateTick = 0;
		dwInterval = 0;
	}

	return Proc_Return;
}

UINT_PTR CVioletta::GetViolettaManager()
{
	UINT_PTR dwViolettaManager = 0;
	UINT_PTR dwGlobal = _Static_Get_Global();
	if (dwGlobal != 0)
		dwViolettaManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_VIOLETTA_MANAGER), dwGlobal);

	return dwViolettaManager;
}

UINT_PTR CVioletta::GetViolettaPopup()
{
	UINT_PTR dwViolettaPopup = 0;
	UINT_PTR dwViolettaManager = GetViolettaManager();
	if (dwViolettaManager != 0)
	{
		dwViolettaPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_VIOLETTA_MANAGER_GET_VIOLETTA_POPUP), dwViolettaManager);
	}
	return dwViolettaPopup;
}

UINT_PTR CVioletta::GetViolettaPopupControl()
{
	UINT_PTR dwViolettaPopupControl = 0;
	UINT_PTR dwViolettaPopup = GetViolettaPopup();
	if (dwViolettaPopup != 0)
	{
		dwViolettaPopupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_VIOLETTA_POPUP_GET_CONTROL), dwViolettaPopup);
	}
	return dwViolettaPopupControl;
}

UINT_PTR CVioletta::GetViolettaMainPopup()
{
	UINT_PTR dwMainPopup = 0;
	UINT_PTR dwViolettaControl = GetViolettaPopupControl();
	if (dwViolettaControl != 0)
	{
		dwMainPopup = __QWORD(dwViolettaControl + OFFSET_VIOLETTA_MAIN_POPUP);
	}
	return dwMainPopup;
}

UINT_PTR CVioletta::GetViolettaNotifyPopup()
{
	UINT_PTR dwNotifyPopup = 0;
	UINT_PTR dwViolettaControl = GetViolettaPopupControl();
	if (dwViolettaControl != 0)
	{
		dwNotifyPopup = __QWORD(dwViolettaControl + OFFSET_VIOLETTA_NOTIFY_POPUP);
	}
	return dwNotifyPopup;
}

UINT_PTR CVioletta::GetViolettaSuccessPopup()
{
	UINT_PTR dwSuccessPopup = 0;
	UINT_PTR dwViolettaControl = GetViolettaPopupControl();
	if (dwViolettaControl != 0)
	{
		dwSuccessPopup = __QWORD(dwViolettaControl + OFFSET_VIOLETTA_SUCCESS_POPUP);
	}
	return dwSuccessPopup;
}

UINT_PTR CVioletta::GetViolettaFailPopup()
{
	UINT_PTR dwFailPopup = 0;
	UINT_PTR dwViolettaControl = GetViolettaPopupControl();
	if (dwViolettaControl != 0)
	{
		dwFailPopup = __QWORD(dwViolettaControl + OFFSET_VIOLETTA_FAIL_POPUP);
	}
	return dwFailPopup;
}

BOOL CVioletta::IsViolettaSuccess()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwSuccessPopup = GetViolettaSuccessPopup();
	if (dwSuccessPopup != 0)
	{
		if (GetGameCtrlActiveHierarchy(dwSuccessPopup) != 0)
			bVisible = TRUE;
	}
	return bVisible;
}

void CVioletta::CloseViolettaSuccess()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_VIOLETTA_SUCCESS_POPUP_CONFIRM_ONUP));
}

BOOL CVioletta::IsViolettaFail()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwFailPopup = GetViolettaFailPopup();
	if (dwFailPopup != 0)
	{
		if (GetGameCtrlActiveHierarchy(dwFailPopup) != 0)
			bVisible = TRUE;
	}
	return bVisible;
}

void CVioletta::CloseViolettaFail()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_VIOLETTA_FAIL_POPUP_CONFIRM_ONUP));
}
