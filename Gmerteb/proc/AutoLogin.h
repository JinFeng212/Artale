#pragma once

#include "../../common/define.h"

enum E_LOGIN_STATUS
{
	ELS_None,
	ELS_Decide,
	ELS_Download,
	ELS_PreDownload,
	ELS_Touch_Screen,
	ELS_Select_Server,
	ELS_Decide_Character,
	ELS_Select_Character,
	ELS_Start_Game,
	ELS_GotoCreate,
	ELS_SelectRace,
	ELS_SelectJob,
	ELS_RandomCustomize,
	ELS_SelectGender,
	ELS_SendRecaptcha,
	ELS_RequestName,
	ELS_ConfirmCreate,
	ELS_Create_Character,
	ELS_InputCharacName,
	ELS_NickNameConfirm,
	ELS_ExistNickname,
	ELS_CloseRace,

	ELS_SwipeRaceList,
	ELS_PageNext,

	ELS_Finish
};

class CAutoLogin
{
public:
	CAutoLogin();
	~CAutoLogin();

public:
	void InitStatus();
	void InitNewCharacter();
	void StartLogin();
	BOOL OnProc();
	BOOL IsLoginFinished();
	void SetNewCharacterName(WCHAR* szCharName);
	void ReturnLobby();
	void SetCharacSelectSatus(BOOL bAutoHuntExhausted = FALSE);
	UINT_PTR GetEnterStartTime() { return m_dwEnterStartTime; }
	void SleepLogin(DWORD dwMicroDelay);
private:
	E_LOGIN_STATUS	m_nStatus;
	UINT_PTR			m_dwDelayTime;
	int				m_dwTouchCount;
	WCHAR		m_szNewCharName[MEDIUM_STRING_LEN];

	UINT_PTR			m_dwEnterStartTime;

	BOOL			m_bReachFromCreateLogic;
	BOOL			m_bSwitchCharacter;

	WCHAR				m_wszUnOverUserName[MAX_CHARAC_NAME_LEN];

	int				m_nCurPageIdx;
	int				m_nJobPageCount;
	int				m_nSwipeCount;

	BOOL			m_bJustSelectServer;
	int				m_nStartGameTryCount;
};

extern CAutoLogin g_AutoLogin;