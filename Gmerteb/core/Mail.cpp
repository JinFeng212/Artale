#include "stdafx.h"
#include "Mail.h"
#include "general.h"
#include "core.h"

CMail g_Mail;

CMail::CMail()
{
}

CMail::~CMail()
{
}

UINT_PTR CMail::GetMailTree(E_Mail_Type nMailType)
{
	UINT_PTR dwMailTree = 0;
	UINT_PTR dwMailInfo = 0;

	if (nMailType == e_Mail_Type_User)
	{
		UINT_PTR dwUserInfo = GetEntityUserInfo();
		if (dwUserInfo)
			dwMailInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_USER_GET_MAIL), dwUserInfo); // User_get_Mail_m2431454960
	}
	else if (nMailType == e_Mail_Type_Account)
	{
		UINT_PTR dwAccountInfo = GetEntityAccount();
		if (dwAccountInfo)
			dwMailInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_ACCOUNT_GET_MAIL), dwAccountInfo); // Account_get_Mail_m3609223191
	}
		
	if (dwMailInfo)
	{
		dwMailTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_DATA_TREE), dwMailInfo);
	}

	return dwMailTree;
}

DWORD CMail::GetNewMailCount(E_Mail_Type nMailType)
{
	DWORD dwMailCount = 0;
	UINT_PTR dwMailTree = GetMailTree(nMailType);
	if (dwMailTree)
		dwMailCount = Dictionary_Get_Count(dwMailTree);
	
	return dwMailCount;
}

QWORD CMail::GetMailNo(UINT_PTR dwMailData)
{
	QWORD qwMailNo = 0;

	if (dwMailData)
	{
		qwMailNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_DATA_GET_MAILNO), dwMailData);
	}
	return qwMailNo;
}

UINT_PTR CMail::_Mail_KeyValuePair_2_Get_Value(UINT_PTR dwKey)
{
	// KeyValuePair_2_get_Value_m1421854688_gshared
	UINT_PTR dwValue = 0;
	if (dwKey)
	{
		/*FuncParam1 funcGetValue = (FuncParam1)Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_KEY_VALUE_PAIR_GET_VALUE);
		dwValue = funcGetValue(dwKey);*/
		dwValue = __QWORD(dwKey + 0x10);
	}
	return dwValue;
}

void CMail::_CQ_Accept_Send(QWORD qwMailNo, DWORD bIsAccountMail, DWORD bIsUserMail)
{
	int nType = 0;
	if (bIsAccountMail)
		nType = 0;
	else if(bIsUserMail)
		nType = 1;

	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_QA_ACCEPT_SEND), qwMailNo, nType);
}

BOOL CMail::AcceptMail(E_Mail_Type nType)
{
	UINT_PTR dwDictElement = 0;
	UINT_PTR dwTree = GetMailTree(nType);
	int nCount = GetNewMailCount(nType);
	DEBUG_PRINT(nCount);
	if (dwTree)
	{
		//Func_Int64Ret_Param1 fnGetAccountMailCharNo = (Func_Int64Ret_Param1)Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_DATA_GET_ACCOUNT_MAIL_CHAR_NO);

		int nMailCount = Dictionary_Get_Count(dwTree);
		for (int i = 0; i < nMailCount; i++)
		{
			UINT_PTR qwMailNo = Dictionary_Get_ItemKey(dwTree, i);
			//XMsg(L"Mail No[%llX][%X][%X]", qwMailNo, (HIDWORD)qwMailNo, (LODWORD)(qwMailNo));
			if (qwMailNo && (DWORD)qwMailNo > 0 && (qwMailNo << 16) > 0)
			{
				/*DWORD dwType = 0;
				if (nType == e_Mail_Type_User)
				{
					dwType = 0;
					if (fnGetAccountMailCharNo(dwMailData) != 0)
						dwType = 1;
				}
				else
				{
					dwType = 1;
				}*/
				DWORD bIsUserMail = FALSE;
				//bIsUserMail = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAIL_DATA_GET_ISUSERMAIL), dwMailData);

				XMsg(L"[Mail] Mail No [%llX], MailType: [%d]", qwMailNo, nType);
				if(nType == e_Mail_Type_Account)
					_CQ_Accept_Send(qwMailNo, 1, 0);
				else
					_CQ_Accept_Send(qwMailNo, 0, 1);
				return Proc_Return;
			}
		}
	}

	return Proc_Continue;
}

BOOL CMail::IsNewMailExist()
{
	BOOL bExist = FALSE;

	UINT_PTR dwBaseSlot = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MENU_GET_BASESLOT), OFFSET_MENUTYPE_TOPMAIL, 0);
	if (dwBaseSlot)
	{
		UINT_PTR dwNewMark = __QWORD(dwBaseSlot + OFFSET_MENU_NEWMARK);
		if(dwNewMark)
			bExist = GetGameObjectActiveSelf(dwNewMark);
	}

	return bExist;
}

void CMail::OpenMailBox()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MAILBOX));
}

UINT_PTR CMail::GetMailBox()
{
	return __Field(ADDR_FUNC_FIELD_GET_MAILBOX);
}

UINT_PTR CMail::GetMailBoxCtrl()
{
	UINT_PTR qwCtrl;
	UINT_PTR qwMailBox = GetMailBox();
	if (qwMailBox)
		qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MAILBOX_CTRL), qwMailBox);
	return qwCtrl;
}

void CMail::ChangeMailTab(E_Mail_Type nType)
{
	UINT_PTR qwCtrl = GetMailBoxCtrl();
	if (qwCtrl)
	{
		UINT_PTR qwButtons = __QWORD(qwCtrl + OFFSET_MAILBOX_BTNS);
		DEBUG_PRINT(qwButtons);
		if (qwButtons)
		{
			UINT_PTR* pTabs = (UINT_PTR*)(qwButtons + 0x20);
			if (pTabs)
			{
				UINT_PTR qwBtn = pTabs[nType];
				if (qwBtn)
					CUIButtonTouch(qwBtn);
			}
		}
	}
#if 0
	UINT_PTR dwTemp[16] = { 0, };
	__DWORD((UINT_PTR)dwTemp + 0x10) = nType;
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MAILBOX_CHANGE_TAB), (UINT_PTR)dwTemp);
#endif
}

void CMail::AcceptAllMail()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ACCEPT_ALL_MAIL));
}

void CMail::CloseMailBox()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MAIL_BOX));
}

BOOL CMail::IsOpenResultRecvPopup()
{
	return (CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_IS_OPEN_RESULT_RECV_POPUP)) & 0xFF) != 0;
}

void CMail::CloseMailResultRecvPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MAIL_RECV_RESULT_POPUP));
}