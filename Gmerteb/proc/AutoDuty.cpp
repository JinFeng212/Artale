#include"stdafx.h"
#include "AutoDuty.h"
#include "../core/general.h"
#include "../core/Core.h"
#include "../core/Inven.h"
#include "../core/GameMap.h"
#include "../core/guild.h"
#include "SettingInfo.h"
#include "AutoHunt.h"
#include "AutoLogin.h"
#include "Schedule.h"
#include "dungeon/AutoMini.h"
#include "dungeon/AutoDaily.h"
#include "dungeon/AutoElite.h"
#include "dungeon/AutoMonster.h"
#include "dungeon/AutoMulung.h"
#include "dungeon/AutoPirate.h"
#include "dungeon/AutoPyramid.h"
#include "../AutoEngine.h"
#include "../core/Character.h"
#include "../core/Quest.h"
#include "../core/Mail.h"
#include "../ComUIManager.h"
#include "../core/GuildDungeon.h"
#include "../core/asmfunc.h"
#include "../core/reward.h"

CAutoDuty g_AutoDuty;

CAutoDuty::CAutoDuty()
{
	InitStatus();
}

CAutoDuty::~CAutoDuty()
{
}

void CAutoDuty::InitStatus()
{
	m_nStatus = e_AutoDuty_Init;
	m_nMapleAdventureStatus = EMAS_Wait;
	m_nMailAcceptStatus = EMRS_Watch;
	m_nAttendanceStatus = EAST_None;
	g_Duty.InitDutyHuntStatus();
	m_dwCurMapleAdventurePoint = 0;
	m_pCurDuty = NULL;
	m_dwWaitTimeBe4Adventure = 0;
	m_nFreePassStatus = EEFP_Check;
	m_dwCheckAdventureTime = 0;
	m_nGuildAttendStatus = EGAS_Check;
	m_nAgitIndex = 0;
}

BOOL CAutoDuty::IsExistHunt()
{
	BOOL bExist = FALSE;
#if 0
	if (g_Duty.IsExistDailyHunt() == TRUE)
		bExist = TRUE;
#endif
	return bExist;
}

BOOL CAutoDuty::IsArrivedInDailyHuntArea()
{
	BOOL bArrived = FALSE;

	if (m_pCurDuty != NULL)
	{
		UINT_PTR dwCurMapEnName = 0;
		UINT_PTR dwCurWorldFlyweight = g_GameMap.GetCurFlyweight();
		if (dwCurWorldFlyweight)
			dwCurMapEnName = __QWORD(dwCurWorldFlyweight + OFFSET_WORLD_NAME_CODE);

		GString strName(dwCurMapEnName);

		if (wcscmp(strName.GetString(), m_pCurDuty->szEnTargetMapName) == 0)
			bArrived = TRUE;
	}

	return bArrived;
}

BOOL CAutoDuty::OnProc()
{
	BOOL bRet = Proc_Continue;
#if 1
	switch (m_nStatus)
	{
	case e_AutoDuty_Init:
	{
		g_AutoHunt.Stop();

		m_pCurDuty = NULL;
		if (g_Schedule.IsFinishHuntArea(e_HuntArea_DailyHunt) == FALSE)
		{
			XMsg(L"[AutoDuty] Move to Auto Duty Move Status.");
			m_nStatus = e_AutoDuty_Move;
		}
		else
		{
			g_nHuntStatus = e_HuntStatus_Decide;
		}
		break;
	}
	case e_AutoDuty_Move:
	{
		m_pCurDuty = g_Duty.FindDailyHunt();
		if (m_pCurDuty != NULL)
		{
			if (IsDirectMoving() == FALSE)
			{
				XMsg(L"[AutoDuty] Go to daily hunt area. id [%X]", m_pCurDuty->dwId);
				g_Duty.GotoDailyDutyHuntArea(m_pCurDuty->dwId);
				CAutoEngine::SleepEngine(3000);
			}
			else
			{
				XMsg(L"[AutoDuty] Moving..., check arrive");
				m_nStatus = e_AutoDuty_CheckArrive;

			}
			bRet = Proc_Return;
		}
		else
		{
			XMsg(L"[AutoDuty] No exist daily hunt task.");
			m_nStatus = e_AutoDuty_Init;
		}
		break;
	}
	case e_AutoDuty_CheckArrive:
	{
		if (IsArrivedInDailyHuntArea())
		{
			XMsg(L"[AutoDuty] Arrived hunt area.");
			m_nStatus = e_AutoDuty_Hunt;
			CAutoEngine::SleepEngine(500);
			bRet = Proc_Return;
		}
		else
		{
			BOOL bIsMoving = IsDirectMoving();
			BOOL bStone = g_InvenInfo.IsExistDirectMoveStone();
			XMsg(L"[AutoDuty] Moving State [%d][%d][%d]...", bIsMoving, g_SettingInfo.GetMajor()->bUseTeleport, bStone);
			if (bIsMoving == TRUE)
			{
				if (g_SettingInfo.GetMajor()->bUseTeleport == 1 && bStone == TRUE)
				{
					XMsg(L"[AutoDuty] Use Direct stone");
					g_InvenInfo.UseDirectMoveStone();
					CAutoEngine::SleepEngine(3000);
				}
			}
			else
			{
				XMsg(L"[AutoDuty] Go to daily duty hunt area, id:[%X]", m_pCurDuty->dwId);
				g_Duty.GotoDailyDutyHuntArea(m_pCurDuty->dwId);
				CAutoEngine::SleepEngine(3000);
			}
		}
		break;
	}
	case e_AutoDuty_Hunt:
	{
		if (g_Duty.IsFinishCurDailyHunt() == FALSE)
		{
			XMsg(L"[AutoDuty] Duty huntting....");
			if (g_Schedule.IsFinishHuntArea(e_HuntArea_DailyHunt) == TRUE)
			{
				XMsg(L"[AutoDuty] Auto Duty must exit.");
				m_nStatus = e_AutoDuty_Init;
				bRet = Proc_Return;
			}
			else
			{
				if (g_AutoHunt.IsStart() == FALSE)
				{
					if (IsRide() == TRUE)
					{
						g_Character.PigRideLeave();
					}
					g_AutoHunt.Start(e_HuntType_Paid);
				}
			}
		}
		else
		{
			XMsg(L"Finish daily hunt task.");
			m_nStatus = e_AutoDuty_Init;
			bRet = Proc_Return;
		}
		break;
	}
	default:
		break;
	}
#endif
	return bRet;
}

void CAutoDuty::StartMapleAdventureProc()
{
	m_nMapleAdventureStatus = EMAS_Wait;
}

BOOL CAutoDuty::OnMapleAdventureProc()
{
	BOOL bRet = Proc_Return;

	if (g_Character.GetCurLevel() < 30)
		return Proc_Continue;

	if (g_Quest.GetQuestDialogCtrl() || g_Quest.GetQuestRewardPopupCtrl())
		return Proc_Continue;

	switch (m_nMapleAdventureStatus)
	{
	case EMAS_Wait:
	{
		if (IsInAnyDungeon())
		{
			bRet = Proc_Continue;
			break;
		}

		//if (g_AutoLogin.GetCurLoginedCharacterNo() == 0)
		{
			m_nMapleAdventureStatus = EMAS_Watch;
			m_dwCheckAdventureTime = 0;
			break;
		}

		/*if (g_SettingInfo.GetMajor()->bNotWaitRecvMapleAdventure == FALSE && m_dwWaitTimeBe4Adventure == 0)
		{
			srand(GetTickCount());
			m_dwWaitTimeBe4Adventure = rand() % 600;
		}
		if (m_dwCheckAdventureTime == 0)
			m_dwCheckAdventureTime = GetTickCount64();
		if (GetTickCount64() - m_dwCheckAdventureTime > (m_dwWaitTimeBe4Adventure * 1000))
		{
			XMsg(L"[MapleAdventure] Maple adventure started(%dsec)", m_dwWaitTimeBe4Adventure);
			m_dwCheckAdventureTime = 0;
			m_nMapleAdventureStatus = EMAS_Watch;
			break;
		}*/
		return Proc_Continue;
	}
	break;
	case EMAS_Watch:
	{
		/*if(m_dwCurMapleAdventurePoint != 0)
			return Proc_Continue;

		if (g_AutoLogin.GetCurLoginedCharacterNo() != 0)
			return Proc_Continue;*/

		if(m_dwCheckAdventureTime == 0 || GetTickCount64() - m_dwCheckAdventureTime > 6 * 3600 * 1000)
		{
			XMsg(L"[MapleAdventure] Start Maple adventure popup Proc");
			/*if (IsMainInterfaceBackground() == FALSE)
			{
				XMsg(L"[MapleAdventure] Make background maininterface");
				InputKeyEscape();
				CAutoEngine::SleepEngine(5000);
				break;
			}*/
			m_nMapleAdventureStatus = EMAS_OpenMenu;
			m_dwCheckAdventureTime = GetTickCount64();
			break;
		}
		bRet = Proc_Continue;
	}
		break;
	case EMAS_OpenMenu:
	{
		if (g_GameMap.IsOpenSelectChannel())
		{
			_SendLog(L"死亡,關閉頻道窗口<2>");
			g_GameMap.CloseSelectChannel();
			break;
		}

		if (IsMainMenuOpen())
		{
			XMsg(L"[MapleAdventure] Main Menu is Opened");
			m_nMapleAdventureStatus = EMAS_CloseMenu;
		}
		else
		{
			XMsg(L"[MapleAdventure] Open Main Menu");
			OpenMainMenu();
		}
		CAutoEngine::SleepEngine(2000);
	}
	break;
	case EMAS_CloseMenu:
	{
		if (g_Duty.IsMapleAdventureVisible() == FALSE)
		{
			XMsg(L"[MapleAdventure] Maple adventure Not Found");
			m_dwCurMapleAdventurePoint = 1001;
			m_nMapleAdventureStatus = EMAS_Close;
		}
		else
		{
			XMsg(L"[MapleAdventure] Maple adventure Menu Button Visible");
			m_nMapleAdventureStatus = EMAS_Open;
		}
	}
	break;
	case EMAS_Open:
	{
		if (g_Duty.GetMapleAdventureField() == 0)
		{
			XMsg(L"[MapleAdventure] Open Maple adventure popup");
			g_Duty.OpenMapleAdventurePopup();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[MapleAdventure] Maple adventure popup opened");
			g_Duty.RefreshMapleAdventureData();
			CAutoEngine::SleepEngine(1000);
			m_nMapleAdventureStatus = EMAS_Calc;
		}
	}
		break;
	case EMAS_Calc:
	{
		XMsg(L"[MapleAdventure] Check maple adventure waiting point");
		DWORD dwWaitPoint = g_Duty.GetMapleAdventureWaitPoint();
		if (dwWaitPoint > 0)
		{
			if (g_SettingInfo.GetMajor()->bCalcMapleAdventure)
			{
				XMsg(L"[MapleAdventure] Calc Maple Adventure point");
				g_Duty.CalcMapleAdventurePoint();
				CAutoEngine::SleepEngine(1500);
			}
			XMsg(L"[MapleAdventure] Move to Recv Maple Adventure point");
			m_nMapleAdventureStatus = EMAS_RecvAll;
		}
		else
		{
			XMsg(L"[MapleAdventure] No Maple Adventure point");
			m_nMapleAdventureStatus = EMAS_Close;
		}
		m_dwCurMapleAdventurePoint = g_Duty.GetMapleAdventurePoint();
	}
		break;
	case EMAS_RecvAll:
	{
		XMsg(L"[MapleAdventure] Check to Recv all adventure waiting point");
		/*if (g_SettingInfo.GetMajor()->bCheckRemainDate)
		{*/
			XMsg(L"[MapleAdventure] Recv all Maple Adventure point");
			g_Duty.RecvAllMapleAdventureReward();
			CAutoEngine::SleepEngine(1500);
		/*}*/
		m_nMapleAdventureStatus = EMAS_Close;
	}
		break;
	case EMAS_Close:
	{
		if (g_Duty.GetMapleAdventureField() != 0)
		{
			XMsg(L"[MapleAdventure] Close Maple Adventure popup");
			g_Duty.CloseMapleAdventurePopup();
			CAutoEngine::SleepEngine(1500);
		}
		else if (IsMainMenuOpen())
		{
			XMsg(L"[MapleAdventure] Close Main Menu");
			CloseMainMenu();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			m_nMapleAdventureStatus = EMAS_Watch;
			m_dwCheckAdventureTime = GetTickCount64();
		}
	}
		break;
	default:
		break;
	}

	return bRet;
}

BOOL CAutoDuty::OnAcceptMailProc()
{
	BOOL bRet = Proc_Return;
	static QWORD dwLastCheckTime = 0;
	static DWORD dwPrevLevel = 0;
	if ((g_Character.GetCurLevel() >= 20 && dwPrevLevel < 20)
		|| (g_Character.GetCurLevel() >= 100 && dwPrevLevel < 100))
		dwLastCheckTime = 0;
	dwPrevLevel = g_Character.GetCurLevel();

	switch (m_nMailAcceptStatus)
	{
	case EMRS_Watch:
	{
		if (g_SettingInfo.GetMajor()->bRecvPost == TRUE)
		{
			if (GetTickCount64() - dwLastCheckTime > 10 * 60 * 1000 || g_bCheckMailExist)
			{
				// if (g_Mail.GetNewMailCount(e_Mail_Type_Account) > 0 || g_Mail.GetNewMailCount(e_Mail_Type_User) > 0)
				if(g_Mail.IsNewMailExist() || g_bCheckMailExist)
				{
					XMsg(L"[Mail] ==================================== New mail exist ====================================");
					m_nMailAcceptStatus = EMRS_Open;
					break;
				}
				else
				{
					dwLastCheckTime = GetTickCount64();
				}
			}
		}
		return Proc_Continue;
	}
		break;
	case EMRS_Open:
	{
		if (g_Mail.GetMailBox())
		{
			XMsg(L"[Mail] MailBox is opened, Accept all account mail");

			if (g_SettingInfo.GetMajor()->dwMailCharacterNo == 0 || g_Character.m_nCurOrderNo == g_SettingInfo.GetMajor()->dwMailCharacterNo - 1)
			{
				g_Mail.AcceptAllMail();
				CAutoEngine::SleepEngine(1500);
			}
			m_nMailAcceptStatus = EMRS_ChangeTab;
		}
		else
		{
			XMsg(L"[Mail] Open MailBox");
			g_Mail.OpenMailBox();
			CAutoEngine::SleepEngine(1500);
		}
	}
		break;
	case EMRS_ChangeTab:
	{
		if (g_Mail.IsOpenResultRecvPopup())
		{
			XMsg(L"[Mail] Close Mail recv result popup");
			g_Mail.CloseMailResultRecvPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Mail.GetMailBox() == 0)
		{
			XMsg(L"[Mail] Finish, no mailbox opened");
			g_Mail.OpenMailBox();
			//m_nMailAcceptStatus = EMRS_Finish;
			break;
		}

		XMsg(L"[Mail] Change Mail tab to user");
		g_Mail.ChangeMailTab(e_Mail_Type_Account);
		m_nMailAcceptStatus = EMRS_Accept_User;
		CAutoEngine::SleepEngine(500);
	}
		break;
	case EMRS_Accept_User:
	{
		XMsg(L"[Mail] Accept all user mail");
		g_Mail.AcceptAllMail();
		m_nMailAcceptStatus = EMRS_ChangeTab2;
		CAutoEngine::SleepEngine(1500);
	}
		break;
	case EMRS_ChangeTab2:
	{
		if (g_Mail.IsOpenResultRecvPopup())
		{
			XMsg(L"[Mail] Close Mail recv result popup");
			g_Mail.CloseMailResultRecvPopup();
			CAutoEngine::SleepEngine(1000);
			break;
		}

		if (g_Mail.GetMailBox() == 0)
		{
			XMsg(L"[Mail] Finish, no mailbox opened");
			g_Mail.OpenMailBox();
			//m_nMailAcceptStatus = EMRS_Finish;
			break;
		}

		XMsg(L"[Mail] Change Mail tab to user");
		g_Mail.ChangeMailTab(e_Mail_Type_Share);
		m_nMailAcceptStatus = EMRS_Accept_Share;
		CAutoEngine::SleepEngine(500);

		break;
	}
	case EMRS_Accept_Share:
	{
		XMsg(L"[Mail] Accept all user mail");
		g_Mail.AcceptAllMail();
		m_nMailAcceptStatus = EMRS_Finish;
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case EMRS_Finish:
	{
		UINT_PTR qwCtrl = 0;
		if (IsNowTopWidget(L"ConfirmPopup(Clone)", L"Button_Cancel_280x70", FALSE, NULL, &qwCtrl))
		{
			_SendLog(L"删除邮件");
			UINT_PTR qwConfirmBtn = __QWORD(qwCtrl + OFFSET_POPUP_CONFORM);
			if (qwConfirmBtn != 0)
				CUIButtonTouch(qwConfirmBtn);
			break;
		}

		if (g_Mail.IsOpenResultRecvPopup())
		{
			XMsg(L"[Mail] Close Mail recv result popup");
			g_Mail.CloseMailResultRecvPopup();
			CAutoEngine::SleepEngine(500);
			break;
		}

		if (g_Mail.GetMailBox())
		{
			XMsg(L"[Mail] Close mailbox");
			g_Mail.CloseMailBox();
			CAutoEngine::SleepEngine(1000);
		}
		else
		{
			m_nMailAcceptStatus = EMRS_Watch;
			dwLastCheckTime = GetTickCount64();
			g_bCheckMailExist = FALSE;
		}
	}
		break;
	default:
		break;
	}

	return Proc_Return;
}

UINT_PTR GetEventMultiDayAttendCtrl()
{
	UINT_PTR dwCtrl = 0;

	UINT_PTR dwEventMultiDayAttend = __Field(ADDR_FUNC_FIELD_GET_EVENT_MULTIDAY_POPUP);
	if (dwEventMultiDayAttend)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_MULTIDAY_ATTEND_CTRL), dwEventMultiDayAttend);

	return dwCtrl;
}

BOOL CAutoDuty::OnEventFreePassProc()
{
	//if (g_SettingInfo.GetMajor()->bReceiveFootstepMission/* && g_Character.GetCurLevel() >= 100*/)
	if(FALSE)
	{
		static QWORD dwPrevCheckTime = 0;
		switch (m_nFreePassStatus)
		{
		case EEFP_None:
			return Proc_Continue;
		case EEFP_Check:
		{
			/*if (GetTickCount64() - dwPrevCheckTime < 12 * 60 * 60 * 1000)
				return Proc_Continue;*/

			if (GetEventMultiDayAttendCtrl() == FALSE)
				return Proc_Continue;
			m_nFreePassStatus = EEFP_OpenUI;
			break;
		}
		case EEFP_OpenUI:
		{
			if (GetEventMultiDayAttendCtrl())
			{
				XMsg(L"[EventMultiDay] Move to Free pass");
				CAutoEngine::SleepEngine(500);
				m_nFreePassStatus = EEFP_FreePass;
			}
			else
			{
				XMsg(L"[EventMultiDay] Open Event multiday popup");
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_EVENTMULTI_DAY_POPUP));
				CAutoEngine::SleepEngine(1500);
			}
			break;
		}
		case EEFP_FreePass:
		{
			UINT_PTR dwCtrl = GetEventMultiDayAttendCtrl();
			if (dwCtrl)
			{
				XMsg(L"[EventMultiDay] Free pass");
				UINT_PTR dwBtnFreePass = __QWORD(dwCtrl + OFFSET_FREEPASS_BTN);
				if (dwBtnFreePass)
				{
					XMsg(L"[EventMultiDay] Set FreePass button click");
					SetClickButtonWithHandle(dwBtnFreePass);
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SEND_FREEPASS_BTN_ONUP));
					CAutoEngine::SleepEngine(1000);
				}
				m_nFreePassStatus = EEFP_Close;
			}
		}
		case EEFP_Close:
		{
			if (GetEventMultiDayAttendCtrl())
			{
				XMsg(L"[EventMultiDay] Close Event Multi Day popup");
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_EVENT_MULTI_DAY_ATTEND_POPUP));
				CAutoEngine::SleepEngine(500);
				break;
			}

			dwPrevCheckTime = GetTickCount64();
			m_nFreePassStatus = EEFP_Check;
			break;
		}
		default:
			break;
		}

		return Proc_Return;
	}
	else
	{
		UINT_PTR dwCtrl = GetEventMultiDayAttendCtrl();
		if (dwCtrl)
		{
			XMsg(L"[EventMultiDay] Close Event Multi Day popup");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_EVENT_MULTI_DAY_ATTEND_POPUP));
			return Proc_Return;
		}

		return Proc_Continue;
	}
}

void CAutoDuty::StartGuildAttendance()
{
	m_nGuildAttendStatus = EGAS_Check;
}

BOOL CAutoDuty::IsAttendingGuild()
{
	return m_nGuildAttendStatus != EGAS_None && m_nGuildAttendStatus != EGAS_Check;
}

BOOL CAutoDuty::GuidAttendanceProc()
{
	static BOOL s_bStartedCampFire = FALSE;
	static BOOL m_nJoinTryCount = 0;

	switch (m_nGuildAttendStatus)
	{
	case EGAS_None:
		return Proc_Continue;
	case EGAS_Check:
	{
		if (g_SettingInfo.GetMajor()->bUseGuildAttendance == FALSE)
			return Proc_Continue;

		if (g_Character.GetCurLevel() < 100)
			return Proc_Continue;

		static QWORD qwPrevTick = 0;
		if (GetTickCount64() - qwPrevTick < 2 * 60 * 60 * 1000)
			return Proc_Continue;
		qwPrevTick = GetTickCount64();

		//if (g_Character.GetGuildNo() != 0)
		{
			XMsg(L"[Guild] Start guild Attendance");
			m_nGuildAttendStatus = EGAS_OpenMenu;
			m_nAgitIndex = 0;
			break;
		}

		return Proc_Continue;
	}
	break;
	case EGAS_OpenMenu:
	{
		if (IsMainMenuOpen())
		{
			XMsg(L"[Guild] Main Menu is opened");
			m_nJoinTryCount = 0;
			m_nGuildAttendStatus = EGAS_Open;
		}
		else
		{
			XMsg(L"[Guild] Open Main Menu");
			OpenMainMenu();
			_SleepEngine(2000);
		}
	}
	break;
	case EGAS_Open:
	{
		UINT_PTR qwConfirmBtn = 0;
		if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"ConfirmButton", FALSE, &qwConfirmBtn) == TRUE)
		{
			XMsg(L"[Guild] Enter Guild By withdraw");
			if (qwConfirmBtn)
				CUIButtonTouch(qwConfirmBtn);
			m_nGuildAttendStatus = EGAS_Finish;
			break;
		}

		if (g_Character.GetGuildNo() == 0 && g_GuildDungeon.IsOpenGuildUnenterPopup())
		{
			XMsg(L"[Guild] Not in guild, join first");
			m_nGuildAttendStatus = EGAS_Join;
			break;
		}

		UINT_PTR qwPopup = g_Guild.GetGuildInformationCtrl(); // GetIControlWithName("GuildInformationPopup_V2(Clone)");
		if (qwPopup)
		{
			XMsg(L"[Guild] Guild info popup is opened");
			m_nGuildAttendStatus = EGAS_Attend;
		}
		else
		{
			XMsg(L"[Guild] Open Guild info popup");
			g_Guild.OpenGuildInfoPopup();
			_SleepEngine(2000);
		}
		break;
	}
	case EGAS_Join:
	{
		if (g_GuildDungeon.IsOpenGuildUnenterPopup())
		{
			XMsg(L"[GuildLadder] Show join popup");
			m_nJoinTryCount++;
			g_GuildDungeon.JoinButtonHandler();
		}
		else
		{
			XMsg(L"[GuildLadder] Move to join auto join");
			m_nGuildAttendStatus = EGAS_SelAllList;
		}
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case EGAS_SelAllList:
	{
		XMsg(L"[GuildLadder] Select all list tab");
		g_GuildDungeon.ChangeGuildSubTab(2);
		CAutoEngine::SleepEngine(3000);
		m_nGuildAttendStatus = EGAS_QuickJoin;
		break;
	}
	case EGAS_QuickJoin:
	{
		XMsg(L"[GuildLadder] Try to direct join");
		g_GuildDungeon.DirectJoinGuild();
		CAutoEngine::SleepEngine(2000);
		m_nGuildAttendStatus = EGAS_ConfirmJoin;
		break;
	}
	case EGAS_ConfirmJoin:
	{
		XMsg(L"[GuildLadder] Confirm quick join");
		g_GuildDungeon.QuickJoinOnUp();
		m_nGuildAttendStatus = EGAS_Open;
		CAutoEngine::SleepEngine(2000);
		break;
	}
	case EGAS_Attend:
	{
		UINT_PTR qwPopup = g_Guild.GetGuildInformationCtrl(); // GetIControlWithName("GuildInformationPopup_V2(Clone)");
		if (qwPopup)
		{
			UINT_PTR qwBtn = __QWORD(qwPopup + OFFSET_GET_ATTENDANCEBTN);	// public CUIButton GetAttendanceButtno;
			if (qwBtn && CUIButton_Is_Active(qwBtn))
			{
				XMsg(L"[Guild] Get Attendance");
				CUIButtonTouch(qwBtn);
				_SleepEngine(2000);
			}
		}
		m_nGuildAttendStatus = EGAS_OpenContent;
	}
	break;
	case EGAS_OpenContent:
	{
		XMsg(L"[Guild] Open Content(%d)", m_nAgitIndex);
		if (m_nAgitIndex >= 4)
		{
			XMsg(L"[Guild] Check all attendance(4)");
			m_nGuildAttendStatus = EGAS_Finish;
			break;
		}

		if (m_nAgitIndex != 1 && g_Guild.IsRedDotVisible(m_nAgitIndex))
		{
			if (g_Guild.OpenContentPopup(m_nAgitIndex))
			{
				XMsg(L"[Guild] Open Agit Popup(%d)", m_nAgitIndex);
				m_nGuildAttendStatus = EGAS_CheckPopup;
				s_bStartedCampFire = FALSE;
				break;
			}
		}

		XMsg(L"[Guild] No Reddot(%d)", m_nAgitIndex);
		m_nAgitIndex++;
	}
	break;
	case EGAS_CheckPopup:
	{
		if (ConfirmConfirmPopup())
		{
			XMsg(L"[Guild] Confirm Camp fire");
			_SleepEngine(1500);
			break;
		}

		UINT_PTR qwIControl = 0;
		if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"CancelButton", FALSE, NULL, &qwIControl) == TRUE)
		{
			UINT_PTR qwTreePoup = __QWORD(qwIControl + OFFSET_CAMPFIRE_POPUP); // public CampfireBuffPopup CampfireBuffPopup;
			if (qwTreePoup && GetGameCtrlActiveHierarchy(qwTreePoup))
			{
				UINT_PTR qwBtn = __QWORD(qwTreePoup + OFFSET_CAMPFIRE_CONFIRM); // public CUIButton ConfirmButton; -> public class CampfireBuffPopup : MonoBehaviour
				if (qwBtn && CUIButton_Is_Active(qwBtn))
				{
					CUIButtonTouch(qwBtn);
					break;
				}
			}
		}

		if (IsNowTopWidget(L"GuildCampFirePopup(Clone)", L"btn_exit") == TRUE)
		{
			if (g_Guild.DoCampFire() == FALSE)
			{
				if (s_bStartedCampFire == FALSE)
				{
					XMsg(L"[Guild] Start Camp Fire");
					g_Guild.StartCampFire();
					s_bStartedCampFire = TRUE;
					_SleepEngine(2000);
				}
				else
				{
					XMsg(L"[Guild] No Camp Fire avalable");
					g_Guild.CloseCampFirePopup();
					_SleepEngine(1000);
				}
			}
			else
			{
				XMsg(L"[Guild] Do Camp Fire");
				_SleepEngine(1500);
			}
			break;
		}

		if (IsNowTopWidget(L"GuildSubPopup(Clone)", NULL) == TRUE)
		{
			if (g_Guild.ConfirmGuildSubPopup() == FALSE)
			{
				XMsg(L"[Guild] No acceptable Sub popup");
				g_Guild.CloseGuildSubPopup();
			}
			else
			{
				XMsg(L"[Guild] Accept GuildSub Popup");
			}
			_SleepEngine(1500);
			break;
		}
		m_nAgitIndex++;
		m_nGuildAttendStatus = EGAS_OpenContent;
	}
	break;
	case EGAS_Finish:
	{
		UINT_PTR qwButton = 0;
		if (IsNowTopWidget(L"GuildPopup(Clone)", L"ButtonPopupClose", FALSE, &qwButton) == TRUE)
		{
			XMsg(L"[Guild] Close Guild Popup");
			if (qwButton)
				CUIButtonTouch(qwButton);
			_SleepEngine(1500);
			break;
		}

		if (IsMainMenuOpen())
		{
			XMsg(L"[Guild] Close Top Menu");
			CloseMainMenu();
			_SleepEngine(1000);
			break;
		}

		m_nGuildAttendStatus = EGAS_None;
	}
	break;
	}

	return Proc_Return;
}

BOOL CAutoDuty::OnAttendanceProc()
{
	switch (m_nAttendanceStatus)
	{
	case EAST_None:
	{
		static QWORD qwPrevTick = 0;
		if (GetTickCount64() - qwPrevTick < 60 * 60 * 1000)
			return Proc_Continue;
		qwPrevTick = GetTickCount64();

		if (g_Duty.IsHasNewAttendance())
		{
			XMsg(L"[Attendance] Has new attendance");
			m_nAttendanceStatus = EAST_Open;
			break;
		}
		return Proc_Continue;
	}
	case EAST_Open:
	{
		if (g_Reward.IsCombinedDutyPopupShow())
		{
			XMsg(L"[Attendance] Change attendance tab");
			g_Duty.SelectAttendanceTab(); // public class CombinedDuty -> ChangeTab
			m_nAttendanceStatus = EAST_GetReward;
		}
		else
		{
			XMsg(L"[Attendance] Open Combined Duty");
			FnCallwith11Param(1, 0x227, 0x10, 0, 0, 1, 0, 0, 0, -1, 0, Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY)); // 0x11
		}
		_SleepEngine(1500);
		break;
	}
	case EAST_GetReward:
	{
		if (g_Duty.ConfirmRewardItemResultPopup())
		{
			XMsg(L"[Attendance] Confirm ItemResultPopup");
			_SleepEngine(500);
			break;
		}

		if (g_Duty.GetBonusReward())
		{
			XMsg(L"[Attendance] Get Bonus Reward");
			_SleepEngine(1000);
			break;
		}

		m_nAttendanceStatus = EAST_Close;
		break;
	}
	case EAST_Close:
	{
		if (g_Reward.IsCombinedDutyPopupShow())
		{
			XMsg(L"[Attendance] Close Combined Duty");
			g_Reward.CloseCombinedDuty();
			_SleepEngine(1000);
			break;
		}

		XMsg(L"[Attendance] Attendance finished");
		m_nAttendanceStatus = EAST_None;
	}
	break;
	}

	return Proc_Return;
}