#pragma once
class CAutoManager
{
public:
	CAutoManager(void);
	~CAutoManager(void);

private:
	HANDLE		m_hAgentMainThread;
	HANDLE		m_hMouseClickThread;


	WNDPROC		m_orgGameMainProc;
	BOOL		m_bIsGameReady;
public:
	HANDLE		m_hMapleModule;
	DWORD		m_dwMaplePID;
	HWND		m_hGameMainWnd;
	HWND		m_hGameFrameWnd;

public:
	void		StartEngineAction();
	void		FinishHakunaAction();

	void		SetGameReady(BOOL bReady);
	BOOL		IsGameReady() { return m_bIsGameReady; };
	static void	AgentMainThread(void* pParam);
	static void	MouseClickThread(void* pParam);

	static LRESULT CALLBACK MapleNewWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	void OnThreadSafeFunction();
	void OnCommonRunCode();
};

extern CAutoManager g_AutoManager;
