#pragma once

#define MANAGER_MAX_PACKET_SIZE		1024 * 1024 * 1
#define GD_MANAGER_TOOL_PORT		18733
#define GD_TINY_STR_LEN				16
#define GD_SHORT_STR_LEN			32
#define GD_LONG_STR_LEN				128

enum E_MPakcetOpcode
{
	e_MPacketOpcode_None = 0,
	e_MPacketOpcode_Info,
	e_MPacketOpcode_Num,
};

#pragma pack(push, 1) 

typedef struct _stMPacket
{
	DWORD			dwLen;
	E_MPakcetOpcode	nOpcode;
} MPacket, *PMPacket;

typedef struct _stBlockTime
{
	DWORD			dwYear;
	DWORD			dwMonth;
	DWORD			dwDay;
	DWORD			dwHour;
	DWORD			dwMinute;
	DWORD			dwSecond;
}BlockTime, *PBlockTime;

typedef struct _stEmulInfo
{
	int		nEmulNo;
	int		nLevel;
	__int64 nMoney;
	__int64 nRedMoney;
	__int64 nStorageGold;
	__int64 nStorageBonusGold;
	/*__int64	aryMoney[8];
	__int64	aryStorageMoney[8];*/
	int		nParty;
	int		nInvenEmptySlot;
	int		nBattlePoint;
	int		nCharacterSlotNo;
	int		nStarForce;
	int		nAraneForce;
	int		nJob;
	int		nAdventurePoint;
	int		nCurrentChannel;
	int		bStrangerExist;
	BlockTime stBlockedTime;
	TCHAR	szCurStatus[GD_SHORT_STR_LEN];
	int		nRemainTime;
	TCHAR	szCard[GD_SHORT_STR_LEN];
	TCHAR	szRegion[GD_TINY_STR_LEN];
	TCHAR	szServer[GD_TINY_STR_LEN];
	TCHAR	szCharName[GD_SHORT_STR_LEN];
	TCHAR	wszAccountName[MEDIUM_STRING_LEN];
	int		bPetExpireSoon;
	TCHAR	wszCurLocation[GD_SHORT_STR_LEN];
	int		nWaitTimeToRun;
	int		nSubGameNo;
	__int64 nStartMoney;
	__int64 nStartRedMoney;
	int		nSaveDate;
} EmulInfo, *PEmulInfo;

typedef struct _stMInfoPacket : public MPacket
{
	TCHAR	szComName[GD_SHORT_STR_LEN];
	TCHAR	szCpuName[GD_LONG_STR_LEN];
	double	cpuUsage;
	__int64 memoryFree;
	__int64 memoryTotal;
	TCHAR	szGpuName[GD_LONG_STR_LEN];
	int		gpuUsage;
	int		gpuMemoryUsage;
	int		gpuMemoryTotal;
	int		nCount;
	EmulInfo	aryEmulInfo[MAX_DEVICE_NO];
} MInfoPacket, *PMInfoPacket;
#pragma pack(pop)