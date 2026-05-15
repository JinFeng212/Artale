#pragma once
#include<time.h>
#include"struct.h"

#define GD_STR_GAME_PLAYER_FILE_NAME		_T("player")
#define GD_STR_SSR_Local_Nat_Conf			_T("local_nat.conf")
#define GD_STR_SSR_RedSock_Conf				_T("redsock.conf")
#define GD_STR_NPSN_START_PATTERN			"npsn&quot;:"
#define GD_STR_NPSN_END_PATTERN				",&quot;"
#define GD_STR_NPTOKEN_START_PATTERN		"nptoken&quot;:"
#define GD_STR_NPTOKEN_END_PATTERN			"&quot;"
#define GD_STR_NPSN_SETTING_PREFIX			"npsn="
#define GD_STR_NPTOKEN_SETTING_PREFIX		"nptoken="
#define GD_STR_NATION_START_PATTERN			"<string name=\"Nation\">"
#define GD_STR_NATION_END_PATTERN			"</string>"
#define GD_STR_GUEST_IGNORE_FILE_NAME		_T("fiverocks.xml")
#define GD_STR_MOMO_ANDROID_ID_PATTERN		"propertySettings.phoneAndroidId"
#define GD_STR_NAME_FILE_NAME				_T("name.txt")
#define GD_STR_MEMO_FILE_NAME				_T("intro.csv")
#define GD_STR_MOMO_VMS_PROCESS_NAME		_T("ldboxheadless.exe")
#define GD_STR_NOX_VMS_PROCESS_NAME			_T("noxvmhandle.exe")

/*#define GD_STR_NPSNS_CONTENT			_T("<?xml version='1.0' encoding='utf-8' standalone='yes' ?>\n") \
										_T("<map>\n") \
										_T("    <string name=\"toy\">{&quot;loginTermsList&quot;:[{&quot;childTermsID&quot;:0,&quot;isAgree&quot;:1,&quot;isOptional&quot;:-1,&quot;isUpdate&quot;:0,&quot;optional&quot;:0,&quot;parentsTermsID&quot;:0,&quot;termID&quot;:27,&quot;title&quot;:&quot;用戶授權與使用條款&quot;,&quot;type&quot;:[]},{&quot;childTermsID&quot;:0,&quot;isAgree&quot;:1,&quot;isOptional&quot;:-1,&quot;isUpdate&quot;:0,&quot;optional&quot;:0,&quot;parentsTermsID&quot;:0,&quot;termID&quot;:29,&quot;title&quot;:&quot;NEXON隱私權規範&quot;,&quot;type&quot;:[]}],&quot;npsn&quot;:%S,&quot;nptoken&quot;:&quot;%S&quot;,&quot;serviceId&quot;:&quot;1429&quot;,&quot;type&quot;:9999}</string>\n") \
										_T("    <string name=\"twitterSecretToken\"></string>\n") \
										_T("    <string name=\"snsStatus\">{&quot;102&quot;:false,&quot;101&quot;:false}</string>\n") \
										_T("    <string name=\"snsUserinfo\">{&quot;age_range_max&quot;:0,&quot;age_range_min&quot;:0,&quot;gender&quot;:0,&quot;memType&quot;:0,&quot;npsn&quot;:0}</string>\n") \
										_T("    <string name=\"twitterToken\"></string>\n") \
										_T("</map>\n")*/

#define GD_STR_NPSNS_CONTENT			_T("<?xml version='1.0' encoding='utf-8' standalone='yes' ?>\n") \
										_T("<map>\n") \
										_T("<string name = \"toy\">{&quot;loginTermsList&quot;:[{&quot;childTermsID&quot;:0,&quot;isAgree&quot;:1,&quot;isOptional&quot;:-1,&quot;isUpdate&quot;:1,&quot;optional&quot;:0,&quot;parentsTermsID&quot;:0,&quot;termID&quot;:27,&quot;title&quot;:&quot;&#x7528;&#x6236;&#x6388;&#x6B0A;&#x8207;&#x4F7F;&#x7528;&#x689D;&#x6B3E;&quot;,&quot;type&quot;:[]},{&quot;childTermsID&quot;:0,&quot;isAgree&quot;:1,&quot;isOptional&quot;:-1,&quot;isUpdate&quot;:1,&quot;optional&quot;:0,&quot;parentsTermsID&quot;:0,&quot;termID&quot;:29,&quot;title&quot;:&quot;NEXON&#x96B1;&#x79C1;&#x6B0A;&#x898F;&#x7BC4;&quot;,&quot;type&quot;:[]}],&quot;npsn&quot;:%S,&quot;nptoken&quot;:&quot;%S&quot;,&quot;serviceId&quot;:&quot;1429&quot;,&quot;type&quot;:9999}</string>\n") \
										_T("<string name = \"twitterSecretToken\"></string>\n") \
										_T("<string name = \"snsStatus\">{&quot;102&quot;:false,&quot;101&quot;:false}</string>\n") \
										_T("<string name = \"snsUserinfo\">{&quot;age_range_max&quot;:0,&quot;age_range_min&quot;:0,&quot;gender&quot;:0,&quot;memType&quot;:0,&quot;npsn&quot;:0}</string>\n") \
										_T("<string name = \"twitterToken\"></string>\n") \
										_T("</map>")

#define GD_STR_SSR_PACKAGE_NAME				L"in.zhaoj.shadowsocksr"
#define GD_STR_SSR_CHK_PACKAGE				L"tun2socks"
#define GD_STR_SSR_ACTIVITY_NAME			L"in.zhaoj.shadowsocksr/com.github.shadowsocks.Shadowsocks"

#define GD_STR_MAPLE_LIB_ABSOLUTE_PATH	_T("/data/app/com.nexon.maplem.global-1/lib")

#define GD_RAM_SIZE_COUNT				9
#define GD_MAX_CPU_COUNT				4
#define GD_MAX_HTTP_ID_LEN				16

#define GD_MAX_MAPLE_CONNECT_TIME		1000 * 60 * 3
#define GD_MAX_MAPLE_LOGIN_TIME			8
#define GD_EMULATOR_FAULT_OK_POS_X		744
#define GD_EMULATOR_FAULT_OK_POS_Y		448
#define GD_MAX_LOOKUP_USER_COUNT		500
#define GD_MIN_THRESHOLD_LEVEL			1
#define GD_MAX_THRESHOLD_LEVEL			200

#if PRODUCT_LOG_MODE
#define GD_SETTING_PAGE_COUNT			10
#else
#define GD_SETTING_PAGE_COUNT			9
#endif
#define GD_VM_MEMORY_LIMIT				100 * 1024 * 1024

#define GD_WM_RELOAD_ITEM_INFO		(WM_USER + 0x1001)
#define GD_WM_RELOAD_SKILL_INFO		(WM_USER + 0x1002)
#define GD_WM_UPDATE_SETTING_UI		(WM_USER + 0x1003)
#define GD_WM_FINISH_BINDING		(WM_USER + 0x1004)
#define GD_WM_APPLY_ALL_SETTING		(WM_USER + 0x1005)
#define MSG_SETTING_FILE_CHANGED	(WM_USER + 0x1006)
#define GD_WM_VERY_GOOD_EQUIP		(WM_USER + 0x1007)
#define GD_WM_SAVE_UI_SETTING_NOTICE (WM_USER + 0x1008)

#define SET_CHECK(nID, nCheck)								((CButton*)GetDlgItem(nID))->SetCheck(nCheck? 1:0)
#define GET_CHECK(nID)										(BOOL)((CButton*)GetDlgItem(nID))->GetCheck()
#define SET_WND_INT(nID, nValue)							SetDlgItemInt(nID, nValue)
#define GET_WND_INT(nID)									GetDlgItemInt(nID)
#define ENABLE_WINDOW(nID, nEnable)							GetDlgItem(nID)->EnableWindow(nEnable)
#define SET_WND_STRING(nID, lpStr)							SetDlgItemText(nID, lpStr)
#define GET_WND_STRING(nID, lpStr)							GetDlgItemText(nID, lpStr, sizeof(lpStr) / sizeof(TCHAR))
#define GET_CUR_SEL(nID)									((CComboBox*)GetDlgItem(nID))->GetCurSel()
#define SET_CUR_SEL(nID, nValue)							((CComboBox*)GetDlgItem(nID))->SetCurSel(nValue)
#define SHOW_WND(nID, bShow)								GetDlgItem(nID)->ShowWindow(bShow == TRUE? SW_SHOW : SW_HIDE)

typedef struct _ST_SKILL_NAME
{
	WCHAR szTypeName[MEDIUM_STRING_LEN];
	WCHAR szName[MEDIUM_STRING_LEN];
} SKILL_NAME, *PSKILL_NAME;

typedef struct _ST_CLIENT_INFO
{
	DWORD	nNo;
	BOOL	bAuthority;
	DWORD	dwAuthorityTime;
	DWORD	dwProcessId;
	DWORD	dwClientSocket;
	DWORD	dwPortNo;
	DWORD	dwExecuteTime;
	DWORD	dwGameExecuteTime;
	DWORD	dwCharacterSelectedTime;
	DWORD	bFirstAdvertise;
	DWORD	dwCloseAdvertiseCount;
	DWORD	dwPingTime;
	BOOL	bFixedParty;

	BOOL	bLogined;
	BOOL	bAutoStart;

	DWORD	dwExpNoChangeDetectTime;
	DWORD	dwMesoNoChangeDetectTime;

	DWORD	dwItemCount;
	ItemInfo aryItemInfo[MAX_ITEM_COUNT];

	DWORD	dwSkillCount;
	SkillInfo arySkillInfo[MAX_SKILL_COUNT];

	int		nAuthFailCount;

	DWORD	dwServer;
	WCHAR	szName[MEDIUM_STRING_LEN];
	QWORD	dwGameMoney;
	QWORD	dwGoldLeaf;
	QWORD	dwCash;
	DWORD	dwMiniTicket;
	DWORD	dwPartyMemCnt;
	DWORD	dwLevel;
	DWORD	dwInvenEmptyCount;
	DWORD	dwStarForce;
	DWORD	dwAraneForce;
	BOOL	bSendCharInfo;
	QWORD	qwGameRedMoney;
	BOOL	bPartyLeader;
	DWORD	dwJob;
	DWORD	dwBattlePoint;
	DWORD	nCardRemainTime;
	DWORD	nCardRealTime;
	clock_t stAuthRecordTime;

	QWORD	dwExp;
	DWORD	dwXPos;
	DWORD	dwYPos;
	DWORD	dwHuntStatus;

	DWORD	dwMiniCount;
	DWORD	dwDailyCount;
	DWORD	dwEliteCount;
	DWORD	dwMonsterCount;
	DWORD	dwMulungCount;
	DWORD	dwPirateCount;
	DWORD	dwPyramidCount;
	DWORD	dwEvolvingCount;
	DWORD	dwCookingCount;
	DWORD	dwMTowerCount;
	DWORD	bBuyedTreasure;
	DWORD	bEpisodeCleared;
	QWORD	qwCharacterNo;
	DWORD	dwCharacterSlotNo;
	DWORD	dwAdventurePoint;
	DWORD	bIsStrangerExist;
	DWORD	dwCurChannel;
	DWORD	bIsBlocked;
	DWORD	bGuildDungeonCleared;
	DWORD	dwExpeditionCleared;
	DWORD	dwDimensionGoCount;
	DWORD	bDisassembleCleared;

	BOOL	bDownloading;
	BOOL	bTouchScreenShowed;
	DWORD	dwAuthWindowIndex;
	BOOL	bExecutedSSRVpn;
	DWORD	dwGameProcessID;
	TCHAR	wszLocation[SHORT_STRING_LEN];
	HWND	hWndEmulater;
	BOOL	bDisconnectedOnce;
	BOOL	aryAutoHuntExhausted[GD_CHARACTER_CHANGE_RANGE];
	BOOL	bAuctionSellerAccount;
	BOOL	bHandyCreateCharacter;
	BOOL	bPetExpireSoon;
	DWORD	dwMParkEnterCount;
	BOOL	bIsAutoPlayAvailable;
	DWORD	dwReconnectTime;
	QWORD	aryStorageMoney[8];
	WCHAR	wszAbsoluteLibPath[MAX_STRING_LEN];
	WCHAR	wszDeviceName[MAX_STRING_LEN];
	DWORD	bCompleteAutoHunt;
	QWORD	qwStorageGold;
	QWORD	qwStorageBonusGold;
	DWORD	nExpTimeHour;
	DWORD	nExpBeginCharacNo;
	DWORD	dwContinent;
	DWORD	dwDailyInitTick;

	_ST_CLIENT_INFO()
	{
		nNo = 0;
		bAuthority = FALSE;
		dwAuthorityTime = 0;
		dwProcessId = 0;
		dwClientSocket = 0;
		qwStorageGold = 0;
		dwPortNo = 0;
		dwExecuteTime = 0;
		dwGameExecuteTime = 0;
		dwCharacterSelectedTime = 0;
		bTouchScreenShowed = FALSE;
		dwPingTime = 0;
		dwItemCount = 0;
		bLogined = FALSE;
		bAutoStart = FALSE;
		memset(aryItemInfo, 0, sizeof(aryItemInfo));
		dwSkillCount = 0;
		memset(arySkillInfo, 0, sizeof(arySkillInfo));
		memset(wszLocation, 0, sizeof(wszLocation));
		nAuthFailCount = 0;
		bIsBlocked = FALSE;
		dwReconnectTime = 0;

		dwServer = 0;
		memset(szName, 0, sizeof(szName));
		dwGameMoney = 0;
		dwGoldLeaf = 0;
		dwCash = 0;
		dwMiniTicket = 0;
		bSendCharInfo = FALSE;
		dwLevel = 0;
		dwInvenEmptyCount = 0;
		dwPartyMemCnt = 0;
		dwBattlePoint = 0;
		dwJob = 0;

		dwExp = 0;
		dwXPos = 0;
		dwYPos = 0;
		dwHuntStatus = 0;
		dwAraneForce = 0;

		dwMiniCount = 0;
		dwDailyCount = 0;
		dwEliteCount = 0;
		dwMonsterCount = 0;
		dwMulungCount = 0;
		dwPirateCount = 0;
		dwPyramidCount = 0;
		dwEvolvingCount = 0;
		dwCookingCount = 0;
		dwMTowerCount = 0;
		bBuyedTreasure = 0;
		bEpisodeCleared = 0;

		dwExpNoChangeDetectTime = 0;
		dwMesoNoChangeDetectTime = 0;

		bDownloading = FALSE;
		dwAuthWindowIndex = 0;
		bFixedParty = FALSE;
		bExecutedSSRVpn = FALSE;
		nCardRemainTime = 0;
		dwAdventurePoint = 0;
		memset(wszLocation, 0, sizeof(wszLocation));
		bDisconnectedOnce = FALSE;
		memset(aryAutoHuntExhausted, 0, sizeof(aryAutoHuntExhausted));
		bAuctionSellerAccount = FALSE;
		bHandyCreateCharacter = FALSE;
		nCardRealTime = 0;
		bPetExpireSoon = FALSE;
		bIsAutoPlayAvailable = FALSE;
		memset(aryStorageMoney, 0, sizeof(aryStorageMoney));
		memset(wszDeviceName, 0, sizeof(wszDeviceName));
		bCompleteAutoHunt = FALSE;
		dwContinent = 0;
		dwDailyInitTick = 0;
	}
} CLIENT_INFO, *PCLIENT_INFO;

typedef struct _ST_EMULATOR_INFO
{
	E_EmulatorType nType;
	BOOL	bUse;
	DWORD	dwResolutionX;
	DWORD	dwResolutionY;
	DWORD	dwResolutionDpi;
	DWORD	dwCpuCount;
	DWORD	dwRamSize;
	BOOL	bBridgeMode;
	DWORD	dwGlobalIpAddress;
	BOOL	bUseVpn;
	BOOL	bAutoSort;
	DWORD	dwDelayTime;

	DWORD	dwReserved;	// Not using

	_ST_EMULATOR_INFO()
	{
		nType = e_EmulatorType_Momo;
		bUse = FALSE;
		dwResolutionX = 960;
		dwResolutionY = 540;
		dwResolutionDpi = 160;
		dwCpuCount = 2;
		dwRamSize = 1536;
		bBridgeMode = FALSE;
		dwGlobalIpAddress = 0;
		bUseVpn = FALSE;
		bAutoSort = TRUE;
	}
} EMULATOR_INFO, *PEMULATOR_INFO;

typedef struct _ST_ACCOUNT_INFO
{
	BOOL	bUse;
	char	szAccount[MAX_CARD_LEN];
	char	szPassword[MAX_CARD_LEN];
	TCHAR	szSettingName[MAX_STRING_LEN];

	_ST_ACCOUNT_INFO()
	{
		bUse = TRUE;
		memset(szAccount, 0, sizeof(szAccount));
		memset(szPassword, 0, sizeof(szPassword));
		memset(szSettingName, 0, sizeof(szSettingName));
	}
} ACCOUNT_INFO, *PACCOUNT_INFO;

typedef struct _ST_EX_ACCOUNT_INFO
{
	TCHAR	wszGameAccount[MAX_STRING_LEN];
	TCHAR	wszGamePwd[MAX_STRING_LEN];

	_ST_EX_ACCOUNT_INFO()
	{
		memset(wszGameAccount, 0, sizeof(wszGameAccount));
		memset(wszGamePwd, 0, sizeof(wszGamePwd));
	}
} EXACCOUNT_INFO, * PEXACCOUNT_INFO;

typedef struct _stExAccountInfo
{
	BOOL	bUse;
	TCHAR	wszGameAccount[MEDIUM_STRING_LEN];
	TCHAR	wszGamePwd[MEDIUM_STRING_LEN];
}GAccountInfo, *PGAccountInfo;

typedef struct _st_RoAccountInfo
{
	DWORD nRotateMode;
	int nRotateCount;
	GAccountInfo aryGameAccount[MAX_ROTATE_COUNT];
}RoAccountInfo, *PRoAccountInfo;

typedef struct _ST_SETTING_INFO
{
	int				nAccountCount;
	ACCOUNT_INFO	aryAccountInfo[MAX_DEVICE_NO];
	EMULATOR_INFO	stEmulatorInfo;
	BOOL			bUseManager;
	DWORD			dwManagerIp;
	BOOL			bFixAutoChannel;
	TCHAR			szGameInstalledPath[MAX_PATH];
	TCHAR			szNoUseString[MAX_PATH];
	TCHAR			szUserId[SHORT_STRING_LEN];
	TCHAR			szPcId[SHORT_STRING_LEN];
	DWORD			dwFixedPartySize;
	BOOL			bConnectError;
	BOOL			bPingError;
	DWORD			bUseAuctionGlobal;
	DWORD			bPartyReorgnize;
	DWORD			dwPartyReorgnizeInterval;
	BOOL			bRestartSSRDisconnect;
	DWORD			dwChangeChannelDelayTime;
	DWORD			dwAuthServerType;
	DWORD			bRunEmulAtOnce;
	DWORD			bUseAssetLocalDownload;
	DWORD			bChangeCpuType;
	DWORD			bMomo40AfterVersion;
	DWORD			dwSortWndCnt;
	DWORD			bCloseAdvertise;
	DWORD			dwChangeSellItemSetting;
	DWORD			bAutoEquipPetAndBuff;
	DWORD			bChangeFrame30FPS;
	DWORD			bValuateSuitItem;
	DWORD			bCheckNexonIP;
	DWORD			bCustomEmulParty;
	DWORD			bUseAutoPartyMode;
	DWORD			aryPartyGroupNo[MAX_DEVICE_NO];
	DWORD			aryChannelFirstNo[MAX_DEVICE_NO];
	DWORD			aryChannelSecondNo[MAX_DEVICE_NO];
	DWORD			dwRestartTypeByNoExp;
	DWORD			dwRestartTypeByNoMeso;
	DWORD			bRestartFullAuto;
	DWORD			dwRestartFullAutoInterval;
	DWORD			bAutoStartGameAfterDelay;
	DWORD			dwDailyInitTime;
	DWORD			bMomo64BitVersion;
	DWORD			bAutoMountPotion;
	DWORD			bAutoUseMesoTicket;
	DWORD			bAutoUseAbrasiveBox;
	DWORD			bAutoUsePetBox;
	DWORD			bAutoUseInvenExpand;
	DWORD			bAutoUseStoreExpand;
	DWORD			bNoUseAllItem;
	DWORD			bRestartByPartyWait;
	DWORD			dwPartyWaitLimit;
	DWORD			bRestartEmulWithGame;
	DWORD			bUseAbrasiveAtOnce;
	DWORD			bOptimizeFPS;
	DWORD			dwOptimizeFPSValue;
	DWORD			bPartyOpenMapMode;
	DWORD			bUsePartyStarforce;
	DWORD			bUsePartyAutoPlay;
	BYTE			aryStarforceLvList[100];
	DWORD			dwPartyAutoKeepCount;
	DWORD			bUsePartyPassword;
	char			szPartyPassword[16];
	DWORD			bEmulPlusFailDirectJoin;
	DWORD			dwEmulPlusJoinFailCount;
	DWORD			bUseAlternateRun;
	int				nAlternateGroup1From;
	int				nAlternateGroup1To;
	int				nAlternateGroup2From;
	int				nAlternateGroup2To;
	int				nLoginDelaySeconds;
	DWORD			bUseKeepRunEmul;
	int				nKeepEmulCount;
	WCHAR			aryShareFolderName[MAX_DEVICE_NO][SHORT_STRING_LEN];
	EXACCOUNT_INFO	aryAccountInfoEx[MAX_DEVICE_NO];
	DWORD			bUseMultiMode;
	DWORD			bAccountBlocked[MAX_DEVICE_NO];
	DWORD			dwNexonAddress;
	DWORD			bResetRange;
	DWORD			dwRestRangeVal;
	DWORD			bHandyCreateMode;
	DWORD			bCheckNexonFail;
	int				nNexonFailCnt;
	DWORD			bLoginFailDelay;
	int				nLoginFailDelayMin;
	RoAccountInfo	aryRoAccountInfo[MAX_DEVICE_NO_EX];
	int				nNexonFailWaitMin;
	DWORD			bCheckAloneParty;
	DWORD			dwAlonePartyMin;
	DWORD			bSelectFullParty;
	DWORD			dwFullPartyCnt;
	DWORD			dwWaitLoginMin;
	DWORD			bConfirmErrMsg;
	int				dwConfirmErrInterval;
	int				dwConfirmErrCnt;

	_ST_SETTING_INFO()
	{
		dwWaitLoginMin = 0;
		nAccountCount = 0;
		nNexonFailWaitMin = 0;
		memset(aryAccountInfo, 0, sizeof(aryAccountInfo));
		memset(aryAccountInfoEx, 0, sizeof(aryAccountInfoEx));
		bUseManager = FALSE;
		dwManagerIp = 0;
		bFixAutoChannel = TRUE;
		memset(szGameInstalledPath, 0, sizeof(szGameInstalledPath));
		memset(szNoUseString, 0, sizeof(szNoUseString));
		memset(szUserId, 0, sizeof(szUserId));
		memset(szPcId, 0, sizeof(szPcId));
		memset(aryPartyGroupNo, 0, sizeof(aryPartyGroupNo));
		memset(aryChannelFirstNo, 0, sizeof(aryChannelFirstNo));
		memset(aryChannelSecondNo, 0, sizeof(aryChannelSecondNo));
		memset(aryRoAccountInfo, 0, sizeof(aryRoAccountInfo));
		dwFixedPartySize = 2;
		bConnectError = FALSE;
		bPingError = FALSE;
		bUseAuctionGlobal = FALSE;
		bPartyReorgnize = FALSE;
		dwPartyReorgnizeInterval = 0;
		dwChangeChannelDelayTime = 5;
		dwAuthServerType = 0;
		bMomo40AfterVersion = 0;
		dwSortWndCnt = 3;
		bCloseAdvertise = FALSE;
		bMomo64BitVersion = FALSE;
		bUseKeepRunEmul = FALSE;
		nKeepEmulCount = 20;
		bCheckNexonFail = FALSE;
		nNexonFailCnt = 0;
	}
} SETTING_INFO, *PSETTING_INFO;

typedef struct _ST_LOG_INFO
{
	int			nEmulNo;
	SYSTEMTIME	tmLogTime;
	TCHAR		szLog[MAX_LOG_LEN];
} LOG_INFO, *PLOG_INFO;

enum E_RUN_GAME_STATUS
{
	e_Run_Game_No_Emul2Run = 0x10000,
	e_Run_Game_Currently_Running = 0x10001
};

typedef struct _stBannedEmulInfo
{
	int		nEmulNo;
	DWORD	dwLastAuthTime;
}BannedEmulInfo, *PBannedEmulInfo;

typedef struct {
	TCHAR					*pTargetPath;
	PIMAGE_DOS_HEADER		pDosHeader;
	PIMAGE_NT_HEADERS		pNtHeaders;

	BOOLEAN					bLoadFromBuffer;
	DWORD					dwImage;
	DWORD					dwImageSizeOnDisk;

	DWORD					dwLoaderBase;
	DWORD					dwLoaderRelocatedBase;

	DWORD					dwMapBase;

} PE_LDR_PARAM;

typedef struct
{
	WORD	offset : 12;
	WORD	type : 4;
} IMAGE_RELOC, *PIMAGE_RELOC;

typedef struct _stAutoTradeItemInfo
{
	int		nGameNo;
	QWORD	qwItemNo;
}AutoTradeItemInfo, *PAutoTradeItemInfo;