#pragma once
class CLookupManager
{
public:
	CLookupManager();
	~CLookupManager();

public:
	void SetServerInfo(WCHAR* szUserId, WCHAR* szPcId);
	void RefreshLookupInfo();
	BOOL IsExistUser(int nServer, WCHAR* szUserName);
	BOOL IsExistUser(int nServer, LookupUserInfo* pUserInfo);
	void RequestAddCharName(int nEmulNo, int nServer, WCHAR* szCharName, QWORD dwGameMoney, DWORD dwMiniTicket);

public:
	LookupUserInfo	m_aryUserInfo[MAX_SERVER_COUNT][GD_MAX_LOOKUP_USER_COUNT];
	int				m_aryUserCount[MAX_SERVER_COUNT];
	WCHAR			m_szUserId[SHORT_STRING_LEN];
	WCHAR			m_szPcId[SHORT_STRING_LEN];
};

