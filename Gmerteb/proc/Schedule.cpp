#include "stdafx.h"
#include "Schedule.h"
#include "SettingInfo.h"
#include "AutoQuest.h"
#include "AutoDuty.h"
#include "AutoStarForce.h"
#include "dungeon/AutoDaily.h"
#include "dungeon/AutoMini.h"
#include "dungeon/AutoElite.h"
#include "dungeon/AutoEvolving.h"
#include "dungeon/AutoMonster.h"
#include "dungeon/AutoMulung.h"
#include "dungeon/AutoPirate.h"
#include "dungeon/AutoPyramid.h"
#include "dungeon/AutoCooking.h"
#include "dungeon/AutoMTower.h"
#include "dungeon/AutoEpisode.h"
#include "dungeon/AutoGuild.h"
#include "dungeon/AutoExpedition.h"
#include "dungeon/AutoDimension.h"
#include "dungeon/AutoMPark.h"
#include "dungeon/AutoExpDungeon.h"
#include "AutoPet.h"
#include "../core/CookingDungeon.h"
#include "../core/ExpTimeDungeon.h"
#include "../core/ExpeditionDungeon.h"
#include "../core/MiniDungeon.h"
#include "AutoTreasureBoxOnce.h"
#include "JewelCombine.h"
#include "../core/Auction.h"
#include "../core/Inven.h"
#include "../core/general.h"
#include "../core/DimensionInvade.h"
#include "../core/Character.h"
#include "../core/Storage.h"
#include "AutoInit.h"
#include "../core/core.h"

CSchedule g_Schedule;

CSchedule::CSchedule()
{
}

CSchedule::~CSchedule()
{
}

BOOL CSchedule::IsDepositMoneyNeeded(__int64 &qwMoneyToDeposit, __int64& qwBonusToDeposit)
{
	//DWORD dwStartMoney = GD_DEPOSIT_MESO_BY_SCHEDULE;
	qwMoneyToDeposit = g_InvenInfo.GetGameMoneyNormal() - g_SettingInfo.GetAdditional()->dwStorageMoneyRemain * 10000;
	qwBonusToDeposit = g_InvenInfo.GetGameMoneyBonus() - g_SettingInfo.GetAdditional()->dwStorageBonusRemain * 10000;
	XMsg(L"bonus:%lld, Normal:%lld", qwBonusToDeposit, qwMoneyToDeposit);
	if (qwMoneyToDeposit <= 0 && qwBonusToDeposit <= 0)
		return FALSE;
	if (g_SettingInfo.GetAdditional()->bCheckStorageStart && g_InvenInfo.GetGameMoneyNormal() >= g_SettingInfo.GetAdditional()->dwStorageStartMoney * 10000)
	{
		return TRUE;
	}
	if (g_SettingInfo.GetAdditional()->bCheckStorageBonus && g_InvenInfo.GetGameMoneyBonus() >= g_SettingInfo.GetAdditional()->dwStorageStartBonus * 10000)
	{
		return TRUE;
	}

	return FALSE;
}

BOOL CSchedule::IsStartableHunt(E_HuntArea nHuntArea)
{
	BOOL bStart = FALSE;

	if (g_SettingInfo.GetSchedule()->bSkipDungeonTradePermit)
	{
		if (g_Auction.GetTradePermit() == TRUE &&
			(nHuntArea != e_HuntArea_StarForce &&
				nHuntArea != e_HuntArea_StarForce_NoHunt &&
				nHuntArea != e_HuntArea_StarForce_OnlyAuto &&
				nHuntArea != e_HuntArea_World &&
				nHuntArea != e_HuntArea_World_NoHunt &&
				nHuntArea != e_HuntArea_World_OnlyAuto &&
				nHuntArea != e_HuntArea_Quest &&
				nHuntArea != e_HuntArea_AdventureYard))
		{
			static QWORD dwPrevLogTime = 0;
			if (GetTickCount64() - dwPrevLogTime > 20 * 1000)
			{
				XMsg(L"[[[[[[[[[[[[[[[[[[[[[ Trade Permit Already available!!! ]]]]]]]]]]]]]]]]]]]");
				dwPrevLogTime = GetTickCount64();
			}
			return FALSE;
		}
	}

	if (g_SettingInfo.IsExistSchedule(nHuntArea) == TRUE)
	{
		//XMsg(L"[Schedule] Exist Schedule:%d", nHuntArea);
		switch (nHuntArea)
		{
		case e_HuntArea_Quest:
		{
			if (g_AutoQuest.IsExistQuest() == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_Daily:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoDaily.IsEnterable(g_SettingInfo.GetDungeon()->dwDailyCount) == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_Episode:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoEpisode.IsEnterable() == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_1stEpisode:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoEpisode.IsEnterable(1) == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_2ndEpisode:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoEpisode.IsEnterable(2) == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_ChangeCharacter:
		{
			bStart = TRUE;
		}
		break;
		case e_HuntArea_Mini:
		{
//			if (g_SettingInfo.GetDungeon()->bMini == 1)
//			{
				if (g_AutoInit.IsInitializeFinished() == FALSE)
					break;

				if (g_AutoMini.IsEnterable(g_SettingInfo.GetDungeon()->dwMiniCount, g_SettingInfo.GetDungeon()->dwMiniTime) == TRUE)
				{
					bStart = TRUE;
				}
//			}
			break;
		}
		case e_HuntArea_Elite:
		{
// 			if (g_SettingInfo.GetDungeon()->bElite == 1)
// 			{
				if (g_AutoInit.IsInitializeFinished() == FALSE)
					break;

				if (g_AutoElite.IsEnterable(g_SettingInfo.GetDungeon()->dwEliteCount) == TRUE)
				{
					bStart = TRUE;
				}
//			}
			break;
		}
		case e_HuntArea_Pyramid:
		{
// 			if (g_SettingInfo.GetDungeon()->bPyramid == 1)
// 			{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

				if (g_Character.GetCurLevel() >= 60 && g_AutoPyramid.IsEnterable(g_SettingInfo.GetDungeon()->dwPyramidCount) == TRUE)
				{
					bStart = TRUE;
				}
//			}
			break;
		}
		case e_HuntArea_Mulung:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;
// 			if (g_SettingInfo.GetDungeon()->bMulung == 1)
// 			{
				if (g_AutoMulung.IsEnterable(g_SettingInfo.GetDungeon()->dwMulungCount) == TRUE)
				{
					bStart = TRUE;
				}
//			}
			break;
		}
		case e_HuntArea_Evolving:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;
			// 			if (g_SettingInfo.GetDungeon()->bMulung == 1)
			// 			{
			if (g_AutoEvolving.IsEnterable(g_SettingInfo.GetDungeon()->dwEvolvingCount) == TRUE)
			{
				bStart = TRUE;
			}
			//			}
			break;
		}
		case e_HuntArea_Monster:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;
// 			if (g_SettingInfo.GetDungeon()->bMonster == 1)
// 			{
				if (g_Character.GetCurLevel() >= 80 && g_AutoMonster.IsEnterable(g_SettingInfo.GetDungeon()->dwMonsterCount) == TRUE)
				{
					bStart = TRUE;
				}
//			}
			break;
		}
		case e_HuntArea_OpenTreasure:
		{
			bStart = FALSE;

			/*if (g_AutoBuyTreasureOnce.IsBuyed() == FALSE && g_InvenInfo.GetGameMoneyBonus() >= 50 * 10000)
				bStart = TRUE;*/
			break;
		}
		case e_HuntArea_StarForce:
		case e_HuntArea_StarForce_NoHunt:
		{
			//if(g_Character.GetCharacStarForce() >= 10)
				bStart = TRUE;
			break;
		}
		case e_HuntArea_World:
		case e_HuntArea_World_NoHunt:
		{
			int nMapLevelToGo = g_SettingInfo.GetCurLevelMapIndex(g_Character.GetCurLevel());
			//XMsg(L"----------------Map Level to go:%d", nMapLevelToGo);
			if(nMapLevelToGo > 0)
				bStart = TRUE;
			break;
		}
		case e_HuntArea_StarForce_OnlyAuto:
		case e_HuntArea_StarForce_Offline:
		{
			if (GetAutoPlayTime() > 0)
			{
				bStart = TRUE;
			}
		}
		break;
		case e_HuntArea_World_OnlyAuto:
		{
			/*if (g_bAllCharacterExaustedTime == FALSE && GetAutoPlayTime() == 0)
			{
				XMsg(L"[Schedule] AutoHunt time is all exhausted, Unable to start hunt");
				bStart = FALSE;
			}
			else
			{*/
			int nMapLevelToGo = g_SettingInfo.GetCurLevelMapIndex(g_Character.GetCurLevel());
			//XMsg(L"----------------Map Level to go:%d", nMapLevelToGo);
			if (nMapLevelToGo == 0 || GetAutoPlayTime() == 0)
				bStart = FALSE;
			else
				bStart = TRUE;
			/* }*/
		}
		break;
		case e_HuntArea_Deposit_Meso:
		{
			if(g_Storage.IsStorageSaved() == FALSE)
			{
				XMsg(L"[Schedule] Storage not saved");
				bStart = TRUE;
			}
		}
		break;
		case e_HuntArea_DailyHunt:
		{
			if (g_AutoDuty.IsExistHunt() == TRUE)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_JewelCombine:
		{
			if (g_JewelCombine.IsCombineFinished() == FALSE)
			{
				g_JewelCombine.StartProc();
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_GuildLadder:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_Character.GetCurLevel() >= 30 && g_AutoGuild.IsEnterable() && !IsInTimePeriod(g_SettingInfo.GetMajor()->dwContinent, 20, 23))
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_AdventureYard:
		{
			if (g_Character.GetCurLevel() >= 20 && g_Character.GetCurLevel() < 100)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_PetEquip:
		{
			g_AutoPet.ShowCurStatus();
			if(g_AutoPet.IsPetEquipFinished() == FALSE)
				bStart = TRUE;
			break;
		}
		case e_HuntArea_Expedition:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoExpedition.IsEnterable())
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_Dimension:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoDimension.IsEnterable(g_SettingInfo.GetDungeon()->dwCookingCount)/* && g_DimensionInvade.GetTicketCount() > 0*/)
			{
				bStart = TRUE;
			}
			break;
		}
		case e_HuntArea_Cooking:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoCooking.IsEnterable(g_SettingInfo.GetDungeon()->dwCookingCount)/* && g_CookingDungeon.GetTicketCount() > 0*/)
				bStart = TRUE;
		}
		break;
		case e_HuntArea_MonsterPark:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoMPark.IsEnterable(g_SettingInfo.GetAdditional()->dwMParkEnterCount))
				bStart = TRUE;
		}
		break;
		case e_HuntArea_ExpTimeDungeon:
		{
			if (g_AutoInit.IsInitializeFinished() == FALSE)
				break;

			if (g_AutoExpTimeDG.IsEnterable())
				bStart = TRUE;
		}
		break;
		default:
			break;
		}
	}

	return bStart;
}

BOOL CSchedule::IsFinishHuntArea(E_HuntArea nHuntArea)
{
	BOOL bFinish = FALSE;

	//XMsg(L"IsFinishHuntArea entered");
	if (g_SettingInfo.IsExistSchedule(nHuntArea) == TRUE)
	{
		DWORD dwLevel = g_Character.GetCurLevel();
		DWORD dwAreaCount = 0;
		
		WORD* pAreaArray = NULL;
		pAreaArray = g_SettingInfo.GetLevelSchedule(dwLevel, dwAreaCount);

		for (DWORD dwIndex = 0; dwIndex < dwAreaCount; dwIndex++)
		{
			E_HuntArea nPrevHuntArea = (E_HuntArea)pAreaArray[dwIndex];
			if (nPrevHuntArea == nHuntArea)
			{
				if (IsStartableHunt(nHuntArea) == FALSE)
					bFinish = TRUE;
				break;
			}
			else
			{
				if (IsStartableHunt(nPrevHuntArea) == TRUE)
				{
					bFinish = TRUE;
					break;
				}
			}
		}
	}
	else
	{
		bFinish = TRUE;
	}

	return bFinish;
}

E_HuntStatus CSchedule::GetHuntStatus(BOOL bCheckLevelArea/*=FALSE*/)
{
	E_HuntStatus nHuntStatus = e_HuntStatus_Decide;

	DWORD dwLevel = g_Character.GetCurLevel();
	//XMsg(L"CharacterLevel:%d", dwLevel);
	DWORD dwAreaCount = 0;
	WORD* pAreaArray = NULL;

	pAreaArray = g_SettingInfo.GetLevelSchedule(dwLevel, dwAreaCount);

	if (g_MiniDungeon.IsInDungeon())
	{
		return e_HuntStatus_Mini;
	}

	if (g_ExpTimeDungeon.IsInDungeon())
	{
		return e_HuntStatus_ExpTimeDungeon;
	}

	//XMsg(L"AreaCount:%d", dwAreaCount);
	for (DWORD dwIndex = 0; dwIndex < dwAreaCount; dwIndex++)
	{
		E_HuntArea nHuntArea = (E_HuntArea)pAreaArray[dwIndex];
		//XMsg(L"----Startable Hunt:%d", nHuntArea);
		if (bCheckLevelArea == TRUE || IsStartableHunt(nHuntArea) == TRUE)
		{
			//XMsg(L"----Startable Hunt Checked");
			switch (nHuntArea)
			{
			case e_HuntArea_Quest:
				nHuntStatus = e_HuntStatus_Quest;
				break;
			case e_HuntArea_Daily:
				nHuntStatus = e_HuntStatus_Daily;
				break;
			case e_HuntArea_Episode:
			{
				g_nStoryChapter = 0;
				nHuntStatus = e_HuntStatus_Episode;
				break;
			}
			case e_HuntArea_1stEpisode:
			{
				g_nStoryChapter = 1;
				nHuntStatus = e_HuntStatus_Episode;
				break;
			}
			case e_HuntArea_2ndEpisode:
			{
				g_nStoryChapter = 2;
				nHuntStatus = e_HuntStatus_Episode;
				break;
			}
			case e_HuntArea_ChangeCharacter:
			{
				nHuntStatus = e_HuntStatus_ChangeCharacter;
				break;
			}
			case e_HuntArea_Mini:
				nHuntStatus = e_HuntStatus_Mini;
				break;
			case e_HuntArea_Elite:
				nHuntStatus = e_HuntStatus_Elite;
				break;
			case e_HuntArea_Pyramid:
				nHuntStatus = e_HuntStatus_Pyramid;
				break;
			case e_HuntArea_Mulung:
				nHuntStatus = e_HuntStatus_Mulung;
				break;
			case e_HuntArea_Evolving:
				nHuntStatus = e_HuntStatus_Evolving;
				break;
			case e_HuntArea_DailyHunt:
				nHuntStatus = e_HuntStatus_DutyHunt;
				break;
			case e_HuntArea_Monster:
				nHuntStatus = e_HuntStatus_Monster;
				break;
			case e_HuntArea_OpenTreasure:
				nHuntStatus = e_HuntStatus_OpenTreasure;
				break;
			case e_HuntArea_StarForce:
			{
				g_bWorldHuntNoSkill = FALSE;
				nHuntStatus = e_HuntStatus_StarForce;
			}
			break;
			case e_HuntArea_StarForce_OnlyAuto:
			case e_HuntArea_StarForce_Offline:
			{
				if (GetAutoPlayTime() > 0)
					nHuntStatus = e_HuntStatus_StarForce;
			}
				break;
			case e_HuntArea_StarForce_NoHunt:
			{
				g_bWorldHuntNoSkill = TRUE;
				nHuntStatus = e_HuntStatus_StarForce;
			}
				break;
			case e_HuntArea_World:
			{
				g_bWorldHuntNoSkill = FALSE;
				nHuntStatus = e_HuntStatus_World;
			}
			break;
			case e_HuntArea_World_OnlyAuto:
			{
				if (GetAutoPlayTime() > 0)
					nHuntStatus = e_HuntStatus_World;
			}
			break;
			case e_HuntArea_World_NoHunt:
			{
				g_bWorldHuntNoSkill = TRUE;
				nHuntStatus = e_HuntStatus_World;
			}
			break;
			case e_HuntArea_Deposit_Meso:
			{
				g_Storage.StartProc();
				nHuntStatus = e_HuntStatus_Deposit_Meso;
			}
			break;
			case e_HuntArea_JewelCombine:
			{
				nHuntStatus = e_HuntStatus_JewelCombine;
			}
			break;
			case e_HuntArea_GuildLadder:
			{
				nHuntStatus = e_HuntStatus_GuildLadder;
			}
			break;
			case e_HuntArea_AdventureYard:
			{
				nHuntStatus = e_HuntStatus_AdventureYard;
			}
			break;
			case e_HuntArea_PetEquip:
			{
				nHuntStatus = e_HuntStatus_PetEquip;
			}
			break;
			case e_HuntArea_Expedition:
			{
				nHuntStatus = e_HuntStatus_Expedition;
			}
			break;
			case e_HuntArea_Dimension:
			{
				nHuntStatus = e_HuntStatus_Dimension;
			}
			break;
			case e_HuntArea_Cooking:
			{
				nHuntStatus = e_HuntStatus_Cooking;
			}
			break;
			case e_HuntArea_MonsterPark:
			{
				nHuntStatus = e_HuntStatus_MonsterPark;
			}
			break;
			case e_HuntArea_ExpTimeDungeon:
			{
				nHuntStatus = e_HuntStatus_ExpTimeDungeon;
			}
			break;
			default:
				break;
			}
			break;
		}
	}

	return nHuntStatus;
}

