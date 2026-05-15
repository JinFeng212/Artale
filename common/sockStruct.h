#pragma once
#include <winsock2.h>
#include "config.h"
#include "struct.h"

#define MAX_PACKET_SIZE				1024 * 1024 * 2


enum E_PACKET_OPCODE
{
	e_PacketOpcode_None = 0,

	e_SO_UI_Connect,
	e_SO_UI_Disconnect,

	e_SO_UI_Ping,
	e_UI_SO_Pong,

	e_UI_SO_Start_Auto,
	e_UI_SO_Stop_Auto,

	e_UI_SO_Request_Inven,
	e_SO_UI_InvenItem,

	e_UI_SO_Request_Skill,
	e_SO_UI_SkillInfo,

	e_UI_SO_New_Setting,

	e_SO_UI_Login,
	e_SO_UI_Start_Auto,
	e_SO_UI_Stop_Auto,

	e_SO_UI_GameDisconnect,
	e_So_UI_AutoHuntTime_Exahusted,

	e_SO_UI_MiniCount,
	e_SO_UI_DailyCount,
	e_SO_UI_EliteCount,
	e_SO_UI_MonsterCount,
	e_SO_UI_MulungCount,
	e_SO_UI_PirateCount,
	e_SO_UI_PyramidCount,
	e_SO_UI_EvolvingCount,
	e_SO_UI_CookingCount,
	e_SO_UI_MTowerCount,
	e_SO_UI_MonsterParkCount,
	e_SO_UI_TreasureBuyed,
	e_SO_UI_EpisodeCleared,
	e_SO_UI_GuildDungeon,
	e_SO_UI_ExpeditionDungeon,
	e_SO_UI_DimensionInvade,
	e_SO_UI_DisassembleFinish,

	e_SO_UI_Log,

	e_SO_UI_StartDownload,
	e_SO_UI_FinishDownload,
	e_SO_UI_Touch_Screen_Displayed,

	e_SO_UI_CharInfo,

	e_SO_UI_LookupUser,
	e_UI_SO_LookupUser,

	e_SO_UI_RunCaptcha,
	e_SO_UI_CaptchaUrl,
	e_UI_SO_Captcha_Response,
	e_SO_UI_NPSN_Data,
	e_SO_UI_AccountNpsn_Data,
	e_UI_SO_Check_Npsn_Result,

	e_UI_SO_Game_Address,
	e_UI_So_Party_Info,

	e_UI_SO_RegistSell,
	e_SO_UI_RegistSell,
	e_SO_UI_BuyTradeItem,

	e_SO_UI_RequestName,
	e_UI_SO_NewCharacterName,

	e_UI_So_Charac_Name_Info,
	e_UI_SO_LeavePary_DoubleLeader,
	e_UI_So_Change_PartyChannel,
	e_SO_UI_Client_WndInfo,

	e_UI_SO_Get_Second_Config,
	e_SO_UI_Set_Second_Config,

	e_UI_So_New_Second_Config,
	e_SO_UI_Critical_Alert,
	e_UI_So_New_AutoUI_Setting,

	e_SO_UI_Pong_Error,
	e_SO_UI_Auction_Item_Log,

	e_SO_UI_VeryGoodEquip,
	e_SO_UI_ExitGame_NoMpChange,
	e_SO_UI_Get_UnExhausted_Character_No,
	e_UI_SO_UnExhausted_Character_No,
	e_SO_UI_ExitGame_No_AutoHunt_Time,
	e_SO_UI_ExitGame_OfflineHunt,

	// Temp for Test
	e_UI_SO_Get_CharacterNo,
	e_SO_UI_Set_CharacterNo,
	e_UI_SO_Send_PartyRequest,
	e_SO_UI_Character_Selected,

	// Opcode for Debug
	e_UI_SO_ReadMemory,
	e_UI_SO_WriteMemory,
	e_UI_SO_HookFunc,
	e_UI_SO_UnhookFunc,
	e_UI_SO_RunCode,

	e_SO_UI_InputTap_Request,
	e_SO_UI_Input_KeyEvent,
	e_SO_UI_InputSwipe_Request,
	e_UI_SO_OpenAuction_StopAuto,
	e_SO_UI_ExitEmulater_MySelf,
	e_SO_UI_Character_Handy_Create,
	e_SO_UI_Pet_Expire_Soon,
	e_UI_SO_AutoTradeMode_Changed,
	e_UI_SO_AutoTrade_Reg_Request,
	e_SO_UI_AutoTrade_SellComplete,
	e_SO_UI_NoScheduleExit,
	e_SO_UI_StorageMoney,
	e_UI_SO_Craft_Restore_Scroll,
	e_SO_UI_Set_Rec_Skill,
	e_SO_UI_IsSet_Skill,
	e_UI_SO_SetSkill_Res,
	e_UI_SO_SettingName,
	e_SO_UI_Account_Blocked,

	e_PacketOpcode_Num,
};

typedef struct _stBasePacket
{
	DWORD dwLen;
	DWORD nOpcode;
	DWORD nEmulNo;
	DWORD dwAdditonalData;
	QWORD qwAddtionalData2;
} BasePacket, * PBasePacket;

typedef struct _stInvenInfoPacket : public BasePacket
{
	DWORD dwCount;
	DWORD dwFlag;
	WCHAR szName[MEDIUM_STRING_LEN];
} InvenInfoPacket, * PInvenInfoPacket;

typedef struct _stSkillInfoPacket : public BasePacket
{
	DWORD dwFlag;
	WCHAR szType[MEDIUM_STRING_LEN];
	WCHAR szName[MEDIUM_STRING_LEN];
} SkillInfoPacket, * PSkillInfoPacket;

typedef struct _stPingPacket : public BasePacket
{
	QWORD dwExp;
	DWORD dwXPos;
	DWORD dwYPos;
	DWORD dwStatus;
	DWORD bIsBlocked;
} PingPacket, * PPingPacket;

typedef struct _stSwipeRequestPacket : public BasePacket
{
	DWORD dwX1Pos;
	DWORD dwY1Pos;
	DWORD dwX2Pos;
	DWORD dwY2Pos;
} SwipeRequestPacket, * PSwipeRequestPacket;

typedef struct _stLogPacket : public BasePacket
{
	WCHAR wszLog[MAX_STRING_LEN];
} LogPacket, * PLogPacket;

typedef struct _stDungeonCountPacket : public BasePacket
{
	DWORD dwCount;
} DungeonCountPacket, * PDungeonCountPacket;

typedef struct _stStartAutoPacket : public BasePacket
{
	DWORD dwHuntStatus;
	DWORD dwMiniCount;
	DWORD dwDailyCount;
	DWORD dwElitecount;
	DWORD dwMonsterCount;
	DWORD dwMulungCount;
	DWORD dwPirateCount;
	DWORD dwPyramidCount;
	DWORD dwEvolvingCount;
	DWORD dwCookingCount;
	DWORD dwMTowerCount;
	DWORD bTreasureBuyed;
	DWORD bEpisodeCleared;
	DWORD bGuildDungeonCleared;
	DWORD dwExpeditionCleared;
	DWORD dwDimensionGoCount;
	DWORD bDisassembleCleared;
	DWORD dwLoginedUser;
	DWORD dwMParkCount;
	DWORD bAutoTradeMode;
} StartAutoPacket, * PStartAutoPacket;

typedef struct _stLookupUserInfo
{
	DWORD dwResult;;
	WCHAR		szUserName[MEDIUM_STRING_LEN];

} LookupUserInfo, * PLookupUserInfo;

typedef struct _stUserLookupPacket : public BasePacket
{
	DWORD	dwUserCount;
	LookupUserInfo	aryUserInfo[MAX_GAME_USER_LOOKUP_COUNT];
} UserLookupPacket, * PUserLookupPacket;

typedef struct _stCharInfoPacket : public BasePacket
{
	DWORD dwServer;
	WCHAR szName[MEDIUM_STRING_LEN];
	QWORD dwGameMoney;
	QWORD qwStorageMoney;
	QWORD qwStorageBonusGold;
	QWORD dwGoldLeaf;
	QWORD dwCash;
	DWORD dwMiniTicket;
	DWORD nLevel;
	DWORD nParty;
	DWORD nInvenEmptySlot;
	QWORD qwGameRedMoney;
	DWORD bPartyLeader;
	DWORD dwCurChannel;
	DWORD dwBattlePoint;
	DWORD dwStarForce;
	DWORD dwAraneForce;
	DWORD dwJob;
	DWORD dwCurHuntState;
	QWORD qwCharacterNo;
	DWORD dwAdventurePoint;
	DWORD bIsStrangerExist;
	DWORD bIsAuctionSeller;
	DWORD bIsAutoPlayAvailable;
	DWORD nCharacterSlotNo;
	DWORD bIsExpeditionCircuit;
	WCHAR wszLeaderName[MEDIUM_STRING_LEN];
	DWORD dwRegion;
	DWORD nDailyInitTick;
	WCHAR wszLocation[SHORT_STRING_LEN];
} CharInfoPacket, * PCharInfoPacket;

typedef struct _stCaptchaPacket : public BasePacket
{
	WCHAR szResponse[MAX_CAPTCHA_RESPONSE_LEN];
} CaptchaPacket, * PCaptchaPacket;

typedef struct _stTestPacket : public BasePacket
{
	WCHAR szStringVal[LONG_STRING_LEN];
	DWORD dwCode;
	DWORD dwValue1;
	QWORD qwValue2;
} TestPacket, * PTestPacket;

typedef struct _stAddressPacket : public BasePacket
{
	DWORD dwGD_LIB_IL2CPP_CHECKSUM_RESULT;
	DWORD dwGD_LIB_NGSM_CHECKSUM_RESULT;
	DWORD dwADDR_FUNC_GAME_THREAD;
	DWORD dwADDR_FUNC_LOGIN_BY_TOUCH;
	DWORD dwADDR_FUNC_LOGIN_START_GAME;
	DWORD dwADDR_FUNC_GET_AUTOPLAY_POPUP;
	DWORD dwADDR_FUNC_GET_BATTLER;
	DWORD dwADDR_FUNC_OBJECT_STAIC_GET_CONTAINER;
	DWORD dwADDR_FUNC_OBJECT_CONTAINER_GET_ENUMERATOR;
	DWORD dwADDR_FUNC_PLAYER_GET_PARTY;
}AddressPacket, * PAddressPacket;

typedef struct _stFixedPartyInfoPacket : public BasePacket
{
	DWORD dwPartyLeaderChannel;
	int nPartyAutoKeepCount;
	int aryAutoPlayGameIndex[6];
	DWORD dwMemberCount;
	PartyMemInfoEx aryPartyMemInfo[MAX_PARTY_USER_COUNT];
}FixedPartyInfoPacket, * PFixedPartyInfoPacket;


typedef struct _stRegistSellPacket : BasePacket
{
	RegistSellInfo stRegistSell;
} RegistSellPacket, * PRegistSellPacket;

typedef struct _stBuyTradePacket : BasePacket
{
	WCHAR		szItemName[MEDIUM_STRING_LEN];
	WCHAR		szItemEnName[MEDIUM_STRING_LEN];
	WCHAR		szItemType[MEDIUM_STRING_LEN];
	QWORD		dwPrice;
	DWORD		dwLevel;
} BuyTradePacket, * PBuyTradePacket;

typedef struct _stNewCharNamePacket : BasePacket
{
	WCHAR		szCharName[MEDIUM_STRING_LEN];
} NewCharNamePacket, * PNewCharNamePacket;

typedef struct _stCheckSumBundlePacket : BasePacket
{
	BYTE pbyExeMemoryChecksum[MD5_RESULT_LEN];
	BYTE pbyAuthMemoryChecksum[MD5_RESULT_LEN];
	BYTE pbyExeFileChecksum[MD5_RESULT_LEN];
	BYTE pbyAuthFileChecksum[MD5_RESULT_LEN];
}CheckSumBundlePacket, * PCheckSumBundlePacket;

typedef struct _stSecondConfigBufferPacket : BasePacket
{
	DWORD	nConfigLen;
	BYTE pbySecondBufferPacket[PACKET_BUFF_LEN];
}SecondConfigBufferPacket, * PSecondConfigBufferPacket;

typedef struct _stAutoUINewSettingPacket : BasePacket
{
	DWORD bUseAuctionGlobal;
	DWORD bReoganizeParty;
	DWORD dwPartyReorganizeInterval;
	DWORD bValuateSuitItem;
	DWORD bFixChannel;
	DWORD dwFirstChannel;
	DWORD dwSecondChannel;
	DWORD dwDailyInitTime;
	DWORD bAutoMountPotion;

	DWORD bAutoUseMesoTicket;
	DWORD bAutoUseAbrasiveBox;
	DWORD bAutoUsePetBox;
	DWORD bAutoUseInvenExpand;
	DWORD bAutoUseStoreExpand;
	DWORD bNoUseAllItem;
	DWORD bUsePartyAutoPlay;
	DWORD bUsePartyStartforce;
	BYTE aryPartyStarforceSetting[100];
	DWORD bEmulPlusFailDirectJoin;
	DWORD dwEmulPlusFailCountBeforeJoin;
}AutoUINewSettingPacket, * PAutoUINewSettingPacket;

typedef struct _stAuctionRegistLogPacket : BasePacket
{
	DWORD dwRegistType;
	DWORD bIsBuyer;
	WCHAR		tszItemName[MEDIUM_STRING_LEN];
	WCHAR		tszItemEnName[MEDIUM_STRING_LEN];
	QWORD qwItemCost;
}AuctionRegistLogPacket, * PAuctionRegistLogPacket;

typedef struct _stReadMemoryPacket : public BasePacket
{
	QWORD qwAddress;
	QWORD bRealAddress;
	DWORD dwReadType;
	DWORD dwBytes;
} ReadMemoryPacket, * PReadMemoryPacket;

typedef struct _stWriteMemoryPacket : public BasePacket
{
	QWORD qwAddress;
	DWORD bRealAddress;
	DWORD dwWriteType;
	DWORD dwBytes;
	BYTE buffer[SHORT_STRING_LEN];
} WriteMemoryPacket, * PWriteMemoryPacket;

typedef struct _stHookPacket : public BasePacket
{
	QWORD dwAddress;
	DWORD bRealAddress;
	DWORD dwParamCount;
	DWORD dwPatchBytes;
	DWORD bIgnore;
	DWORD dwFuncType1;
	DWORD dwFuncType2;
} HookPacket, * PHookPacket;

typedef struct _stUnhookPacket : public BasePacket
{
	QWORD dwAddress;
	DWORD bRealAddress;
} UnhookPacket, * PUnhookPacket;

typedef struct _stRunCodePacket : public BasePacket
{
	DWORD dwCodeNo;
	QWORD qwFuncAddr;
	QWORD qwParam1;
	QWORD qwParam2;
	QWORD qwParam3;
	QWORD qwParam4;
	QWORD qwParam5;
	QWORD qwParam6;
	QWORD qwParam7;
	QWORD qwParam8;
	QWORD qwParam9;
	QWORD qwParam10;
	WCHAR szParam[512];
} RunCodePacket, * PRunCodePacket;

typedef struct _stNpsnDataPacket : public BasePacket
{
	WCHAR szParam1[LONG_STRING_LEN];
	WCHAR szParam2[LONG_STRING_LEN];
} NpsnDataPacket, * PNpsnDataPacket;