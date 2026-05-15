#pragma once

#include <vector>
#include "AutoUIDlg.h"

using namespace std;

class CAutoManager
{
public:
	CAutoManager();
	~CAutoManager();

public:
	void SetMaplePCInstallPath(CString strPath);
	CString GetMaplePCInstallPath();

	BOOL CheckAdbProcessError(BOOL bTerminateAll = FALSE);
	BOOL IsAdbConnected(int nGameNo);

	CString GetLeidianDeivceName(int nGameNo);
	HWND GetEmualterWindow(int nGameNo, BOOL bPrint = FALSE);

	BOOL QuitGame(int nGameNo);

	CString GetMapleStoryMVersion(int nGameNo);
	BOOL CheckGameVersionValid(int nGameNo);
	BOOL ChangeRegion(int nGameNo);

	BOOL AddClientInfo(CLIENT_INFO* pNewClientInfo);
	BOOL DeleteClientInfo(CLIENT_INFO* pDelClientInfo);
	BOOL DeleteClientInfo(int nGameNo);
	int GetClientCount();
	virtual inline CLIENT_INFO* GetClientInfo(int nGameNo);
	BOOL ResetClient(int nGameNo, BOOL bRunTime);
	void TerminateAllGameClient();
	BOOL CleanClientInfo();

	void SetSocket(int nGameNo, DWORD dwSocket, DWORD dwProcessID);
	DWORD GetSocket(int nGameNo);
	int CloseSocket(DWORD dwSocket);

	void SetPing(int nGameNo, QWORD dwExp, DWORD dwXPos, DWORD dwYPos, DWORD bIsBlocked, DWORD dwHuntStatus);
	DWORD GetPingTime(int nGameNo);
	DWORD GetExpNoChangeDetectTime(int nGameNo);
	DWORD GetMesoNoChangeDetectTime(int nGameNo);
	void SetMesoNoChangeDetectedTime(int nGameNo, DWORD dwTick);

	void InitItemInfo(int nGameNo);
	void AddItemInfo(int nGameNo, WCHAR* szItemName, DWORD dwItemCount);
	void DeleteItemInfo(int nGameNo, int nItemIndex);
	DWORD GetItemCount(int nGameNo);
	PItemInfo GetItemInfo(int nGameNo, DWORD nItemIndex);

	void InitSkillInfo(int nGameNo);
	void AddSkillInfo(int nGameNo, WCHAR* szSkillType, WCHAR* szSkillName);
	void DeleteSkillInfo(int nGameNo, int nSkillIndex);
	DWORD GetSkillCount(int nGameNo);
	PSkillInfo GetSkillInfo(int nGameNo, DWORD nSkillIndex);

	virtual inline BOOL IsAuthorized(int nGameNo);
	void SetAuthority(int nGameNo, BOOL bAuthority);
	void SetAuthorityTime(int nGameNo, DWORD dwTime);
	DWORD GetAuthorityTime(int nGameNo);

	void SetRunningTime(int nGameNo, DWORD dwRunTime);
	DWORD GetRunTime(int nGameNo);

	void SetLogined(int nGameNo, BOOL bLogined);
	virtual _declspec(noinline) BOOL IsLogined(int nGameNo);

	void SetAutoStart(int nGameNo, BOOL bAutoStart);
	BOOL IsAutoStart(int nGameNo);

	int GetAuthFailCount(int nGameNo);
	void IncreaseAuthFailCount(int nGameNo, int nCount = 1);
	void ResetAuthFailCount(int nGameNo);

	DWORD GetServer(int nGameNo);
	WCHAR* GetCurName(int nGameNo);
	QWORD GetGameMoney(int nGameNo);
	QWORD GetGoldLeaf(int nGameNo);
	QWORD GetCash(int nGameNo);
	DWORD GetMiniTicket(int nGameNo);
	BOOL IsSendCharInfo(int nGameNo);
	//void SetCharacterInfo(int nGameNo, DWORD dwServer, WCHAR* szName, QWORD dwGameMoney, QWORD dwGoldLeaf, QWORD dwCash, DWORD dwMiniTicket, DWORD dwCharLevel, DWORD dwParty, DWORD dwInvenCnt, QWORD dwGameRedMoney, DWORD dwBattlePoint, DWORD dwStarForce, DWORD dwJob, DWORD dwCurHuntState, QWORD qwCharacterNo, DWORD dwAdevnturePoint, DWORD dwCurChannel, DWORD bIsStrangerExist);
	void SetCharacterInfo(PCharInfoPacket pCharacterInfo);
	void SetAuthWindowIdx(int nGameNo, DWORD dwWindowIdx);
	_declspec(noinline) DWORD GetAuthWindowIdx(int nGameNo);

	QWORD GetCurExp(int nGameNo);
	DWORD GetCurXPos(int nGameNo);
	DWORD GetCurYPos(int nGameNo);
	DWORD GetHuntStatus(int nGameNo);
	void SetHuntStatus(int nGameNo, QWORD dwExp, DWORD dwXPos, DWORD dwYPos, DWORD dwStatus);

	DWORD GetMiniCount(int nGameNo);
	void SetMiniCount(int nGameNo, DWORD dwCount);

	DWORD GetDailyCount(int nGameNo);
	void SetDailyCount(int nGameNo, DWORD dwCount);

	DWORD GetEliteCount(int nGameNo);
	void SetEliteCount(int nGameNo, DWORD dwCount);

	DWORD GetMonsterCount(int nGameNo);
	void SetMonsterCount(int nGameNo, DWORD dwCount);

	DWORD GetMulungCount(int nGameNo);
	void SetMulungCount(int nGameNo, DWORD dwCount);

	DWORD GetPirateCount(int nGameNo);
	void SetPirateCount(int nGameNo, DWORD dwCount);

	DWORD GetPyramidCount(int nGameNo);
	void SetPyramidCount(int nGameNo, DWORD dwCount);

	DWORD GetEvolvingCount(int nGameNo);
	DWORD GetCookingCount(int nGameNo);
	void SetEvolvingCount(int nGameNo, DWORD dwCount);

	void SetCookingCount(int nGameNo, DWORD dwCount);
	DWORD GetMTowerCount(int nGameNo);
	void SetMTowerCount(int nGameNo, DWORD dwCount);
	DWORD GetTreasureBuyed(int nGameNo);
	void SetTreasureBuyed(int nGameNo, DWORD dwBuyed);
	DWORD GetEpisodeCleared(int nGameNo);
	void SetEpisodeCleared(int nGameNo, DWORD dwCleared);
	DWORD GetGuildDungeonClreared(int nGameNo);
	void SetGuildDungeonClreared(int nGameNo, DWORD dwCleared);
	DWORD GetExpeditionDungeonCleared(int nGameNo);
	void SetExpeditionDungeonCleared(int nGameNo, DWORD dwCleared);
	DWORD GetDimensionCount(int nGameNo);
	void SetDimensionCount(int nGameNo, DWORD dwCleared);
	DWORD GetDisassembleFinished(int nGameNo);
	void SetDisassembleFinished(int nGameNo, DWORD dwCleared);
	BOOL IsDownloading(int nGameNo);
	void SetDownloading(int nGameNo, BOOL bDownload);


	void AddAppLog(const TCHAR* szFormat, ...);
	void RecordSkillSetCharacName(WCHAR* szCharName);
	BOOL IsSkillSetCharacName(WCHAR* szName);

	void SetFixedPartyEnabled(int nGameNo, BOOL bFixedParty);
	BOOL GetFixedPartyEnabled(int nGameNo);

	DWORD GetExeCheckSum(BYTE* pbResult);
	DWORD GetAuthModuleCheckSum(BYTE* pbResult);
	DWORD GetAuthFileCheckSum(BYTE *pbyResult);
	DWORD GetExeFileCheckSum(BYTE *pbyResult);
	int GetFirstAuthorizedEmul(int nCurEmulNo = -1);

	void SetTouchScreenShowed(int nGameNo, BOOL bShowed);

	BOOL TerminateProcessByName(CString strExeName, BOOL bOnlyCheck = FALSE);
	void AutoSortEmulWindow(int nGameNo = -1);
	BOOL IsGameAccountBlocked(int nGameNo);
	BOOL IsAliveClient(int nGameNo);
	BOOL IsAccountCookieExist(int nGameNo);
	BOOL IsAccountCookieExist(WCHAR* wszAccount);
	void DeleteAccountCookie(int nGameNo);
	int GetAliveClientCount();

private:
	E_EmulatorType			m_nEmulatorType;
	vector<CLIENT_INFO*>	m_aryClientInfo;
	CString					m_strEmulatorPath;
};

