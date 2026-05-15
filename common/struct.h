#pragma	once
#include "config.h"
#include <wchar.h>
#include <math.h>
#include "network/MProtocal.h"

struct Vector3 // TypeDefIndex: 1519
{
	float x; // 0x8
	float y; // 0xC
	float z; // 0x10
	QWORD dwReserve;
	void init()
	{
		x = 0;
		y = 0;
		z = 0;
		dwReserve = 0;
	}
	BOOL isInvalid()
	{
		if (!x && !y && !z) return TRUE;
		return FALSE;
	}
};

struct Vector2 // TypeDefIndex: 1519
{
	float x; // 0x8
	float y; // 0xC
	DWORD dwReserve;

	Vector2()
	{
		x = 0.0;
		y = 0.0;
	}

	Vector2(float xPos, float yPos)
	{
		x = xPos;
		y = yPos;
	}

	void init()
	{
		x = 0;
		y = 0;
	}
	BOOL isInvalid()
	{
		if (!x && !y) return TRUE;
		return FALSE;
	}
};

typedef struct _stGamePos
{
	int x;
	int y;

	_stGamePos(int nX, int nY)
	{
		x = nX;
		y = nY;
	}

	_stGamePos()
	{
		x = 0;
		y = 0;
	}
	BOOL IsInvalid()
	{
		if (!x && !y) return TRUE;
		return FALSE;
	}
	int GetDistance(_stGamePos stPos)
	{
		return (int)sqrt((double)((x - stPos.x) * (x - stPos.x) + (y - stPos.y) * (y - stPos.y)));
	}
} GamePos, *PGamePos;

typedef struct _stCharacLobbyData
{
	DWORD dwJob;
	int	nLevel;
	WCHAR wszName[SHORT_STRING_LEN];
}CharacLobbyData;

typedef struct _stCharacterInfo
{
	int         nLevel;
	QWORD		qwCurHP;
	QWORD		qwMaxHP;
	DWORD		dwCurMP;
	DWORD		dwMaxMP;
	int			nHpPercent;
	int			nMpPercent;
	QWORD		qwExperience;
	DWORD		dwJob;
	GamePos		stPosition;
	UINT_PTR	qwAgent;
	UINT_PTR	qwWalker;
	Vector2		WalkerPos;
	UINT_PTR	qwActionNew;
	DWORD		dwStarForce;
	DWORD		dwAraneForce;
	DWORD		dwBattlePoint;
	E_JobBranch_Type nJobBranch;
	Vector2		stColliderSize;
	WCHAR		szName[MEDIUM_STRING_LEN];
	QWORD		qwCharacNo;
} stCharacterInfo;

typedef struct _stItemInfo
{
	QWORD qwPtr;
	QWORD dwNo;
	QWORD qwBase;
	DWORD dwCount;
	QWORD qwFlyweight;
	DWORD dwJob;
	DWORD dwGender;
	DWORD dwGrade;		// Normal : 1, Rare : 2, Epic : 3, Unique : 4, Legendary : 5, Mythic : 6
	DWORD dwEquipLevel;
	DWORD dwEquipMaxLevel;
	DWORD dwEnchantLevel;
	DWORD dwEnchantMaxLevel;
	DWORD dwUseLevel;
	DWORD dwHpValue;
	DWORD dwMpValue;
	QWORD dwEquip;
	DWORD bSealed;
	DWORD dwSellPrice;
	DWORD bShopSell;
	DWORD bStorage;
	DWORD bEquipable;
	DWORD bTrade;
	QWORD dwStrategy;
	DWORD dwItemIndex;
	DWORD dwType;		// 0 : Gita, 4 : Equip, 5 : Potion, 1: 
	DWORD dwBind;		// None : 0, Bind : 1, Trade : 2, TradeForStorage : 3
	DWORD dwEquipTrade;
	DWORD bIsUnique;
	DWORD bValued;
	DWORD dwPotentialGrade;	
	QWORD dwEmblemFlyweight;
	QWORD dwEmblemUpgradeFlyweight;
	DWORD bIsExpired;
	DWORD bIsLocked;
	DWORD bIsJewel;
	DWORD dwJewelColor;
	DWORD dwJewelGrade;
	WCHAR szEnName[MAX_STRING_LEN];
	WCHAR szKrName[MAX_STRING_LEN];
	WCHAR szEquipEnName[MAX_STRING_LEN];
	WCHAR szEquipKrName[MAX_STRING_LEN];
	int nRemainDays;
	DWORD bIsMaxLevel;
} ItemInfo, *PItemInfo;

typedef struct _stSkillInfo
{
	UINT_PTR dwPtr;
	DWORD dwId;
	DWORD dwLevel;
	DWORD dwMaxLevel;
	UINT_PTR dwFlyweight;
	int dwGrade;
	DWORD dwLearnLevel;
	DWORD dwSkillIndex;
	int nQuickSlotIdx;
	WCHAR szEnType[MEDIUM_STRING_LEN];		// SkillType_Active, SkillType_Buff, SkillType_Passive
	WCHAR szKrType[MEDIUM_STRING_LEN];
	WCHAR szEnName[MEDIUM_STRING_LEN];
	WCHAR szKrName[MEDIUM_STRING_LEN];
	
	_stSkillInfo()
	{
		dwPtr = 0;
		dwId = 0;
		dwLevel = 0;
		dwMaxLevel = 0;
		dwFlyweight = 0;
		dwGrade = 0;
		dwLearnLevel = 0;
		memset(szEnType, 0, sizeof(szEnType));
		memset(szKrType, 0, sizeof(szKrType));
		memset(szEnName, 0, sizeof(szEnName));
		memset(szKrName, 0, sizeof(szKrName));
	}

	BOOL IsEqualGrade(DWORD dwValue)
	{
		BOOL bEqual = FALSE;
		if (dwValue == 0 && (dwLearnLevel == 3 || dwLearnLevel == 1))
			bEqual = TRUE;
		else if (dwValue == 1 && dwLearnLevel == 30)
			bEqual = TRUE;
		else if (dwValue == 2 && dwLearnLevel == 60)
			bEqual = TRUE;
		else if (dwValue == 3 && dwLearnLevel == 100)
			bEqual = TRUE;
		else if (dwValue == 4 && dwLearnLevel > 100)
			bEqual = TRUE;
		else if (dwValue == 5 && dwLearnLevel > 100)
			bEqual = TRUE;

		return bEqual;
	}

	BOOL IsUpgrade()
	{
		return (dwLevel < dwMaxLevel);
	}

	BOOL IsActive()
	{
		BOOL bActive = FALSE;
		if (wcsstr(szKrName, L"森林之吻") != NULL || 
			wcsstr(szKrName, L"回歸赫日埡") != NULL ||
			wcsstr(szKrName, L"水晶花園傳送") != NULL)
			return FALSE;
		if (wcslen(szEnType) > 0)
		{
			if (wcscmp(szEnType, GD_EN_STR_SKILL_TYPE_ACTIVE) == 0)
			{
				bActive = TRUE;
			}
		}
		return bActive;
	}

	BOOL IsBuff()
	{
		BOOL bBuff = FALSE;
		if (wcslen(szEnType) > 0)
		{
			if (wcscmp(szEnType, GD_EN_STR_SKILL_TYPE_BUFF) == 0)
			{
				bBuff = TRUE;
			}
		}
		return bBuff;
	}

	BOOL IsPassive()
	{
		BOOL bPassive = FALSE;
		if (wcslen(szEnType) > 0)
		{
			if (wcscmp(szEnType, GD_EN_STR_SKILL_TYPE_PASSIVE) == 0)
			{
				bPassive = TRUE;
			}
		}
		return bPassive;
	}
} SkillInfo, *PSkillInfo;

typedef struct _stMajorSetting
{
	DWORD dwContinent;
	DWORD dwServer;
	DWORD dwCharacter;
	DWORD dwCharacterJob;

	////////////////////// No in Use
	DWORD bFixChannel;
	DWORD dwChannel1;
	DWORD dwChannel2;
	DWORD dwChannel3;
	///////////////////////////////

	DWORD bAutoChangeChannel;
	DWORD nRemainDateVal;

	DWORD bMatchless;
	DWORD bPickAllItem;
	DWORD bAutoEquip;
	DWORD bAutoSkillPoint;
	DWORD bAutoRune;
	DWORD bAutoFever;
	DWORD bAutoSell;
	DWORD bAutoDisassemble;
	DWORD bAutoMountSkill;
	DWORD bRestReward;
	DWORD dwRestRewardType;
	WORD bAbsenceReward;
	WORD nPetPotionPer;
	DWORD bEventReward;
	DWORD bTaskReward;
	DWORD bQuestReward;
	DWORD bFreeTreasure;
	DWORD bRecvPost;
	DWORD bUseUIQuest;
	DWORD bReviveOrgPos;
	DWORD bUseTeleport;
	DWORD bOpenChoiceBox;
	DWORD bForgeEquip;

	DWORD bUseGuildAttendance;
	DWORD bEnchanEquip;

	DWORD bUseMagicalMove;
	DWORD bMagicalMoveOnlyUpDown;
	DWORD bStealSkill;

	DWORD bMakeAsBurningCharacter;

	DWORD bIgnoreSkillCoolTime;
	DWORD dwStealSkillLevel;

	DWORD bMakeBurningCharacterAll;
	WORD	bCreateOnlyMale;
	WORD	bCreateOnlyFemale;

	DWORD	bAutoChargeAutoHuntTime;
	DWORD	bCalcMapleAdventure;
	DWORD	bCheckRemainDate;
	DWORD	bTeleportNoCheckUser;
	DWORD	bOpenAdventureBox;
	DWORD	dwMagicTeleportWaitTime;
	DWORD	bBuyFeverBuff;
	DWORD	bBuyMesoReward;
	DWORD	dwMagicTeleportWaitTimeTo;
	DWORD	bNeverReceiveLevelupReward;
	DWORD	bReceiveFootstepMission;
	DWORD	dwChangeCharacterRange;
	DWORD	bNotWaitRecvMapleAdventure;
	DWORD	bSellNormalAbrasive;
	DWORD	bUseMagicTeleportAutoplay;
	DWORD	bPickAll5SecFadai;
	DWORD	bUseSiaCustomSkill;
	DWORD	bRecheckEquip;

	BYTE	bDropJewelItems;
	BYTE	bKeepRedJewel;
	BYTE	bKeepBlueJewel;
	BYTE	bKeepGreenJewel;
	BYTE	bKeepYellowJewel;
	BYTE	bKeepPurpleJewel;
	BYTE	bUseRandomMagicTele;
	BYTE	dwMailCharacterNo;
	DWORD	bEquipLelEvent;

	DWORD aryReservedData[3];
} MajorSetting, *PMajorSetting;

typedef struct _stDungeonSetting
{
	DWORD bDaily;
	DWORD dwDailyDifficulty;
	DWORD dwDailyWeekEnd;
	DWORD dwDailyCount;

	DWORD bMini;
	DWORD dwMiniLevel;
	DWORD dwMiniTime;
	DWORD dwMiniCount;

	DWORD bElite;
	DWORD dwEliteLevel;
	DWORD dwEliteDifficulty;
	DWORD dwEliteCount;

	DWORD bPyramid;
	DWORD dwPyramidDifficulty;
	DWORD dwPyramidCount;
	DWORD dwPyramidPerson;

	DWORD bMulung;
	DWORD dwMulungCount;

	DWORD bPirate;
	DWORD dwPirateCount;
	DWORD dwPiratePerson;

	DWORD bExpedition;
	DWORD dwExpeditionFail;
	DWORD bZakum;
	DWORD dwZakumDifficulty;
	DWORD bPink;
	DWORD dwPinkDifficulty;
	DWORD bHorntail;
	DWORD dwHorntailDifficulty;
	DWORD bFemal;
	DWORD dwFemalDifficulty;

	DWORD bMonster;
	DWORD dwMonsterCount;
	DWORD dwMonsterPerson;

	DWORD bBuyDailyDGTicket;
	DWORD dwEvolvingCount;
	DWORD bAutoCore;
	DWORD bBuyExp;
	DWORD bBuyCoin;
	DWORD bBuyMonsterLevel;
	DWORD bBuyBossMonster;

	DWORD dwDimensionCount;

	DWORD dwDailyDGStartTime;
	DWORD dwMiniDGStartTime;

	DWORD dwCookingCount;
	DWORD dwMTowerCount;

	DWORD dwEliteDGStartTime;
	DWORD dwMulungDGStartTime;
	DWORD dwEvolvingDGStartTime;
	DWORD dwPyramidDGStartTime;
	DWORD dwMonsterDGStartTime;
	DWORD dwCookingDGStartTime;
	DWORD dwMTowerDGStartTime;

	DWORD dwDailyDGEndTime;
} DungeonSetting, *PDungeonSetting;

typedef struct _stPartyMemInfo
{
	DWORD dwChannel;
	WCHAR szName[MEDIUM_STRING_LEN];
}PartyMemInfo, *PPartyMemInfo;

typedef struct _stPartyMemInfoEx
{
	DWORD bIsLeader;
	DWORD dwChannel;
	DWORD dwHuntState;
	QWORD qwCharacNo;
	DWORD dwStarforceLevel;
	WCHAR szName[MEDIUM_STRING_LEN];
}PartyMemInfoEx, *PPartyMemInfoEx;

typedef struct _stPartySetting
{
	DWORD dwPartyMemberCount;
	PartyMemInfo aryPartyMember[MAX_PARTY_USER_COUNT];

	DWORD bBanishIdlePlayer;
	DWORD bReorganizeParty;
	DWORD dwReoganizePartyInterval;
	DWORD dwReserveData[61];
} PartySetting, *PPartySetting;

typedef struct _stStarForceSetting
{
	DWORD bStarForce;
	DWORD dwStarForceLevel;
	DWORD dwStarForcePartyType;
	DWORD bStarForceAutoRecruit;
	DWORD bEnterBestStarForce;
	DWORD bUseStarForceParty;
	DWORD dwMaxStarLevel;
	DWORD aryReservedData[7];
} StarForceSetting, *PStarForceSetting;

typedef struct _stBuffSkillSetting
{
	DWORD bUseBuff;
	WCHAR szBuffName[MEDIUM_STRING_LEN];
} BuffSkillSetting, *PBuffSkillSetting;

typedef struct _stAttackSkillSetting
{
	DWORD bUseSkill;
	DWORD dwSkillInterval;
	WCHAR szSkillName[MEDIUM_STRING_LEN];
	DWORD bUseLevel;
	DWORD bContinueAttack;
	DWORD bPerfectAttack;
} AttackSkillSetting, *PAttackSkillSetting;

typedef struct _stHuntSetting
{
	DWORD bBuyHpPotion;
	DWORD dwHpPotionLevel;
	DWORD dwHpPotionCount;

	DWORD bUseHpPotion;
	DWORD dwHpValue;

	DWORD bBuyMpPotion;
	DWORD dwMpPotionLevel;
	DWORD dwMpPotionCount;

	DWORD bUseMpPotion;
	DWORD dwMpValue;

	DWORD bAutoBuff;
	BuffSkillSetting aryBuffSkill[GD_BUFF_SKILL_COUNT];
	AttackSkillSetting aryAttackSkill[GD_ATTACK_SKILL_COUNT];

	DWORD dwAutoHuntType;		// E_AutoHuntType
	DWORD dwAccessDistance;
	DWORD dwGameAutoLevel;

	DWORD bUseEquipedSkill;
	DWORD dwUseEquipedSkillLevel;

	DWORD dwUseEquipedSkillCoolTimeFrom;
	DWORD dwUseEquipedSkillCoolTimeTo;

	BYTE aryMount100LvSkill[GD_ATTACK_SKILL_COUNT + 1];

	DWORD bMountPetBuff;

	DWORD dwConvertAutoLevel;


	DWORD aryReservedData[2];
} HuntSetting, *PHuntSetting;

typedef struct _stHuntMapInfo
{
	DWORD dwMapIndex;
	DWORD dwHuntLevel;
} HuntMapInfo, *PHuntMapInfo;

typedef struct _stWorldHuntSetting
{
	DWORD		bSingleMoveChannel;
	DWORD		dwAutoUserCount;
	DWORD		bRequestParty;
	DWORD		bPartyMoveChannel;

	DWORD		dwPartyHuntMode;
	DWORD		bAutoParty;

	DWORD		bReservedVariable;	// Currently not using

	DWORD		dwHuntMapCount;
	HuntMapInfo aryHuntMapInfo[MAX_WORLD_MAP_COUNT];

	DWORD		bUseNoHuntTeleport;
	DWORD		dwNoHuntTelportTimeFrom;
	DWORD		dwNoHuntTelportTimeTo;

	DWORD aryReservedData[7];
} WorldHuntSetting, *PWorldHuntSetting;

typedef struct _stItemSetting
{
	DWORD dwBuffItemCount;
	WCHAR aryBuffItemNames[MAX_BUFF_ITEM_COUNT][MEDIUM_STRING_LEN];
	DWORD bAutoEquipPetAndBuff;
	DWORD bNoEquipPetBuff;
	DWORD bDeleteItems;

	DWORD aryReservedData[7];
} ItemSetting, *PItemSetting;

typedef struct _stScheduleSetting
{
	DWORD	dwHuntAreaCount0;
	WORD	aryHuntArea0[MAX_SCHEDULE_COUNT];
	DWORD	dwThresholdLevel0;
	DWORD	dwHuntAreaCount1;
	WORD	aryHuntArea1[MAX_SCHEDULE_COUNT];
	DWORD	dwThresholdLevel1;
	DWORD	dwHuntAreaCount2;
	WORD	aryHuntArea2[MAX_SCHEDULE_COUNT];

	DWORD	bAutoChangeCharacter;

	DWORD	bSkipDungeonTradePermit;

	DWORD	bAutoChangeCharacter2;
	DWORD	bAutoExitNoSchedule;

	DWORD	bDisconnectAfterFinish;
	DWORD	dwReconnectTime;
} ScheduleSetting, *PScheduleSetting;

typedef struct _stAuctonSetting
{
	DWORD bUse;
	DWORD bActionType;
	QWORD dwGoodsMinPrice;
	QWORD dwGoodsMaxPrice;
	QWORD dwLimitMoney;
	
	DWORD bBuyEquipWhenHaveNone;
	QWORD dwBuyForSellMinPrice;

	DWORD bStopAuctionByLimit;
	DWORD dwBuyCountLimit;

	DWORD bRegistBuyedItemFixedPrice;
	DWORD dwBuyedItemRegistMinPrice;
	DWORD dwBuyedItemRegistMaxPrice;

	DWORD aryReserved[27];
}AuctionSetting, *PAuctionSetting;

typedef struct _stForgeSetting
{
	DWORD bGetForgeBeltFromBox;
	DWORD bForgeBelt2Epic;
	DWORD bEnchantEpicBelt;
	DWORD bLevelUpFirst;

	DWORD bGetForgeGloveFromBox;
	DWORD bForgeGlove2Rare;
	DWORD bEnchantRareGlove;
	DWORD bForgeEpicUniqueGlove;

	DWORD bForgeWeapon;
	DWORD bForgeWeapon2Epic;
	DWORD bEnchantEpicWeapon;
	DWORD bComposeEpicWeapon;
	DWORD bForgeUniqueWeapon;

	DWORD bForgeExtraEquip;

	DWORD bForgeClothes;
	DWORD dwClothesForgeStartGrade;
	DWORD bLevelupClothes;
	DWORD bEnchantClothes;
	DWORD dwClothesEnchantLevel;

	DWORD bForgeCap;
	DWORD dwCapForgeStartGrade;
	DWORD bLevelupCap;
	DWORD bEnchantCap;
	DWORD dwCapEnchantLevel;

	DWORD bForgeShoes;
	DWORD dwShoesForgeStartGrade;
	DWORD bLevelupShoes;
	DWORD bEnchantShoes;
	DWORD dwShoesEnchantLevel;

	DWORD bForgeShoulder;
	DWORD dwShoulderForgeStartGrade;
	DWORD bLevelupShoulder;
	DWORD bEnchantShoulder;
	DWORD dwShoulderEnchantLevel;

	DWORD bForgeLongcoat;
	DWORD dwLongcoatForgeStartGrade;
	DWORD bLevelupLongcoat;
	DWORD bEnchantLongcoat;
	DWORD dwLongcoatEnchantLevel;

	DWORD bForgeSubWeapon;
	DWORD dwSubWeaponForgeStartGrade;
	DWORD bLevelupSubWeapon;
	DWORD bEnchantSubWeapon;
	DWORD dwSubWeaponEnchantLevel;

	DWORD dwEnchantStarforceLevel;
	DWORD bCheckEnchantMoney;
	DWORD dwEnchantMoneyAmount;

	DWORD dwWeaponStartStarforceLevel;
	DWORD dwLevelUpFMoney;
	DWORD bUpgradeLongcoat;

	DWORD bUseStarforceBeginner;
	DWORD dwStarforceBeginnerLevel;
	DWORD dwStarforceBeginnerEnchantLevel;
	DWORD dwStarforceBeginnerHuntLevel;
	DWORD bUseBestBeginnerStarforce;
	DWORD bShareEquipAbrasive;

	DWORD bEnchantWeapon;
	DWORD dwEnchantWeaponStarLevel;
	DWORD bEnchantGlove;
	DWORD dwEnchantGlovelStarLevel;
	DWORD bEnchantBelt;
	DWORD dwEnchantBeltStarLevel;
	DWORD bUseOnlyRedGold;
	DWORD bUseMesoDiscount;

	DWORD bStartSubWeapon;
	DWORD dwSubWeaponLimitMeso;
	DWORD bUseStarCatch;
	DWORD bStopAtEpicGrade;

	BYTE bRepairEquip;
	BYTE bCheckRepairMoney;
	BYTE bRepairOnlyRedGold;
	BYTE bBuySubWeaponBox;
	DWORD dwRepairMoneyVal;
	WORD bOpenSuperBox;
	WORD dwSuperBoxMeso;
	DWORD bDeleteEnchantSheet;
	DWORD dwRepairEquipLevel;
	DWORD dwSubWeaponBuyLevel;

	WORD bCheckLevelFMoney;
	WORD dwLevelUpFLevel;

	DWORD bUpgradeStarforce;
	DWORD dwUpgradeStartMoney;

	DWORD dwReserved[1];
}ForgeSetting, *PForgeSetting;

typedef struct _stAddtionalSetting
{
	DWORD bUseSetStealSkill;

	DWORD bUseLv1StealSkill;
	DWORD dwLv1StealSkillID;

	DWORD bUseLv30StealSkill;
	DWORD dwLv30StealSkillID;

	DWORD bUseLv60StealSkill;
	DWORD dwLv60StealSkillID;

	DWORD bUseLv100StealSkill;
	DWORD dwLv100StealSkillID;

	DWORD bUseToggleHunt;	// Not Using
	DWORD dwToggleAutoHuntMin;
	DWORD dwToggleAutoHuntMax;
	DWORD bUseToggleHuntSleep;
	DWORD dwToggleSleepTime;
	DWORD bUseToggleHuntManual;
	DWORD dwToggleManualTime;

	DWORD bUseEpisodeDealy;
	DWORD dwEpisodeDelayFrom;
	DWORD dwEpisodeDelayTo;

	DWORD dwExpeditionDGStartTime12;
	DWORD dwExpeditionDGStartTime20;

	DWORD dwEliteDGPartyMemberCnt;
	DWORD bEliteGetAddReward;
	DWORD dwEliteAddRewardAmount;

	HuntMapInfo aryHuntMapExInfo[MAX_WORLD_MAP_EX_COUNT];
	DWORD bEliteEnterChaos;

	DWORD dwMParkEnterCount;
	DWORD dwMParkStartTime;

	DWORD bEliteQuickEnter;
	DWORD bEliteRetryOnReward;

	DWORD bUseContinuousSkillLimit;
	DWORD dwContinuosSkillUseMin;
	DWORD dwContinuosSkillUseMax;

	DWORD bUseStationHunt;
	DWORD bUse75StarforceStationHunt;

	DWORD bCheckStorageStart;
	DWORD dwStorageStartMoney;
	AttackSkillSetting aryAttackExSkill[GD_ATTACK_EX_SKILL_COUNT];
	DWORD aryMount100LvSkill[GD_ATTACK_EX_SKILL_COUNT];

	BuffSkillSetting aryBuffExSkill[GD_BUFF_EX_SKILL_COUNT];
	DWORD bHuntMiniBeforeLogout;

	DWORD bDoExpCircuit;
	DWORD aryGoExpDungeon[4];
	DWORD dwMinPartyMemberCnt;

	DWORD dwHPPotionStepLevel1;
	DWORD dwHPPotionStepLevel2;
	DWORD dwHPPotionStepLevel3;
	DWORD dwHPPotionStep1;
	DWORD dwHPPotionStep2;
	DWORD dwHPPotionStep3;
	DWORD dwHPPotionStep4;

	DWORD dwMPPotionStepLevel1;
	DWORD dwMPPotionStepLevel2;
	DWORD dwMPPotionStepLevel3;
	DWORD dwMPPotionStep1;
	DWORD dwMPPotionStep2;
	DWORD dwMPPotionStep3;
	DWORD dwMPPotionStep4;

	DWORD dwStorageMoneyRemain;
	DWORD bCheckStorageBonus;
	DWORD dwStorageStartBonus;
	DWORD dwStorageBonusRemain;
	DWORD nDailyInitTime;
	DWORD bConvertToStartNo; // bResetRange
	DWORD nRestRangeVal;

	int nDelItemCount;
	WCHAR aryDelItemList[MAX_SKILL_COUNT][SHORT_STRING_LEN];

	BYTE aryReserved[3836];
}AdditionalSetting, * PAdditionalSetting;

typedef struct _stShopSetting
{
	DWORD bBuyDailyDGSheet;
	DWORD	nBuyDailyDGCount;

	DWORD bBuyMiniDGSheet;
	DWORD nBuyMiniCount;

	DWORD bBuyPyramidSheet;
	DWORD nBuyPyramidCount;
	
	DWORD bBuyMulungSheet;
	DWORD nBuyMulungCount;

	DWORD bBuyEvolvingSheet;
	DWORD nEvolvingCount;

	DWORD bNoBuyAfterAuction;

	DWORD bBuyPyramidForRepair;
}ShopSetting, * PShopSetting;

typedef struct _stAutoSetting
{
	MajorSetting		stMajorSetting;
	DungeonSetting		stDungeonSetting;
	StarForceSetting	stStarForceSetting;
	PartySetting		stPartySetting;
	HuntSetting			stHuntSetting;
	WorldHuntSetting	stWorldHuntSetting;
	ItemSetting			stItemSetting;
	ScheduleSetting		stScheduleSetting;
	AuctionSetting		stAuctionSetting;
	ForgeSetting		stForgeSetting;
	AdditionalSetting	stAdditionalSetting;
	ShopSetting			stShopSetting;
} AutoSetting, *PAutoSetting;

typedef struct _stWorldMapName
{
	WCHAR szWorldGroupSet[MEDIUM_STRING_LEN];
	WCHAR szWorldGroup[MEDIUM_STRING_LEN];
	WCHAR szWorld[MEDIUM_STRING_LEN];
} WorldMapName, *PWorldMapName;

typedef struct _stCharacterSlotInfo
{
	UINT_PTR dwCharacterData;
	UINT_PTR dwCharacterPlayerInfo;
	QWORD qwCharacterNo;
	WCHAR szCharacterName[MEDIUM_STRING_LEN];
	DWORD dwLevel;
	BOOL bBurning;
}CharacterSlotInfo, *PCharacterSlotInfo;

typedef struct _stAuctionItem
{
	UINT_PTR	dwAuctionItem;
	QWORD		dwAuctionNo;
	QWORD		dwSellPrice;
	QWORD		dwCharNo;
	DWORD		dwSellState;
	QWORD		dwCreateTime;
	UINT_PTR	qwItemPtr;
	UINT_PTR	qwItemBase;
	QWORD		dwItemNo;
	UINT_PTR	qwItemFlyweight;
	UINT_PTR	qwEquip;
	DWORD		dwItemIndex;
	int			nItemUpgradeLevel;
	DWORD		dwEquipLevel;
	DWORD		dwItemGrade;
	DWORD		dwItemJob;
	WCHAR		szItemEnName[MEDIUM_STRING_LEN];
	WCHAR		szItemKrName[MEDIUM_STRING_LEN];
	WCHAR		szTypeName[MEDIUM_STRING_LEN];
	WCHAR		szTypeEnName[MEDIUM_STRING_LEN];
} AuctionItem, *PAuctionItem;


typedef struct _stRegistSellItem
{
	QWORD dwCharNo;
	QWORD dwItemNo;
	QWORD dwSellPrice;
	WCHAR	szItemName[MEDIUM_STRING_LEN];
	WCHAR	szItemEnName[MEDIUM_STRING_LEN];
	WCHAR	szTypeName[MEDIUM_STRING_LEN];
	WCHAR	szTypeEnName[MEDIUM_STRING_LEN];
	DWORD dwLevel;
	DWORD dwGrade;
	DWORD dwJob;
	QWORD dwCreateTime;
	DWORD bRegistered;
	int nGameNoToBuy;
} RegistSellItem, *PRegistSellItem;

typedef struct _stRegistSellInfo
{
	DWORD dwEmulNo;
	DWORD dwCount;
	RegistSellItem aryItems[MAX_AUCTION_REGIST_COUNT];
} RegistSellInfo, *PRegistSellInfo;

struct _stSkillData
{
	WCHAR		wszTwSkillName[MEDIUM_STRING_LEN];
	char szSkillName[MAX_STRING_LEN];
	char szKrSkillName[MEDIUM_STRING_LEN];
	char szType[32];
	DWORD dwId;
	int nMaxLevel;
	int	nLearnLevel;
	int nGrade;
	int bSkillingCancel;
};

typedef struct _stUPanel
{
	UINT_PTR dwUPanel;
	int nControlCount;
	UINT_PTR aryControls[MAX_CONTROL_COUNT];
	int nDepthLayer;
	BOOL bIsNeedBackground;
	char szPanelName[LONG_STRING_LEN];
}UPanel, * PUPanel;

typedef struct _stAutoHuntData_D
{
	int	nCharacterCount;
	WCHAR aryGameOverCharac[MAX_CHARACTER_SLOT_COUNT][SHORT_STRING_LEN];
}AutoHuntData_D;

typedef struct _stCharacLogData
{
	int	nUserCount;
	WCHAR aryActionCompleted[MAX_DEVICE_NO][SHORT_STRING_LEN];
}CharacLogData;

typedef struct _stTimeValue
{
	int nDate;
	int nHour;
	int nMinute;
}TimeValue;

typedef struct _RotAccData
{
	DWORD	bEndAccount;
	WCHAR szGameAccount[MEDIUM_STRING_LEN];
	BOOL	aryEndAutoPlay[MAX_CHARACTER_SLOT_COUNT];
	int		nLastConCharacIdx;
	QWORD	qwAutoExpireTime;
}RotAccData, *PRotAccData;

typedef struct _stGameSaveData
{
	WCHAR szGameAccount[MEDIUM_STRING_LEN];
	AutoHuntData_D stAutoHuntData;
	CharacLogData stSkillSetComplete;
	TimeValue stLastSaveTick;
	int			nSavedRotateCount;
	int			nCurOnlineAccIdx;
	RotAccData aryRotateData[MAX_ROTATE_COUNT];
}GameSaveData;

typedef struct _stAccountData
{
	int	nGameNo;
	int nSubNo;
	int nActiveCharcNo;
	WCHAR wszAccountName[MEDIUM_STRING_LEN];
	BlockTime stBlockedTime;
	int		nRemainTime;
	WCHAR	szCard[GD_SHORT_STR_LEN];
	WCHAR	szRegion[GD_TINY_STR_LEN];
	WCHAR	szServer[GD_TINY_STR_LEN];
	EmulInfo arySlotData[MAX_CHARAC_SLOT_COUNT_PAGE];
}AccountData, *PAccountData;

typedef struct _stPCGameData
{
	WCHAR wszPCName[MEDIUM_STRING_LEN];
	AccountData m_aryAccountData[MAX_DEVICE_NO_EX][MAX_ROTATE_COUNT];
}PCGameData, * PPCGameData;