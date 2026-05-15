#pragma	once

#define ARM_ENGINE
#define PSEUDO_PARAM_MODE	0
#define CHARACTER_CREATE_DEBUG	0
#define NEW_VERSION_PATCH	0		// It must be activated when patch is in taken





#ifdef _DEBUG
#define	DEBUG_MODE			1
#else
#define	DEBUG_MODE			0
#endif





#ifdef _DEBUG
#define PRODUCT_LOG_MODE	1
//#define NO_AUTOPLAY_TEST
#else
#define PRODUCT_LOG_MODE	0
#endif


//#define NEW_AUTH_TEST_MODE




//#define USE_MULTI_MODE

#define ENGINE_AUTH_MODE	0


#define GD_ENGINE_WORK		1
#define NO_REALTIME_AUTH_MODE	0

#define WCHAR		wchar_t
#define QWORD unsigned __int64


#define	HOST_SOCKET_PORT				23748


#define	SHORT_STRING_LEN		32
#define	MEDIUM_STRING_LEN		64
#define	LONG_STRING_LEN			128
#define	MAX_STRING_LEN			256
#define PACKET_BUFF_LEN			1024
#define MAX_READ_LEN			1026
#define MAX_BUFF_LEN			1024 * 4
#define MD5_RESULT_LEN			16
#define MAX_STARFORCE_PARTY_COUNT	20
#define MAX_UPANEL_COUNT		100
#define MAX_CONTROL_COUNT		20
#define MAX_CHARAC_NAME_LEN		32
#define MAX_CARD_LEN			32

#define MAX_SERVER_COUNT				10
#define	MAX_DEVICE_NO					150
#define MAX_DEVICE_NO_EX				50
#define MAX_ROTATE_COUNT				15
#define MAX_ROTATE_COUNT_LIMIT			10
#define	MAX_LOG_LEN						128
#define	MAX_LOG_COUNT					1000
#define MAX_ZHONGKONG_CHARAC_COUNT		4
#define MAX_CON_CLIENT_COUNT			10




#define MAX_CHARACTER_SLOT_COUNT		20
#define MAX_CHARAC_SLOT_COUNT_PAGE		7
#define MAX_ITEM_COUNT					2000
#define MAX_BUFF_ITEM_COUNT				200
#define MAX_SKILL_COUNT					100
#define TOTAL_SKILL_COUNT				500
#define MAX_BUFF_COUNT					30
#define MAX_SHOP_ITEM_COUNT				100
#define MAX_CHANNEL_COUNT				200
#define MAX_PARTY_USER_COUNT			10
#define MAX_GAME_OBJECT_COUNT			1000
#define MAX_MAP_NPC_COUNT				100
#define MAX_AUTO_PLAY_TIME				360 * 60
#define MAX_DUTY_COUNT					200
#define MAX_WORLD_MAP_COUNT				550 
#define MAX_WORLD_MAP_EX_COUNT			600
#define MAX_SKILL_SLOT_COUNT			32
#define MAX_FEVER_BUFF_INFO_COUNT		10
#define MAX_DISCONNECT_WAIT_TIME		3 * 60 * 1000
#define MAX_GAME_PING_TIME				60 * 1000
#define FAST_ENGINE_INTERVAL			300
#define SLOW_ENGINE_INTERVAL			500
#define MIN_ACCESS_DISTANCE				6
#define MAX_ACCESS_DISTANCE				22
#define MAX_GAME_USER_LOOKUP_COUNT		10
#define MAX_PARTY_MEMBER_COUNT			6
#define MAX_PARTY_GROUP_COUNT			20
#define GD_BUFF_SKILL_COUNT				9
#define GD_ATTACK_SKILL_COUNT			7
#define GD_ATTACK_EX_SKILL_COUNT		11
#define GD_BUFF_EX_SKILL_COUNT			12
#define MAX_AUCTION_REGIST_COUNT		15
#define MAX_AUCTION_BUY_COUNT			10
#define AUCTION_TRADE_MINI_COST			4000 * 10000
#define GD_OPEN_NORMAL_BOX_BASE_MONEY	100 * 10000
#define GD_LEVELUP_ITEM_MONEY_LIMIT		200 * 10000
#define GD_ENCHANT_ITEM_MONEY_MIN		200 * 10000
#define GD_ENCHANT_ITEM_MONEY_RICH		500 * 10000
#define GD_RANKUP_ITEM_MONEY_LIMIT		100 * 10000
#define GD_COMPOSE_ITEM_MONEY_LIMIT		200 * 10000
#define GD_BUY_NEW_TREASUREBOX_LIMIT	6500 * 10000
#define GD_DEPOSIT_MESO_BY_SCHEDULE		1 * 10000
#define GD_STANDARD_ENCHANT_LEVEL		20
#define GD_CHARACTER_CHANGE_RANGE		18


#define LD_BUY_POTION_MIN_COUNT				30
#define LD_CONNECT_REWARD_CHECK_INTERVAL	1000 * 60
#define LD_MAX_SELL_COUNT					3
#define MAX_DATA_LINE_LEN					512

//#define GD_INVEN_FULL_DETECT_SLOT_COUNT	150
#define GD_INVEN_FULL_DETECT_SLOT_COUNT	11
#define GD_AUCTION_WEAPON_SUB_CATEGORY_COUNT	22
#define GD_AUCTION_ARMOR_SUB_CATEGORY_COUNT		7
#define MAX_MEMO_SAMPLE_COUNT			23685
#define MAX_SCHEDULE_COUNT				28
#define GD_DECK_PET_COUNT				3
#define GD_MAX_PET_COUNT				100

#define GD_STR_EMUL_SHARED_FOLDER			_T("lord")
#define GD_STR_ENGINE_SETTING_FILE_NAME		_T("setting")
#define	GD_STR_AUTO_WORK_PATH				_T("/data/data/com.facebook.lite")
#define GD_STR_AUTO_WORK_SETTING_NAME		_T("_bpcache")
#define	ADDR_HOST_IP_NOX_DEFAULT			"172.17.99.2"
#define	ADDR_HOST_IP_MOMO_DEFAULT			"172.16.2.2"
#define	ADDR_HOST_IP_MOMO_DEFAULT_SUB		"172.16.1.2"
#define GD_DEFAULT_RESOLUTION_X				960
#define GD_DEFAULT_RESOLUTION_Y				540
#define GD_DEFAULT_RESOLUTION_DPI			160


#define Proc_Continue	FALSE
#define Proc_Return		TRUE

#define GD_STR_MAPLE_LIB_PATH			_T("/data/data/com.nexon.maplem.global/lib/")
#define GD_STR_MAPLE_LIB_APP_PATH1		_T("/data/app/com.nexon.maplem.global-1/lib/arm/")
#define GD_STR_MAPLE_LIB_APP_PATH2		_T("/data/app/com.nexon.maplem.global-2/lib/arm/")
#define GD_STR_OPTION_ROOT_SETTING_PATH	L"Option_Root.txt"
#define GD_STR_ITEM_OPTION_ROOT_SYMBOL	"Default_Option_0,2"	//	_T("OtherEffectAlpha,0")
#define GD_STR_FRAME_30FPS_SETTING_LINE	"Framerate,0"
#define GD_STR_FRAME_60FPS_SETTING_LINE	"Framerate,1"
#define GD_STR_SELLITEM_SETTING_KEYWORD	"SellItemAutoSetting_"
#define GD_STR_DISASSEM_SETTING_KEYWORD	"DisassemAutoSetting_"
#define GD_STR_DISASSEM_SETTING_SAMPLE	_T(",Weapon:Armor:/Normal:Rare:Epic:/None:Rare:Epic:Unique:Legendary:/-1")
#define GD_KR_STR_SKILL_TYPE_ACTIVE		L"Active"
#define GD_KR_STR_SKILL_TYPE_BUFF		L"Buff"
#define GD_KR_STR_SKILL_TYPE_PASSIVE	L"Passive"

#define GD_STR_ENGINE_FILE_NAME			_T("libFZG.so")
#define GD_STR_PSEUDO_ENGINE_FILE_NAME	_T("libFZG.so")
#define GD_STR_INJECTER_FILE_NAME		_T("bpconf")
#define GD_STR_INJECT_BRIDGE_NAME		_T("libvcore.so")
#define GD_STR_INJECT_EMUL_PATH			_T("/data/app-lib/")
#define GD_STR_INJECT_GAME_LIB_PATH		_T("/data/data/com.nexon.maplem.global/lib/")

#define GD_EN_STR_SKILL_TYPE_ACTIVE		L"SkillType_Active"
#define GD_EN_STR_SKILL_TYPE_BUFF		L"SkillType_Buff"


#define GD_EN_STR_SKILL_TYPE_PASSIVE	L"SkillType_Passive"

#define GD_STR_PSEUDO_RECAPTCHA_URL		"http://jiankong.applinzi.com/recaptcha.html"
#define MAX_CAPTCHA_RESPONSE_LEN		512

//#define A_UTH_SVR_IP_JP		"35.189.136.182"
#define AUTH_SVR_IP_AMERICA			"23.225.146.218"
#define AUTH_SVR_IP_HONGKONG		"47.244.30.37"
#define AUTH_SVR_IP_HONGKONG2		"193.227.103.55"
#define AUTH_SVR_IP_SHANGHAI		"47.103.98.168"

#define AUTH_SVR_IP_TEST			"47.75.213.176"

#define AUTH_SVR_PORT	11098

#ifndef _countof
#define _countof(arrayX) (sizeof(arrayX)/sizeof(arrayX[0]))
#endif

enum E_HuntStatus
{
	e_HuntStatus_Decide,
	e_HuntStatus_Quest,
	e_HuntStatus_Mini,
	e_HuntStatus_Daily,
	e_HuntStatus_Elite,
	e_HuntStatus_Pyramid,
	e_HuntStatus_Mulung,
	e_HuntStatus_Pirate,
	e_HuntStatus_Monster,
	e_HuntStatus_OpenTreasure,
	e_HuntStatus_Evolving,
	e_HuntStatus_StarForce,
	e_HuntStatus_World,
	e_HuntStatus_Deposit_Meso,
	e_HuntStatus_Episode,
	e_HuntStatus_DutyHunt,
	e_HuntStatus_JewelCombine,
	e_HuntStatus_GuildLadder,
	e_HuntStatus_Expedition,
	e_HuntStatus_Dimension,
	e_HuntStatus_Cooking,
	e_HuntStatus_MonsterPark,
	e_HuntStatus_ExpTimeDungeon,
	e_HuntStatus_ChangeCharacter,
	e_HuntStatus_AdventureYard,
	e_HuntStatus_PetEquip,
	e_HuntStatus_Num,
};

enum E_MEMORY_ADDRESS_TYPE
{
	e_IDA_Address,
	e_Memory_Address
};

enum E_EmulatorType
{
	e_EmulatorType_Momo = 0,
	e_EmulatorType_Nox,
	e_EmulatorType_Num,
};

enum E_Day_Of_Week
{
	e_Day_Monday,
	e_Day_Tuesday,
	e_Day_Wednesday,
	e_Day_Thursday,
	e_Day_Friday,
	e_Day_All,
	e_Day_Week_Num,
};

enum E_DailyDifficulty
{
	e_DailyDifficulty_Normal,
	e_DailyDifficulty_Hard,
	e_DailyDifficulty_VeryHard,
	e_DailyDifficulty_Hell,
	e_DailyDifficulty_Default,
	e_DailyDifficulty_Num
};

enum E_EliteDifficulty
{
	e_EliteDifficulty_Normal,
	e_EliteDifficulty_Hard,
	e_EliteDifficulty_Num
};

enum E_NetPyramid_Difficulty
{
	//e_NetPyramid_Normal,
	e_NetPyramid_Hard,
	e_NetPyramid_Chaos,
	//e_NetPyramid_Hell,
	e_NetPyramid_Difficulty_Num
};

enum E_ExpeditionDifficulty
{
	e_ExpeditionDifficulty_Normal,
	e_ExpeditionDifficulty_Hard,
	e_ExpeditionDifficulty_Chaos,
	e_ExpeditionDifficulty_Num
};

enum E_WeekType
{
	e_WeekType_Monday,
	e_WeekType_Tuesday,
	e_WeekType_Wednesday,
	e_WeekType_Thursday,
	e_WeekType_Friday,
	e_WeekType_Num,
};

enum E_Mini_DG_PlayTime
{
	e_Mini_PlayTime_15M,
	e_Mini_PlayTime_30M,
	e_Mini_PlayTime_60M,
	e_Mini_PlayTime_120M,
	e_Mini_PlayTime_Num,
};

enum E_Mini_DG_Booster
{
	e_Mini_Booster_Attack,
	e_Mini_Booster_Armor,
	e_Mini_Booster_Move,
	e_Mini_Booster_Monster,
	e_Mini_Booster_Metho,
	e_Mini_Booster_Item,
	e_Mini_Booster_Num,
};

enum E_ContinentType
{
	e_ContinentType_America,
	e_ContinentType_Europe,
	e_ContinentType_Asia1,
	e_ContinentType_Asia2,
	e_ContinentType_Num,
};

enum E_PartyHunt_Type
{
	e_PartyHunt_NoHunt,
	e_PartyHunt_Fixed,
	e_PartyHunt_Random,
	e_PartyHunt_EmulBtn,
	e_PartyHunt_Starforce,
	e_PartyHunt_Type_Num
};

enum E_RestRewardType
{
	e_RestRewardType_Exp,
	e_RestRewardType_Material,
	e_RestRewardType_Metho,
	e_RestRewardType_Num
};

enum E_AutoHuntType
{
	e_AutoHuntType_Game = 0,
	e_AutoHuntType_Self,
	e_AutoHuntType_Mix,
	e_AutoHuntType_Convert,
	e_AutoHuntType_Toggle
};

enum E_HuntArea
{
	e_HuntArea_Quest = 0,
	e_HuntArea_Daily,
	e_HuntArea_Mini,
	e_HuntArea_Elite,
	e_HuntArea_Mulung,
	e_HuntArea_StarForce,
	e_HuntArea_StarForce_NoHunt,
	e_HuntArea_StarForce_OnlyAuto,
	e_HuntArea_World,
	e_HuntArea_World_NoHunt,
	e_HuntArea_World_OnlyAuto,
	e_HuntArea_Evolving,
	e_HuntArea_Pyramid,
	e_HuntArea_Monster,
	e_HuntArea_OpenTreasure,
	e_HuntArea_Deposit_Meso,
	e_HuntArea_Episode,
	e_HuntArea_DailyHunt,
	e_HuntArea_JewelCombine,
	e_HuntArea_GuildLadder,
	e_HuntArea_Dimension,
	e_HuntArea_Expedition,
	e_HuntArea_Cooking,
	e_HuntArea_MonsterPark,
	e_HuntArea_ExpTimeDungeon,
	e_HuntArea_1stEpisode,
	e_HuntArea_2ndEpisode,
	e_HuntArea_ChangeCharacter,
	e_HuntArea_AdventureYard,
	e_HuntArea_StarForce_Offline,
	e_HuntArea_PetEquip,
	e_HuntArea_Num,
};

// public const Type PartyInvite = ;
enum E_ChatData_Type
{
	e_ChatDataType_None = 0,
	e_ParyInvite = 8,
	e_FriendInvite = 9,
	e_AutoPartyJoin = 12,
	e_AutomaticJoinPossbleParty = 13,
};

enum E_DungeonEnterType
{
	e_DungeonEnterType_One,
	e_DungeonEnterType_Free,
	e_DungeonEnterType_All,
	e_DungeonEnterType_Num,
};

enum E_PotionBuyType
{
	e_PotionBuyType_Equal = 0,
	e_PotionBuyType_Low1,
	e_PotionBuyType_Low2,
	e_PotionBuyType_Low3,
	e_PotionBuyType_Low4,
	e_PotionBuyType_Low5,
	e_PotionBuyType_Low6,
	e_PotionBuyType_Num,
};

enum E_RaceType
{
	e_RaceType_Adventurer = 1,
	e_RaceType_Cygnus = 2,
	e_RaceType_Aran = 3,
	e_RaceType_Mercedes = 4,
	e_RaceType_Evan = 5,
	e_RaceType_Luminous = 6,
	e_RaceType_Phantom = 7,
	e_RaceType_Eunwol = 8,
	e_RaceType_Resistance = 9,
	e_RaceType_Demon = 10,
	e_RaceType_Xenon = 11,
	e_RaceType_Cannoneer = 12,
	e_RaceType_Kaiser = 13,
	e_RaceType_AngelicBuster = 14,
	e_RaceType_PathFinder = 15,
	e_RaceType_DualBlade = 16,
	e_RaceType_Kinesis = 17,
	e_RaceType_Ark = 18,
	e_RaceType_SiaAstelle = 21,
	e_RaceType_Kanna = 0x3EB,
	e_RaceType_Hoyoung = 0x3EC,
	e_RaceType_Hayato = 0x3ED,
	e_RaceType_Erel = 25,
	e_RaceType_Lel = 0x1B,
	e_RaceType_Lynn = 0x44D,
	e_RaceType_Kain = 0x18,
	e_RaceType_Num,
};

enum E_JobBranch_Type
{
	e_JobBranch_Warrior,
	e_JobBranch_Archer,
	e_JobBranch_Thief,
	e_JobBranch_Magician,
	e_JobBranch_Pirate,
	e_JobBranch_Num
};

enum E_JobType
{
	e_JobType_None				= 0,
	e_JobType_DarkKnight		= 1,	// 모험가/다크나이트	黑騎士
	e_JobType_BowMaster			= 2,	// 모험가/보우마스터	箭神
	e_JobType_NightLord			= 3,	// 모험가/나이트로드	夜使者
	e_JobType_Bishop			= 4,	// 모험가/비숍	主教
	e_JobType_Corsair			= 5,	// 모험가/캡틴	槍神
	e_JobType_DawnWarrior		= 6,	// 시그너스/소울마스터	聖魂劍士
	e_JobType_WindArcher		= 7,	// 시그너스/윈드브레이커	破風使者
	e_JobType_NightWalker		= 8,	// 시그너스/나이트워커	暗夜行者
	e_JobType_BlazeWizard		= 9,	// 시그너스/플레임위자드	烈焰巫師
	e_JobType_ThunderBreaker	= 10,	// 시그너스/스트라이커	閃雷悍將
	e_JobType_Aran				= 11,	// 아란	狂狼勇士
	e_JobType_Mercedes			= 12,	// 메르세데스	精靈遊俠
	e_JobType_Evan				= 13,	// 에반	龍魔導士
	e_JobType_Luminous			= 14,	// 루미너스 夜光
	e_JobType_Hero				= 15,	// 모험가/히어로	英雄
	e_JobType_Marksman			= 16,	// 모험가/신궁	神射手
	e_JobType_Shadower			= 17,	// 모험가/섀도어	暗影神偷
	e_JobType_Paladin			= 18,	// 모험가/팔라딘	聖騎士
	e_JobType_ArchMage			= 19,	// 모험가/아크메이지(썬,콜)	大魔導士(冰、雷) bvf
	e_JobType_buccaneer			= 20,	// 모험가/바이퍼	拳霸
 	e_JobType_Phantom			= 21,	// 팬텀	幻影俠盜
 	e_JobType_EunWol			= 22,	// 은월 隱月
 	e_JobType_BattleMage		= 23,	// 배틀메이지 炼狱巫师 末日反抗军
	e_JobType_Mechanic			= 24,	// 메카닉 機甲戰神
	e_JobType_WildHunter		= 25,	// 와일드헌터 狂豹獵人
	e_JobType_ArchMage_Fire		= 26,	// 모험가/아크메이지(불,독)	大魔導士(火、毒)
	e_JobType_DemonSlayer		= 27,	// 데몬슬레이어 惡魔殺手
	e_JobType_DemonAvenger		= 28,	// 데몬어벤져 惡魔復仇者
	e_JobType_Xenon				= 29,	// 제논 傑諾 Xenon
	e_JobType_Cannoneer			= 30,	// 重砲指揮官 Cannoneer 캐논슈터
	e_JobType_Kaiser			= 31,	// 카이저 凱撒 Kaiser
	e_JobType_AngelicBuster		= 32,	// 엔젤릭버스터 天使破壞者 AngelicBuster
	e_JobType_PathFinder		= 33,	// 開拓者 PathFinder 개척자
	e_JobType_DualBlade			= 34,	// 影武者 DualBlade 듀얼블레이드
	e_JobType_Kinesis			= 35,	// 凱內西斯 Kinesis 키네시스
	e_JobType_Blaster			= 36,	// 爆拳槍神 Blaster 블래스터
	e_JobType_Ark				= 37,	// 亞克 Ark 아크
	e_JobType_SiaAstelle		= 40,	// 施亞 SiaAstelle 시아 아스텔
	e_JobType_Hoyoung			= 41,	// 虎影 Hoyoung 호영
	e_JobType_Kanna				= 0x65,	// 陰陽師 Kanna 칸나
	e_JobType_Hayato			= 0x66,	// 劍豪 Hayato 하야토
	e_JobType_Erel				= 44,	// 葉裡 Erel
	e_JobType_Lynn				= 0x67,	// 琳恩 Lynn 琳恩
	e_JobType_Lel				= 46, // 艾伊爾 Lel
	e_JobType_Kain				= 43, // 凱殷 Kain
	e_JobType_Num				= 46
};

enum E_CharacterGender
{
	e_CharacterGender_Male = 1,
	e_CharacterGender_Female = 2,
	e_CharacterGender_Num = 3,
};

enum E_Equip_Grade
{
	e_Equip_None = 0,
	e_Equip_Normal = 1,
	e_Equip_Rare = 2,
	e_Equip_Epic = 3,
	e_Equip_Unique = 4,
	e_Equip_Legendary = 5,
	e_Equip_Mythic = 6,
	e_Equip_Ancient = 7,
	E_Equip_Grade_Num
};

enum E_TREASURE_STATUS
{
	e_TreasureStatus_None,
	e_TreasureStatus_Decide,
	e_TreasureStatus_OpenDialog,
	e_TreasureStatus_ClickBox,
	e_TreasureStatus_CloseResult,
	e_TreasureStatus_CloseDialog,
	e_TreasureStatus_Num,
};

enum E_Auction_MainCategory
{
	e_AuctionMain_Category_Weapon,
	e_AuctionMain_Category_Amor,
	e_AuctionMain_Category_Codi,
	e_AuctionMain_Category_Supplies,
	e_AuctionMain_Category_Collabo,
	e_AuctionMain_Category_Count,
};

#define GD_STARFORCE_LEVEL_COUNT		34
static int g_aryStarforceField[] = {
	40,
	45,
	55,
	65,
	75,
	80,
	90,
	105,
	110,
	113,
	115,
	118,
	120,
	123,
	126,
	128,
	130,
	133,
	136,
	139,
	142,
	144,
	147,
	150,
	153,
	158,
	165,
	168,
	171,
	174,
	177,
	180,
	184,
	194
};

enum E_REGISTER_TYPE
{
	e_Reg_RAX = 0,
	e_Reg_RBX,
	e_Reg_RCX,
	e_Reg_RDX,
	e_Reg_RSI,
	e_Reg_RDI,
	e_Reg_RIP,
	e_Reg_RSP,
	e_Reg_RBP,
	e_Reg_RFL,
	e_Reg_R8,
	e_Reg_R9,
	e_Reg_R10,
	e_Reg_R11,
	e_Reg_R12,
	e_Reg_R13,
	e_Reg_R14,
	e_Reg_R15,
	e_Reg_Arg5,
	e_Reg_Arg6,
	e_Reg_Count,
};

enum E_SIGN_TYPE
{
	e_Sign_Plus = 0,
	e_Sign_Minus,
	e_Sign_Count,
};

enum E_DATA_VALUE_TYPE
{
	e_DVT_BIT = 0,
	e_DVT_BYTE,
	e_DVT_WORD,
	e_DVT_DWORD,
	e_DVT_DWORD64,
	e_DVT_Count,
};