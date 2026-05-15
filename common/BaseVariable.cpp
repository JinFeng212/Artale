#include "stdafx.h"
#include "BaseVariable.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

TCHAR g_aryAdbPrefix[e_EmulatorType_Num][MAX_STRING_LEN] = { _T(""), _T("nox_") };
int g_aryRamSize[GD_RAM_SIZE_COUNT] = { 256, 512, 768, 1024, 1536, 2048, 3072, 4096, 8192 };
TCHAR g_aryDailyDifficulty[e_DailyDifficulty_Num][MEDIUM_STRING_LEN] = { _T("困難"), _T("非常困難"), _T("地獄"), _T("混沌"), _T("默認") };
TCHAR g_aryEliteDifficulty[e_EliteDifficulty_Num][MEDIUM_STRING_LEN] = { _T("普通"), _T("困難") };
TCHAR g_aryPyramidDifficulty[e_NetPyramid_Difficulty_Num][MEDIUM_STRING_LEN] = { /*_T("普通"), */_T("困難"), _T("混亂")/*, _T("地獄") */};
TCHAR g_aryExpeditionDifficulty[e_ExpeditionDifficulty_Num][MEDIUM_STRING_LEN] = { _T("普通"), _T("困難"), _T("混亂") };
TCHAR g_aryWeekTypeString[e_Day_Week_Num][MEDIUM_STRING_LEN] = { _T("週一"), _T("週二"), _T("週三"), _T("週四"), _T("週五"), _T("全週")};
TCHAR g_aryContinentString[e_ContinentType_Num][MEDIUM_STRING_LEN] = { _T("美國"), _T("歐洲"), _T("亞洲1"), _T("亞洲2") };
TCHAR g_aryServerString[e_ContinentType_Num][MAX_SERVER_COUNT][MEDIUM_STRING_LEN] = 
{
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜"), _T("艾里西溫"), _T("依諾西斯") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜"), _T("艾里西溫"), _T("依諾西斯"), _T(""), _T("温迪亞"), _T("凯伊尼") },
	{ _T("聯盟"), _T("傑尼斯"), _T("克羅亞"), _T("斯卡尼亞"), _T("露娜") }
};

int g_aryServerCountByContinent[e_ContinentType_Num] = { 4, 4, 10, 5 };
TCHAR g_aryPartyHuntType[e_PartyHunt_Type_Num][MEDIUM_STRING_LEN] = { _T("不組隊"), _T("本機"), _T("隨機"), _T("本機PLUS"), _T("星力組隊") };
char g_aryContinentPattern[e_ContinentType_Num][MEDIUM_STRING_LEN] = { "LiveNA", "LiveEU", "LiveAsia1", "LiveAsia2" };
TCHAR g_aryDungeonEnterString[e_DungeonEnterType_Num][MEDIUM_STRING_LEN] = { _T("只刷壹次"), _T("只刷免費"), _T("刷全部") };
TCHAR g_aryMiniTimeString[e_Mini_PlayTime_Num][MEDIUM_STRING_LEN] = { _T("7分鐘"), _T("15分鐘"), _T("30分鐘"), _T("120分鐘") };
TCHAR g_aryBuyPotionLevelString[e_PotionBuyType_Num][MEDIUM_STRING_LEN] = { _T("3階段"), _T("4階段"), _T("5階段"), _T("6階段"), _T("7階段"), _T("8階段"), _T("9階段") };
TCHAR g_aryRestRewardString[e_RestRewardType_Num][MEDIUM_STRING_LEN] = { _T("經驗值"), _T("材料"), _T("金幣") };
TCHAR g_aryHuntAreaString[e_HuntArea_Num][MEDIUM_STRING_LEN] = 
{
	_T("主線任務"), 
	_T("每日地下城"), 
	_T("迷你副本"), 
	_T("精英副本"), 
	_T("武陵道场"),
	_T("星力战场"),
	_T("星力战场發呆"),
	_T("AUTO星力战场"),
	_T("世界狩獵"),
	_T("世界狩獵發呆"),
	_T("AUTO世界狩猎"),
	_T("進化系統"),
	_T("奈特的金字塔"),
	_T("__________"), //_T("怪物狩獵團"),
	_T("50萬抽寶箱一次"),
	_T("金幣存倉"),
	_T("故事探險隊"),
	_T("每日狩獵"),
	_T("珠寶合成"),
	_T("公會榮譽戰"),
	_T("次元入侵"),
	_T("遠征隊"),
	_T("湯寶寶"),
	_T("怪物公園"),
	_T("空間的邊界"),
	_T("故事隊ch1"),
	_T("故事隊ch2"),
	_T("更換角色"),
	_T("冒險修練場"),
	_T("星力戰場AUTO開啟後下線"),
	_T("裝備基本寵物")
};

TCHAR g_aryCharacterJobString[e_JobType_Num][MEDIUM_STRING_LEN] = 
{
	_T("无"),
	_T("黑騎士"),	// e_JobType_DarkKnight
	_T("箭神"),		// e_JobType_BowMaster
	_T("夜使者"),	// e_JobType_NightLord
	_T("主教"),		// e_JobType_Bishop
	_T("槍神"),		// e_JobType_Corsair
	_T("聖魂劍士"),	// e_JobType_DawnWarrior
	_T("破風使者"),	// e_JobType_WindArcher
	_T("暗夜行者"),	// e_JobType_NightWalker
	_T("烈焰巫師"),	// e_JobType_BlazeWizard
	_T("閃雷悍將"),	// e_JobType_ThunderBreaker
	_T("狂狼勇士"),	// e_JobType_Aran
	_T("精靈遊俠"),	// e_JobType_Mercedes
	_T("龍魔導士"),	// e_JobType_Evan
	_T("夜光"),		// e_JobType_Luminous
	_T("英雄"),		// e_JobType_Hero
	_T("神射手"),	// e_JobType_Marksman
	_T("暗影神偷"),	// e_JobType_Shadower
	_T("聖騎士"),	// e_JobType_Paladin
	_T("大魔導士(冰,雷)"),	// e_JobType_ArchMage
	_T("拳霸"),		// e_JobType_buccaneer
	_T("幻影俠盜"),	// e_JobType_Phantom
	_T("隱月"),		// e_JobType_EunWol
	_T("炼狱巫师"),	// e_JobType_BattleMage
	_T("機甲戰神"),	// e_JobType_Mechanic
	_T("狂豹獵人"),	// e_JobType_WildHunter
	_T("大魔导士(火,毒)"),	// e_JobType_ArchMage_Fire
	_T("惡魔殺手"),	// e_JobType_DemonSlayer
	_T("惡魔復仇者"),	// e_JobType_DemonAvenger
	_T("傑諾"),		// e_JobType_Xenon
	_T("重砲指揮官"),		// e_JobType_Cannoneer
	_T("凱撒"),		// e_JobType_Kaiser
	_T("天使破壞者"), // e_JobType_AngelicBuster
	_T("開拓者"),		// e_JobType_PathFinder
	_T("影武者"),		// e_JobType_DualBlade
	_T("凱內西斯"),		// e_JobType_Kinesis
	_T("爆拳槍神"),		// e_JobType_Blaster
	_T("亞克"),		// e_JobType_Ark
	_T("施亞"),		// e_JobType_SiaAstelle
	_T("虎影"),		// e_JobType_Hoyoung
	_T("陰陽師"),		// e_JobType_Kanna
	_T("劍豪"),		// e_JobType_Hayato
	_T("琳恩"),		// e_JobType_Kanna
	_T("葉裡"),		// e_JobType_Erel
	_T("艾伊爾"),		// e_JobType_Lel
	_T("凱殷"),		// e_JobType_Kain
};

SKILL_NAME g_arySkillData[TOTAL_SKILL_COUNT] =
{
	// 1-1
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("狂刃三連斬") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Soul Elemental") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flicker") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("殘像追擊") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shadow Tackle") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Falling Moon") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Soul Speed") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Moon Shadow") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Moon Cross") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Rising Sun") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("True Sight") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Moon Dancer") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Crescent Divide") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Impaling Rays") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Equinox Cycle") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Styx Crossing") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Soul Forge") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Glory of the Guardians") },
	// 1-2
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Breeze Arrow") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Wind Walk") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Storm Elemental") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Fairy Spiral") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Gust Shot") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Bow Booster") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Sylvan Aid") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Sentient Arrow") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Pinpoint Pierce") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Emerald Flower") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Albatross") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Song of Heaven") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Spiraling Vortex") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Emerald Dust") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Touch of the Wind") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Sharp Eyes") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Albatross Max") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Monsoon") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Storm Bringer") },
	// 1-3
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Lucky Seven") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shadow Dodge") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Dark Elemental") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Haste") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Dark Sight") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Triple Throw") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Throwing Booster") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Quad Star") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shadow Spark") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Dark Servant") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Spirit Projection") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Darkness Ascending") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Quintuple Star") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Dark Omen") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shadow Stitch") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Dominion") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Shadow Illution") },
	// 1-4
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Orbital Flame") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flame Bite") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Greater Orbital Flame") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flame Vortex") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flashfire") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Controlled Burn") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Ignition") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Word of Fire") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Grand Orbital Flame") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flame Tempest") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Cinder Maelstrom") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Phoenix Run") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Liberated Magic") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Final Orbital Flame") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Blazing Extinction") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Towering Inferno") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Burning Conduit") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Fires of Creation") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Flame Barrier") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Dragon Familiar") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Cataclysm") },
	// 1-5
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Lightning Punch") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flash") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Lightning Elemental") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shark Sweep") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Tidal Crash") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Knuckle Booster") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Ascension") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Thunder") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Gale") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Annihilate") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Thunderbolt") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Typhoon") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Arc Charger") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Speed Infusion") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Deep Rising") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Primal Bolt") },
	// 2-1
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("劍氣縱橫") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Piercing Drive") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("集中之槍") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("追隨者") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Iron Will") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("神聖之火") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("極速武器") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Charge") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("拉曼查之槍") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("十字深鎖鏈") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("暗炎斬連殺") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("暗靈審判") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("魔防消除") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("暗之獻祭") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Final Pact") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Nightshade Explosion") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("黑暗的渴望") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Epic Adventure") },
	// 2-2
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("斷魂箭") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("炸彈箭") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("躍退射擊") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("魔幻箭筒") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("無形之箭") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("快速之箭") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Flame Surge") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("召喚鳳凰") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Hookshot") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Arrow Platter") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("終極射擊：箭") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Hurricane") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Binding Shot") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Arrow Stream") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("會心之眼") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("無限箭筒") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Gritty Guest") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Concentration") },
	// 2-3
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("雙飛斬") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Bandit Slash") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("隱身術") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("爆破鏢") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Gust Charm") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("速度激發") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("極速暗殺") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("三飛閃") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("影網術") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Shade Splitter") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("絕殺領域") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("無形鏢") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("影分身") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Quad Star") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Showdown") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("穢土轉升．改") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Frailty Curse") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Shadow Shifter") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("黑暗能量") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Four Seasons") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Bleed Dart") },
	// 2-4
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("魔靈彈") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("瞬間移動") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("魔心防禦") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("神聖之箭") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("群體治癒") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("天使祝福") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("極速詠唱") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("淨化") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("聖光") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("神聖之泉") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("神聖祈禱") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("聖十字魔法盾") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("瞬間移動精通") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("聖靈守護") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("核爆術") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("聖龍精通") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("復甦之光") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("天怒") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("天使之箭") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("進階祝福") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("魔力無限") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("天堂之門") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Righteously Indignant") },
	// 2-5
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("雙子星攻擊") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("旋風斬") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("三重火力") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("散射") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Recoil Shot") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Scurvy Summons") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Bullet Barrage") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("迅雷再起") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Blunderbuster") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("彈丸潰擊") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Octo-Cannon") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Cross Cut Blast") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Luck of the Die") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("瞬‧迅雷") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Eight-Legs Easton") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("戰艦鯨魚號") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("爆頭射擊") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("無盡追擊") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("海盜砲擊艇") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Jolly Roger") },
	{ GD_KR_STR_SKILL_TYPE_ACTIVE, _T("Ugly Bomb") },
	{ GD_KR_STR_SKILL_TYPE_BUFF, _T("Whaler's Potion") },
};


TCHAR g_aryBuffItemNames[MAX_BUFF_ITEM_COUNT][MEDIUM_STRING_LEN] =
{
	{ _T("柳橙汁"), },
	{ _T("仙桃果實"), },
	{ _T("桃子汁"), },
	{ _T("水梨"), },
	{ _T("柿子"), },
	{ _T("郊遊便當"), },
	{ _T("通明丸"), },
	{ _T("醒目丹"), },
	{ _T("鳳梨糖果"), },
	{ _T("粉紅中秋糕點"), },
	{ _T("披薩"), },
	{ _T("蜂蜜罐"), },
	{ _T("南瓜塊"), },
	{ _T("礦泉水"), },
	{ _T("小豆粥"), },
	{ _T("紅色果實"), },
	{ _T("紅豆刨冰"), },
	{ _T("糯米糕點"), },
	{ _T("年糕湯"), },
	{ _T("爆米花"), },
	{ _T("榖茶"), },
	{ _T("栗子"), },
	{ _T("豬肉串"), },
	{ _T("烤地瓜"), },
	{ _T("沙拉"), },
	{ _T("壽司(鮪魚)"), },
	{ _T("壽司")},
	{ _T("星星糖果"), },
	{ _T("辣的烤肉串"), },
	{ _T("草莓糖果"), },
	{ _T("草莓鮮奶油蛋糕"), },
	{ _T("水果糖"), },
	{ _T("蘋果口味果汁"), },
	{ _T("蘋果派"), },
	{ _T("金達萊"), },
	{ _T("小雞餅乾"), },
	{ _T("烤年糕"), },
	{ _T("蹦蹦巧克力"), },
	{ _T("泡泡糖"), },
	{ _T("蕎麥蒟蒻"), },
	{ _T("奶油魷魚乾"), },
	{ _T("拿鐵咖啡"), },
	{ _T("蛋糕"), },
	{ _T("愛心糖果禮盒"), },
	{ _T("拐杖糖"), },
	{ _T("桃子罐頭"), },
	{ _T("碳酸飲料"), },
	{ _T("胡蘿蔔汁"), },
	{ _T("起司蛋糕"), },
	{ _T("栗子"), },
	{ _T("幸運草"), },
	{ _T("椰子果汁"), },
	{ _T("餅乾"), },
	{ _T("涼爽果汁"), },
	{ _T("玉米"), },
	{ _T("棉花棒棒糖"), },
	{ _T("妖魔的蛋"), },
	{ _T("一杯咖啡"), },
	{ _T("魷魚乾"), },
	{ _T("包子"), },
	{ _T("雞蛋"), },
	{ _T("連翹花"), },
	{ _T("清爽的草莓汁"), },
	{ _T("炸雞"), },
	{ _T("雞排"), },
	{ _T("炸蝦"), },
	{ _T("糖葫蘆"), },
	{ _T("水果鮮奶油蛋糕"), },
	{ _T("鮮果牛奶"), },
	{ _T("鮮果優格"), },
	{ _T("葡萄汁"), },
	{ _T("萬聖節糖果"), },
	{ _T("漢堡"), },
	{ _T("韓果"), },
	{ _T("手工三明治"), },
	{ _T("蜂蜜"), },
	{ _T("大熱狗"), },
	{ _T("熱狗堡"), },
	{ _T("棒冰棒"), },
	{ _T("紅棗"), },
	{ _T("檸檬"), },
	{ _T("楓之谷雞米花"), },
	{ _T("楓之谷特製便當"), },
	{ _T("乳酪"), },
	{ _T("蒙奇新鮮香蕉"), },
	{ _T("明明夫人的便當"), },
	{ _T("艾蒿松糕"), },
	{ _T("蘑菇糖果"), },
	{ _T("香菇特製味噌拉麵"), },
	{ _T("奈咪的便當"), },
	{ _T("柳橙"), },
	{ _T("E.X.P 安特羅皮"), },
	{ _T("黃金星星藥水"), },
	{ _T("白色星星藥水"), },
	{ _T("彩虹星星藥水"), },
	{ _T("魔王剋星的祕藥"), },
	{ _T("高級王怪殺手的秘藥"), },
	{ _T("驚人祝福 (EXP)"), },
	{ _T("愛情巧克力棒"), },
	{ _T("豚骨蛇湯（7天）"), },
	{ _T("蛇湯"), },
	{ _T("歸還者的恩寵"), },
	{ _T("天婦羅碟子"), },
	{ _T("天婦羅串"), },
	{ _T("紅豆饅頭"), },
	{ _T("郊遊飯糰"), },
	{ _T("淚濕的炸醬麵"), },
	{ _T("經驗值獲得量30%增加券"), },
	{ _T("特製紅豆刨冰"), },
	{ _T("紅色經驗值增加券"), },
	{ _T("橘色經驗值增加券"), },
	{ _T("黃色經驗值增加券"), },
	{ _T("紫色經驗值增加券"), },
	{ _T("紫色經驗值增加券"), },
	{ _T("紫色經驗值增加券"), },
	{ _T("E.X.P 安特羅皮"), },
	{ _T("橘色經驗值增加券(1小時)"), },
	{ _T("原味巧克力棒"), },
	{ _T("2018美味年糕湯"), },
	{ _T("涼拌海蜇皮"), },
	{ _T("綠水靈布丁)"), },
	{ _T("嫩寶料理)"), },
	{ _T("菇菇刀削麵"), },
	{ _T("涼拌海蜇皮"), },
	{ _T("綠水靈布丁"), },
	{ _T("綠水靈布丁(Lv.1)"), },
	{ _T("嫩寶料理"), },
	{ _T("菇菇刀削麵"), },
	{ _T("炒豬肉"), },
	{ _T("涼拌海蜇皮"), },
	{ _T("綠水靈布丁"), },
	{ _T("嫩寶料理"), },
	{ _T("菇菇刀削麵"), },
	{ _T("炒豬肉(Lv.1)"), },
};