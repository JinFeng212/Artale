#include "stdafx.h"
#include "AutoQuest.h"
#include "SettingInfo.h"
#include "Schedule.h"
#include "../AutoEngine.h"
#include "../core/option.h"
#include "../core/core.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../ComUIManager.h"

CAutoQuest g_AutoQuest;

CAutoQuest::CAutoQuest()
{
	InitStatus();
}

CAutoQuest::~CAutoQuest()
{
}

void CAutoQuest::InitStatus()
{
	m_nStatus = EAQS_Decide;
	m_pCurQuestInfo = NULL;
	m_dwQuestStartTick = 0;
}

BOOL CAutoQuest::IsExistQuest()
{
	BOOL bExist = FALSE;

	//if (g_Quest.GetFirstQuest(0) != NULL)
	if(g_Quest.StartQuest(TRUE))
		bExist = TRUE;

	return bExist;
}

BOOL CAutoQuest::OnProc()
{
	static QWORD s_dwLastCheckTime = 0;
	if (GetTickCount64() - s_dwLastCheckTime < 3000)
		return Proc_Continue;
	s_dwLastCheckTime = GetTickCount64();

	XMsg(L"AutoQuest Doing...");
	static BOOL bChangeSetting = FALSE;
	if (bChangeSetting == TRUE && GetOptionOneCtrl() != 0)
	{
		XMsg(L"[Quest] Close Option");
		CloseOptionOne();
		bChangeSetting = FALSE;
		return Proc_Return;
	}

	if (g_Quest.IsOpenCrystalGarden())
	{
		_SendLog(_T("【確認任務傳送】"));
		g_Quest.ConfirmCrystalGarden();
		CAutoEngine::SleepEngine(2000);
	}

	RefreshTopPanel();
	if (GetUPanelWithName("ActionCommandSkipInterface(Clone)"))
	{
		XMsg(L"[Quest] ====Skip ActionCommandSkipInterface(Clone)====");
		
		UINT_PTR qwSkipInter = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_ACTION_COMMAND_SKIP)));
		DEBUG_PRINT(qwSkipInter);
		if (qwSkipInter && __BYTE(qwSkipInter + OFFSET_VISIBLE_SKIP_BTN));
		{
			UINT_PTR qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTIONCOMMAND_GET_CTRL), qwSkipInter);
			DEBUG_PRINT(qwCtrl);
			if (qwCtrl)
			{
				UINT_PTR qwSkipBtn = __QWORD(qwCtrl + OFFSET_SKIPINTER_SKIP);
				DEBUG_PRINT(qwSkipBtn);
				if (qwSkipBtn && GetGameCtrlActiveHierarchy(qwSkipBtn))
				{
					CUIButtonTouch(qwSkipBtn);
					CAutoEngine::SleepEngine(2000);
					return Proc_Return;
				}
			}
		}
	}

	if (IsQuestSettingValid() == FALSE)
	{
		if (GetUPanelWithName("QuestDialog(Clone)"))
		{
			XMsg(L"[Quest] ====Next QuestDialog(Clone)====");
			g_Quest.ClickQuestDialogButton();
			CAutoEngine::SleepEngine(2000);
			return Proc_Return;
		}

		if (bChangeSetting == FALSE)
		{
			if (GetOptionOneCtrl() == 0)
			{
				XMsg(L"[Quest] Open Option");
				OpenOptionOne(0);
				CAutoEngine::SleepEngine(2000);
				return Proc_Return;
			}
			else
			{
				XMsg(L"[Quest] Change Option");
				ChangeRootOption(0xA1, 2);
				ChangeRootOption(0xA2, 1);
				ChangeRootOption(0xA3, 1);
				bChangeSetting = TRUE;
				return Proc_Return;
			}
		}
	}

	static QWORD s_dwAutoPlayLastTime = 0;
	static DWORD s_dwPrevCharacPosX = 0;
	static DWORD s_dwPrevCharacPosY = 0;
	if (s_dwAutoPlayLastTime != 0 &&
		(s_dwPrevCharacPosX != g_Character.GetPosition().x ||
		s_dwPrevCharacPosY != g_Character.GetPosition().y))
	{
		s_dwAutoPlayLastTime = GetTickCount64();
	}
	s_dwPrevCharacPosX = g_Character.GetPosition().x;
	s_dwPrevCharacPosY = g_Character.GetPosition().y;

	if (g_Quest.IsPlayingQuest() || 
		IsAutoPlaying() || 
		IsDirectMoving() ||
		GetUPanelWithName("ActionCommandSkipInterface(Clone)") ||
		GetUPanelWithName("ActionCommandPopup(Clone)") ||
		GetUPanelWithName("QuestActionCommandInterface(Clone)") ||
		g_Quest.GetQuestDialog())
	{
		XMsg(L"[Quest] Auto Playing Quest or Hunting");
		s_dwAutoPlayLastTime = GetTickCount64();
	}
	else
	{
		if (s_dwAutoPlayLastTime == 0 || GetTickCount64() - s_dwAutoPlayLastTime > 25 * 1000)
		{
			XMsg(L"[Quest] No Playing Quest or Hunting, start quest");
			g_Quest.StartQuest();
			s_dwAutoPlayLastTime = GetTickCount64();
		}
	}

	return Proc_Continue;
}

void CAutoQuest::CheckFault()
{
	BOOL bFault = FALSE;
	GamePos stCurPos = g_Character.GetPosition();
	QWORD dwCurTime = GetTickCount64();

	static GamePos stPrevPos;
	static QWORD dwPrevTime = 0;

	if (stPrevPos.x == stCurPos.x && stPrevPos.y == stCurPos.y)
	{
		if (dwPrevTime != 0 && dwCurTime - dwPrevTime > 3 * 60 * 1000)
		{
			XMsg(L"[Quest] Quest Fault.");
			//g_bForceChangeChannel = TRUE;
			_SendLog(L"重啟遊戲(主線任務錯誤)");
			KillMe();
			dwPrevTime = dwCurTime;
		}
	}
	else
	{
		dwPrevTime = dwCurTime;
	}
	stPrevPos = stCurPos;
}
