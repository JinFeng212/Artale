#include "stdafx.h"
#include "AutoEngine.h"
#include "proc/SettingInfo.h"
#include "proc/Schedule.h"
#include "proc/AutoInit.h"
#include "proc/AutoShop.h"
#include "proc/AutoProtect.h"
#include "proc/AutoQuest.h"
#include "proc/AutoSkill.h"
#include "proc/AutoChannel.h"
#include "proc/AutoDuty.h"
#include "proc/AutoStarForce.h"
#include "proc/AutoHunt.h"
#include "proc/AutoParty.h"
#include "proc/AutoWorldHunt.h"
#include "proc/AutoMap.h"
#include "proc/AutoForge.h"
#include "proc/AutoPet.h"
#include "proc/dungeon/AutoMini.h"
#include "proc/dungeon/AutoDaily.h"
#include "proc/dungeon/AutoElite.h"
#include "proc/dungeon/AutoPyramid.h"
#include "proc/dungeon/AutoMulung.h"
#include "proc/dungeon/AutoPirate.h"
#include "proc/dungeon/AutoMonster.h"
#include "proc/dungeon/AutoEvolving.h"
#include "proc/dungeon/AutoCooking.h"
#include "proc/dungeon/AutoMTower.h"
#include "proc/dungeon/AutoEpisode.h"
#include "proc/dungeon/AutoGuild.h"
#include "proc/dungeon/AutoExpedition.h"
#include "proc/dungeon/AutoDimension.h"
#include "proc/dungeon/AutoMPark.h"
#include "proc/dungeon/AutoExpDungeon.h"
#include "proc/AutoProtect.h"
#include "proc/AutoTreasureBoxOnce.h"
#include "proc/JewelCombine.h"
#include "proc/AutoLogin.h"
#include "proc/dungeon/AutoYard.h"
#include "proc/AutoAuction.h"
#include "proc/StealSkill.h"
#include "core/Character.h"
#include "core/Core.h"
#include "core/general.h"
#include "core/Inven.h"
#include "core/GameActor.h"
#include "core/Quest.h"
#include "core/Duty.h"
#include "core/Skill.h"
#include "core/option.h"
#include "core/GameMap.h"
#include "core/Party.h"
#include "core/pet.h"
#include "core/Forge.h"
#include "core/EliteDungeon.h"
#include "core/MonsterPark.h"
#include "core/DailyDungeon.h"
#include "core/MiniDungeon.h"
#include "core/MonsterDungeon.h"
#include "core/AdventureYard.h"
#include "core/GuildDungeon.h"
#include "core/PyramidDungeon.h"
#include "core/MulungDungeon.h"
#include "core/EpisodeDungeon.h"
#include "core/ExpTimeDungeon.h"
#include "core/CookingDungeon.h"
#include "core/Storage.h"
#include "proc/SettingInfo.h"
#include "proc/Violetta.h"
#include "ComUIManager.h"
#include "AutoManager.h"
#include "core/EvolvingSystem.h"
#include "core/DimensionInvade.h"
#include "core/ExpeditionDungeon.h"
#include "core/MTowerDungeon.h"
#include "core/Mail.h"
#include "core/GameLogin.h"

CAutoEngine g_AutoEngine;

CAutoEngine::CAutoEngine()
{
	m_bCheckGameSetting = FALSE;
}

CAutoEngine::~CAutoEngine()
{
}

void CAutoEngine::Init()
{
	g_nHuntStatus = e_HuntStatus_Decide;
	g_AutoChannel.InitStatus();
	g_AutoShop.InitStatus();
	g_AutoQuest.InitStatus();
	g_AutoDuty.InitStatus();
	g_AutoMini.InitStatus(FALSE);
	g_AutoDaily.InitStatus(FALSE);
	g_AutoElite.InitStatus(FALSE);
	g_AutoMulung.InitStatus(FALSE);
	g_AutoEvolving.InitStatus(FALSE);
	g_AutoCooking.InitStatus(FALSE);
	g_AutoPyramid.InitStatus(FALSE);
	g_AutoPirate.InitStatus(FALSE);
	g_AutoStarForce.InitStatus();
	g_AutoWorldHunt.InitStatus();
	g_AutoExpedition.InitStatus();
	g_AutoMPark.InitStatus(FALSE);
	g_stealSkill.StartProc();
	g_AutoDimension.InitStatus();
}

BOOL CAutoEngine::OnBusyRefreshProc(UINT_PTR dwCurTime)
{
	BOOL bRet = FALSE;
	static QWORD dwPrevCheckTime = 0;
	static BOOL bPrint = TRUE;

	if (dwCurTime - dwPrevCheckTime > FAST_ENGINE_INTERVAL)
	{
		XMsg(L"[XLOG][DebugTrace] ======================== <BusyRefreshProc> ========================");
		bRet = g_Character.RefreshCharacterInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshCharacterInfo Finished> ========================");
		g_GameActor.RefreshActor(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshActor Finished> ========================:%d", g_Character.GetCurLevel());
		dwPrevCheckTime = dwCurTime;
	}
	if (bPrint == TRUE)
		bPrint = FALSE;
	return bRet;
}

BOOL CAutoEngine::OnSlowRefreshProc(UINT_PTR dwCurTime)
{
	BOOL bRet = FALSE;
	static QWORD dwPrevCheckTime = 0;
	if (dwCurTime - dwPrevCheckTime > SLOW_ENGINE_INTERVAL)
	{
		static BOOL bPrint = TRUE;

		XMsg(L"[XLOG][DebugTrace] ======================== <OnSlowRefreshProc> ========================:%d", g_Character.GetCurLevel());
		if (g_InvenInfo.RefreshBag(bPrint) > 0)
			bRet = TRUE;
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshBag Finished> ========================:%d", g_Character.GetCurLevel());
		if (g_Character.GetCurLevel() > 5)
		{
			XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Pet Info> ========================:%d", g_Character.GetCurLevel());
			g_Pet.RefreshDeckPetList(bPrint);
		}
		XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Pet Finished> ========================:%d", g_Character.GetCurLevel());
		g_InvenInfo.RefreshSuit(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshSuit Finished> ========================:%d", g_Character.GetCurLevel());
		g_Quest.RefreshQuestInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshQuestInfo Finished> ========================:%d", g_Character.GetCurLevel());
		g_Quest.RefreshQuestTheme(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshQuestTheme Finished> ========================:%d", g_Character.GetCurLevel());
		g_Duty.RefreshDutyInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshDutyInfo Finished> ========================:%d", g_Character.GetCurLevel());
		g_Skill.RefreshSkill(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshSkill Finished> ========================:%d", g_Character.GetCurLevel());
		g_Skill.RefreshBuff(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshBuff Finished> ========================:%d", g_Character.GetCurLevel());
		if(g_AutoInit.IsInitializeFinished())
			g_Skill.RefreshFeverBuff(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshFeverBuff Finished> ========================:%d", g_Character.GetCurLevel());
		dwPrevCheckTime = dwCurTime;
		if (bPrint)
			bPrint = FALSE;
	}
	return bRet;
}

E_RefreshResult CAutoEngine::OnRefreshProc()
{
	E_RefreshResult nRet = e_RefreshResult_Fail;

	if (g_GameMap.GetCurWorldID() == 0)
		return nRet;

	QWORD dwCurTime = GetTickCount64();
	XMsg(L"[XLOG][DebugTrace] ======================== Refresh Proc Start ========================");
	if (OnBusyRefreshProc(dwCurTime) == TRUE)
		nRet = e_RefreshResult_Ignore;
	XMsg(L"[XLOG][DebugTrace] ======================== <OnBusyRefreshProc Finished> ========================");

	if (OnSlowRefreshProc(dwCurTime) == TRUE)
		nRet = e_RefreshResult_Success;

	return nRet;
}

void ShowCurrentStatus()
{
	static QWORD s_dwShowStatusTime = 0;
	if (GetTickCount64() - s_dwShowStatusTime > 1 * 1000)
	{
		XMsg(L"[Current Status] g_nHuntStatus: %d", g_nHuntStatus);
		s_dwShowStatusTime = GetTickCount64();
	}
}

BOOL EscapeUnexpectedDungeon()
{
	BOOL bRet = Proc_Continue;

	if (g_nHuntStatus != e_HuntStatus_Cooking && g_CookingDungeon.IsInDungeon())
	{
		_SendLog(L"退出糖寶寶副本");
		g_CookingDungeon.OnWorld();
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
	}
	if (g_nHuntStatus != e_HuntStatus_MonsterPark && (g_MonsterPark.IsHuntFinish() || g_MonsterPark.IsInDungeon()))
	{
		_SendLog(L"退出怪物公園");
		g_MonsterPark.OnWorld();
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
	}
	return bRet;
}

BOOL CAutoEngine::OnWatchMpChangeProc()
{
	if (g_Character.GetCurLevel() < 15)
		return Proc_Continue;
	/*if (IsInAnyDungeon() == TRUE)
		return Proc_Continue;
	DWORD nJobType = g_Character.GetCurJob();
	if (nJobType == e_JobType_DemonSlayer && nJobType == e_JobType_AngelicBuster && nJobType == e_JobType_Aran && nJobType == e_JobType_DemonAvenger)
		return Proc_Continue;*/

	static QWORD s_dwLastMpChangeTime = 0;
	static DWORD s_dwLastMpValue = 0;
	DWORD dwCurMp = g_Character.GetCharacterInfo()->dwCurMP;
	if(dwCurMp != s_dwLastMpValue || g_bRunAuto == FALSE)
		s_dwLastMpChangeTime = GetTickCount64();

	if (s_dwLastMpChangeTime > 0 && GetTickCount64() - s_dwLastMpChangeTime > 5 * 60 * 1000)
	{
		XMsg(L"[MpWatchProc] No mana change for 5 minutes, restart game");
		g_ComUIManager.SendEventPacketToUI(e_SO_UI_GameDisconnect);
		XMsg(L"[ExitGameProcess]================<Exit Game by No Mana Change>==============");
		KillMe();
		return Proc_Return;
	}
	s_dwLastMpValue = dwCurMp;
	return Proc_Continue;
}

void CAutoEngine::CheckGameSetting()
{
	if (IsGameSettingChecked() == FALSE)
	{
		BOOL bMustRestart = FALSE;
		/*if (g_bChangeSellItemSetting && g_AutoShop.ChangeItemSellSetting() == TRUE)
		{
			XMsg(L"[CheckItemSellSetting] SellItemSetting Changed");
			_SendLog(L"已變更出售设定");
			bMustRestart = TRUE;
		}*/

		if (g_bChangeOptionRootSetting && ChangeOptionRootSetting() == TRUE)
		{
			XMsg(L"[EnvironmentSetting] Option Root Setting Changed");
			_SendLog(L"已變更遊戲基本设定");
			bMustRestart = TRUE;
		}

		if (g_dwChangeFrame30FPS != 0 && ChangeFrameRate() == TRUE)
		{
			XMsg(L"[FrameRateSetting] Frame FPS Setting Changed");
			_SendLog(L"已變更FPS设定");
			bMustRestart = TRUE;
		}

		/*if (bMustRestart)
		{
			XMsg(L"[CheckItemSellSetting] Restart Engine to Appy ItemSellingSetting or Option Root Change");
			_SendLog(L"为激活游戏设定，重启游戏");
			KillMe();
		}
		else*/
		{
			XMsg(L"[GameSetting] All Setting is Valid");
		}
		SetGameSettingChecked(TRUE);
	}
}

BOOL CAutoEngine::OnMainGameLogic()
{
	//g_mutexEngine.lock();
	XMsg(L"[XLOG][MainThread]================<1>================");

	g_AutoManager.OnThreadSafeFunction();

	if (g_bLoginedToGame)
	{
		if (g_dwMoveStartedTime > 0)
		{
			Cell* pCurCell = (Cell*)g_GameMap.GetCurCell();
			XMsg(L"[ManulHunt] Check Reached to Target Pos(%d,%d)", pCurCell->get_CellX(), g_dwTargetCellX);
			if (GetTickCount64() - g_dwMoveStartedTime > 15000 ||
				(g_dwTargetCellX == 30000 && GetTickCount64() - g_dwMoveStartedTime > 1000) ||
				(g_dwTargetCellX == 0 && GetTickCount64() - g_dwMoveStartedTime > 2500) ||
				(g_dwTargetCellX != 0 &&
					pCurCell &&
					((g_dwMoveStartedType == 1 && (DWORD)pCurCell->get_CellX() <= g_dwTargetCellX) || (g_dwMoveStartedType == 2 && (DWORD)pCurCell->get_CellX() >= g_dwTargetCellX))))
			{
				XMsg(L"[ManulHunt] Reached to target pos(%d)", g_dwTargetCellX);
				if (g_dwMoveStartedType == 1)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_UP));
				else if (g_dwMoveStartedType == 2)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_UP));
				else if (g_dwMoveStartedType == 3)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_UP_ON_UP));
				else if (g_dwMoveStartedType == 4)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_UP));
				g_dwMoveStartedType = 0;
				g_dwMoveStartedTime = 0;
				g_dwTargetCellX = 0;
			}
			else
			{
				UINT_PTR dwTemp[3] = { 0, };
				if (g_dwMoveStartedType == 1)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_LEFT_ON_HOVER));
				else if (g_dwMoveStartedType == 2)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_RIGHT_ON_HOVER));
				else if (g_dwMoveStartedType == 3)
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_UP_ON_HOVER), (UINT_PTR)dwTemp);
				else if (g_dwMoveStartedType == 4)
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_DOWN_ON_HOVER));
			}
		}
	}

	if (g_Violetta.OnProc() == Proc_Return)
		return Proc_Return;

	static QWORD dwPrevTime = 0;
	QWORD dwCurTime = GetTickCount64();
	if (dwCurTime - dwPrevTime < FAST_ENGINE_INTERVAL) return Proc_Continue;
	dwPrevTime = dwCurTime;

	XMsg(L"[XLOG][MainThread]================<2>================");

	g_SettingInfo.OnSettingInfoProc();
	XMsg(L"[XLOG][MainThread]================<3>================");

	if (g_AutoEngine.OnAssistEngineProc() == Proc_Return)
		return Proc_Return;

	XMsg(L"[XLOG][MainThread]================<4>================");

	if (g_bLoginedToGame == FALSE)
	{
		if (g_AutoLogin.OnProc() == Proc_Return)
			return Proc_Return;
	}

	/*
	#if !GD_ENGINE_WORK
		return;
	#endif*/
	XMsg(L"[XLOG][MainThread]================<6>================");

	if (g_bLoginedToGame == TRUE)
	{
		XMsg(L"[XLOG][MainThread]================<Logined>================");
		if (g_GameLogin.IsOpenTouchStart())
		{
			XMsg(L"TouchStart Opened while Hunting");
			g_bLoginedToGame = FALSE;
			g_AutoLogin.StartLogin();
			return Proc_Return;
		}

		if (g_AutoEngine.OnAutoEngineProc() == Proc_Return)
			return Proc_Return;
	}
	//g_mutexEngine.unlock();

	return Proc_Continue;
}

BOOL CAutoEngine::OnAutoEngineProc()
{
	BOOL bRet = Proc_Continue;
	QWORD dwCurTime = GetTickCount64();

	if (dwCurTime < EngineDelayTime)
		return bRet;

	if (g_AutoExpedition.OnCircuitExpProc() == Proc_Return)
		return Proc_Return;

	XMsg(L"[XLOG][AutoEngine]================<1>================");
	bRet = OnBlackScreenProc();
	if (bRet == Proc_Return)
		return bRet;
	XMsg(L"[XLOG][AutoEngine]================<2>================");

	bRet = OnTutorialProc();
	if (bRet == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][AutoEngine]================<4>================");

	E_RefreshResult nRefreshRet = OnRefreshProc();

	XMsg(L"[XLOG][AutoEngine]================<5>================");
	/*static BOOL sBCheckPhantomLevel = FALSE;
	if (sBCheckPhantomLevel == FALSE)
	{
		if (g_SettingInfo.GetMajor()->bIgnoreSkillCoolTime/ * && g_Character.GetCurLevel() >= 100 && g_Character.GetCurJob() == e_JobType_Phantom* /)
		{
			XMsg(L"[PHANTOM] ***************** Patch skill check funtions *****************");
			g_bNoCoolTimeUseSkill = TRUE;
			sBCheckPhantomLevel = TRUE;
			XMsg(L"[PHANTOM] ***************** Patch skill check funtions finished *****************");
		}
	}*/

	if (nRefreshRet == e_RefreshResult_Fail)
		return bRet;

	if (IsInAnyDungeon() == FALSE)
	{
		//g_Skill.ReleaseTimeoutSkill();

		XMsg(L"[XLOG][AutoEngine]================<6>================");
#if 0
		if (g_SettingInfo.GetSchedule()->bAutoChangeCharacter2)
		{
			if (g_Character.GetCurLevel() > 0 && g_Character.GetCurLevel() >= g_SettingInfo.GetSchedule()->dwThresholdLevel1)
			{
				XMsg(L"[AutoLevelup] <2> Character level is equal or greater than %d", g_SettingInfo.GetSchedule()->dwThresholdLevel1);

				g_AutoLogin.SetCharacSelectSatus();
				g_bLoginedToGame = FALSE;
				return bRet;
			}
		}
		XMsg(L"[XLOG][AutoEngine]================<7>================");

		if (g_SettingInfo.GetSchedule()->bAutoChangeCharacter)
		{
			if (g_Character.GetCurLevel() > 0 && g_Character.GetCurLevel() >= g_SettingInfo.GetSchedule()->dwThresholdLevel0)
			{
				XMsg(L"[AutoLevelup] <1> Character level is equal or greater than %d", g_SettingInfo.GetSchedule()->dwThresholdLevel0);

				g_AutoLogin.SetCharacSelectSatus();
				g_bLoginedToGame = FALSE;
				return bRet;
			}
		}
		XMsg(L"[XLOG][AutoEngine]================<8>================");
#endif

		if (nRefreshRet == e_RefreshResult_Success)
		{
			static DWORD bSendSkillInfo = FALSE;
			if (bSendSkillInfo == FALSE)
			{
				g_ComUIManager.SendSkillInfoToUI();
				bSendSkillInfo = TRUE;
			}
		}
		XMsg(L"[XLOG][AutoEngine]================<9>================");
	}

	if (GetTickCount64() - g_dwSendCharacInfoTime > 10 * 1000)
	{
		if(g_GameMap.GetCurWorldID() != 0)
			g_ComUIManager.SendCharInfoToUI();
		g_dwSendCharacInfoTime = GetTickCount64();
	}

	XMsg(L"[XLOG][AutoEngine]================<9<0>>================");
	if (g_bOpenAuctionAndStopAuto)
	{
		g_bRunAuto = FALSE;
		if (g_Auction.IsOpenAuction())
			g_bOpenAuctionAndStopAuto = FALSE;
		else
		{
			g_Auction.OpenAuction();
			CAutoEngine::SleepEngine(5000);
		}
	}

	if (g_bStopAutoHuntAfterVioletta)
	{
		XMsg(L"[XLOG][AutoEngine] Stop Auto play after violetta");
		if (IsAutoPlaying() == TRUE)
		{
			StartAutoPlay(FALSE);
			return Proc_Return;
		}
		else
			g_bStopAutoHuntAfterVioletta = FALSE;
	}

	if (g_bRefreshSkillOnce)
	{
		g_bRefreshSkillOnce = FALSE;
		BOOL bPrint = TRUE;
		XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Character Start> ========================:%d", g_Character.GetCurLevel());
		g_Character.RefreshCharacterInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Character Info> ========================:%d", g_Character.GetCurLevel());
		g_GameActor.RefreshActor(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Actor Info> ========================:%d", g_Character.GetCurLevel());
		g_InvenInfo.RefreshBag(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshBag Finished> ========================:%d", g_Character.GetCurLevel());
		g_Pet.RefreshDeckPetList(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <Refresh Pet Finished> ========================:%d", g_Character.GetCurLevel());
		//g_InvenInfo.RefreshSuit(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshSuit Finished> ========================:%d", g_Character.GetCurLevel());
		g_Quest.RefreshQuestInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshQuestInfo Finished> ========================:%d", g_Character.GetCurLevel());
		g_Quest.RefreshQuestTheme(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshQuestTheme Finished> ========================:%d", g_Character.GetCurLevel());
		g_Duty.RefreshDutyInfo(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshDutyInfo Finished> ========================:%d", g_Character.GetCurLevel());
		g_Skill.RefreshSkill(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshSkill Finished> ========================:%d", g_Character.GetCurLevel());
		g_Skill.RefreshBuff(bPrint);
		XMsg(L"[XLOG][DebugTrace] ======================== <RefreshBuff Finished> ========================:%d", g_Character.GetCurLevel());
	}
	XMsg(L"[XLOG][AutoEngine]================<9<01>>================");

	if (g_bRunAuto == FALSE)
	{
		XMsg(L"[XLOG][AutoEngine]================<9<1>>================");
		/*if (g_Quest.IsPlayingQuest())
			g_Quest.StopQuest();*/
		if (g_AutoHunt.IsStart() == TRUE)
			g_AutoHunt.Stop();
		XMsg(L"[XLOG][AutoEngine]================<9<2>>================");
		if (g_AutoParty.IsStart() == TRUE)
			g_AutoParty.Stop();
		XMsg(L"[XLOG][AutoEngine]================<9<3>>================");
		return bRet;
	}
	
	if (g_Character.OnChangeCharacterProc() == Proc_Return)
		return Proc_Return;

	XMsg(L"[XLOG][AutoEngine]================<3>================");
	bRet = OnCloseSubPopupProc();
	if (bRet == Proc_Return)
		return bRet;

	if (g_AutoDuty.OnEventFreePassProc() == Proc_Return)
		return bRet;

	if (g_AutoProtect.OnChangeOptionProc() == Proc_Return)
		return bRet;

	XMsg(L"[XLOG][AutoEngine]================<9<4>>================");

	if (g_bWatchManaChange)
	{
		if (OnWatchMpChangeProc() == Proc_Return)
			return Proc_Return;
	}

	if (IsInAnyDungeon() == FALSE)
	{
		XMsg(L"[XLOG][AutoEngine]================<10>================");

		CheckGameSetting();

		//if (g_SettingInfo.GetMajor()->bAutoChargeAutoHuntTime)
#ifndef NO_AUTOPLAY_TEST
		{
			bRet = g_AutoShop.OnChargeAutoPlayTimeProc();
			if (bRet == Proc_Return)
				goto L_SELF_EXIT;
		}
#endif
	}
	XMsg(L"[XLOG][AutoEngine]================<11>================");

	bRet = OnReviveProc();
	if (bRet == Proc_Return)
		goto L_SELF_EXIT;
		
	XMsg(L"[XLOG][AutoEngine]================<11<1>>================");
	static QWORD dwPrevCheckTime = 0;
	if (dwCurTime - dwPrevCheckTime > SLOW_ENGINE_INTERVAL)
	{
		dwPrevCheckTime = dwCurTime;

		XMsg(L"[XLOG][MAJORLOGIC]-------------1----------------");
		bRet = g_AutoInit.OnProc();
		if (bRet == Proc_Return)
			goto L_SELF_HUNT;

		XMsg(L"[XLOG][MAJORLOGIC]-------------2----------------");
#if 0
		if (g_SettingInfo.GetItem()->bAutoEquipPetAndBuff/* && g_bDisconnectedOnce == FALSE*/ && g_bPetExpireSoon == FALSE)
		{
			XMsg(L"[XLOG][MAJORLOGIC]-------------2<1>----------------");
			bRet = g_AutoPet.OnEquipPetProc();
			if (bRet == Proc_Return)
				goto L_SELF_HUNT;
		}
#endif
		bRet = g_AutoPet.OnPetAutoHpPotionProc();
		if (bRet == Proc_Return)
			return bRet;

		XMsg(L"[XLOG][MAJORLOGIC]-------------3----------------");
		bRet = OnMacroPreventProc();
		if (bRet == Proc_Return)
			goto L_SELF_EXIT;

		XMsg(L"[XLOG][MAJORLOGIC]-------------3<1>----------------");

		if (g_AutoShop.IsOpeningNewTreasureBox() == FALSE &&
			g_nHuntStatus != e_HuntStatus_JewelCombine)
		{
			bRet = g_AutoShop.OnInvenProc();
			if (bRet == Proc_Return)
				return bRet;

			/*bRet = OnSellNormalAbrasiveProc();
			if (bRet == Proc_Return)
				return bRet;*/
			bRet = g_AutoShop.OnBuyPotionProc();
			if (bRet == Proc_Return)
				return bRet;
		}

		XMsg(L"[XLOG][MAJORLOGIC]-------------4<1>----------------");


		// IsInAnyDungeon() == FALSE
		if (g_nHuntStatus == e_HuntStatus_StarForce || 
			g_nHuntStatus == e_HuntStatus_World || 
			g_nHuntStatus == e_HuntStatus_Quest || 
			g_nHuntStatus == e_HuntStatus_Mini || 
			g_nHuntStatus == e_HuntStatus_AdventureYard ||
			IsInAnyDungeon(TRUE) == FALSE)
		{
			XMsg(L"[XLOG][MAJORLOGIC]-------------5(0)----------------");
			bRet = g_AutoForge.OnEquipBetterEquipProc();
			if (bRet == Proc_Return)
				return Proc_Return;

			XMsg(L"[XLOG][MAJORLOGIC]-------------5<1>----------------");
			bRet = g_AutoForge.OnRecheckEquipProc();
			if (bRet == Proc_Return)
				return Proc_Return;
			XMsg(L"[XLOG][MAJORLOGIC]-------------5(2)----------------");

			bRet = g_AutoDuty.OnAttendanceProc();
			if (bRet == Proc_Return)
				return bRet;

			XMsg(L"[XLOG][MAJORLOGIC]-------------5<3>----------------");
#if 1
			bRet = g_AutoDuty.OnAcceptMailProc();
			if (bRet == Proc_Return)
				return bRet;
#else
			bRet = OnRecvPostProc();
			if (bRet == Proc_Return)
				return bRet;
#endif

			bRet = g_AutoDuty.GuidAttendanceProc();
			if (bRet == Proc_Return)
				return bRet;

			XMsg(L"[XLOG][MAJORLOGIC]-------------6(0)----------------");
			bRet = g_AutoShop.OnProc();
			if (bRet == Proc_Return)
				goto L_SELF_HUNT;

			if (g_Auction.IsOpenAuction() == FALSE)
			{
				XMsg(L"[XLOG][MAJORLOGIC]-------------6(1)----------------");
				if (g_SettingInfo.GetMajor()->bCalcMapleAdventure)
				{
					bRet = g_AutoDuty.OnMapleAdventureProc();
					if (bRet == Proc_Return)
						goto L_SELF_HUNT;
				}
			}

			XMsg(L"[XLOG][MAJORLOGIC]-------------6(2)----------------");
			if (g_Character.GetCurJob() == e_JobType_Phantom)
			{
				bRet = g_stealSkill.OnProc();
				if (bRet == Proc_Return)
					goto L_SELF_EXIT;
			}

			if (g_Character.GetCurHpPer() > 0 && g_AutoBuyTreasureOnce.IsOpeningTreasureBox50() == FALSE)
			{
				XMsg(L"[XLOG][MAJORLOGIC]-------------7----------------");
				bRet = g_AutoChannel.OnProc();
				if (bRet == Proc_Return)
					goto L_SELF_EXIT;

				XMsg(L"[XLOG][MAJORLOGIC]-------------8----------------");
				bRet = g_AutoProtect.OnProc();
				if (bRet == Proc_Return)
					goto L_SELF_HUNT;

				XMsg(L"[XLOG][MAJORLOGIC]-------------9----------------");
				if (g_Auction.IsOpenAuction() == FALSE)
				{
					bRet = g_AutoForge.OnProc();
					if (bRet == Proc_Return)
						goto L_SELF_EXIT;
				}

				XMsg(L"[XLOG][MAJORLOGIC]-------------11----------------");

				bRet = g_AutoMap.OnReturnTownProc();
				if (bRet == Proc_Return)
					goto L_SELF_HUNT;


				XMsg(L"[XLOG][MAJORLOGIC]-------------12----------------");
#if 1
				bRet = g_AutoMap.EscapeClosedArea();
				if (bRet == Proc_Return)
					goto L_SELF_HUNT;
#endif

				XMsg(L"[XLOG][MAJORLOGIC]-------------13----------------");
				if (g_nHuntStatus == e_HuntStatus_World)
				{
					bRet = g_AutoMap.OnNoTeleportProc();
					if (bRet == Proc_Return)
						goto L_SELF_EXIT;
				}
			}
		}

		///////////// Only for Debug
		ShowCurrentStatus();
		////////////////////////////
		XMsg(L"[XLOG][MAJORLOGIC]-------------14<%d>----------------", g_nHuntStatus);

#if 0
		WCHAR wszRandomLog[MAX_PATH] = {0,};
		for (int i = 0;i < 8; i++)
			wszRandomLog[i] = L'A' + rand() % 26;
		OutputDebugString(wszRandomLog);
#endif

		if (EscapeUnexpectedDungeon() == Proc_Return)
			return bRet;

		XMsg(L"[XLOG][MAJORLOGIC]-------------15, g_nHuntStatus:[%d]----------------", g_nHuntStatus);

		if (g_Forge.IsOpenForge() == FALSE && g_Auction.IsOpenAuction() == FALSE)
		{
			if (g_Storage.OnProc() == Proc_Return)
				return bRet;
		}

		static BOOL s_bFirstCheckDungeon = FALSE;
		if (s_bFirstCheckDungeon == FALSE)
		{
			DWORD dwPanelKind = GetSidePanelKind();
			if (dwPanelKind == 13 || dwPanelKind == 20 || dwPanelKind == 11)
			{
				_SendLog(L"退出精灵副本[%d]", dwPanelKind);
				g_Dungeon.ExitDungeonEx();
				SleepEngine(5000);
				return Proc_Return;
			}
			s_bFirstCheckDungeon = TRUE;
		}

		if (g_nHuntStatus != e_HuntStatus_AdventureYard && g_AdventureYard.IsInDungeon() == TRUE)
		{
			_SendLog(L"退出冒險修煉場");
			g_AdventureYard.Finish();
			SleepEngine(2000);
			return Proc_Return;
		}
		XMsg(L"[XLOG][MAJORLOGIC]-------------15-0----------------");

		/////////////////////////////////////////////////////////////start
		/*WCHAR wszStatus[32] = {0,};
		wsprintf(wszStatus, L"1=========%d======", g_nHuntStatus);
		OutputDebugString(wszStatus);*/

		switch (g_nHuntStatus)
		{
		case e_HuntStatus_Decide:
		{
			if (DecideHuntStatus() == FALSE)
			{
				_SleepEngine(1000);
			}
			break;
		}
		case e_HuntStatus_Quest:
		{
			if (g_Schedule.GetHuntStatus(TRUE) != e_HuntStatus_Quest)
			{
				_SendLog(L"主綫任務已完成");
				if (g_Quest.IsPlayingQuest())
				{
					g_Quest.StopQuest();
				}
				g_nHuntStatus = e_HuntStatus_Decide;
				break;
			}
			bRet = g_AutoQuest.OnProc();
			break;
		}
		case e_HuntStatus_Mini:
		{
			bRet = g_AutoMini.OnProc();
			break;
		}
		case e_HuntStatus_Daily:
		{
			bRet = g_AutoDaily.OnProc();
			break;
		}
		case e_HuntStatus_Episode:
		{
			bRet = g_AutoEpisode.OnProc();
			break;
		}
		case e_HuntStatus_OpenTreasure:
		{
			bRet = g_AutoBuyTreasureOnce.OnOpenTreasureBox50Proc();
			break;
		}
		case e_HuntStatus_Elite:
		{
			bRet = g_AutoElite.OnProc();
			break;
		}
		case e_HuntStatus_Pyramid:
		{
			bRet = g_AutoPyramid.OnProc();
			break;
		}
		case e_HuntStatus_Mulung:
		{
			bRet = g_AutoMulung.OnProc();
			break;
		}
/*
		case e_HuntStatus_Pirate:
		{
			bRet = g_AutoPirate.OnProc();
			break;
		}*/
		case e_HuntStatus_DutyHunt:
		{
			bRet = g_AutoDuty.OnProc();
			break;
		}
		case e_HuntStatus_Monster:
		{
			bRet = g_AutoMonster.OnProc();
			break;
		}
		case e_HuntStatus_Evolving:
		{
			bRet = g_AutoEvolving.OnProc();
			break;
		}
		case e_HuntStatus_StarForce:
		{
			bRet = g_AutoStarForce.OnProc();
			break;
		}
		case e_HuntStatus_World:
		{
			bRet = g_AutoWorldHunt.OnProc();
			break;
		}
		case e_HuntStatus_Deposit_Meso:
		{
			bRet = g_Storage.OnProc();
		}
		break;
		case e_HuntStatus_JewelCombine:
		{
			bRet = g_JewelCombine.OnCombineProc();
			break;
		}
		case e_HuntStatus_GuildLadder:
		{
			bRet = g_AutoGuild.OnProc();
			break;
		}
		case e_HuntStatus_Expedition:
		{
			//bRet = g_AutoExpedition.OnProc();
			break;
		}
		case e_HuntStatus_Dimension:
		{
			bRet = g_AutoDimension.OnProc();
			break;
		}
		case e_HuntStatus_Cooking:
		{
			bRet = g_AutoCooking.OnProc();
			break;
		}
		case e_HuntStatus_MonsterPark:
		{
			bRet = g_AutoMPark.OnProc();
			break;
		}
		case e_HuntStatus_ExpTimeDungeon:
		{
			bRet = g_AutoExpTimeDG.OnProc();
			break;
		}
		case e_HuntStatus_AdventureYard:
		{
			bRet = g_AutoYard.OnProc();
			break;
		}
		case e_HuntStatus_PetEquip:
		{
			bRet = g_AutoPet.OnDefaultPetEquipProc();
			break;
		}
		case e_HuntStatus_ChangeCharacter:
		{
			if(g_Mail.IsNewMailExist())
				g_bCheckMailExist = TRUE;

			g_Character.StartChangeCharacter();
			/*
			int nNo = g_AutoLogin.GetCurLoginedCharacterNo();
			if (nNo >= 0)
			{
				_SendLog(L"[更換角色] 角色號:%d", nNo + 1);
				g_ComUIManager.SendEventPacketToUI(e_So_UI_AutoHuntTime_Exahusted, nNo);
			}
			else
			{
				_SendLog(L"[更換角色]");
			}
			g_AutoLogin.SetCharacSelectSatus(TRUE);
			g_Storage.SetCheckStorageMode(FALSE);
			g_Storage.SetStorageSaved(FALSE);
			g_bLoginedToGame = FALSE;*/
		}
		break;
		default:
			break;
		}

		if (bRet == Proc_Return)
		{
			if(g_nHuntStatus == e_HuntStatus_World ||
				g_nHuntStatus == e_HuntStatus_StarForce ||
				g_nHuntStatus == e_HuntStatus_Mini)
				goto L_SELF_HUNT;
			else
				goto L_SELF_EXIT;
		}

		XMsg(L"[XLOG][MAJORLOGIC]-------------16----------------");

		if (g_Character.GetCurHpPer() > 0)
		{
			if (g_SettingInfo.GetWorldHunt()->dwPartyHuntMode != e_PartyHunt_NoHunt)
			{
				if (g_nHuntStatus == e_HuntStatus_StarForce || g_nHuntStatus == e_HuntStatus_World)
				{
					bRet = g_AutoParty.OnProc();
					if (bRet == Proc_Return)
						goto L_SELF_HUNT;
				}
				else
					g_dwPartyCheckTime = 0;
			}

			XMsg(L"[XLOG][MAJORLOGIC]-------------17----------------");


			bRet = g_AutoSkill.OnProc();
			if (bRet == Proc_Return)
				goto L_SELF_HUNT;

			XMsg(L"[XLOG][MAJORLOGIC]-------------18----------------");

			/*bRet = g_AutoAuction.OnProc();
			if (bRet == Proc_Return)
			{
				goto L_SELF_HUNT;
			}*/
			XMsg(L"[XLOG][MAJORLOGIC]-------------19----------------");
		}
	}

L_SELF_HUNT:
	if (g_EpisodeDungeon.IsInDungeon() == FALSE && g_nHuntStatus != e_HuntStatus_Quest)
	{
		g_AutoHunt.OnProc();
	}
L_SELF_EXIT:
	XMsg(L"[XLOG][MAJORLOGIC]-------------20----------------");

	return bRet;
}

BOOL CAutoEngine::OnAssistEngineProc()
{
	UINT_PTR dwExitPopup = GetExitPopupCtrl();
	if (dwExitPopup)
	{
		XMsg(L"[PackagePortalFunc] Close Exit Popup");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EXIT_POPUP_CLOSE));
	}

	static QWORD dwPrevPingTime = GetTickCount64();
	QWORD dwCurTime = GetTickCount64();

	if (dwCurTime - dwPrevPingTime > MAX_GAME_PING_TIME)
	{
		XMsg(L"Send ping");
		g_ComUIManager.SendPingToUI();
		dwPrevPingTime = dwCurTime;
	}

	QWORD dwPongTime = g_ComUIManager.GetPongTime();
	if (dwPongTime != 0 && dwCurTime - dwPongTime > MAX_GAME_PING_TIME * 30)
	{
		XMsg(L"Pong Error");
		g_ComUIManager.SendEventPacketToUI(e_SO_UI_Pong_Error);
		EngineError(TRUE);
		return Proc_Return;
	}

	static BOOL bInitStatus = FALSE;

	//int dwCurHour = 0, dwCurMinute = 0;
	//int nCurDate = GetCurTimeInfo(g_SettingInfo.GetMajor()->dwContinent, dwCurHour, dwCurMinute);
	/*BOOL bSeller = g_bUseAuctionGlobal && g_SettingInfo.GetAuction()->bUse && g_AutoAuction.IsSeller();
	if (bSeller)
	{
		static DWORD dwPrevHour = -1;
		if (dwCurHour == 0 && dwCurMinute == 0 && dwPrevHour == 23)
		{
			XMsg(L"[Init] ########## Seller restart emulater ##########");
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_ExitEmulater_MySelf);
		}
		dwPrevHour = dwCurHour;
		return Proc_Continue;
	}*/

	int nCurHour = 0;
	int nCurMinute = 0;
	GetLocalTimeInfo(nCurHour, nCurMinute);

	int nCurTimeStamp = nCurHour * 60 + nCurMinute;
	static int nPrevStamp = 0;
	//XMsg(L"PrevStamp:%d,ResetTick:%d,CurStamp:%d", nPrevStamp, g_nResetDailyTick, nCurTimeStamp);

	if((g_nResetDailyTick == 0 && nPrevStamp > nCurTimeStamp) || 
		(g_nResetDailyTick > 0 && nPrevStamp > 0 && nPrevStamp < g_nResetDailyTick && nCurTimeStamp >= g_nResetDailyTick))
	{
		g_bAllCharacterExaustedTime = FALSE;
		g_AutoInit.ResetInit(TRUE);
		g_AutoLogin.InitNewCharacter();
		_SendLog(L"【重置游戲每日數據(%d|%d)】", nCurTimeStamp, g_nResetDailyTick);
		g_SettingInfo.SaveGameData(TRUE, TRUE);
		if (g_SettingInfo.GetAdditional()->bConvertToStartNo && g_Character.m_nCurOrderNo != g_SettingInfo.GetMajor()->dwCharacter)
		{
			g_bReturnMainCharcTime = TRUE;
			g_Character.StartChangeCharacter();
		}
	}
	nPrevStamp = nCurTimeStamp;

	/*static QWORD qwPrevTick = 0;
	if (GetTickCount64() - qwPrevTick > 5000)
	{
		EnableShowPromotion(FALSE);
		qwPrevTick = GetTickCount64();
	}*/

	return Proc_Continue;
}

BOOL OnClosePetTimePopup()
{
	static QWORD dwLastCheckTime = 0;
	if (g_bPetExpireSoon || GetTickCount64() - dwLastCheckTime > 5000)
	{
		if (g_Pet.IsExpirePetExist() == FALSE)
		{
			g_bPetExpireSoon = FALSE;
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_Pet_Expire_Soon, 1);
		}
		dwLastCheckTime = GetTickCount64();
	}
	else
	{
		UINT_PTR dwPetPopup = __Field(ADDR_FUNC_FIELD_GET_PET_TIME_POPUP);
		if (dwPetPopup)
		{
			XMsg(L"[PetTimePopup] Close pet time popup");
			if (g_bPetExpireSoon == FALSE)
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_Pet_Expire_Soon, 0);
			g_bPetExpireSoon = TRUE;
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_PET_TIME_POPUP));
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL CAutoEngine::OnCloseSubPopupProc()
{
	//XMsg(L"-------OnCloseSubPopupProc------------1");


	if (OnCloseCustomWebViewProc() == Proc_Return)
	{
		_SendLog(L"關閉活动公告");
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------2");
	if (OnAutoHuntResultCloseProc() == Proc_Return)
	{
		_SendLog(L"關閉掛機結果單床");
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------3");
	if (OnCloseTopWidgetProc() == Proc_Return)
	{
		_SendLog(L"關閉組合包單床");
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------4");
#if 1
	if (g_AutoDuty.IsAttendingGuild() == FALSE && OnGuildSubPopupCloseProc() == Proc_Return)
	{
		_SendLog(L"關閉工會單床");
		return Proc_Return;
	}
#endif

	//XMsg(L"-------OnCloseSubPopupProc------------5");
	if (OnCloseEventDailyPopup() == Proc_Return)
	{
		_SendLog(L"關閉每日活動單床");
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------6");
	if (OnClosePetTimePopup() == Proc_Return)
	{
		_SendLog(L"關閉寵物時間單床");
		SleepEngine(1000);
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------8");
	if (g_GameMap.IsOpenTeleportComplete() == TRUE)
	{
		_SendLog(L"關閉移動完成單床");
		g_GameMap.CloseTeleportComplete();
		return Proc_Return;
	}

	//XMsg(L"-------OnCloseSubPopupProc------------10");
	if (g_nHuntStatus != e_HuntStatus_Mini && g_MiniDungeon.IsOpenResultWindow() == TRUE)
	{
		g_MiniDungeon.ClickExitButton();
		CAutoEngine::SleepEngine(1000);
	}


	//XMsg(L"-------OnCloseSubPopupProc------------11");
	UINT_PTR dwCloseBtnPtr = 0;
	if (IsNowTopWidget(L"EventAttendancePopup(Clone)", L"ButtonPopupClose", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉活動簽到窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"ResultPopup", L"Exit", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉次元結果窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	UINT_PTR qwGuideCtrl = 0;
	// public class Control_PCGuidePopup : IControl
	if (IsNowTopWidget(L"PCGuidePopup(Clone) ", L"CloseBtn", FALSE, NULL, &qwGuideCtrl) == TRUE)
	{
		_SendLog(L"關閉指導窗口");
		if (qwGuideCtrl != 0)
		{
			UINT_PTR qwNext = __QWORD(qwGuideCtrl + OFFSET_GUIDE_NEXT);
			if (qwNext && GetGameCtrlActive(qwNext))
				CUIButtonTouch(qwNext);
			else
			{
				UINT_PTR qwConfirm = __QWORD(qwGuideCtrl + OFFSET_GUIDE_CONFIRM);
				if (qwConfirm && GetGameCtrlActive(qwConfirm))
					CUIButtonTouch(qwConfirm);
				else
				{
					UINT_PTR qwClose = __QWORD(qwGuideCtrl + OFFSET_GUIDE_CLOSE);
					if (qwClose)
						CUIButtonTouch(qwClose);
				}
			}
		}
	}
	if (IsNowTopWidget(L"BoostDutyMissionGuidePopup(Clone)", L"CancelButton", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉活動簽到窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"BoostDutyMissionRewardResultPopup(Clone)", L"ResultPopupClose", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉獎勵窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"NewAttendentPopup(Clone)", L"Close", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉本月簽到活動窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"CombinedComeBackUserNoticePopup(Clone)", L"ButtonPopupClose", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉冒險家再次展開窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"MainInterface(Clone)", L"CloseButton", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉窗口<1>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"ExpireMailExitPopup(Clone)", L"CancelButton", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉窗口<2>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"EasyMoviePlayPopup(Clone)", L"Button_Language_1", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"選擇預言彈窗<2>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if(IsNowTopWidget(L"BoxItemOpenResultPopup(Clone)", L"BtnConfirm", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"選擇預言彈窗<4>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"CommonPackagePopup_Template_C(Clone)", L"CloseButton", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"選擇預言彈窗<5>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"AdventureYard(Clone)", L"CloseButton", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"選擇預言彈窗<5>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"CommonAlertPopup(Clone)", L"btnConfirm", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"選擇預言彈窗<6>");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	if (IsNowTopWidget(L"AdventureYardInterface(Clone)", L"ConfirmButton_Close", FALSE, &dwCloseBtnPtr))
	{
		XMsg(L"[AdventureYard] Finished Adventure yard2.");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (IsNowTopWidget(L"AdventureYardInterface(Clone)", L"ConfirmButton", FALSE, &dwCloseBtnPtr))
	{
		XMsg(L"[AdventureYard] Finished Adventure yard.");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (IsNowTopWidget(L"EliteDungeonReward(Clone)", L"BtnReturn", FALSE, &dwCloseBtnPtr))
	{
		XMsg(L"[Elite Dungeon] Rewaord Popup displayed");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (IsNowTopWidget(L"DisassembleResultPopup(Clone)", L"ConfirmButton", FALSE, &dwCloseBtnPtr))
	{
		XMsg(L"[Disassemble] Result Popup");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (IsNowTopWidget(L"ThemaEliteSingleClearPopup(Clone)", L"BtnExit", FALSE, &dwCloseBtnPtr))
	{
		_SendLog(L"精英副本已完成");
		CUIButtonTouch(dwCloseBtnPtr);
		SleepEngine(4000);
		return Proc_Return;
	}
	else if (IsNowTopWidget(L"JewelCombineResultPopup(Clone)", L"Button_Confirm_280x70", FALSE, &dwCloseBtnPtr))
	{
		_SendLog(L"寶石合成結果");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (IsNowTopWidget(L"PackagePortalV2(Clone)", L"BtnClose", FALSE, &dwCloseBtnPtr))
	{
		_SendLog(L"關閉商店廣告");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}
	else if (g_nHuntStatus != e_HuntStatus_Mini && IsNowTopWidget(L"MiniDungeon(Clone)", L"ExitBtn", FALSE, &dwCloseBtnPtr))
	{
		_SendLog(L"關閉迷你結果單窗");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}

	//XMsg(L"-------OnCloseSubPopupProc------------7");
	/*if (OnCloseRandomBoxMultipleResultPopup() == Proc_Return)
	{
		return Proc_Return;
	}*/
	//XMsg(L"-------OnCloseSubPopupProc------------9");
	if (g_InvenInfo.IsOpenRandomBoxResultPopup() == TRUE)
	{
		_SendLog(L"關閉箱子結果單床(1)");
		g_InvenInfo.CloseRandomBoxResultPopup();
		CAutoEngine::SleepEngine(1000);
	}
	//XMsg(L"-------OnCloseSubPopupProc------------12");

	if(ConfirmDiasassemUnsetPopup())
	{
		_SendLog(L"關閉分解窗口");
		XMsg(L"[Disassemble] Confirm Disassemble Unset Popup");
		return Proc_Return;
	}
	//XMsg(L"-------OnCloseSubPopupProc------------13");

	/*UINT_PTR dwGiveupPopup = __Field(ADDR_FUNC_GET_QUEST_GIVEUP_POPUP);
	if ((g_dwForceMovePopupOpenTime > 0 && GetTickCount64() - g_dwForceMovePopupOpenTime > 1000) ||
		dwGiveupPopup != 0)
	{
		XMsg(L"[OnCloseSubPopupProc] Close Quest Giveup Popup");
		InputKeyEscape();
		g_dwForceMovePopupOpenTime = 0;
		SleepEngine(5000);
		return Proc_Return;
	}*/
	//XMsg(L"-------OnCloseSubPopupProc------------14");

	/*if (g_SettingInfo.GetMajor()->bAutoSkillPoint)
	{
		static QWORD dwPrevCheckTime = 0;
		if (GetTickCount64() - dwPrevCheckTime > 60 * 1000 && g_Skill.IsOpenQuickSkillManager())
		{
			//_SendLog(L"關閉加點窗口");
			XMsg(L"[OnCloseSubPopupProc] Close Quick Skill Manager Popup");
			dwPrevCheckTime = GetTickCount64();
			g_Skill.CloseQuickSkillEquip();
			return Proc_Return;
		}
	}*/

	//XMsg(L"-------OnCloseSubPopupProc------------15");
	if (g_GuildDungeon.GetMatchResultCtrl())
	{
		_SendLog(L"關閉窗口(11)");
		XMsg(L"[GuildLadder] Confirm Match Result Popup");
		g_GuildDungeon.MatchResultConfirmOnUp();
	}

	static QWORD dwContentsOpenCheckTime = 0;
#if 0
	DWORD dwIsOpen = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONTENTS_OPENPOPUP_ISOPEN));
	BOOL bContentsPopupIsOpen = dwIsOpen & 0xF;
#else
	BOOL bContentsPopupIsOpen = GetContentOpenPopupControl() != 0;
#endif
	if (GetTickCount64() - dwContentsOpenCheckTime > 5 * 1000)
	{
		dwContentsOpenCheckTime = GetTickCount64();
		if (bContentsPopupIsOpen)
		{
			_SendLog(L"關閉窗口(12)");
			XMsg(L"[ContentsOpenPopup]Close contents open popup");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_CONTENTS_OPENPOPUP));
		}
		
		UINT_PTR dwGuildTournamentPopup = __Field(ADDR_FUNC_GET_GUILD_TOURNAMENT_POPUP);
		if (dwGuildTournamentPopup)
		{
			_SendLog(L"關閉窗口(13)");
			XMsg(L"[ContentsOpenPopup] Close GuildTournamentBannerPopup");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GUILD_TOURNAMENT_BANNER_POPUP_CLOSE));
		}

		UINT_PTR qwSurpriseCtrl = 0;
		if (IsNowTopWidget(L"SurprisePackage(Clone)", L"CloseButton", FALSE, NULL, &qwSurpriseCtrl) == TRUE)
		{
			_SendLog(L"關閉包裹窗口");
			/*if (dwCloseBtnPtr != 0)
				CUIButtonTouch(dwCloseBtnPtr);*/
			/*UINT_PTR qwClose = __QWORD(qwSurpriseCtrl + 0xE8);
			if (qwClose)
				CUIButtonTouch(qwClose);*/
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_SURPRISE_PACKAGE));
		}
	}
	//XMsg(L"-------OnCloseSubPopupProc------------16");

	static QWORD dwPrevSeasonTick = 0;
	if (GetTickCount64() - dwPrevSeasonTick > 120 * 1000)
	{
		dwPrevSeasonTick = GetTickCount64();
		UINT_PTR dwIsSeasonContents = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SEASON_CONTENTS_POPUP_IS_OPEN));
		if (dwIsSeasonContents & 0xFF)
		{
			XMsg(L"[SeasonContents] Close SeasonContents Notice Popup");
			//_SendLog(L"關閉賽季結束彈窗");
			_SendLog(L"關閉窗口(14)");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SEASON_CONTENTS_POPUP_CLOSE));
		}

		if (g_bOptimizeFPS)
		{
			UINT_PTR dwConfigInst = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIG_GET_INSTANCE));
			if (dwConfigInst)
			{
				UINT_PTR dwDevice = __QWORD(dwConfigInst + OFFSET_CONFIG_DEVICE);
				if (dwDevice)
				{
					DWORD dwFrameRate = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_APPLICATION_GET_FRAME_RATE), dwDevice);
					if (dwFrameRate != g_dwOptmizeFPSValue)
					{
						_SendLog(L"【修改帧数 (%d/%d)】", dwFrameRate, g_dwOptmizeFPSValue);
						CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_APPLICATION_SET_FRAME_RATE), dwDevice, g_dwOptmizeFPSValue);
					}
				}
			}
		}
	}
	//XMsg(L"-------OnCloseSubPopupProc------------17");

	return Proc_Continue;
}

BOOL CAutoEngine::OnBlackScreenProc()
{
	BOOL bRet = Proc_Continue;

#if 0
	if (IsDisconnected() == TRUE)
	{
		//if (g_SettingInfo.GetMajor()->bAutoConnect == 1)
		if (TRUE)
		{
			QWORD dwCurTime = GetTickCount64();
			if (g_dwDisconnectTime == 0)
				g_dwDisconnectTime = dwCurTime;

			if (g_bRunAuto == TRUE && dwCurTime - g_dwDisconnectTime > MAX_DISCONNECT_WAIT_TIME)
			{
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_GameDisconnect);
				XMsg(L"[ExitGameProcess]================1==============");
				KillMe();
			}
		}
		//XMsg(L"Disconnect server. AutoConnect [%d]", g_SettingInfo.GetMajor()->bAutoConnect);
		bRet = Proc_Return;
	}
#endif

	if (bRet == Proc_Return)
		return bRet;

	g_dwDisconnectTime = 0;

	if (IsLoadingScene() == TRUE)
	{
		//XMsg(L"Loading...");
		bRet = Proc_Return;
	}

	return bRet;
}

BOOL CAutoEngine::OnMacroPreventProc()
{
	BOOL bRet = Proc_Continue;
	static int nStatus = 0;

	QWORD dwMacroPreventField = __Field(ADDR_FUNC_FIELD_GET_MACRO_PREVENT_POPUP);
	if (dwMacroPreventField != 0)
	{
		if (nStatus == 0)
		{
			nStatus = 1;
		}
		else if (nStatus == 1)
		{
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_RELEASE_MACRO_SEND), 0);
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MACRO_PREVENT_POPUP_CLOSE));
			nStatus = 0;
		}
		else
		{
			nStatus = 1;
		}
		CAutoEngine::SleepEngine(500);
		bRet = Proc_Return;
	}

	return bRet;
}

BOOL CAutoEngine::OnReviveProc()
{
	BOOL bRet = Proc_Continue;

	static QWORD s_dwDieDetectedTime = 0;
	if (IsDie() == TRUE)
	{
		if (!s_dwDieDetectedTime)
			s_dwDieDetectedTime = GetTickCount64();
		XMsg(L"_____________Character died____________");
		if (g_GameMap.IsOpenSelectChannel())
		{
			_SendLog(L"死亡,關閉頻道窗口");
			g_GameMap.CloseSelectChannel();
			return Proc_Return;
		}
	}
	else
		s_dwDieDetectedTime = 0;

	if (/*(g_nHuntStatus == e_HuntStatus_Decide ||
		g_nHuntStatus == e_HuntStatus_Quest ||
		g_nHuntStatus == e_HuntStatus_StarForce ||
		g_nHuntStatus == e_HuntStatus_World) &&*/
		!g_DailyDungeon.IsInDungeon() &&
		!g_EliteDungeon.IsInDungeon() &&
		!g_MiniDungeon.IsInDungeon() &&
		!g_MonsterDungeon.IsInDungeon() &&
		!g_MulungDungeon.IsInDungeon() &&
		!g_PyramidDungeon.IsInDungeon() &&
		!g_ExpTimeDungeon.IsInDungeon() &&
		(s_dwDieDetectedTime > 0 && GetTickCount64() - s_dwDieDetectedTime > 3 * 1000))
	{
		XMsg(L"Character Die 3 second later...");
		/*if (g_SettingInfo.GetMajor()->bReviveOrgPos == 1 && g_InvenInfo.GetReviveItemCount1() > 0)
		{
			XMsg(L"Revive on original hunt region useing revive item");
			ReviveDirect();
		}
		else*/
		{
			XMsg(L"Revive up");
			ReviveReturnSend();
		}

		SleepEngine(5000);
		Init();
		g_AutoHunt.Stop();
		XMsg(L"[Revive] Finish");
		bRet = Proc_Return;
	}

	return bRet;
}

BOOL CAutoEngine::OnTutorialProc()
{
	BOOL bRet = Proc_Continue;
	
	if (IsBeginerTutorial() == TRUE)
	{
#if 1
		XMsg(L"[Tutorial] Beginer Tutorial");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_TUTORIAL_DEVELOP_SKIP));
		bRet = Proc_Return;
#else
		if (g_Quest.GetQuestRewardPopupField() != 0)
		{
			XMsg(L"[Beginer] Reward Confirm.");
			g_Quest.RewardConfimOnUp();
			CAutoEngine::SleepEngine(2000);
		}
		else if (g_Quest.GetQuestDialog() != 0)
		{
			XMsg(L"[Beginer] Click Buttons.");
			if (g_Quest.ClickQuestDialogButton() == TRUE)
			{
				CAutoEngine::SleepEngine(500);
				bRet = Proc_Return;
			}
		}
		else
		{
			XMsg(L"[Beginer] Skip Tutorial.");
			SkipBeginerTutorial();
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
		}
#endif
	}
	else if (g_Quest.IsOpenForceTutorialDialog() == TRUE)
	{
		XMsg(L"[Tutorial] Open Force Tutorial");
		g_Quest.CloseForceTutorialDialog();
		CAutoEngine::SleepEngine(1000);
		bRet = Proc_Return;
	}
	else if (IsTutorialPopupOpen() == TRUE)
	{
		XMsg(L"[Tutorial] Opened new tutorial popup, end tutorial");
		EndNewTutorialPopup();
		XMsg(L"[Tutorial] Opened new tutorial popup, end tutorial2");
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
	}

	return bRet;
}

BOOL CAutoEngine::DecideHuntStatus()
{
	BOOL bDecide = FALSE;

	g_nHuntStatus = g_Schedule.GetHuntStatus();
	//XMsg(L"Decide huntstatus:%d", g_nHuntStatus);

	if (g_nHuntStatus != e_HuntStatus_Decide)
	{
		bDecide = TRUE;
	}

	if (bDecide == FALSE)
	{
		XMsg(L"[Schedule] #################### No hunt schedule To Do ####################");
		if (g_SettingInfo.IsExistSchedule(e_HuntArea_World_OnlyAuto) || 
			g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_OnlyAuto) ||
			g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_Offline))
		{
			XMsg(L"[Schedule] ============================== CurCharacterNo ==============================(%d)", g_Character.m_nCurOrderNo);
			if (g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_Offline) == FALSE &&
				g_SettingInfo.GetAdditional()->bHuntMiniBeforeLogout &&
				g_MiniDungeon.IsEnoughTicket(g_MiniDungeon.GetFreeTicketCount(), e_Mini_PlayTime_60M) > 0)
			{
				XMsg(L"[Schedule] Go Mini dungeon before character logout");
				g_nHuntStatus = e_HuntStatus_Mini;
				g_bPlayMiniBeforeLogout = TRUE;
				bDecide = TRUE;
			}
			else
			{
				XMsg(L"[Schedule] Deposit:%d, Saved:%d", g_SettingInfo.IsExistSchedule(e_HuntArea_Deposit_Meso), g_Storage.IsStorageSaved());
				/*if (g_SettingInfo.IsExistSchedule(e_HuntArea_Deposit_Meso) && g_Storage.IsStorageSaved() == FALSE)
				{
					g_Storage.StartProc();
					return FALSE;
				}*/

				/*int nCharacNo = g_AutoLogin.GetCurLoginedCharacterNo();
				if(nCharacNo > -1)
					g_ComUIManager.SendEventPacketToUI(e_So_UI_AutoHuntTime_Exahusted, nCharacNo);*/
				if (g_SettingInfo.IsExistSchedule(e_HuntArea_StarForce_Offline))
					g_bLogoutByOfflineHunt = TRUE;
				if (g_SettingInfo.GetSchedule()->bAutoExitNoSchedule)
					g_ComUIManager.SendEventPacketToUI(e_SO_UI_NoScheduleExit, g_Character.m_nCurOrderNo + 1);

				/*_SendLog(L"AUTO結束,角色號:%d,%s", g_Character.m_nCurOrderNo + 1, g_Character.GetCharacterInfo()->szName);
				g_SettingInfo.AddGameOverCharacter(g_Character.GetCharacterInfo()->szName);
				g_Character.StartChangeCharacter();*/
				return FALSE;
			}
		}
		else
		{
			if(g_SettingInfo.GetSchedule()->bAutoExitNoSchedule)
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_NoScheduleExit, g_Character.m_nCurOrderNo + 1);
			else
			{
				EngineError(FALSE);
				return FALSE;
			}
			return FALSE;
		}
	}

	if (g_nHuntStatus == e_HuntStatus_World)
	{
		g_AutoWorldHunt.InitStatus();
	}

	if (g_nHuntStatus == e_HuntStatus_Mini ||
		g_nHuntStatus == e_HuntStatus_Daily ||
		g_nHuntStatus == e_HuntStatus_Elite ||
		g_nHuntStatus == e_HuntStatus_Pyramid ||
		g_nHuntStatus == e_HuntStatus_Mulung ||
		g_nHuntStatus == e_HuntStatus_Pirate ||
		g_nHuntStatus == e_HuntStatus_Monster ||
		g_nHuntStatus == e_HuntStatus_DutyHunt ||
		g_nHuntStatus == e_HuntStatus_Evolving ||
		g_nHuntStatus == e_HuntStatus_StarForce ||
		g_nHuntStatus == e_HuntStatus_World ||
		g_nHuntStatus == e_HuntStatus_Episode ||
		g_nHuntStatus == e_HuntStatus_ExpTimeDungeon)
	{
		/*
		if (IsDirectMoving() == TRUE)
			DirectMoveCancel();
		*/

		if (IsRide() == TRUE)
		{
			g_Character.PigRideLeave();
		}

		SleepEngine(2000);
	}

	if (g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce)
	{
		//_SendLog(L"停止自動掛機(1)");
		g_AutoHunt.Stop(TRUE);
	}

	XMsg(L"[Decide] HuntStatus [%d], Result [%d]", g_nHuntStatus, bDecide);
	return bDecide;
}

void CAutoEngine::EngineError(BOOL bExit)
{
	_SendLog(L"没有日程");
	g_InvenInfo.ReturnVillage();
	g_bRunAuto = FALSE;
	g_ComUIManager.SendEventPacketToUI(e_SO_UI_Stop_Auto);

	if (bExit == TRUE)
	{
		XMsg(L"[ExitGameProcess]================2==============");
		KillMe();
	}
}

void CAutoEngine::SleepEngine(UINT_PTR dwMicroDelay)
{
	//XMsg(L"Delay MainProc %d ms", dwMicroDelay);
	if (GetTickCount64() + dwMicroDelay > EngineDelayTime)
		EngineDelayTime = GetTickCount64() + dwMicroDelay;
}

BOOL CAutoEngine::GetCurrentMapLocation(WCHAR* wszMapName)
{
	if (g_MonsterDungeon.IsInDungeon())
		wcscpy(wszMapName, L"怪物狩獵團");
	else if (g_MulungDungeon.IsInDungeon())
		wcscpy(wszMapName, L"武陵道场");
	else if (g_DailyDungeon.IsInDungeon())
		wcscpy(wszMapName, L"每日地下城");
	else if (g_MiniDungeon.IsInDungeon())
		wcscpy(wszMapName, L"迷你副本");
	else if (g_EliteDungeon.IsInDungeon())
		wcscpy(wszMapName, L"精英副本");
	else if (g_EvolvingSystem.IsInDungeon())
		wcscpy(wszMapName, L"進化系統");
	else if (g_PyramidDungeon.IsInDungeon())
		wcscpy(wszMapName, L"奈特的金字塔");
	else if (g_EpisodeDungeon.IsInDungeon())
		wcscpy(wszMapName, L"故事探險隊");
	else if (g_CookingDungeon.IsInDungeon())
		wcscpy(wszMapName, L"湯寶寶");
	else if (g_DimensionInvade.IsInDungeon())
		wcscpy(wszMapName, L"次元入侵");
	else if (g_ExpeditionDungeon.IsInDungeon())
		wcscpy(wszMapName, L"遠征隊");
	else if (g_MonsterPark.IsInDungeon())
		wcscpy(wszMapName, L"怪物公園");
	else if (g_ExpTimeDungeon.IsInDungeon())
		wcscpy(wszMapName, L"空間的邊界");
	else
		g_GameMap.GetCurMapName(wszMapName);

	if (wszMapName[0])
		return TRUE;
	return FALSE;
}
/*CString CAutoEngine::GetCurLocation()
{
	CString strLocation;
}*/

UINT_PTR EngineDelayTime = 0;