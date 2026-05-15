#pragma	once
#include "../common/define.h"

enum E_RefreshResult
{
	e_RefreshResult_Fail = 0,
	e_RefreshResult_Ignore,
	e_RefreshResult_Success,
	e_RefreshResult_Num,
};

class CAutoEngine
{
public:
	CAutoEngine();
	~CAutoEngine();

public:
	void Init();
	BOOL OnBusyRefreshProc(UINT_PTR dwCurTime);
	BOOL OnSlowRefreshProc(UINT_PTR dwCurTime);
	E_RefreshResult OnRefreshProc();
	BOOL OnWatchMpChangeProc();
	BOOL OnAutoEngineProc();
	BOOL OnAssistEngineProc();
	BOOL OnCloseSubPopupProc();
	BOOL OnBlackScreenProc();
	BOOL OnMacroPreventProc();
	BOOL OnReviveProc();
	BOOL OnTutorialProc();
	BOOL DecideHuntStatus();
	void EngineError(BOOL bExit);
	void CheckGameSetting();
	BOOL OnMainGameLogic();
	static void SleepEngine(UINT_PTR dwMicroDelay);
	BOOL GetCurrentMapLocation(WCHAR* wszMapName);
	//CString GetCurLocation();
	void SetGameSettingChecked(BOOL bChecked) { m_bCheckGameSetting = bChecked; }
	BOOL IsGameSettingChecked() { return m_bCheckGameSetting; }
public:
	BOOL m_bCheckGameSetting;
};

extern CAutoEngine g_AutoEngine;

extern UINT_PTR EngineDelayTime;
#define _SleepEngine CAutoEngine::SleepEngine