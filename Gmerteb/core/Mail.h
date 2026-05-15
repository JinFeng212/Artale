#pragma once
#include "../../common/define.h"

enum E_Mail_Type
{
	e_Mail_Type_User = 0,
	e_Mail_Type_Account = 1,
	e_Mail_Type_Share = 2,
};

class CMail
{
public:
	CMail();
	~CMail();

public:
	DWORD GetNewMailCount(E_Mail_Type nMailType);
	BOOL AcceptMail(E_Mail_Type nType);

	BOOL IsNewMailExist();
	void OpenMailBox();
	UINT_PTR GetMailBox();
	UINT_PTR GetMailBoxCtrl();
	void ChangeMailTab(E_Mail_Type nType);
	void AcceptAllMail();
	void CloseMailBox();
	BOOL IsOpenResultRecvPopup();
	void CloseMailResultRecvPopup();
	UINT_PTR GetMailTree(E_Mail_Type nMailType);
private:
	QWORD GetMailNo(UINT_PTR dwMailData);
	UINT_PTR _Mail_KeyValuePair_2_Get_Value(UINT_PTR dwKey);
	void _CQ_Accept_Send(QWORD qwMailNo, DWORD bIsAccountMail, DWORD nType);

};

extern CMail g_Mail;