#include"stdafx.h"
#include <stdlib.h>
#include "AutoChannel.h"
#include "SettingInfo.h"
#include "../core/GameMap.h"
#include "../AutoEngine.h"
#include "AutoWorldHunt.h"
#include "AutoParty.h"
#include "../core/Party.h"
#include "../core/general.h"
#include "../core/core.h"
#include "../ComUIManager.h"

#define LD_MIN_CHANNEL_CHANGE_TIME		2 * 60 * 1000

CAutoChannel g_AutoChannel;

CAutoChannel::CAutoChannel()
{
	InitStatus();
}

CAutoChannel::~CAutoChannel()
{
}

void CAutoChannel::InitStatus()
{
	m_nStatus = e_ChangeChannelStatus_None;
	m_dwChangeTime = GetTickCount64();
	m_dwMoveChannel = 0;
	m_dwLastChannelCheckTime = GetTickCount64();
}

int CAutoChannel::GetFirstUnbusyChannel()
{
	int nIndex = 0;
	int nMaxChannelCnt = g_GameMap.GetChannelCount();
	if (nMaxChannelCnt == 0) return nIndex;
	while (TRUE)
	{
		if (nIndex >= nMaxChannelCnt)
		{
			nIndex = 0;
			break;
		}
		if (g_GameMap.IsBusyChannel(nIndex) == FALSE)
			break;
		nIndex++;
	}
	return nIndex;
}

BOOL IsFixedPartyMode()
{
	DWORD dwPartyMode = g_SettingInfo.GetWorldHunt()->dwPartyHuntMode;
	return dwPartyMode == e_PartyHunt_Fixed || dwPartyMode == e_PartyHunt_EmulBtn || dwPartyMode == e_PartyHunt_Starforce;
}

BOOL IsSoloMode()
{
	return g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_NoHunt && g_bFixChannel;
}

BOOL CAutoChannel::IsInValidChannel(DWORD dwChannel)
{
	DWORD dwPartyMode = g_SettingInfo.GetWorldHunt()->dwPartyHuntMode;
	if (g_bFixChannel && g_nFirstFixedChannelNo != 0 && g_nSecondFixedChannelNo != 0)
	{
		m_dwMoveChannel = g_nFirstFixedChannelNo;
		return dwChannel == g_nFirstFixedChannelNo || dwChannel == g_nSecondFixedChannelNo;
	}
	else if (dwPartyMode == e_PartyHunt_Fixed || dwPartyMode == e_PartyHunt_EmulBtn || dwPartyMode == e_PartyHunt_Starforce)
	{
		m_dwMoveChannel = g_AutoParty.GetPartyLeaderChannel();

		if (m_dwMoveChannel != 0)
		{
			return dwChannel == m_dwMoveChannel;
		}
		else
			return TRUE;
	}
	else
	{
		return TRUE;
	}
	return TRUE;
}

BOOL CAutoChannel::IsChangingChannel()
{
	return m_nStatus != e_ChangeChannelStatus_None;
}

void CAutoChannel::InitChannelCheckTime()
{
	m_dwLastChannelCheckTime = GetTickCount64();
}

BOOL CAutoChannel::OnFixProc()
{
	BOOL bRet = Proc_Return;
	static UINT_PTR dwMoveTryTime = 0;
	static int s_nContinuosTryCount = 0;

	switch (m_nStatus)
	{
	case e_ChangeChannelStatus_None:
	{
		if (g_GameMap.IsOpenWorldMap() == FALSE)
		{
			DWORD dwCurChannel = g_GameMap.GetCurChannel();
			XMsg(L"[Fix Channel] Move one channel. Current Channel = %d, %d,%d,%d", dwCurChannel, g_bFixChannel, g_nFirstFixedChannelNo, g_nSecondFixedChannelNo);
			if (!IsInValidChannel(dwCurChannel) &&
				(m_dwLastChannelCheckTime > 0 && GetTickCount64() - m_dwLastChannelCheckTime > 30 * 1000))
			{
				XMsg(L"[Fix Channel] Current Channel is different with setting value. Setting Channel [%d], Current Channel [%d] (%d,%d)", m_dwMoveChannel, dwCurChannel, g_nFirstFixedChannelNo, g_nSecondFixedChannelNo);
				if (m_dwMoveChannel > 0)
				{
					m_nStatus = e_ChangeChannelStatus_Open;
					break;
				}
			}

			if(IsInValidChannel(dwCurChannel))
				s_nContinuosTryCount = 0;
		}

		return Proc_Continue;
	}
	case e_ChangeChannelStatus_Open:
	{
		XMsg(L"[Fix Channel] Open select channel window Proc");
		if (g_GameMap.IsOpenSelectChannel() == FALSE)
		{
			XMsg(L"[Fix Channel] Open select channel window.");
			g_GameMap.OpenSelectChannel();
			CAutoEngine::SleepEngine(2000);
			break;
		}
		m_nStatus = e_ChangeChannelStatus_GetList;
		break;
	}
	case e_ChangeChannelStatus_GetList:
	{
		int dwCount = (int)g_GameMap.GetChannelList(TRUE);
		
		XMsg(L"[Fix Channel] Collect channel list information. count [%d]", dwCount);

		if (dwCount > 0)
		{
			XMsg(L"[Fix Channel] Go to change channel");
			m_nStatus = e_ChangeChannelStatus_Change;
			dwMoveTryTime = GetTickCount64();
			CAutoEngine::SleepEngine(300);
		}
		else
		{
			XMsg(L"[Fix Channel] Failed to get channel list");
			m_nStatus = e_ChangeChannelStatus_Open;
		}
		break;
	}
	case e_ChangeChannelStatus_Change:
	{
		if (g_GameMap.IsOpenSelectChannel() == FALSE)
		{
			XMsg(L"[Fix Channel] Channel select popup closed");
			m_nStatus = e_ChangeChannelStatus_None;
			break;
		}

		if (GetTickCount64() - dwMoveTryTime > 15 * 1000)
		{
			XMsg(L"[Fix Channel] Close channel select popup");
			if(g_GameMap.IsOpenSelectChannel())
				g_GameMap.CloseSelectChannel();
			if (s_nContinuosTryCount >= 4)
			{
				_SendLog(L"頻道移動失敗，重啟遊戲");
				KillMe();
			}
			break;
		}

		int nChannelIndex = g_GameMap.FindChannelIndex(m_dwMoveChannel);
		XMsg(L"[Fix Channel] Channel to move(%d->%d)", m_dwMoveChannel, nChannelIndex);
		if (nChannelIndex >= 0)
		{
			XMsg(L"[Fix Channel] Channel Index = %d", nChannelIndex);
			if (g_GameMap.IsBusyChannel(nChannelIndex))
			{
				XMsg(L"[Fix Channel] Busy channel <%d> => Idx: <%d>", m_dwMoveChannel, nChannelIndex);
				m_nStatus = e_ChangeChannelStatus_Change2;
			}
			else
			{
				if (g_Party.IsInParty())
				{
					XMsg(L"[Fix Channel] Character is in party before move channel, leave first");
					_SendLog(L"退出隊伍(1)");
					g_Party.LeaveParty();
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					XMsg(L"[Fix Channel] Try move channel %d(%d)", m_dwMoveChannel, nChannelIndex);
					g_GameMap.MoveChannel(nChannelIndex);
					s_nContinuosTryCount++;
					m_dwLastChannelCheckTime = GetTickCount64();
					CAutoEngine::SleepEngine(g_dwChangeChannelDelayTime * 1000);
				}
			}
		}
		else
		{
			XMsg(L"[Fix Channel] Unable to move channel, Move to change to second channel(%d)", g_nSecondFixedChannelNo);
			m_dwLastChannelCheckTime = 0;
			m_nStatus = e_ChangeChannelStatus_Change2;
		}
		break;
	}
	case e_ChangeChannelStatus_Change2:
	{
		int nChannelIndex = g_GameMap.FindChannelIndex(g_nSecondFixedChannelNo);
		XMsg(L"[Fix Channel] Second Channel index(%d->%d)", g_nSecondFixedChannelNo, nChannelIndex);
		if (nChannelIndex > -1)
		{
			XMsg(L"[Fix Channel] <2> Channel Index = %d", nChannelIndex);
			if (g_GameMap.IsBusyChannel(nChannelIndex))
			{
				XMsg(L"[Fix Channel] <2> Busy channel <%d> => Idx: <%d>", g_nSecondFixedChannelNo, nChannelIndex);
				m_nStatus = e_ChangeChannelStatus_Close;
			}
			else
			{
				if (g_Party.IsInParty())
				{
					XMsg(L"[Fix Channel] Character is in party before move channel, leave first");
					_SendLog(L"退出隊伍(2)");
					g_Party.LeaveParty();
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					g_GameMap.MoveChannel(nChannelIndex);
					m_dwLastChannelCheckTime = GetTickCount64();
					CAutoEngine::SleepEngine(g_dwChangeChannelDelayTime * 1000);
					m_nStatus = e_ChangeChannelStatus_None;
				}
			}
		}
		else
		{
			XMsg(L"[Fix Channel] Unable to move channel close");
			m_dwLastChannelCheckTime = 0;
			m_nStatus = e_ChangeChannelStatus_Close;
		}

		break;
	}
	/*case e_ChangeChannelStatus_Change3:
	{
		int nChannelIndex = 0;
		nChannelIndex = g_GameMap.FindChannelIndex(g_SettingInfo.GetMajor()->dwChannel3);
		if (nChannelIndex > 0)
		{
			XMsg(L"[Fix Channel] <3> Channel Index = %d", nChannelIndex);
			if (g_GameMap.IsBusyChannel(nChannelIndex))
			{
				XMsg(L"[Fix Channel] <3> Busy channel <%d> => Idx: <%d>", g_SettingInfo.GetMajor()->dwChannel3, nChannelIndex);
				m_dwLastChannelCheckTime = GetTickCount64();
				m_nStatus = e_ChangeChannelStatus_None;
			}
			else
			{
				if (g_Party.IsInParty())
				{
					XMsg(L"[Fix Channel] Character is in party before move channel, leave first");
					g_Party.LeaveParty();
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					g_GameMap.MoveChannel(nChannelIndex);
					m_dwLastChannelCheckTime = 0;
					CAutoEngine::SleepEngine(g_dwChangeChannelDelayTime * 1000);
					m_nStatus = e_ChangeChannelStatus_None;
				}
			}
		}
		else
		{
			m_dwLastChannelCheckTime = GetTickCount64();
			m_nStatus = e_ChangeChannelStatus_None;
		}
		bRet = Proc_Return;
		break;
	}*/
	case e_ChangeChannelStatus_Close:
	{
		XMsg(L"[Fix Channel] Close select channel window. Exception proc.");
		if (g_GameMap.IsOpenSelectChannel() == TRUE)
		{
			g_GameMap.CloseSelectChannel();
			CAutoEngine::SleepEngine(1000);
			break;
		}
		m_nStatus = e_ChangeChannelStatus_None;
		break;
	}
	default:
		break;
	}
	
	return bRet;
}

BOOL CAutoChannel::OnAutoProc()
{
	BOOL bRet = Proc_Continue;

	switch (m_nStatus)
	{
	case e_ChangeChannelStatus_None:
	{
		BOOL bChange = FALSE;
		if (/*g_SettingInfo.GetMajor()->bAutoChangeChannel == 1 || */g_bForceChangeChannel == TRUE)
		{
			m_dwMoveChannel = 0;
			// XMsg(L"[Auto Channel] Auto change channel. change interval = %d", g_SettingInfo.GetMajor()->nRemainDateVal);
			/*DWORD dwInterval = g_SettingInfo.GetMajor()->nRemainDateVal * 1000 * 60;
			if (dwInterval < LD_MIN_CHANNEL_CHANGE_TIME)
				dwInterval = LD_MIN_CHANNEL_CHANGE_TIME;*/

			UINT_PTR dwInterval = 0;
			if (g_bForceChangeChannel == TRUE)
			{
				dwInterval = 0;
				g_bForceChangeChannel = FALSE;
			}

			UINT_PTR dwCurTime = GetTickCount64();
			if (dwCurTime - m_dwChangeTime > dwInterval)
			{
				XMsg(L"[Auto Channel] This is a changing channel time.");
				m_nStatus = e_ChangeChannelStatus_Open;
				m_dwChangeTime = dwCurTime;
				bChange = TRUE;
				bRet = Proc_Return;
			}
		}

		if (bChange == FALSE && g_GameMap.IsOpenSelectChannel() == TRUE)
		{
			XMsg(L"[Auto Channel] Unknown error. Open select channel window.");
			m_nStatus = e_ChangeChannelStatus_Close;
			bRet = Proc_Return;
		}
		break;
	}
	case e_ChangeChannelStatus_Open:
	{
		XMsg(L"[Auto Channel] Open select channel window.");
		if (g_GameMap.IsOpenSelectChannel() == FALSE)
		{
			g_GameMap.OpenSelectChannel();
			CAutoEngine::SleepEngine(1000);
		}
		m_nStatus = e_ChangeChannelStatus_GetList;
		bRet = Proc_Return;
		break;
	}
	case e_ChangeChannelStatus_GetList:
	{
		XMsg(L"[Auto Channel] Collect current channel list information.");
		if (g_GameMap.IsOpenSelectChannel() == TRUE)
		{
			int dwCount = (int)g_GameMap.GetChannelList(FALSE);
			XMsg(L"[Auto Channel] Sellectable channel count [%d]", dwCount);
			m_nStatus = e_ChangeChannelStatus_Change;
			CAutoEngine::SleepEngine(300);
		}
		else
		{
			m_nStatus = e_ChangeChannelStatus_Open;
		} 
		bRet = Proc_Return;
		break;
	}
	case e_ChangeChannelStatus_Change:
	{
		XMsg(L"[Auto Channel] Change channel");
		g_GameMap.MoveNextChannel();
		CAutoEngine::SleepEngine(g_dwChangeChannelDelayTime * 1000);
		m_nStatus = e_ChangeChannelStatus_Close;
		bRet = Proc_Return;
		break;
	}
	case e_ChangeChannelStatus_Close:
	{
		XMsg(L"[Auto Channel] Close select channel window. Exception proc.");
		if (g_GameMap.IsOpenSelectChannel() == TRUE)
		{
			g_GameMap.CloseSelectChannel();
			CAutoEngine::SleepEngine(1000);
			bRet = Proc_Return;
		}
		m_nStatus = e_ChangeChannelStatus_None;
		g_AutoWorldHunt.SetNewChannel(TRUE);
		break;
	}
	default:
		break;
	}

	return bRet;
}

BOOL CAutoChannel::OnProc()
{
	BOOL bRet = Proc_Continue;

	if (g_nHuntStatus == e_HuntStatus_StarForce && g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Starforce)
		return bRet;

	if (g_nHuntStatus != e_HuntStatus_Decide && g_nHuntStatus != e_HuntStatus_Pirate && g_nHuntStatus != e_HuntStatus_Pyramid && g_nHuntStatus != e_HuntStatus_Elite)
	{
		if (g_nHuntStatus == e_HuntStatus_Quest)
		{
			bRet = OnAutoProc();
		}
		else if ((g_nHuntStatus == e_HuntStatus_World || g_nHuntStatus == e_HuntStatus_StarForce) && g_SettingInfo.GetWorldHunt()->dwPartyHuntMode == e_PartyHunt_Random)
		{
			if (g_bFixChannel && g_nFirstFixedChannelNo != 0 && g_nSecondFixedChannelNo != 0)
				bRet = OnFixProc();
			else
				bRet = OnAutoProc();
		}
		else
		{
			if (g_nHuntStatus == e_HuntStatus_StarForce || g_nHuntStatus == e_HuntStatus_World)
			{
				if (IsInAnyDungeon() == FALSE)
				{
					bRet = OnFixProc();
				}
				else
					XMsg(L"[AutoChannel] Character is in dungeon");
			}
		}
	}
	return bRet;
}
