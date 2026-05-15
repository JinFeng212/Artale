#pragma once
#include "../../common/define.h"

enum E_CHANGE_CHANNEL_STATUS
{
	e_ChangeChannelStatus_None,
	e_ChangeChannelStatus_Open,
	e_ChangeChannelStatus_GetList,
	e_ChangeChannelStatus_Change,
	e_ChangeChannelStatus_Change2,
	e_ChangeChannelStatus_Change3,
	e_ChangeChannelStatus_Close,
	e_ChangeChannelStatus_Num,
};

class CAutoChannel
{
public:
	CAutoChannel();
	~CAutoChannel();

public:
	void InitStatus();
	int GetFirstUnbusyChannel();
	BOOL IsInValidChannel(DWORD dwChannel);
	BOOL IsChangingChannel();
	void InitChannelCheckTime();
	BOOL OnFixProc();
	BOOL OnAutoProc();
	BOOL OnProc();

private:
	E_CHANGE_CHANNEL_STATUS m_nStatus;
	UINT_PTR		m_dwChangeTime;
	DWORD		m_dwMoveChannel;

	UINT_PTR		m_dwLastChannelCheckTime;
};

extern CAutoChannel g_AutoChannel;

