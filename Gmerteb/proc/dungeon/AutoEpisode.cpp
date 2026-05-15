#include "stdafx.h"
#include "../../core/Character.h"
#include "../../core/dungeon.h"
#include "../../core/general.h"
#include "../../core/GameActor.h"
#include "../../core/Party.h"
#include "../../core/EpisodeDungeon.h"
#include "../AutoMap.h"
#include "../SettingInfo.h"
#include "../AutoHunt.h"
#include "../Schedule.h"
#include "../../core/GameMap.h"
#include "AutoEpisode.h"
#include "../../AutoEngine.h"
#include "../../core/core.h"
#include "../../ComUIManager.h"

CAutoEpisode g_AutoEpisode;

CAutoEpisode::CAutoEpisode()
{
	InitStatus();
}

CAutoEpisode::~CAutoEpisode()
{
}

void CAutoEpisode::InitStatus()
{
	m_nStatus = EEPDS_Decide;
	m_nStoryIndex = 0;
	m_nEpisodeIndex = 0;
	m_nMovePortalCount = 0;
	m_aryFishList.clear();
	m_dwDungeonStartTime = 0;
	m_aryIsNoEpisode[0] = FALSE;
	m_aryIsNoEpisode[1] = FALSE;
	m_bKilledFish = FALSE;
}

BOOL CAutoEpisode::IsEnterable(int nChapter/*=0*/)
{
	if (nChapter == 0)
		return !m_aryIsNoEpisode[0] || !m_aryIsNoEpisode[1];
	else
		return m_aryIsNoEpisode[nChapter - 1] == FALSE;
	return FALSE;
}

BOOL ConfirmQuestDialog()
{
	UINT_PTR dwThemaDG = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_THEMADUNGEON), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_THEMADG_INSTANCE)));
	DEBUG_PRINT(dwThemaDG);
	if (dwThemaDG)
	{
		UINT_PTR dwThemaCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_THEADUNGEON_CONTROL), dwThemaDG);
		DEBUG_PRINT(dwThemaCtrl);
		if (dwThemaCtrl)
		{
			UINT_PTR dwQuestDlg = __QWORD(dwThemaCtrl + OFFSET_TMEMA_QUESTDLG);
			DEBUG_PRINT(dwQuestDlg);
			if (dwQuestDlg)
			{
				for (int i = OFFSE_THEMA_NEXTBTN; i <= OFFSE_THEMA_NEXTBTN + 0x20; i += 8)
				{
					UINT_PTR dwBtn = __QWORD(dwQuestDlg + i);
					if (dwBtn && GetGameCtrlActiveHierarchy(dwBtn))
					{
						XMsg(L"ThemaDungeonQuestDialog Button Active(%llX)", dwBtn);
						CUIButtonTouch(dwBtn);
						return TRUE;
					}
				}
			}
		}
	}

	UINT_PTR dwInterface = g_EpisodeDungeon.GetEpisodeDGInterfaceCtrl();
	if (dwInterface)
	{
		UINT_PTR dwLetter = __QWORD(dwInterface + OFFSET_EPISODE_SPLETTER);
		if (dwLetter)
		{
			UINT_PTR dwCloseBtn = __QWORD(dwLetter + OFFSET_LETTER_CLOSE);
			if (dwCloseBtn && GetGameCtrlActiveHierarchy(dwCloseBtn))
			{
				XMsg(L"close Letter Popup");
				CUIButtonTouch(dwCloseBtn);
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOL CAutoEpisode::OnProc()
{
	BOOL bRet = Proc_Return;

	switch (m_nStatus)
	{
	case EEPDS_Decide:
	{
		XMsg(L"[EpisodeDG] EEPDS_Decide=============1");
		if (g_EpisodeDungeon.IsInDungeon() == TRUE)
		{
			if (m_dwDungeonStartTime == 0)
				m_dwDungeonStartTime = GetTickCount64();

			BOOL bTimeout = FALSE;
			XMsg(L"[EpisodeDG] EEPDS_Decide=============2");
			if (m_nStoryIndex == 1 && (m_nEpisodeIndex == 3 || m_nEpisodeIndex == 6))
			{
				if (m_dwDungeonStartTime > 0 && GetTickCount64() - m_dwDungeonStartTime > 5 * 60 * 1000)
				{
					XMsg(L"Episode Dungeon Timeout 1");
					bTimeout = TRUE;
				}
			}

			if (ConfirmQuestDialog())
			{
				XMsg(L"[EpisodeDG] Confirm QuestDialog");
				CAutoEngine::SleepEngine(1000);
				break;
			}

			XMsg(L"[EpisodeDG] EEPDS_Decide=============3");
			if (bTimeout == FALSE && m_dwDungeonStartTime > 0 && GetTickCount64() - m_dwDungeonStartTime > 30 * 60 * 1000)
			{
				XMsg(L"Episode Dungeon Timeout 2");
				bTimeout = TRUE;
			}

			if (bTimeout)
			{
				XMsg(L"[Episode] (DECIDE) Story%d, Episode%d 5 minute passed, fail", m_nStoryIndex, m_nEpisodeIndex);
				m_nStatus = EEPDS_Exit;
				m_dwDungeonStartTime = 0;
				break;
			}

			XMsg(L"[EpisodeDG] EEPDS_Decide=============4");
			if (g_EpisodeDungeon.IsClearPopupVisible() == TRUE || g_EpisodeDungeon.IsDie() == TRUE)
			{
				XMsg(L"[Episode] Dungeon Finish or character died.");
				CAutoEngine::SleepEngine(1000);
				m_nStatus = EEPDS_Finish;
			}
			else if (g_EpisodeDungeon.IsPlayingAnimation())
			{
				XMsg(L"[Episode] Playing Animation, Wait");
				CAutoEngine::SleepEngine(5000);
			}
			else if (g_EpisodeDungeon.IsPlayDialogAnimation())
			{
				XMsg(L"[Episode] Talk Dialog Displayed");
				g_EpisodeDungeon.OnCompleteQuestDialog();
				CAutoEngine::SleepEngine(2000);
			}
			else if (m_nStoryIndex == 1 && m_nEpisodeIndex == 5)
			{
				int nWaitTime = 10 + rand() % 15;
				XMsg(L"[Episode] Story 1, 5 floor, move to jump, wait[%d]s", nWaitTime);
				m_nMovePortalCount = 0;
				m_nStatus = EEPDS_JumpToPos;
				CAutoEngine::SleepEngine(nWaitTime * 1000);
			}
			else if (g_EpisodeDungeon.GetFishDragControl())
			{
				XMsg(L"[Episode] Move to fish hunt status");
				m_nStatus = EEPDS_KillFish;
				CAutoEngine::SleepEngine(6000);
			}
			else if(g_GameActor.GetActorCount() > 0 || 
				(m_nStoryIndex == 2 && m_nEpisodeIndex == 5) ||
				(m_nStoryIndex == 2 && m_nEpisodeIndex == 7))
			{
				XMsg(L"[Episode] Monster found in this map, move to hunt");
				m_nMovePortalCount = 0;
				m_nStatus = EEPDS_Hunt;
				g_AutoHunt.Start(e_HuntType_Self, TRUE);
				CAutoEngine::SleepEngine(5000);
			}
		}
		else
		{
			g_AutoHunt.Stop();

			if (IsEnterable(g_nStoryChapter) == FALSE)
			{
				if (g_EpisodeDungeon.IsOpenEnterWindow() == TRUE)
				{
					XMsg(L"[Episode] Not enterable, close dungeon");
					g_EpisodeDungeon.CloseDungeon();
					CAutoEngine::SleepEngine(2000);
				}
				else
				{
					XMsg(L"[Episode] Next Hunt Area");
					g_ComUIManager.SendDungeonCount(e_SO_UI_EpisodeCleared, 1);
					g_nHuntStatus = e_HuntStatus_Decide;
					bRet = Proc_Continue;
				}
				break;
			}

			if (g_EpisodeDungeon.IsOpenEnterWindow() == TRUE)
			{
				if (g_Party.IsInParty())
				{
					XMsg(L"[Episode] Leave Party first");
					_SendLog(L"退出隊伍(8)");
					g_Party.LeaveParty();
					CAutoEngine::SleepEngine(2000);
				}
				else
				{
					XMsg(L"[Episode] Move Enter Dungeon");
					m_nStatus = EEPDS_Enter;
					CAutoEngine::SleepEngine(2000);
				}
			}
			else
			{
				XMsg(L"[Episode] Open Enter Dungeon");
				g_EpisodeDungeon.OpenDungeon();
				CAutoEngine::SleepEngine(2000);
			}
		}
		break;
	}
	case EEPDS_Enter:
	{
		XMsg(L"[Episode] EEPDS_Enter");

		if (m_nStoryIndex == 0)
		{
			if (g_nStoryChapter == 2)
				m_nStoryIndex = 2;
			else
				m_nStoryIndex = 1;
		}

		if (IsDie())
		{
			XMsg(L"[Episode] Character died, revive first");
			ReviveReturnSend();
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_EpisodeDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[Episode] Character is in Dungeon, move to decide");
			m_nStatus = EEPDS_Decide;
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_EpisodeDungeon.GetCurSelectStory() != m_nStoryIndex)
		{
			XMsg(L"[Episode] Select Story[%d]", m_nStoryIndex);
			g_EpisodeDungeon.SelectStory(m_nStoryIndex);
			CAutoEngine::SleepEngine(1000);
			break;
		}

		UINT_PTR dwEpisodeItem = g_EpisodeDungeon.GetFirstUnlockedDungeonEpisodeItem();
		if (dwEpisodeItem == 0)
		{
			if ((g_nStoryChapter == 0 && m_nStoryIndex >= 2) || (g_nStoryChapter != 0 && m_nStoryIndex >= g_nStoryChapter))
			{
				XMsg(L"[Episode] No episode to enter [%d]", m_nStoryIndex);
				if (g_nStoryChapter == 0)
				{
					m_aryIsNoEpisode[0] = TRUE;
					m_aryIsNoEpisode[1] = TRUE;
				}
				else
				{
					m_aryIsNoEpisode[g_nStoryChapter - 1] = TRUE;
				}
				m_nStatus = EEPDS_Decide;
			}
			else
			{
				XMsg(L"[Episode] Move to another story");
				m_aryIsNoEpisode[m_nStoryIndex - 1] = TRUE;
				m_nStoryIndex++;
			}
			break;
		}

		int nEpisode = g_EpisodeDungeon.GetEpisodeIndexFromEpisodeItem(dwEpisodeItem);

#if 0
		if (m_nStoryIndex == 2 && nEpisode == 4)
		{
			XMsg(L"[Episode] ====================== Story2 Episode4 reached, finish episode dungeon");
			m_bIsNoEpisode = TRUE;
			m_nStatus = EEPDS_Decide;
			break;
		}
#endif

		int nCurEpisode = g_EpisodeDungeon.GetCurSelectEpisode();
		if (nEpisode != nCurEpisode)
		{
			XMsg(L"[Episode] Select Episode [%d](%d, %d)", m_nStoryIndex, nEpisode, nCurEpisode);
			g_EpisodeDungeon.SelectEpisode(dwEpisodeItem);
			CAutoEngine::SleepEngine(1500);
			break;
		}

		m_nEpisodeIndex = nEpisode;
		XMsg(L"[Episode] Move to start episode(%d, %d)", m_nStoryIndex, nCurEpisode);
		m_nStatus = EEPDS_Start;

		break;
	}
	case EEPDS_Start:
	{
		XMsg(L"[Episode] Start Episode");

		if (g_EpisodeDungeon.ConfirmEpisodeContinue() == TRUE)
		{
			break;
		}

		if (g_EpisodeDungeon.IsInDungeon() == TRUE)
		{
			XMsg(L"[Episode] Move to decide after enter dungeon");
			int nSleepTime = 25 * 1000;
			if (m_nStoryIndex == 1 && m_nEpisodeIndex == 5)
				nSleepTime = 2000;
			else if(m_nStoryIndex == 2 && m_nEpisodeIndex == 4)
				nSleepTime = 2000;
			else if (g_SettingInfo.GetAdditional()->bUseEpisodeDealy)
			{
				int nFrom = g_SettingInfo.GetAdditional()->dwEpisodeDelayFrom;
				int nTo = g_SettingInfo.GetAdditional()->dwEpisodeDelayTo;
				if (nFrom < 10)
					nFrom = 10;
				if (nTo < nFrom)
					nTo = nFrom;
				if (nTo == nFrom)
					nSleepTime = nFrom * 1000;
				else if(nTo > nFrom)
					nSleepTime = (nFrom + rand() % (nTo - nFrom)) * 1000;
			}
			XMsg(L"[Episode] Delay [%d] ms before enter", nSleepTime);
			CAutoEngine::SleepEngine(nSleepTime);
			m_dwDungeonStartTime = 0;
			m_nStatus = EEPDS_Decide;
		}
		else
		{
			XMsg(L"[Episode] Start current selected episode");
			g_EpisodeDungeon.EnterDungeon();
		}
		break;
	}
	case EEPDS_Hunt:
	{
		/*if (m_nStoryIndex == 1 && (m_nEpisodeIndex == 3 || m_nEpisodeIndex == 6))
		{
			if (m_dwDungeonStartTime > 0 && GetTickCount64() - m_dwDungeonStartTime > 5 * 60 * 1000)
			{
				XMsg(L"[Episode] (HUNT) Story%d, Episode%d 5 minute passed, fail", m_nStoryIndex, m_nEpisodeIndex);
				m_nStatus = EEPDS_Exit;
				m_dwDungeonStartTime = 0;
				break;
			}
		}*/

		BOOL bTimeout = FALSE;
		if (m_nStoryIndex == 1 && (m_nEpisodeIndex == 3 || m_nEpisodeIndex == 6))
		{
			if (m_dwDungeonStartTime > 0 && GetTickCount64() - m_dwDungeonStartTime > 5 * 60 * 1000)
			{
				XMsg(L"Episode Dungeon Timeout 3");
				bTimeout = TRUE;
			}
		}

		if (bTimeout == FALSE && m_dwDungeonStartTime > 0 && GetTickCount64() - m_dwDungeonStartTime > 30 * 60 * 1000)
		{
			XMsg(L"Episode Dungeon Timeout 4");
			bTimeout = TRUE;
		}

		if (bTimeout)
		{
			XMsg(L"[Episode] (Hunt) Story%d, Episode%d 5 minute passed, fail", m_nStoryIndex, m_nEpisodeIndex);
			m_nStatus = EEPDS_Exit;
			m_dwDungeonStartTime = 0;
			break;
		}

		if (g_EpisodeDungeon.IsClearPopupVisible() || g_EpisodeDungeon.IsDie() || g_EpisodeDungeon.IsOpenFailPopupDisplayed())
		{
			XMsg(L"[Episode] Move to finish dungeon");
			g_AutoHunt.Stop();
			CAutoEngine::SleepEngine(2000);
			m_nStatus = EEPDS_Finish;
			break;
		}

		if (g_EpisodeDungeon.GetFishDragControl())
		{
			XMsg(L"[Episode] Hunt -> Move to fish hunt status");
			m_nStatus = EEPDS_KillFish;
			m_bKilledFish = FALSE;
			srand(GetTickCount());
			CAutoEngine::SleepEngine(6000);
			break;
		}

		if (g_EpisodeDungeon.IsPlayingAnimation())
		{
			XMsg(L"[Episode] EEPDS_Hunt => Animation displayed");
		}

		if (g_EpisodeDungeon.IsPlayDialogAnimation())
		{
			XMsg(L"[Episode] EEPDS_Hunt => Talk Dialog Displayed");
			g_EpisodeDungeon.OnCompleteQuestDialog();
		}

		if ((m_nStoryIndex == 1 && m_nEpisodeIndex == 6 && m_nMovePortalCount < 2) || 
			(m_nStoryIndex == 2 && m_nEpisodeIndex == 1 && m_nMovePortalCount < 2) ||
			(m_nStoryIndex == 2 && m_nEpisodeIndex == 2 && m_nMovePortalCount < 2) ||
			(m_nStoryIndex == 2 && m_nEpisodeIndex == 3 && m_nMovePortalCount < 2) ||
			(m_nStoryIndex == 2 && m_nEpisodeIndex == 5 && m_nMovePortalCount < 2) ||
			(m_nStoryIndex == 2 && m_nEpisodeIndex == 7 && m_nMovePortalCount < 2))
		{
			static QWORD s_dwNoMobStartTime = 0;
			if (g_GameActor.GetMonsterCount() == 0)
			{
				XMsg(L"[Episode] Story1, Episode6, No any monster");
				if(s_dwNoMobStartTime == 0)
					s_dwNoMobStartTime = GetTickCount64();
				if (GetTickCount64() - s_dwNoMobStartTime > 15 * 1000)
				{
					static BOOL bMoved = FALSE;
					if (bMoved == FALSE)
					{
						XMsg(L"[Episode] Magical teleport to portal pos");
						Vector2 stPortalPos(1990, 240);
						DWORD dwWarpIdx = 0;
						if (m_nStoryIndex == 1 && m_nEpisodeIndex == 6)
						{
							stPortalPos = g_Character.GetNearestPortalPos(240, dwWarpIdx);
							/*stPortalPos.x = 1489;
							stPortalPos.y = 240;*/
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 1)
						{
							stPortalPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							/*stPortalPos.x = 3192;
							stPortalPos.y = 368;*/
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 2)
						{
							stPortalPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							/*stPortalPos.x = 4581;
							stPortalPos.y = 368;*/
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 3)
						{
							stPortalPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							/*stPortalPos.x = 5640;
							stPortalPos.y = 368;*/
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 5)
						{
							stPortalPos = g_Character.GetNearestPortalPos(336, dwWarpIdx);
							/*stPortalPos.x = 2077;
							stPortalPos.y = 336;*/
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 7)
						{
							stPortalPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							/*stPortalPos.x = 1283;
							stPortalPos.y = 368;*/
						}
						g_GameMap.MagicalTeleport(stPortalPos);
						CAutoEngine::SleepEngine(3000);
						bMoved = TRUE;
					}
					else
					{
						XMsg(L"[Episode] Story1, Episode6, Move to next page by portal[%d]", m_nMovePortalCount);
						m_nMovePortalCount++;
						DWORD dwWarpIdx = 0;
						if (m_nStoryIndex == 1 && m_nEpisodeIndex == 6)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(240, dwWarpIdx);
							XMsg(L"Portal Move(%X, %.2f, %.2f)", dwWarpIdx, stPos.x, stPos.y);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 1)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 2)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 3)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							XMsg(L"===========Pos(%.2f,%X)", stPos.x, dwWarpIdx);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 5)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(336, dwWarpIdx);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						else if (m_nStoryIndex == 2 && m_nEpisodeIndex == 7)
						{
							Vector2 stPos = g_Character.GetNearestPortalPos(368, dwWarpIdx);
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
						}
						CAutoEngine::SleepEngine(5000);
						s_dwNoMobStartTime = GetTickCount64();
						bMoved = FALSE;
					}
				}
			}
			else
				s_dwNoMobStartTime = 0;
		}

		if (g_GameActor.GetActorCount() > 0)
		{
			g_AutoHunt.OnEpisodeDungeonHuntProc();
		}


		if (ConfirmQuestDialog())
		{
			XMsg(L"[EpisodeDG] Confirm QuestDialog2");
			CAutoEngine::SleepEngine(1000);
			break;
		}
		XMsg(L"[Episode] Hunting...(%d)", m_nMovePortalCount);
	}
	break;
	case EEPDS_KillFish:
	{
		XMsg(L"----------1----------");
		if (g_EpisodeDungeon.IsClearPopupVisible() || g_EpisodeDungeon.IsDie() || g_EpisodeDungeon.IsOpenFailPopupDisplayed())
		{
			XMsg(L"[Episode] KillFish => Move to finish dungeon");
			CAutoEngine::SleepEngine(2000);
			m_nStatus = EEPDS_Finish;
			break;
		}

		XMsg(L"----------2----------");
		if (g_EpisodeDungeon.IsPlayDialogAnimation())
		{
			XMsg(L"[Episode] KillFish => Talk Dialog Displayed");
			g_EpisodeDungeon.OnCompleteQuestDialog();
			CAutoEngine::SleepEngine(3000);
		}

		XMsg(L"----------3----------");
		RefreshFishList(TRUE);
		if (m_bKilledFish && m_aryFishList.size() == 0)
			break;
		XMsg(L"----------4----------(%d)(%d)", m_aryFishList.size(), m_aryPrevFishList.size());

		/*if (m_aryPrevFishList.size() > 0)
		{
			for (int i = 0; i < m_aryFishList.size(); i++)
			{
				FishData stFish = m_aryFishList.at(i);
				FishData stPrevFish = m_aryPrevFishList.at(i);
				if (stPrevFish.bIsSpawn == FALSE && stFish.bIsSpawn == TRUE && stFish.dwFishMove != 0)
				{
					XMsg(L"============= Kill Spawn Fish (%d) FishMove:%X Type:%d", stFish.nCurrentIndex, stFish.dwFishMove, stFish.nType);
					g_EpisodeDungeon.AddDragData(&stFish);
					m_bKilledFish = TRUE;
					g_EpisodeDungeon.KillFish(stFish.dwFishMove);
				}
			}
		}*/
		for (int i = 0; i < m_aryFishList.size(); i++)
		{
			FishData stFish = m_aryFishList.at(i);
			if (stFish.bIsSpawn == TRUE && stFish.dwFishMove != 0)
			{
				XMsg(L"============= Kill Spawn Fish (%d) FishMove:%X Type:%d", stFish.nCurrentIndex, stFish.dwFishMove, stFish.nType);
				g_EpisodeDungeon.AddDragData(&stFish);
				m_bKilledFish = TRUE;
				g_EpisodeDungeon.KillFish(stFish.dwFishMove);
			}
		}
	}
	break;
	case EEPDS_Exit:
	{
		if (g_EpisodeDungeon.IsInDungeon())
		{
			XMsg(L"[Episode] Force Exit dungeon");
			g_EpisodeDungeon.ExitDungeon();
			CAutoEngine::SleepEngine(3000);
		}
		else
		{
			m_nStatus = EEPDS_Finish;
		}
	}
	break;
	case EEPDS_JumpToPos:
	{
		XMsg(L"[Episode] EEPDS_JumpToPos...(%d, %d)", m_nStoryIndex, m_nEpisodeIndex);
		if (g_EpisodeDungeon.IsClearPopupVisible() || g_EpisodeDungeon.IsDie() || g_EpisodeDungeon.IsOpenFailPopupDisplayed())
		{
			XMsg(L"[Episode] JumpToPos => Move to finish dungeon");
			g_AutoHunt.Stop();
			CAutoEngine::SleepEngine(2000);
			m_nStatus = EEPDS_Finish;
			break;
		}

		if (g_EpisodeDungeon.IsPlayingAnimation())
		{
			XMsg(L"[Episode] JumpToPos => Animation displayed");
			CAutoEngine::SleepEngine(2000);
			break;
		}

		if (g_EpisodeDungeon.IsPlayDialogAnimation())
		{
			XMsg(L"[Episode] Talk Dialog Displayed");
			g_EpisodeDungeon.OnCompleteQuestDialog();
			CAutoEngine::SleepEngine(5000);
			break;
		}


		if (ConfirmQuestDialog())
		{
			XMsg(L"[EpisodeDG] Confirm QuestDialog2");
			CAutoEngine::SleepEngine(1000);
			break;
		}

		XMsg(L"[Episode] 1-5 Steps (%d)", m_nMovePortalCount);
		/*_stGameActorInfo* pActorInfo = g_GameActor.GetTopNPCActorInfo();
		if (pActorInfo)
		{
			XMsg(L"[Episode] Magical Teleport Pos (%d, %d)(%d, %d)", pActorInfo->pos.x, pActorInfo->pos.y, pActorInfo->WalkerPos.x, pActorInfo->WalkerPos.y);
			g_GameMap.MagicalTeleport(pActorInfo->WalkerPos);
		}
		if (g_Character.GetCharacterInfo()->WalkerPos.x >= 1345 && g_Character.GetCharacterInfo()->WalkerPos.x <= 1350)
		{
			XMsg(L"[Episode] Move map portal 1");
			CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), 0x543, 1, 0xBFDD, 0);
			break;
		}*/

		DWORD dwWarpIdx = 0;
		Vector2 stPos = g_Character.GetNearestPortalPos(208, dwWarpIdx);
		stPos.x = 1355;
		if (m_nMovePortalCount == 0)
		{
			XMsg(L"[Episode] Magical Teleport to prepare position(%.2f,%.2f)", stPos.x, stPos.y);
			//Vector2 stPos(963, 1840);
			g_GameMap.MagicalTeleport(stPos);
		}
		else if (m_nMovePortalCount == 1)
		{
			XMsg(L"[Episode] Move map stage(%d,%X)", stPos.x, dwWarpIdx);
			if(stPos.x != 0)
				CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_MOVE_MAP_STAGE), (UINT_PTR)stPos.x, 1, dwWarpIdx, 0, 1);
		}
		else if (m_nMovePortalCount == 3)
		{
			XMsg(L"[Episode] Magical Teleport to goal position");
			//Vector2 stPos(480, 1552);
			Vector2 stPos(730, 1456);
			g_GameMap.MagicalTeleport(stPos);
		}
		else if(m_nMovePortalCount > 3)
		{
			if (m_nMovePortalCount % 3 == 0)
			{
				XMsg(L"[Episode] Move Left");
				g_Character.GoLeft();
			}
			else if (m_nMovePortalCount % 3 == 1)
			{
				XMsg(L"[Episode] Jump First");
				g_Character.Jump();
			}
			else if (m_nMovePortalCount % 3 == 2)
			{
				XMsg(L"[Episode] Move Right");
				g_Character.GoRight();
			}
		}
		m_nMovePortalCount++;

		CAutoEngine::SleepEngine(6000);
	}
	break;
	case EEPDS_Finish:
	{
		XMsg(L"[Episode] Finish Episode Dungeon");
		if (g_EpisodeDungeon.IsClearPopupVisible() == TRUE)
		{
			XMsg(L"[Episode] Exit in Clear popup");
			g_EpisodeDungeon.ExitInClearPopup();
			CAutoEngine::SleepEngine(3000);
			break;
		}

		if (g_EpisodeDungeon.IsOpenFailPopupDisplayed() || g_EpisodeDungeon.IsDie() == TRUE)
		{
			XMsg(L"[Episode] Fail");
			if (g_EpisodeDungeon.IsDie() == TRUE)
			{
				XMsg(L"[Episode] Character died, Exit Dungeon");
				g_EpisodeDungeon.ExitDungeon();
			}
			if (g_EpisodeDungeon.IsOpenFailPopupDisplayed())
			{
				XMsg(L"[Episode] Failed, Exit Dungeon");
				g_EpisodeDungeon.OnWorld();
			}

			if (g_nStoryChapter == 0 && m_nStoryIndex < 2)
			{
				XMsg(L"[Episode] Move to next story");
				m_nStoryIndex = 2;
			}
			else
			{
				XMsg(L"[Episode] Episode all finished");
				g_ComUIManager.SendDungeonCount(e_SO_UI_EpisodeCleared, 1);
				if (g_nStoryChapter == 0)
				{
					m_aryIsNoEpisode[0] = TRUE;
					m_aryIsNoEpisode[1] = TRUE;
				}
				else
					m_aryIsNoEpisode[m_nStoryIndex - 1] = TRUE;
			}

			CAutoEngine::SleepEngine(3000);
			break;
		}

		if ((g_nStoryChapter == 1 || m_nStoryIndex == 2) && m_nEpisodeIndex >= 7)
		{
			XMsg(L"[Episode] All Episode finished");
			g_ComUIManager.SendDungeonCount(e_SO_UI_EpisodeCleared, 1);
			if (g_nStoryChapter == 0)
			{
				m_aryIsNoEpisode[0] = TRUE;
				m_aryIsNoEpisode[1] = TRUE;
			}
			else
				m_aryIsNoEpisode[m_nStoryIndex - 1] = TRUE;
		}

		m_nStatus = EEPDS_Decide;
		break;
	}
	default:
		break;
	}

	return bRet;
}

void GetFishMoveData(int nCurrentIndex, FishData* pFishData)
{
	pFishData->dwFishMove = 0;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_FISH_OBJECT_GET_FISH_MOVE));
	UINT_PTR dwCtrl = g_EpisodeDungeon.GetFishDragControl();
	if (dwCtrl)
	{
		// public DragControl.MiniGameObjectPool minigameObjectPool;
		UINT_PTR dwMiniGameObjectPool = __QWORD(dwCtrl + OFFSET_MINIGAME_POOL);
		if (dwMiniGameObjectPool)
		{
			UINT_PTR dwQueue = __QWORD(dwMiniGameObjectPool + 0x10);
			if (dwQueue)
			{
				int nSize = (int)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEUE_GET_COUNT), dwQueue);
				XMsg(L"Fish Queue Count:%d", nSize);
				for (int i = 0; i < nSize; i++)
				{
					UINT_PTR dwFish = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUEUE_GET_ELEMENT), dwQueue, i);
					if (dwFish)
					{
						UINT_PTR dwFishMove = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_GET_CHARACTER_LOBBY_DATA), dwFish, __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_FISH_OBJECT_GET_FISH_MOVE)));
						XMsg(L"Current Fish Move Data:%d -> %X", nCurrentIndex, dwFishMove);
						if (dwFishMove)
						{
							// public class FishMove : MonoBehaviour
							XMsg(L"FishMove Index:%d,%d", __DWORD(dwFishMove + OFFSET_FISHMOVE_INDEX), nCurrentIndex);
							if (__DWORD(dwFishMove + OFFSET_FISHMOVE_INDEX) == nCurrentIndex)
							{
								pFishData->dwFishMove = dwFishMove;
								break;
							}
						}
					}
				}
			}
		}
	}
}

void CAutoEpisode::RefreshFishList(BOOL bPrint /*= FALSE*/)
{
	m_aryPrevFishList.clear();
	if (m_aryFishList.size() > 0)
	{
		for (int i = 0; i < m_aryFishList.size(); i++)
			m_aryPrevFishList.push_back(m_aryFishList.at(i));
	}
	m_aryFishList.clear();

	UINT_PTR dwFishField = g_EpisodeDungeon.GetFishDragField();
	if (dwFishField)
	{
		UINT_PTR dwList = __QWORD(dwFishField + OFFSET_FISHDATA_LIST);
		int nCout = List_Get_Count(dwList);
		for (int i = 0; i < nCout; i++)
		{
			//UINT_PTR dwItem = List_Get_Item(dwList, i);
			UINT_PTR dwItem = __QWORD(dwList + 0x10) + 0x20 + 0x2C * i;
			/*XMsg(L"FishData (%d) => DelayTick:%d, Speed:%d, Type:%d, start:(%d,%d) middle(%d,%d) end(%d,%d) Idx:%d IsSpawn:%d",
				i, __WORD(dwItem), __DWORD(dwItem + 4), __DWORD(dwItem + 8), __DWORD(dwItem + 0xC), __DWORD(dwItem + 0x10), __DWORD(dwItem + 0x14),
				__DWORD(dwItem + 0x18), __DWORD(dwItem + 0x1C), __DWORD(dwItem + 0x20), __DWORD(dwItem + 0x24), __BYTE(dwItem + 0x28));*/
			FishData stFishData;
			stFishData.nType = __DWORD(dwItem + 8);
			stFishData.nCurrentIndex = __DWORD(dwItem + 0x24);
			//XMsg(L"=================== RefreshFishLis1t (%d)", m_aryFishList.size());
			GetFishMoveData(stFishData.nCurrentIndex, &stFishData);
			stFishData.bIsSpawn = __BYTE(dwItem + 0x28);
			//XMsg(L"=================== RefreshFishLis2t (%d)", m_aryFishList.size());
			if (stFishData.dwFishMove == 0 && stFishData.bIsSpawn == 1)
				stFishData.bIsSpawn = 0;
			m_aryFishList.push_back(stFishData);
			//XMsg(L"=================== RefreshFishLis3t (%d)", m_aryFishList.size());
		}
	}

	if (bPrint)
	{
		XMsg(L"====================================== Fish Count:%d", m_aryFishList.size());
		for (int i = 0; i < m_aryFishList.size(); i++)
		{
			FishData stFish = m_aryFishList.at(i);
			XMsg(L"Fish (%d) => CurrentIndex:%d Spawn:%d FishMove:%X Type:%d", i + 1, stFish.nCurrentIndex, stFish.bIsSpawn, stFish.dwFishMove, stFish.nType);
		}
	}
}
