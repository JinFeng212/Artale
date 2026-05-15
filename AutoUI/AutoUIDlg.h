 
// AutoUIDlg.h : 헤더 파일
//

#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "notice.h"
#include "network/AClientSocket.h"
#include "../common/network/ManagerRequest.h"
#include "../common/config.h"

class CAutoManager;
class CSocketManager;
class CLookupManager;
class CSettingDlg;
class CVerifyRequest;
class CNameManager;

// CAutoUIDlg 대화 상자
class CAutoUIDlg : public CDialogEx
{
// 생성입니다.
public:
	CAutoUIDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_AUTOUI_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnAddClient();
	afx_msg void OnBnClickedBtnModifyClient();
	afx_msg void OnBnClickedBtnDeleteClient();
	afx_msg void OnBnClickedBtnUpClient();
	afx_msg void OnBnClickedBtnDownClient();
	LRESULT SaveUISettingNotice(WPARAM w, LPARAM l);
	afx_msg void OnBnClickedBtnSaveSetting();
	afx_msg void OnNMClickLstClientInfo(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLstClientInfo(NMHDR *pNMHDR, LRESULT *pResult);
	virtual afx_msg void OnBnClickedBtnRunGame();
	afx_msg void OnBnClickedBtnStartAll();
	afx_msg void OnBnClickedBtnStopAll();
	int LogoutException(int nEmulNo);
	afx_msg void OnBnClickedBtnExitGame();
	afx_msg void OnBnClickedBtnExitAll();
	afx_msg void OnBnClickedBtnClose();
	afx_msg void OnBnClickedRdoEmulatorMomo();
	afx_msg void OnBnClickedRdoEmulatorNox();
	afx_msg void OnCbnSelchangeCboLogFilter();
	afx_msg void OnBnClickedChkShowGameLog();
	afx_msg void OnBnClickedBtnClearLog();
	afx_msg void OnBnClickedBtnOpenSetting();
	afx_msg void OnBnClickedBtnBind();
	afx_msg void OnBnClickedBtnSelectEmulPath();
	afx_msg void OnRclickLstClientInfo(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEmulatorAutoStart();
	afx_msg void OnEmulaterChangeGoogldAdID();
	afx_msg void OnResetDailyData();
	afx_msg void OnOpenAccoungDlg();
	afx_msg void OnEmulatorAutoStop();
	afx_msg void OnEmulatorInstallGame();
	afx_msg LRESULT OnPartyGroupNoChanged(WPARAM wParam, LPARAM lParam);
	virtual afx_msg void OnEmulatorExportAccount();
	virtual afx_msg void OnMakeShareFolder();
	virtual afx_msg void OnRegionAmericaSelected();
	virtual afx_msg void OnRegionEuropeSelected();
	virtual afx_msg void OnRegionAsia1Selected();
	virtual afx_msg void OnRegionAsia2Selected();
	virtual afx_msg void OnServerSelected(UINT nID);
	virtual afx_msg void OnPartyNoHuntSelected();
	virtual afx_msg void OnSettingPartySelected();
	virtual afx_msg void OnRandomPartySelected();
	virtual afx_msg void OnEmulBtnPartySelected();
	virtual afx_msg void OnStarforcePartySelected();

	void ChangePartyMode(E_PartyHunt_Type nType);

	afx_msg void OnBnClickedBtnConfirmCaptcha();
	BOOL CloseErrorPopup();
	int GetTimeZoneHour(DWORD dwContinent, int nCurHour);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	BOOL IsAutoRegsiteredGameNo(int nGameNo);
	afx_msg void OnBnClickedChkUseManager();
	afx_msg void OnEnKillfocusEdtDelayTime();
	afx_msg void OnBnClickedBtnSelectAllItem();
	afx_msg void OnBnClickedChkGameConnectError();
	afx_msg void OnBnClickedChkGamePingError();

	LRESULT OnAcceptEmulator(WPARAM w, LPARAM l);
	LRESULT OnConnectEmulator(WPARAM w, LPARAM l);
	LRESULT OnReceiveEmulator(WPARAM w, LPARAM l);
	LRESULT OnDisconnectEmulator(WPARAM w, LPARAM l);

	LRESULT OnConnectManager(WPARAM w, LPARAM l);
	LRESULT OnReceiveManager(WPARAM w, LPARAM l);
	LRESULT OnDisconnectManager(WPARAM w, LPARAM l);

	LRESULT OnFinishBinding(WPARAM w, LPARAM l);
	LRESULT OnApplyAllSetting(WPARAM w, LPARAM l);
	LRESULT OnSettingFileChanged(WPARAM w, LPARAM l);
	static UINT ApplyAllSettingThread(LPARAM lParam);

	LRESULT OnVeryGoodEquip(WPARAM w, LPARAM l);

	DECLARE_MESSAGE_MAP()

public:
	void AddLog(int nGameNo, TCHAR* szMsg);
	void AddLogInfo(PLOG_INFO pLogInfo);
	void AddUILog(int nGameNo, const TCHAR* szFormat, ...);
	void InitBannedEmuls();
	void SetRunGame(BOOL bRunGame);
	CSettingDlg* GetSettingDlg();
	BOOL ReadClientSetting(int nGameNo, PAutoSetting pSetting);

	int GetFirstSellerClientNo(int nBaseIdx);
	void TerminateExitAllGameThread();
	static UINT ExitAllGameThread(void* pParam);
	virtual __declspec(noinline) void AddBannedEmul(int nEmulNo, BOOL bRecheck = FALSE);
	void RemoveBannedEmul(int nEmulNo);
	BOOL IsBannedEmul(int nEmulNo);
	CSocketManager* GetSocketManager();
	CAutoManager* GetAutoManager();
	EMULATOR_INFO* GetEmulatorInfo();
	ACCOUNT_INFO* GetAccountInfo(int nGameNo);
	PSETTING_INFO GetSettingInfo();
	void NavigateNoticePage();

	__declspec(noinline) BOOL init_config_buffer();
	BOOL StartAuto(int nGameNo, BOOL bAuto = FALSE);
	BOOL StopAuto(int nGameNo);
	void SendNewSetting(int nGameNo);
	virtual BOOL IsUniqueAccount(int nIdx);
	void RefreshBannedEmulInfo();
	void SetGameWindowSize();
	BOOL AuthenticateEmul(int nGameNo);
	BOOL CheckKeepEmulCondition(int nGameNo);
	BOOL IsAlternateTimeGameNo(int nGameNo);
	int GetRotateAccountIdx(int nGameNo);
	int GetExecutableEmulater();
	virtual _declspec(noinline) void ShowAccountCurStatus(int nEmulNo, CString strStatus);
	virtual BOOL DetectDoubtModule();
	int GetGameNoToBuy(QWORD qwItemNo);
	void NotifyRegistSellInfo(RegistSellPacket* pRegistSell);
	void GetMachineID(char* szMachineID);
	void LogoutAccount(int nSelIndex);
	void QuitAutoClient(int nSelIndex, BOOL bNoChangeCheck = FALSE, BOOL bNoLogout = FALSE);
	void SetUseClient(int nIdx, BOOL bUse);
	void LogoutAllUnclosedWnd(int nEmulNo);
	BOOL SendEngineAddress(int nEmulNo, CAClientSocket* hSocket);
	void SendSecondConfigBuffer(int nEmulNo, CAClientSocket* hSocket);
	void SendPartyMemberNameInfo(int nGameNo, WCHAR* wszLeaderName = NULL);
	void AddAuctionRegistLog(PAuctionRegistLogPacket pRegistPacket);
	void AddAuctionRegistLog(int nEmulNo, DWORD dwIsBuyer, DWORD dwRegistType, TCHAR* tszItemName, TCHAR* tszItemEnName, QWORD qwCost, int nGameNoToBuy = -1);
	void AddDebugTraceLogEx(int nGameNo, const TCHAR* szFormat, ...);
	void AddDebugTraceLog(int nEmulNo, int nOpcode, WCHAR* wszLog);
	BOOL IsEqualCardLoginExist(int nEmulNo);
	void ChangeEmulContinent(E_ContinentType nContinentType);
	void ChangeEmulServer(int nServerNo);
	void RefreshPartyState(int nGameNo, PAutoSetting pAutoSetting = NULL);
	void CheckDoubleParty();

	void CreateManagerToolSocket();
	void SetNewAuthServer();
	void StartRuningGame();
	BOOL SendGameInfo2Manager();
	void CloseMClientSocket();
	void GetMyExternealIPAddress(TCHAR* tszAccount);
	CNameManager* GetNameManager() { return m_pNameManager; }
	int	GetSecondConfigBufferLength() { return m_stSecondCofigPacket.nConfigLen; }
	void LoadUISetting();
	void SaveUISetting();
	void EnableRunGameButton(BOOL bEnable);
	DWORD IsExportRunMode() { return m_dwExportNPTokenMode; }
	static UINT LuanchLauncherThread(LPVOID pParam);
	BOOL CopyAccountInfo(WCHAR* wszAccountName, BOOL bSave);
	void DeleteWebCache();
	BOOL CopyAccountInfo(int nGameNo, BOOL bSave);
private:
	void InitControls();
	void InitVariable();
	void InitFiles();
	void ReleaseFiles();
	void ReleaseControl();
	virtual int GetRunableGame();
	BOOL GetMainHardIdentifier(char* szMachineID);
	BOOL GetMACAddress(char* szMachineID);
	void GetCpuSerialID(char* szCpuID);
	void GetComputerUIDHash();

	int SendHeartbeat(int nEmulNo, int dwAuthWndIdx, int& nVerifyRes, int& nCardRemainTime, int& nMaxClientNum);
	_declspec(noinline) virtual int CreateAuthWindow(int nEmulNo, int &nVerifyRes, int &dwCreatedAuthWndIdx, int &nCardRemainTime, int& nMaxClientNum);
	virtual int LogoutServer(int dwAuthWindowIdx, char* szAccount, char* szMachineID);
	virtual void HandleAuthenticateResult(int nEmulNo, int nErrorCode, int nVerifyRes, int dwRetAuthWndIdx, int nRemainTime, BOOL bCreateOnce, int nMaxClientNum = 0);
	BOOL BindSerialNo(int nEmulNo);
	
	BOOL IsUseRunClient(int nGameNo);
	BOOL CloseNexonErrorDialog();
	BOOL RunGameProc();
	void check_buffer_ok();
	BOOL MonitorProc();
	BOOL MakeMapleExecutable(int nGameNo);
	BOOL GetGamePath(WCHAR* wszGamePath);

	static UINT LoginNexonThread(LPARAM lParam);

	static UINT AutoThread(LPARAM lParam);
	void TerminateAutoThread();

	_declspec(noinline) virtual BOOL DetectThreatApplications();
	_declspec(noinline) static UINT AuthorityThread(LPARAM lParam);
	void TerminateAuthorityThread();

	void TerminateSaveAllThread();
	static UINT BindingThread(LPARAM lParam);
	void TerminateBindingThread();

	void TerminateRunningThread(int nGameNo);
	void TerminateAllGameThread();

	void RunCaptchaInBrowser();

	void DisplayCardInformation(int nEmulNo, int nRemainTime, int nMaxClientNum);
	void MoveWindowToCorner();

	BOOL CheckEmulatorHalt(int nEmulNo, DWORD* aryMemorySize);
	BOOL IsAutoEngineStarted() { return m_bStartAutoEngine; }
	static UINT GetIpAddressThread(LPVOID pParam);
	DWORD GetFullAutoRestartTime() { return m_dwPrevRestartAutoTime; }
	void SetFullAutoRestartTime() { m_dwPrevRestartAutoTime = GetTickCount(); }
private:
	CListCtrl		m_lstLog;
	CEasyListCtrl	m_lstClientInfo;
	CComboBox		m_cboLogFilter;
	CIPAddressCtrl	m_ctrlManagerIp;
	CIPAddressCtrl m_ctrlAddrNexonIP;
	CComboBox		m_cboFixPartySize;
	CNotice			m_webNotice;
	CSettingDlg*	m_pSettingDlg;

	CSocketManager*	m_pSocketManager;
	CAutoManager*	m_pAutoManager;

	SETTING_INFO	m_stSettingInfo;

	BOOL			m_bStartAutoEngine;

	LOG_INFO		m_aryLogInfo[MAX_LOG_COUNT];
	int				m_nLogCount;

	HANDLE			m_hAuthorityThread;
	HANDLE			m_hApplyAllSettingThread;
	HANDLE			m_hAutoThread;
	int				m_nCurRunGameNo;
	int				m_nCurAccountSubNo;
	DWORD			m_dwLastNexonTryTick;


	char			m_szMachineId[MAX_CARD_LEN + 1];
	HANDLE			m_hBindThread;
	HANDLE			m_hExitAllGameThread;

	IWebBrowser2*	m_pWebBrowser2;
	int				m_nCaptchaEmulNo;
	int				m_nSourceSettingGameNo;

	CManagerRequest*	m_pManagerRequest;

	int				m_nBannedEmulCount;
	BannedEmulInfo	m_aryBannedEmuls[MAX_DEVICE_NO];

	DWORD			m_arySettingChangedTime[MAX_DEVICE_NO];

	CNameManager*	m_pNameManager;
	SecondConfigBufferPacket	m_stSecondCofigPacket;

	CStringArray	m_aryAdbShellList;
	int				m_nUseEmulCount;
	BOOL			m_bUseAutoTradeMode;
	BOOL				m_aryAutoTradeStateList[MAX_DEVICE_NO];
	AutoTradeItemInfo	m_aryAutoTradeRegisteredGameList[3];
	DWORD			m_dwExportNPTokenMode;
	int				m_nExportGameNo;
public:
	BOOL			m_bCriticalState;
	int				m_nSaveAllSettingIdx;
	char			m_szAuthServerIP[SHORT_STRING_LEN];
	HANDLE			m_aryExecuteThread[MAX_DEVICE_NO];
	int				m_arySaveAllSetting[MAX_DEVICE_NO];

	DWORD			m_dwPrevRestartAutoTime;
public:
	EXACCOUNT_INFO* GetAccountInfoEx(int nGameNo);
	afx_msg void OnBnClickedBtnReloadSetting();
	afx_msg void OnEnKillfocusEdtDelayTimeChannel();
	afx_msg void OnBnClickedRdoHongkongServer();
	afx_msg void OnBnClickedRdoShanghaiServer();
	afx_msg void OnBnClickedBtnModifyAllClient();
	afx_msg void OnBnClickedChkRunGameAtonce();
	afx_msg void OnBnClickedRdoAmericaServer();
	afx_msg void OnBnClickedChkCustomEmulParty();
	CComboBox m_ctrlRestartTypeByNoExp;
	CComboBox m_ctrlRestartTypeByNoMeso;
	CComboBox m_ctrlSortWndCnt;
	afx_msg void OnBnClickedRdoHongkongServer2();
	afx_msg void OnBnClickedBtnOpenAuctionMulti();
	afx_msg void OnBnClickedCheckAllItem();
	afx_msg void OnBnClickedBtnOpenMoreSetting();
	afx_msg void OnBnClickedChkOptimizeFps();
	CComboBox m_ctrlGameFrameSetting;
	afx_msg void OnCbnSelchangeCboGameFrameSetting();
	afx_msg void OnBnClickedBtnSortNow();
	CBitmapButton m_ctrlBtnAutoTradeON;
	afx_msg void OnBnClickedBtnToggleAutoTradeOn();
	CBitmapButton m_ctrlBtnAutoTradeOFF;
	afx_msg void OnBnClickedBtnToggleAutoTradeOff();
	void SetAutoUseTrade(BOOL bUse);
	afx_msg void OnBnClickedBtnChangePartyStarforce();
	CComboBox m_ctrlPartyAutoKeepCount;
	afx_msg void OnCbnSelchangeCboPartyAutoKeepCount();
	afx_msg void OnBnClickedChkRevertCheck();
	afx_msg void OnBnClickedBtnRestoreEquipment();
	void SetCurRunGameNo(int nGameNo) { m_nCurRunGameNo = nGameNo; }
	int GetCurRunGameNo() { return m_nCurRunGameNo; }
	int GetCurRunSubNo() { return m_nCurAccountSubNo; }

	/// <summary>
	/// ////////Functions Added since PC version
	/// </summary>
	BOOL InjectAutoDLL(int nGameNo);
	void RestoreAutoDLL();
	afx_msg void OnBnClickedBtnImportGameacc();
	afx_msg void OnBnClickedBtnSelectAllclient();
	WCHAR	m_aryLastLoginAccount[MAX_DEVICE_NO_EX][MEDIUM_STRING_LEN];
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	BOOL IsDuplicatedCard(WCHAR* wszCard);
	afx_msg void OnBnClickedBtnImportKahao();
};

