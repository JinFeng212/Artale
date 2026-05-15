#pragma once
#include "../../common/define.h"

class CGameLogin
{
public:
	CGameLogin();
	~CGameLogin();

public:
	BOOL IsOpenTouchStart();
	BOOL IsOpenServerList();
	int GetServerGroupCount();
	BOOL IsOpenCharacterList();

	UINT_PTR GetServerJoinControl();
	BOOL LoginToGameByTouch();				
	void SelectGameServer(int nServerNo);	
	UINT_PTR GetPlayerPropertyInfo(UINT_PTR dwCharacterData);
	BOOL GetCharacNameFromData(UINT_PTR dwPlayerInfo, WCHAR* wszName);
	DWORD GetCharacterLevelFromData(UINT_PTR dwPlayerInfo);
	DWORD GetCharacterJobFromData(UINT_PTR dwPlayerInfo);
	UINT_PTR GetSelectedCharacData();
	UINT_PTR GetLobbyCharacControl();
	UINT_PTR GetCharacter2Ctrl();
	void SetCharacterName(WCHAR* wszName);
	UINT_PTR GetLobbyCharacterInfo(WCHAR* wszCharacName, UINT_PTR &dwCharacData);
	int GetCharacterSlotNo(WCHAR* wszName);
	UINT_PTR GetLobbyCharacterInfo(int nCharacter, UINT_PTR &dwCharacData);
	void SelectCharacterWithData(UINT_PTR dwPlayerInfo);
	int GetCurSeletedCharIdx();
	BOOL SelectLobbyCharacter(WCHAR* wszCharacName);
	BOOL SelectLobbyCharacter(int nCharacter);
	void StartMapleStoryGame();

	int GetCharacterSlotCount();

	void RefreshCharacterSlotCount(BOOL bPrint = FALSE);
	int GetCreatedSlotCount();
	int GetFirstEnterableCharacter();
	BOOL GetBurningCharacterExist();
	BOOL SelectCharacterJob(E_JobType nJobType);
	int GetCurPageIndex();
	int GetPageCount();
	void MovePageRight();
	void MovePageLeft();

	int GetCreatedSlotCnt() { return m_dwCreatedCharacSlotCnt; }
	PCharacterSlotInfo GetCharacterSlotInfo(int nIdx) { return &m_aryCharacterSlotInfo[nIdx]; }
private:
	int m_dwCreatedCharacSlotCnt;
	CharacterSlotInfo m_aryCharacterSlotInfo[MAX_CHARACTER_SLOT_COUNT];
};

extern CGameLogin g_GameLogin;