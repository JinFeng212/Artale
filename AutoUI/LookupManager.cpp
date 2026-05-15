#include "stdafx.h"
#include "LookupManager.h"
#include "../common/winhttp/WinHttpClient.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define LD_ADD_CHARACTER_NAME_URL		_T("http://jiankong.applinzi.com/namecheckin/data_submit.php?user_id=%s&pc_id=%s&window_id=%d&server=%s&name=%s&gold=%llu&mini_ticket=%d&pw=Ai3MnnS85Ns")
#define LD_REFRESH_CHARACTER_NAME_URL	_T("http://jiankong.applinzi.com/namecheckin/mps_s_all.php?server=%s&pw=Ai3MnnS85Ns")
#define LD_CHECK_CHARACTER_NAME_URL		_T("http://jiankong.applinzi.com/namecheckin/mps_s.php?server=%s&name=%s&pw=Ai3MnnS85Ns")

CLookupManager::CLookupManager()
{
	memset(m_aryUserCount, 0, sizeof(m_aryUserCount));
	memset(m_aryUserInfo, 0, sizeof(m_aryUserInfo));
	memset(m_szUserId, 0, sizeof(m_szUserId));
	memset(m_szPcId, 0, sizeof(m_szPcId));
}


CLookupManager::~CLookupManager()
{
}

void CLookupManager::SetServerInfo(WCHAR* szUserId, WCHAR* szPcId)
{
	wcscpy(m_szUserId, szUserId);
	wcscpy(m_szPcId, szPcId);
}

void CLookupManager::RefreshLookupInfo()
{
	wstring szUrl = L"";
	wstring szResponseHeader = L"";
	wstring szResponse = L"";

	CString strUrl;

	memset(m_aryUserCount, 0, sizeof(m_aryUserCount));
	memset(m_aryUserInfo, 0, sizeof(m_aryUserInfo));
	int nStartPos = 0, nEndPos = 0;

	for (int i = 0; i < MAX_SERVER_COUNT; i++)
	{
		strUrl.Format(LD_REFRESH_CHARACTER_NAME_URL, g_aryServerString[2][i]);
		szUrl = strUrl;
		WinHttpClient httpClient(szUrl);

		httpClient.SetRequireValidSslCertificates(FALSE);

		if (httpClient.SendHttpRequest())
		{
			szResponseHeader = httpClient.GetResponseHeader();
			szResponse = httpClient.GetResponseContent();

			int nUserCount = 0;
			WCHAR* szContext = NULL;
			WCHAR* szContent = (WCHAR*)szResponse.c_str();
			WCHAR* szName = wcstok_s(szContent, L",", &szContext);
			while (szName != NULL)
			{
				wcscpy_s(m_aryUserInfo[i][nUserCount].szUserName, MEDIUM_STRING_LEN, szName);
				szName = wcstok_s(NULL, L",", &szContext);
				nUserCount++;
			}
			m_aryUserCount[i] = nUserCount;
		}
	}
}

BOOL CLookupManager::IsExistUser(int nServer, WCHAR* szUserName)
{
	BOOL bExist = FALSE;

	for (int i = 0; i < m_aryUserCount[nServer]; i++)
	{
		if (wcscmp(m_aryUserInfo[nServer][i].szUserName, szUserName) == 0)
		{
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

BOOL CLookupManager::IsExistUser(int nServer, LookupUserInfo* pUserInfo)
{
	BOOL bExist = FALSE;

	pUserInfo->dwResult = 0;
	for (int i = 0; i < m_aryUserCount[nServer]; i++)
	{
		if (wcscmp(m_aryUserInfo[nServer][i].szUserName, pUserInfo->szUserName) == 0)
		{
			pUserInfo->dwResult = 1;
			bExist = TRUE;
			break;
		}
	}

	return bExist;
}

void CLookupManager::RequestAddCharName(int nEmulNo, int nServer, WCHAR* szCharName, QWORD dwGameMoney, DWORD dwMiniTicket)
{
	wstring szUrl = L"";
	wstring szResponseHeader = L"";
	wstring szResponse = L"";

	CString strUrl;

	strUrl.Format(LD_ADD_CHARACTER_NAME_URL, 
		m_szUserId,
		m_szPcId,
		nEmulNo + 1,
		g_aryServerString[2][nServer],
		szCharName,
		dwGameMoney,
		dwMiniTicket);

	szUrl = strUrl;
	WinHttpClient httpClient(szUrl);

	httpClient.SetRequireValidSslCertificates(FALSE);

	if (httpClient.SendHttpRequest())
	{
		szResponseHeader = httpClient.GetResponseHeader();
		szResponse = httpClient.GetResponseContent();
	}
}
