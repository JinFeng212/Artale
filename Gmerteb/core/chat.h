#pragma once
#include "../../common/define.h"

class CChat
{
public:
	CChat();
	~CChat();

public:
	UINT_PTR GetQuickChat();
	UINT_PTR GetChatData();
	E_ChatData_Type GetChatType(UINT_PTR dwChatData);
	BOOL GetChatName(UINT_PTR dwChatData, WCHAR* szName);

	BOOL ClickAccept(UINT_PTR dwQuickChat);
	BOOL ClickRefuse(UINT_PTR dwQuickChat);

	BOOL ClickAccept();
	BOOL ClickRefuse();

};

extern CChat g_Chat;