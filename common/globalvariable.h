#pragma once
#include "struct.h"
#include "config.h"
#include "sockStruct.h"
#include <mutex>
//#include "../Gmerteb/data.h"

extern HANDLE g_hMyProc;

extern DWORD64 g_qwMapleAddress;

extern int		g_nSocketClientFd;
extern int		g_nMyDeviceID;


extern DWORD64 g_qwAddrGameAsseblyBase;

extern DWORD64 g_qwGameLoginScreenShowTime;
extern DWORD64 g_qwEngineDelayEndTime;

extern DWORD64 g_qwReturnReason;
extern BOOL	g_bThreadSafeCall;

extern DWORD64 g_qwCharacterMoveEndTime;
extern char	g_cKeyDownCharHexCode;
extern POINT g_ptMouseOriginalPos;
extern DWORD64 g_qwMouseClickedTime;
extern int		g_nAccountCount;
extern int      g_nPartyCaptainDeviceID;
extern DWORD  g_dwMyObjectID;
extern WCHAR  g_wszMyCharacterName[MAX_CHARAC_NAME_LEN];
extern BOOL	g_bRunGrowUp;

extern BOOL	g_bParty;

extern BOOL	gm_bPartyScriptChanged;
extern BOOL	gm_bPartyReturnTownRequest;
extern BOOL	gm_bPartyGoFightRequest;
extern BOOL	gm_bPartyCaptainSelected;

extern BOOL	g_bTeamSpirit;
extern DWORD64	g_qwNoticedMagicSwordMessageID;
extern WCHAR g_wszSettingPath[MAX_PATH];
extern WCHAR g_wszSettingFolder[MAX_PATH];
extern WCHAR g_wszScriptPath[MAX_PATH];

extern DWORD g_dwRecordReturnTK;
extern DWORD g_dwServerID;

extern DWORD g_dwSwitchQuestLv;

extern DWORD g_dwLastQuestMobTk;
extern BOOL g_bCommandMove;
extern BOOL g_bNeedActivateScreen;
extern BOOL g_bBlocked;
extern DWORD g_dwTestVar;
extern DWORD g_dwQuestLv;

// 로스트아크
extern DWORD64 g_qwProcessEventFunc;
extern DWORD64 g_qwQuestRelated;
extern BOOL g_bTriggerFight;

extern DWORD64 g_qwDailyPtr;
extern DWORD64 g_qwMapPtr;
extern BOOL g_bFishHooking;
extern DWORD64 g_qwFishAlert;
extern DWORD64 g_qwGiftMAnager;

extern DWORD g_dwCurCharacter;

extern DWORD g_dwMouseX1;
extern DWORD g_dwMouseY1;
extern DWORD g_dwMouseX2;
extern DWORD g_dwMouseY2;

extern DWORD	g_bRightClick;

extern BOOL bGlobalTest;

extern BOOL g_bAttacked;
extern BOOL g_StartTest;



extern BOOL		g_bAutoTradeMode;

extern DWORD	g_dwMoveStartedType;
extern QWORD	g_dwMoveStartedTime;
extern DWORD	g_dwTargetCellX;
extern BOOL g_bUsePartyAutoPlay;
extern E_HuntStatus	g_nHuntStatus;
extern int		g_nPartyAutoplayGameCount;
extern int g_aryPartyAutoKeepGames[6];
extern DWORD g_nConfig_len;
extern QWORD	g_dwLastMagicalTeleportTime;
extern BOOL	g_bAutoUsePetBox;
extern BOOL	g_bAutoUseAbrasiveBox;
extern QWORD g_qwPrevEuipedEquipment;
extern DWORD g_dwChangeFrame30FPS;
extern BOOL g_bChangeOptionRootSetting;
extern BOOL	g_bUsePartyPassword;
extern char	g_szPartyPassword[16];
extern BOOL g_bCheckMailExist;
extern BOOL		g_bForceChangeChannel;
extern UINT_PTR g_dwChangeChannelDelayTime;
extern int g_nFirstFixedChannelNo;
extern int g_nSecondFixedChannelNo;
extern BOOL g_bFixChannel;
extern DWORD g_nConfig_len;
extern BOOL g_bRunAuto;
extern char g_arySecondConfigBuffer[PACKET_BUFF_LEN];
extern DWORD g_nConfig_len;

extern BOOL g_bUseAuctionGlobal;
extern BOOL g_bReorganizeParty;
extern DWORD g_dwReorganizePartyInterval;
extern BOOL g_bValuateSuitItem;
extern QWORD g_dwDailyInitTime;
extern int	g_nResetDailyTick;
extern BOOL g_bAutoMountPotion;
extern BOOL	g_bAutoUseMesoTicket;
extern BOOL	g_bAutoUseInvenExpand;
extern BOOL	g_bAutoUseStoreExpand;
extern BOOL	g_bNoUseAllItem;
extern BOOL	g_bUsePartyStarforce;
extern BOOL	g_bEmulPlusFailDirectJoin;
extern DWORD g_dwEmulPlusFailCountBeforeJoin;
extern int g_nLoginDelaySeconds;
extern BYTE g_aryStarforceLevelSetting[100];
extern BOOL     g_bLoginedToGame;
extern BOOL		g_bOpenAuctionAndStopAuto;
extern BOOL		g_bCraftRestoreScroll;
extern BOOL		g_bCraftAllScroll;
extern BOOL		g_bNoScrollToRestore;
extern BOOL g_bSellItemBeforeBuy;
extern BOOL g_bChangeSellItemSetting;
extern BOOL g_bSellItemIncludeAccessory;
extern BOOL g_bSellItemIncludeEpicEquip;
extern BOOL g_bSellItemIncludeUniqEquip;
extern BOOL g_bSellItemIncludeMisc;
extern BOOL g_bWorldHuntNoSkill;
extern BOOL g_bAntiAttackMonster;
extern BOOL g_bExportNPTokenMode;
extern BOOL g_bLogoutByOfflineHunt;
extern BOOL g_bUseKeepEmul;
extern BOOL g_bAllCharacterExaustedTime;
extern BOOL g_bPlayMiniBeforeLogout;
extern BOOL g_bUseMaxDungeonTicket;
extern int	g_nStoryChapter;
extern QWORD g_dwSendCharacInfoTime;
extern QWORD g_dwPartyMatchStartTime;
extern BOOL g_bStopAutoHuntAfterVioletta;
extern BOOL g_bRefreshSkillOnce;
extern BOOL g_bWatchManaChange;
extern QWORD g_dwPartyCheckTime;
extern BOOL g_bPetExpireSoon;
extern QWORD g_dwForceMovePopupOpenTime;
extern BOOL g_bOptimizeFPS;
extern DWORD g_dwOptmizeFPSValue;
extern QWORD g_dwDisconnectTime;
extern BOOL g_bRecheckEquip;
extern UINT_PTR g_dwTargetWalker;
extern BOOL g_bRestartByPartyWait;
extern DWORD g_dwPartyWaitLimit;
extern BOOL g_bUseAbrasiveAtOnce;
extern BOOL g_bExitNoRestExpParty;
extern BOOL g_bPartyOpenMapMode;
extern BOOL g_bAutoMovingMap;
extern int g_nUseRotateMode;

extern UINT_PTR g_dwCallFuncAddress;

extern UINT_PTR g_dwRunParam_1;
extern UINT_PTR g_dwRunParam_2;
extern UINT_PTR g_dwRunParam_3;
extern UINT_PTR g_dwRunParam_4;
extern UINT_PTR g_dwRunParam_5;
extern UINT_PTR g_dwRunParam_6;
extern UINT_PTR g_dwRunParam_7;
extern UINT_PTR g_dwRunParam_8;
extern UINT_PTR g_dwRunParam_9;
extern UINT_PTR g_dwRunParam_10;
extern WCHAR	g_szRunParamString[MAX_STRING_LEN];
extern DWORD g_dwRunParam_Count;

extern DWORD g_dwRunCodeNo_11;
extern DWORD g_dwRunCodeNo_12;
extern DWORD g_dwRunCodeNo_13;
extern DWORD g_dwRunCodeNo_14;
extern DWORD g_dwRunCodeNo_15;
extern DWORD g_dwRunCodeNo_16;
extern DWORD g_dwRunCodeNo_17;
extern DWORD g_dwRunCodeNo_18;
extern DWORD g_dwRunCodeNo_19;
extern DWORD g_dwRunCodeNo_20;
extern DWORD g_dwRunCodeNo_21;
extern DWORD g_dwRunCodeNo_22;
extern DWORD g_dwRunCodeNo_23;
extern DWORD g_dwRunCodeNo_24;
extern DWORD g_dwRunCodeNo_25;
extern DWORD g_dwRunCodeNo_26;
extern DWORD g_dwRunCodeNo_27;
extern DWORD g_dwRunCodeNo_28;
extern DWORD g_dwRunCodeNo_29;
extern DWORD g_dwRunCodeNo_30;
extern DWORD g_dwRunCodeNo_31;
extern DWORD g_dwRunCodeNo_32;
extern DWORD g_dwRunCodeNo_33;
extern DWORD g_dwRunCodeNo_34;
extern DWORD g_dwRunCodeNo_35;
extern DWORD g_dwRunCodeNo_36;
extern DWORD g_dwRunCodeNo_37;
extern DWORD g_dwRunCodeNo_38;
extern DWORD g_dwRunCodeNo_39;
extern DWORD g_dwRunCodeNo_40;

extern int g_nRunOnWndProcCode;
extern DWORD g_qwModuleBaseAddr;
extern std::mutex g_mutexEngine;
extern BOOL g_bAutoSortWindow;
extern WCHAR g_wszCurAccountName[MAX_STRING_LEN];
extern QWORD g_qwQuestOnGoTime;
extern BOOL g_bReturnMainCharcTime;
extern UINT_PTR g_qwBannedRoadFly;