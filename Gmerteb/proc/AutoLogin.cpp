#include "stdafx.h"
#include "../core/general.h"
#include "../core/Character.h"
#include "../core/GameLogin.h"
#include "../core/GameMap.h"
#include "../core/GameActor.h"
#include "../core/EpisodeDungeon.h"
#include "AutoPet.h"
#include "AutoTreasureBoxOnce.h"
#include "AutoLogin.h"
#include "AutoDuty.h"
#include "AutoSkill.h"
#include "AutoForge.h"
#include "../AutoEngine.h"
#include "SettingInfo.h"
#include "CreateCharacter.h"
#include "AutoShop.h"
#include "dungeon/AutoMini.h"
#include "AutoInit.h"
#include "../core/core.h"
#include "../ComUIManager.h"
#include "../AutoManager.h"
#include "dungeon/AutoDaily.h"
#include "dungeon/AutoElite.h"
#include "dungeon/AutoMonster.h"
#include "dungeon/AutoPirate.h"
#include "dungeon/AutoPyramid.h"
#include "dungeon/AutoMulung.h"
#include "dungeon/AutoEvolving.h"
#include "dungeon/AutoCooking.h"
#include "dungeon/AutoMTower.h"
#include "dungeon/AutoMPark.h"
#include "dungeon/AutoDimension.h"
#include "AutoWorldHunt.h"
#include "AutoStarForce.h"
#include "AutoQuest.h"
#include "AutoChannel.h"
#include "StealSkill.h"
#include "../core/Storage.h"
#include "dungeon/AutoGuild.h"
#include "JewelCombine.h"
#include "dungeon/AutoEpisode.h"

CAutoLogin g_AutoLogin;

CAutoLogin::CAutoLogin()
{
	InitStatus();
}

CAutoLogin::~CAutoLogin()
{
}

void CAutoLogin::InitStatus()
{
	m_nStatus = ELS_Decide;
	m_dwDelayTime = 0;
	m_dwTouchCount = 0;
	memset(m_szNewCharName, 0, sizeof(m_szNewCharName));
	m_dwEnterStartTime = 0;
	m_bReachFromCreateLogic = FALSE;
	m_bSwitchCharacter = FALSE;
	memset(m_wszUnOverUserName, 0, sizeof(m_wszUnOverUserName));

	m_nCurPageIdx = 0;
	m_nJobPageCount = 0;
	m_nSwipeCount = 0;
	m_bJustSelectServer = FALSE;
	m_nStartGameTryCount = 0;
}

BOOL CloseCombackUserRewardPopup()
{
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby)
		{
			UINT_PTR dwCombackUserRewardPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_COMEBACK_REWARD_POPUP), dwLobby);
			if (dwCombackUserRewardPopup)
			{
				UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CTRL_COMEBACK_USER_REWARD_POPUP), dwCombackUserRewardPopup);
				if (dwCtrl)
				{
#if 0
					DWORD dwBtn = __DWORD(dwCtrl + OFFSET_COMEBACK_CONFIRM);
					DEBUG_PRINT(dwBtn);
					if (dwBtn)
					{
						CUIButtonTouch(dwBtn);
						return TRUE;
					}
#else
					CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CTRL_COMEBACK_USER_REWARD_POPUP_CLOSE));
#endif
				}
			}
		}
	}

	return FALSE;
}

BOOL CAutoLogin::IsLoginFinished()
{
	return m_nStatus == ELS_Finish;
}

void SortGameWindow()
{
	HWND hWnd = g_AutoManager.m_hGameMainWnd;
	if (hWnd == NULL)
		return;

	RECT rcEmul;
	::GetWindowRect(hWnd, &rcEmul);

	//if (g_SettingInfo.GetShared()->stEmulatorInfo.bAutoSort)
	{
		/*int screenWidth = ::GetSystemMetrics(SM_CXSCREEN);
		int screenHeight = ::GetSystemMetrics(SM_CYSCREEN);

		int nEleWidth = screenWidth / g_SettingInfo.GetShared()->dwSortWndCnt;
		int nEleHeight = nEleWidth * 9 / 16;

		XMsg(L"DeviceNo:%d Screen(%d,%d) Element(%d,%d)", g_nMyDeviceID, screenWidth, screenHeight, nEleWidth, nEleHeight);
		int nXPos = (g_nMyDeviceID % g_SettingInfo.GetShared()->dwSortWndCnt) * nEleWidth;
		int nYPos = (g_nMyDeviceID / g_SettingInfo.GetShared()->dwSortWndCnt) * nEleHeight;
		XMsg(L"Position (%d,%d)", nXPos, nYPos);*/
		MoveWindow(hWnd, g_nMyDeviceID * 50, 0, rcEmul.right - rcEmul.left, rcEmul.bottom - rcEmul.top, FALSE);
	}
}

void GetUnOverCharacName(WCHAR* wszUnOverName)
{
	int nCount = g_GameLogin.GetCreatedSlotCnt();
	if ((int)g_SettingInfo.GetMajor()->dwCharacter >= nCount)
		return;
		
	int nRangeVal = g_SettingInfo.GetMajor()->dwChangeCharacterRange;
	if (nRangeVal > nCount)
		nRangeVal = nCount;

	nRangeVal += g_SettingInfo.GetMajor()->dwCharacter;

	for (int j = g_SettingInfo.GetMajor()->dwCharacter;j < nRangeVal; j++)
	{
		int i = j;
		if (i >= nCount)
			i -= nCount;
		PCharacterSlotInfo pSlotInfo = g_GameLogin.GetCharacterSlotInfo(i);
		XMsg(L"IsOverCharacter:%s", pSlotInfo->szCharacterName);
		if (pSlotInfo && pSlotInfo->szCharacterName[0] && g_SettingInfo.IsGameOverCharacter(pSlotInfo->szCharacterName) == FALSE)
		{
			wcscpy(wszUnOverName, pSlotInfo->szCharacterName);
			break;
		}
	}

}

void CAutoLogin::InitNewCharacter()
{

	g_AutoChannel.InitStatus();
	g_AutoQuest.InitStatus();
	g_AutoStarForce.InitStatus();
	g_AutoWorldHunt.InitStatus();
	g_stealSkill.StartProc();
	g_AutoMini.InitStatus(TRUE);
	g_AutoDaily.InitStatus(TRUE);
	g_AutoElite.InitStatus(TRUE);
	g_AutoMonster.InitStatus(TRUE);
	g_AutoPirate.InitStatus(TRUE);
	g_AutoPyramid.InitStatus(TRUE);
	g_AutoMulung.InitStatus(TRUE);
	g_AutoEvolving.InitStatus(TRUE);
	g_AutoCooking.InitStatus(TRUE);
	g_AutoMTower.InitStatus(TRUE);
	g_AutoGuild.SetEnterable(FALSE);
	g_AutoMPark.InitStatus(TRUE);
	g_AutoDimension.InitStatus();
	g_AutoBuyTreasureOnce.InitStatus(TRUE);
	g_AutoShop.InitDisassembleStatus(FALSE);
	g_ComUIManager.SendDungeonCount(e_SO_UI_DisassembleFinish, 0);
	g_JewelCombine.StartProc();
	g_AutoEpisode.InitStatus();

	g_AutoShop.InitShopSettingChange();
	g_AutoMini.SetEnterCount(0);
	g_AutoInit.ResetInit();
	g_AutoForge.StartRestoreProc();
	g_AutoDuty.StartMapleAdventureProc();
	g_AutoPet.StartDefaultPetEquip();
	g_nHuntStatus = e_HuntStatus_Decide;
	XMsg(L"HuntStauts:%d", g_nHuntStatus);
	g_AutoBuyTreasureOnce.StartSubWeaponTreasure();
	g_Storage.SetStorageSaved(FALSE);
	g_AutoSkill.StartSkillSetProc();
	g_bCraftRestoreScroll = FALSE;
	g_AutoDuty.StartGuildAttendance();
}

void CAutoLogin::StartLogin()
{
	m_nStatus = ELS_Decide;
}

BOOL CAutoLogin::OnProc()
{
	BOOL bRet = Proc_Return;

	UINT_PTR dwCurTime = GetTickCount64();
	if (dwCurTime < m_dwDelayTime)
	{
		//XMsg(L"----------Login Sleeping-------");
		return Proc_Return;
	}

	static QWORD qwLoginStartTick = GetTickCount64();
	if (m_nStatus != ELS_Decide)
		qwLoginStartTick = 0;

	DWORD dwCurWorldId = g_GameMap.GetCurWorldID();
	if (m_bSwitchCharacter == FALSE && m_nStatus != ELS_Finish && dwCurWorldId != 0)
	{
		int nLevel = g_Character.GetCurLevel();
		XMsg(L"[Login] Entered into game. %d, Loading delay Time: 30s", dwCurWorldId);
		m_nStartGameTryCount = 0;
		m_nStatus = ELS_Finish;
		m_dwEnterStartTime = 0;
		if(nLevel <= 3)
			SleepLogin(5 * 1000);
		else
			SleepLogin(g_SettingInfo.GetShared()->stEmulatorInfo.dwDelayTime * 1000);

		return Proc_Return;
	}

	
	UINT_PTR dwCloseBtnPtr = 0;
	if (IsNowTopWidget(L"SimpleExitPopup(Clone)", L"Button_Cancel_280x70", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉单床");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
	}

	UINT_PTR qwControl = 0;
	if (IsNowTopWidget(L"BurningManagerCheckPopup", L"btn_Cancel", FALSE, NULL, &qwControl) == TRUE)
	{
		if (qwControl)
		{
			UINT_PTR qwList = __QWORD(qwControl + OFFSET_BURNING_LIST);
			if (qwList)
			{
				int nCount = List_Get_Count(qwList);
				BOOL bActive = FALSE;
				for (int i = 0; i < nCount; i++)
				{
					UINT_PTR qwButton = List_Get_Item(qwList, i);
					if (qwButton && CUIButton_Is_Active(qwButton) == FALSE)
					{
						CUIButtonTouch(qwButton);
						SleepLogin(500);
						bActive = TRUE;
						break;
					}
				}
				if (bActive == FALSE)
				{
					UINT_PTR qwConfirm = __QWORD(qwControl + OFFSET_BURNING_LIST - 8);
					if (qwConfirm)
						CUIButtonTouch(qwConfirm);
				}
			}
			return Proc_Return;
		}
	}


	if (SkipEasyMoviePlay() == TRUE)
		SleepLogin(2000);

	if (m_nStatus == ELS_SelectRace || m_nStatus == ELS_SelectJob || m_nStatus == ELS_GotoCreate || m_nStatus == ELS_SelectGender)
	{
		if (g_SettingInfo.GetMajor()->dwCharacterJob == e_JobType_None)
		{
			XMsg(L"[Login] Character created nothing, wait<2>");
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_Character_Handy_Create);
			m_nStatus = ELS_None;
		}
	}

	if (CloseCombackUserRewardPopup() == TRUE)
	{
		SleepLogin(1000);
		return Proc_Return;
	}

	CheckNetworkError();

	static int nCloseGoogleMsgCnt = 0;
	static UINT_PTR s_dwTouchStartDisplayed = 0;
	switch (m_nStatus)
	{
	case ELS_None:
	{
		XMsg(L"[Auto Login] Wait User to create character manually");
		SleepLogin(3000);
	}
	break;
	case ELS_Decide:
	{
		if (qwLoginStartTick > 0 && GetTickCount64() - qwLoginStartTick > 20 * 1000)
		{
			
			static QWORD qwPrevClickTick = 0;
			if (GetTickCount64() - qwPrevClickTick > 10 * 1000)
			{
				RECT rcEmul;
				::GetWindowRect(g_AutoManager.m_hGameMainWnd, &rcEmul);
				int nX = 387 * (rcEmul.right - rcEmul.left) / 804;
				int nY = 305 * (rcEmul.bottom - rcEmul.top) / 511;
				if (Loa_IsColorConditionOK(nX, nY, 0, 10))
				{
					XMsg(L"======Try to Agree all terms======(%d,%d)", nX, nY);
					::SetForegroundWindow(g_AutoManager.m_hGameMainWnd);
					::SetFocus(g_AutoManager.m_hGameMainWnd);

					SimulateLeftClick(rcEmul.left + nX, rcEmul.top + nY);
					//::PostMessage(g_AutoManager.m_hGameMainWnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELONG(nX, nY));
					//::PostMessage(g_AutoManager.m_hGameMainWnd, WM_LBUTTONUP, MK_LBUTTON, MAKELONG(nX, nY));
				}
				qwPrevClickTick = GetTickCount64();
			}
		}

		if (IsOpenDownloadPopup() == TRUE)
		{
			m_nStatus = ELS_Download;
			nCloseGoogleMsgCnt = 0;
			SleepLogin(2000);
		}
		else if (g_CreateCharacter.IsOpenExistNickName() == TRUE)
		{
			m_nStatus = ELS_ExistNickname;
			SleepLogin(2000);
		}
		else if (g_CreateCharacter.IsOpenRaceSelect() == TRUE)
		{
			m_nStatus = ELS_SwipeRaceList;
			m_nSwipeCount = 0;
			SleepLogin(1000);
		}
		else if (g_GameLogin.IsOpenCharacterList() == TRUE)
		{
			/*if (m_dwTouchCount < 4)
			{
				XMsg(L"[Auto Login] <2>Close Message Count = %d", m_dwTouchCount);
				m_dwTouchCount++;
				CloseGooglePlayMessage();
				SleepLogin(3000);
				break;
			}*/

			m_bJustSelectServer = FALSE;
			m_nStatus = ELS_Select_Character;
			SleepLogin(5000);
		}
		else if (g_GameLogin.IsOpenServerList() == TRUE)
		{
			m_nStatus = ELS_Select_Server;
			SleepLogin(3000);
		}
		else if (g_GameLogin.IsOpenTouchStart() == TRUE)
		{
			if (!s_dwTouchStartDisplayed)
			{
				SortGameWindow();
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_Touch_Screen_Displayed);
				s_dwTouchStartDisplayed = GetTickCount64();
			}

			XMsg(L"[Auto Login] Touch to start displayed");
			
			//if (GetTickCount64() - s_dwTouchStartDisplayed > 3 * 1000)
			{
				if (m_dwTouchCount < 4)
				{
					XMsg(L"[Auto Login] Close Message Count = %d", m_dwTouchCount);
					m_dwTouchCount++;
					SleepLogin(2000);
				}
				else
				{
					XMsg(L"[Auto Login] Move to touch screen, delay %d secs, IsExportMode:%d", g_nLoginDelaySeconds, g_bExportNPTokenMode);

					WCHAR wszNpsn[MAX_STRING_LEN] = { 0, };
					g_Character.GetAccountNpsn(wszNpsn);
					XMsg(L"Npsn Code:%s,%s", g_wszCurAccountName, wszNpsn);
					if(wszNpsn[0])
						g_ComUIManager.SendNPTokenData(e_SO_UI_AccountNpsn_Data, g_wszCurAccountName, wszNpsn);

					if (g_bExportNPTokenMode)
					{
						char szNPSN[LONG_STRING_LEN] = { 0, };
						char szToken[LONG_STRING_LEN] = { 0, };
						memset(szNPSN, 0, sizeof(szNPSN));
						memset(szToken, 0, sizeof(szToken));
						UINT_PTR dwInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_FACADE_STATIC_GET_INSTANCE));
						if (dwInstance)
						{
							UINT_PTR dwFacade = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_FACADE), dwInstance);
							if (dwFacade)
							{
								UINT_PTR dwNPSNCode = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_NPSN_CODE), dwFacade);
								GString strNPACode(dwNPSNCode);
								/*for (int i = 0; i < strlen(szNPSN); i++)
								{
									if (szNPSN[i] < 0x30 || szNPSN[i] > 0x39)
									{
										szNPSN[i] = '\0';
										break;
									}
								}*/

								UINT_PTR dwToken = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_NPSN_TOKEN), dwFacade);
								GString strToken(dwToken);
								/*for (int i = 0; i < strlen(szToken); i++)
								{
									if (!((szToken[i] >= 0x30 && szToken[i] <= 0x39) ||
										(szToken[i] >= 'a' && szToken[i] <= 'z') ||
										(szToken[i] >= 'A' && szToken[i] <= 'Z')))
									{
										szToken[i] = '\0';
										break;
									}
								}*/
								XMsg(L"===== Character NPACode: [%s][%s]", szNPSN, szToken);
								g_ComUIManager.SendNPTokenData(e_SO_UI_NPSN_Data, strNPACode.GetString(), strToken.GetString());
								m_nStatus = ELS_None;
								break;
							}
						}
					}
					

					m_nStatus = ELS_Touch_Screen;
					SleepLogin((3 + g_nLoginDelaySeconds) * 1000);
					break;
				}
			}
			SleepLogin(2000);
		}
		else if(s_dwTouchStartDisplayed > 0 || m_dwEnterStartTime > 0)
		{
			XMsg(L"[Login] Check Entered into game");

			DWORD dwCurWorldId = g_GameMap.GetCurWorldID();
			if (dwCurWorldId != 0)
			{
				XMsg(L"[Login] Enter game. %d, Loading delay Time: (%d)s", dwCurWorldId, g_SettingInfo.GetShared()->stEmulatorInfo.dwDelayTime);
				m_nStatus = ELS_Finish;
				m_dwEnterStartTime = 0;
				SleepLogin(g_SettingInfo.GetShared()->stEmulatorInfo.dwDelayTime * 1000);
			}

			if (m_dwEnterStartTime > 0 && GetTickCount64() - m_dwEnterStartTime > 60 * 1000)
			{
				XMsg(L"[Login] 60 second elapsed since login");
				m_dwEnterStartTime = GetTickCount64();
			}
			//XMsg(L"[Auto Login] Unexpected mode");
			//m_nStatus = ELS_Touch_Screen;
		}
		break;
	}
	case ELS_Download:
	{
		CheckRestartPopupDisplayed();

		if (IsOpenDownloadPopup() == TRUE)
		{
			if (IsBlockedAccount() == TRUE)
			{
				XMsg(L"[Login] ########################### Game Account is Banned ###########################");
				g_ComUIManager.SendEventPacketToUI(e_SO_UI_Account_Blocked);
				SleepLogin(10000);
				
				break;
			}
			SleepLogin(2000);
			XMsg(L"[Login] ELS_Download");
			ConfirmDownloadResource();
			m_nStatus = ELS_PreDownload;
			nCloseGoogleMsgCnt = 0;
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_StartDownload);
			break;
		}
		m_nStatus = ELS_Decide;
		break;
	}
	break;
	case ELS_PreDownload:
	{
		if (nCloseGoogleMsgCnt >= 4)
		{
			XMsg(L"[Login] Move to decide after close message on download");
			SleepLogin(6000);
			m_nStatus = ELS_Decide;
		}
		else
		{
			XMsg(L"[Login] Close Google message by enter key");
			SleepLogin(5000);
		}
		nCloseGoogleMsgCnt++;
	}
	break;
	case ELS_Touch_Screen:
	{
		XMsg(L"[Login] Touch game screen");
		DWORD dwCurWorldId = g_GameMap.GetCurWorldID();
		if (dwCurWorldId != 0)
		{
			XMsg(L"[Login] Game Entered by AutoHunting State, WorldID:(%d), Loading delay Time: (%d)s", dwCurWorldId, g_SettingInfo.GetShared()->stEmulatorInfo.dwDelayTime);
			m_nStatus = ELS_Finish;
			m_dwEnterStartTime = 0;
			SleepLogin(g_SettingInfo.GetShared()->stEmulatorInfo.dwDelayTime * 1000);
			break;
		}

		static BOOL bSendDownload = FALSE;
		if (bSendDownload == FALSE)
		{
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_FinishDownload);
			bSendDownload = TRUE;
		}

		if (g_GameLogin.IsOpenServerList() == TRUE)
		{
			XMsg(L"[Login] Server list opened, go to select server");
			m_nStatus = ELS_Select_Server;
			SleepLogin(3000);
			break;
		}

		if (g_GameLogin.IsOpenTouchStart() == TRUE)
		{
			XMsg(L"[Login] Try to Enter to server");
			if (g_GameLogin.LoginToGameByTouch() == TRUE)
				SleepLogin(12000);
			else
			{
				XMsg(L"[Login] Send Group List");
				//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CN_GROUPIST_SEND));
				//system("input keyevent 23");
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_ON_GROUPLIST));
				SleepLogin(6000);
			}
			m_nStartGameTryCount = 0;
		}
		else
		{
			XMsg(L"[Login] Open touch screen disappeared");
			m_nStatus = ELS_Decide;
			break;
		}

		//m_nStatus = ELS_Decide;
		break;
	}
	case ELS_Select_Server:
	{
		XMsg(L"Continent <%d> Server:<%d>", g_SettingInfo.GetMajor()->dwContinent, g_SettingInfo.GetMajor()->dwServer);
		DWORD dwServer = g_SettingInfo.GetServerNoToEnter();
		
		XMsg(L"[Login] Select Server. %d", dwServer);
		if (g_GameLogin.IsOpenServerList() == TRUE)
		{
			g_GameLogin.SelectGameServer(dwServer);
			SleepLogin(3000);
		}
		m_nStatus = ELS_Decide;
		break;
	}
	case ELS_Select_Character:
	{
		if (g_SettingInfo.GetShared()->bHandyCreateMode)
		{
			_SendLog(L"【手動創建模式】");
			g_ComUIManager.SendEventPacketToUI(e_SO_UI_Character_Handy_Create);
			m_nStatus = ELS_None;
			break;
		}

		XMsg(L"[Login] Select Character");
		if (g_CreateCharacter.IsOpenRaceSelect())
		{
			if (m_bJustSelectServer == TRUE)
			{
				XMsg(L"[Login] Close Race select window");
				//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_RACESELECT_CLOSE));
				UINT_PTR dwReturnBtn = g_CreateCharacter.GetRaceCreateReturnBtn();
				if(dwReturnBtn)
					CUIButtonTouch(dwReturnBtn);
				SleepLogin(5000);
				break;
			}
			else
			{
				XMsg(L"[Login] No Character");
				m_nStatus = ELS_SwipeRaceList;
				m_nSwipeCount = 0;
				break;
			}
		}
		m_bJustSelectServer = TRUE;

		if (g_CreateCharacter.GetBurningCharacterPopup())
		{
			if (g_SettingInfo.GetMajor()->bMakeAsBurningCharacter)
			{
				XMsg(L"[Login] Confirm Burning character event popup");
				g_CreateCharacter.ConfirmBurningCharacter();
			}
			else
			{
				XMsg(L"[Login] Cancel Burning character event popup");
				g_CreateCharacter.CancelBurningCharacter();
			}
			SleepLogin(5000);
			break;
		}

		if (g_GameLogin.IsOpenCharacterList() == TRUE)
		{
			XMsg(L"[Login] Character list is opened");
			g_GameLogin.RefreshCharacterSlotCount(TRUE);

			int nCharacterIdx = -1;
			if (g_nUseRotateMode != 0)
			{
				PRotAccData pData = g_SettingInfo.GetRotateAccountData(g_wszCurAccountName);
				if (pData != NULL)
				{
					_SendLog(L"最後綫:%s-%d", g_wszCurAccountName, pData->nLastConCharacIdx + 1);
					nCharacterIdx = pData->nLastConCharacIdx;
				}
				if (nCharacterIdx < 0)
					nCharacterIdx = 0;
			}
			else
			{
				int nRangeVal = g_SettingInfo.GetMajor()->dwCharacter + g_SettingInfo.GetMajor()->dwChangeCharacterRange;

				memset(m_wszUnOverUserName, 0, sizeof(m_wszUnOverUserName));
				GetUnOverCharacName(m_wszUnOverUserName);

				if (!m_wszUnOverUserName[0])
				{
					XMsg(L"[AutoLogin] All character's Auto Hunt time is timeout(%d/%d)", g_GameLogin.GetCreatedSlotCnt(), nRangeVal);
					if (g_GameLogin.GetCreatedSlotCnt() < 7 && nRangeVal > g_GameLogin.GetCreatedSlotCnt())
					{
						_SendLog(L"要創建角色(%d/%d)", g_GameLogin.GetCreatedSlotCnt(), nRangeVal);
						m_nStatus = ELS_GotoCreate;
						break;
					}

					_SendLog(L"【所有的角色跑完】");
					if (g_SettingInfo.GetSchedule()->bDisconnectAfterFinish || g_bUseKeepEmul)
					{
						if (g_SettingInfo.GetSchedule()->dwReconnectTime == 0)
							g_SettingInfo.GetSchedule()->dwReconnectTime = 5;
						g_ComUIManager.SendEventPacketToUI(e_SO_UI_ExitGame_No_AutoHunt_Time, g_SettingInfo.GetSchedule()->dwReconnectTime);
						m_nStatus = ELS_None;
						break;
					}
					else
					{
						nCharacterIdx = 0;
						g_bAllCharacterExaustedTime = TRUE;
					}
					m_nStatus = ELS_None;
					break;
				}
				else
				{
					_SendLog(L"進入角色:%s", m_wszUnOverUserName);
					if (g_bLogoutByOfflineHunt)
						nRangeVal = 15;
					XMsg(L"Unexchausted character:%s Range:%d", m_wszUnOverUserName, nRangeVal);
					nCharacterIdx = g_GameLogin.GetCharacterSlotNo(m_wszUnOverUserName);
				}
			}

			XMsg(L"[Login] Try to select character <%d/%d>", nCharacterIdx, g_GameLogin.GetCreatedSlotCount());
			if(nCharacterIdx >= g_GameLogin.GetCreatedSlotCount())
			{
				XMsg(L"[AutoLogin] Character Index is larger than slot count, exit game");
				KillMe();
				return Proc_Return;
			}

			int nPageIdx = nCharacterIdx / 7;
			int nCurPageIdx = g_GameLogin.GetCurPageIndex();
			XMsg(L"CharacterIdx to Enter(%d) Page(%d) CurPage:%d", nCharacterIdx, nPageIdx, nCurPageIdx);
			if (nCurPageIdx < nPageIdx)
			{
				XMsg(L"Move Page Right");
				g_GameLogin.MovePageRight();
				SleepLogin(4000);
				break;
			}
			else if (nCurPageIdx > nPageIdx)
			{
				XMsg(L"Move Page Left");
				g_GameLogin.MovePageLeft();
				SleepLogin(4000);
				break;
			}

			if (g_GameLogin.GetCreatedSlotCount() > 0 && g_GameLogin.GetCreatedSlotCount() > nCharacterIdx % 7)
			{
				_SendLog(L"進入角色號:%d/%d", nCharacterIdx + 1, g_GameLogin.GetCharacterSlotCount());
				if (g_GameLogin.SelectLobbyCharacter(nCharacterIdx % 7))
				{
					m_dwEnterStartTime = 0;
					m_dwTouchCount = 0;
					XMsg(L"[AutoLogin] Move to start game");
					m_nStatus = ELS_Start_Game;
					SleepLogin((2 + g_nLoginDelaySeconds) * 1000);
				}
			}
			else
			{
				if (m_bSwitchCharacter == TRUE)
				{
					XMsg(L"[Login] Wait characterlist open...");
					SleepLogin(3000);
					break;
				}

				if (g_SettingInfo.GetMajor()->dwCharacterJob == e_JobType_None)
				{
					/*if (g_GameLogin.GetCreatedSlotCount() > 0)
					{
						XMsg(L"[Login] Set to not create character, join with prev character");
						m_nStatus = ELS_Start_Game;
					}
					else*/
					{
						g_ComUIManager.SendEventPacketToUI(e_SO_UI_Character_Handy_Create);
						m_nStatus = ELS_None;
						XMsg(L"[Login] Character created nothing, wait");
						SleepLogin(3000);
					}
				}
				else
				{
					m_nStatus = ELS_GotoCreate;
					SleepLogin(4000);
				}
			}
		}
		else
		{
			if (m_bReachFromCreateLogic == TRUE)
			{
				XMsg(L"[Login] Name duplicate or failed to create");
				m_nStatus = ELS_RequestName;
				break;
			}
			m_nStatus = ELS_Decide;
		}

		break;
	}
	case ELS_Start_Game:
	{
		XMsg(L"[Login] Click start button. Enter game");
		if (m_nStartGameTryCount >= 3)
		{
			_SendLog(L"[登錄]關閉廣告單床");
			//InputKeyEscape();
			m_nStartGameTryCount = 0;
			break;
		}
		SleepLogin(10000);
		m_nStatus = ELS_Decide;
		EnableShowPromotion(FALSE);
		InitNewCharacter();
		m_dwEnterStartTime = GetTickCount64();
		memset(m_wszUnOverUserName, 0, sizeof(m_wszUnOverUserName));
		g_GameLogin.StartMapleStoryGame();
		m_nStartGameTryCount++;
		break;
	}
	case ELS_ExistNickname:
	{
		XMsg(L"[Login] ELS_ExistNickname");
		if (g_CreateCharacter.IsOpenExistNickName() == TRUE)
		{
			g_CreateCharacter.CloseLobbyPopup();
			SleepLogin(1000);
		}
		m_nStatus = ELS_RequestName;
		break;
	}
	case ELS_GotoCreate:
	{
		XMsg(L"[Login] ELS_GotoCreate");

		if (g_SettingInfo.GetMajor()->dwCharacterJob == e_JobType_Shadower)
		{
			XMsg(L"[Login] Shadower not create character");
			m_nStatus = ELS_None;
			break;
		}

		if (g_CreateCharacter.IsOpenRaceSelect() == FALSE)
		{
			XMsg(L"[Login] Click Create character in lobby");
			g_CreateCharacter.ClickCreateCharacter();
			SleepLogin(2000);
		}
		else
		{
			m_bReachFromCreateLogic = FALSE;
			m_nStatus = ELS_SwipeRaceList;
			m_nSwipeCount = 0;
		}
		break;
	}
	case ELS_SwipeRaceList:
	{
		/*if (m_nSwipeCount >= 3)
		{*/
			m_nStatus = ELS_SelectRace;
			SleepLogin(1000);
			break;
		/*}

		E_RaceType nRaceType = g_CreateCharacter.GetRaceType((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		int nIdx = g_CreateCharacter.GetRaceUIIndexByRaceType(nRaceType);
		XMsg(L"[Login] JobType:%d, RaceType:%d, RaceUI Index:%d", g_SettingInfo.GetMajor()->dwCharacterJob, nRaceType, nIdx);
		if (nIdx >= 8)
		{
			int x1 = g_nScreenWidth * 798 / GD_DEFAULT_RESOLUTION_X;
			int x2 = g_nScreenWidth * 130 / GD_DEFAULT_RESOLUTION_X;
			int yPos = g_nScreenHeight * 480 / GD_DEFAULT_RESOLUTION_Y;
			g_ComUIManager.SendSwipeRequestPacket(x1, yPos, x2, yPos);
		}
		m_nSwipeCount++;
		SleepLogin(500);*/
	}
	break;
	case ELS_SelectRace:
	{
		XMsg(L"[Login] ELS_SelectRace");

		if (g_CreateCharacter.IsOpenRaceSelect() == TRUE)
		{
			m_nStatus = ELS_SendRecaptcha;
			E_RaceType nRaceType = g_CreateCharacter.GetRaceType((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
			XMsg(L"[Login] Select Race(%d)", nRaceType);
			//g_CreateCharacter.SelectRaceByUI(nRaceType);
			g_CreateCharacter.SelectRace((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
			SleepLogin(2000);
 		}

		break;
	}
	case ELS_SendRecaptcha:
	{
		XMsg(L"[Login] ELS_SendRecaptcha");
#if !CHARACTER_CREATE_DEBUG
		g_CreateCharacter.CheckRecaptchaCharacterCreate();
		SleepLogin(6000);
		m_nStatus = ELS_SelectJob;
		/*
		ScreenTouch(202, 363);
		m_nCurPageIdx = 0;
		m_nJobPageCount = g_CreateCharacter.GetJobPageIndex((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		m_nStatus = ELS_PageNext;
		SleepLogin(6000);*/
#endif
		break;
	}
	case ELS_SelectJob:
	{
		XMsg(L"[Login] ELS_SelectJob");
		/*GamePos stJobPos = g_CreateCharacter.GetJobPosInPage((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		ScreenTouch(stJobPos.x, stJobPos.y);*/
		XMsg(L"[Login] Select Character Job[%d]", g_SettingInfo.GetMajor()->dwCharacterJob);
		g_GameLogin.SelectCharacterJob((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		m_nStatus = ELS_RandomCustomize;
		
		SleepLogin(1000);

		break;
	}
	case ELS_RandomCustomize:
	{
		XMsg(L"[Login] ELS_RandomCustomize");
		g_CreateCharacter.MakeRandomCostume();
		m_nStatus = ELS_SelectGender;
		SleepLogin(1500);

		break;
	}
	case ELS_SelectGender:
	{
		XMsg(L"[Login] ELS_SelectGender");
		int nGenderIndex = 0;
		int nRand = rand();
		if (g_SettingInfo.GetMajor()->bCreateOnlyMale + g_SettingInfo.GetMajor()->bCreateOnlyFemale == 1)
		{
			if (g_SettingInfo.GetMajor()->bCreateOnlyMale)
				nGenderIndex = 0;
			else if (g_SettingInfo.GetMajor()->bCreateOnlyFemale)
				nGenderIndex = 1;
		}
		else
			nGenderIndex = nRand % (e_CharacterGender_Num - 1);
		if (nGenderIndex == 0)
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_MALE_GENDER_ONUP));
		else
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_FEMALE_GENDER_ONUP));
		m_nStatus = ELS_ConfirmCreate;
		SleepLogin(1000);
	}
	case ELS_ConfirmCreate:
	{
		XMsg(L"[Login] ELS_ConfirmCreate");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_CREATE_ON_UP));	// Namespace: NGameProcess.NLobby.NHandler.NControl.NCharacterCreate,  public class CustomizeConfirm : IHandler
#if 0
		E_RaceType nRaceType = g_CreateCharacter.GetRaceType((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		DEBUG_PRINT(nRaceType);
		g_CreateCharacter.ConfirmCreateCharacter(nRaceType);
#endif
		SleepLogin(40000);
		m_nStatus = ELS_RequestName;

		break;
	}
	case ELS_RequestName:
	{
		XMsg(L"[Login] ELS_RequestName");
		g_ComUIManager.SendEventPacketToUI(e_SO_UI_RequestName);
		SleepLogin(5000);
		break;
	}
	/*case ELS_Create_Character:
	{
		XMsg(L"[Login] ELS_Create_Character(%d)", g_SettingInfo.GetMajor()->dwCharacterJob);
		g_CreateCharacter.CreateCharacter((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob, m_szNewCharName);
		SleepLogin(3000);
		m_nStatus = ELS_Select_Character;
		break;
	}*/
	case ELS_InputCharacName:
	{
		XMsg(L"[Login] Input character name");
		g_GameLogin.SetCharacterName(m_szNewCharName);
		SleepLogin(3000);
		m_nStatus = ELS_NickNameConfirm;
		break;
	}
	case ELS_NickNameConfirm:
	{
		XMsg(L"[Login] Confirm Create character");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_NICKNAME_CONFIRM_ONUP));	// Namespace: NGameProcess.NLobby.NHandler.NControl.NCharacterCreate,  public class NickNameConfirm : IHandler
#if 0
		E_RaceType nRaceType = g_CreateCharacter.GetRaceType((E_JobType)g_SettingInfo.GetMajor()->dwCharacterJob);
		g_CreateCharacter.CreateCharacterAfterNickName(nRaceType);
#endif
		m_bJustSelectServer = TRUE;
		m_nStatus = ELS_Select_Character;
		m_bReachFromCreateLogic = TRUE;
		SleepLogin(5000);
		break;
	}
	case ELS_Finish:
	{
		g_ComUIManager.SendEventPacketToUI(e_SO_UI_Login);
		g_AutoEngine.SetGameSettingChecked(FALSE);
		g_AutoSkill.StartSkillSetProc();
		g_bLoginedToGame = TRUE;
		if (g_EpisodeDungeon.IsInDungeon())
		{
			XMsg(L"[Login] Exit in Episode dungeon");
			g_EpisodeDungeon.ExitDungeon();
			SleepLogin(3000);
		}
		XMsg(L"[Login] Main auto Engine operate");
		break;
	}
	default:
		break;
	}

	return bRet;
}

void CAutoLogin::SetNewCharacterName(WCHAR* szCharName)
{
	memset(m_szNewCharName, 0, sizeof(m_szNewCharName));
	wcscpy(m_szNewCharName, szCharName);
	m_nStatus = ELS_InputCharacName;
}

void CAutoLogin::ReturnLobby()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNNC_RETURN_LOBBY));
}

void CAutoLogin::SetCharacSelectSatus(BOOL bAutoHuntExhausted/*=FALSE*/)
{
	XMsg(L"===========Go to select character=======");
	//StartAutoPlay(FALSE);
	//ReturnLobby();
	//CAutoLogin::SleepLogin(5000);
	m_nStatus = ELS_Select_Character;
	m_bSwitchCharacter = TRUE;
}

void CAutoLogin::SleepLogin(DWORD dwMicroDelay)
{
	if (GetTickCount64() + dwMicroDelay > m_dwDelayTime)
		m_dwDelayTime = GetTickCount64() + dwMicroDelay;
}