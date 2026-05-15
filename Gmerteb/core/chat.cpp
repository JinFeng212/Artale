#include "stdafx.h"
#include "chat.h"
#include "../../common/addrpatch.h"
#include "core.h"
#include "gstring.h"
#include "general.h"

CChat g_Chat;

CChat::CChat()
{
}

CChat::~CChat()
{
}

UINT_PTR CChat::GetQuickChat()
{
	UINT_PTR dwQuickChat = 0;
	UINT_PTR dwNewChat = __Field(ADDR_FUNC_CHAT_FIELD_GET_NEW_CHAT);
	if (dwNewChat != 0)
	{
		UINT_PTR dwChatControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_NEW_CHAT_GET_CONTROL), dwNewChat);
		if (dwChatControl != 0 && GetGameCtrlActiveHierarchy(dwChatControl))
		{
			dwQuickChat = __QWORD(dwChatControl + OFFSET_CHAT_QUICK_CHAT);
		}
	}

	return dwQuickChat;
}

UINT_PTR CChat::GetChatData()
{
	UINT_PTR dwChatData = 0;
	UINT_PTR dwQuickChat = GetQuickChat();
	if (dwQuickChat != 0)
	{
		dwChatData = __QWORD(dwQuickChat + OFFSET_CHAT_DATA);
	}

	return dwChatData;
}

E_ChatData_Type CChat::GetChatType(UINT_PTR dwChatData)
{
	E_ChatData_Type nChatType = e_ChatDataType_None;
	if (dwChatData != 0)
		nChatType = (E_ChatData_Type)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_TYPE), dwChatData);

	return nChatType;
}

BOOL CChat::GetChatName(UINT_PTR dwChatData, WCHAR* szName)
{
	BOOL bRet = FALSE;

	if (dwChatData != 0)
	{
		UINT_PTR dwChatName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_NAME), dwChatData);
		if (dwChatName != 0)
		{
			GString strName;
			strName.SetBuffer(dwChatName);
			strName.GetString(szName);
			bRet = TRUE;
		}
	}
	return bRet;
}

BOOL CChat::ClickAccept(UINT_PTR dwQuickChat)
{
	BOOL bClick = FALSE;

	if (dwQuickChat != 0)
	{
		UINT_PTR dwBtnAccept = __QWORD(dwQuickChat + OFFSET_PARTY_JOIN_ACCEPT);
		if (dwBtnAccept != 0)
		{
			CUIButtonTouch(dwBtnAccept);
			bClick = TRUE;
		}
	}

	return bClick;
}

BOOL CChat::ClickAccept()
{
	BOOL bClick = FALSE;

	UINT_PTR dwChatData = GetChatData();

	if (dwChatData != 0)
	{
		UINT_PTR dwCharNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_CHAR_NO), dwChatData);
		if (dwCharNo != 0)
		{
			UINT_PTR dwPartyInvite = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_PARTY_INVITE), dwChatData);
			if (dwPartyInvite != 0)
			{
				UINT_PTR dwPartyFrame = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_INVITE_GET_PARTY_FRAME), dwPartyInvite);
				UINT_PTR dwInfraIndex = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_INVITE_GET_INFRA_INDEX), dwPartyInvite);

				CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_ACCEPT_SEND), 0, 1, dwCharNo, dwPartyFrame, dwInfraIndex);
			}
		}

		UINT_PTR dwChatDataKey = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_KEY), dwChatData);
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_REMOVE), dwChatDataKey);

		UINT_PTR dwQuickChat = g_Chat.GetQuickChat();
		if (dwQuickChat != 0)
		{
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_CHAT_SUB_QUICK_CHAT), dwQuickChat);
		}

		bClick = TRUE;
	}

	return bClick;
}

BOOL CChat::ClickRefuse()
{
	BOOL bClick = FALSE;

	UINT_PTR dwChatData = GetChatData();

	if (dwChatData != 0)
	{
		UINT_PTR dwCharNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_CHAR_NO), dwChatData);
		if (dwCharNo != 0)
		{
			UINT_PTR dwPartyInvite = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_PARTY_INVITE), dwChatData);
			if (dwPartyInvite != 0)
			{
				DWORD dwInfraIndex = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_INVITE_GET_INFRA_INDEX), dwPartyInvite);
				CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_REFUSAL_SEND), dwCharNo, dwInfraIndex);
			}
		}

		UINT_PTR dwChatDataKey = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_DATA_GET_KEY), dwChatData);
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHAT_REMOVE), dwChatDataKey);
		UINT_PTR dwQuickChat = g_Chat.GetQuickChat();
		if (dwQuickChat != 0)
		{
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_CHAT_SUB_QUICK_CHAT), dwQuickChat);
		}

		bClick = TRUE;
	}

	return bClick;
}

BOOL CChat::ClickRefuse(UINT_PTR dwQuickChat)
{
	BOOL bClick = FALSE;

	if (dwQuickChat != 0)
	{
		UINT_PTR dwBtnRefuse = __QWORD(dwQuickChat + OFFSET_PARTY_JOIN_REFUSE);
		if (dwBtnRefuse != 0)
		{
			//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUIBUTTON_UPPRESS), dwBtnRefuse, 1);
			CUIButtonTouch(dwBtnRefuse);
			bClick = TRUE;
		}
	}

	return bClick;
}

