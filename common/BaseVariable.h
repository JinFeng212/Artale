#pragma once

extern TCHAR g_aryAdbPrefix[e_EmulatorType_Num][MAX_STRING_LEN];
extern int g_aryRamSize[GD_RAM_SIZE_COUNT];
extern TCHAR g_aryDailyDifficulty[e_DailyDifficulty_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryEliteDifficulty[e_EliteDifficulty_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryPyramidDifficulty[e_NetPyramid_Difficulty_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryExpeditionDifficulty[e_ExpeditionDifficulty_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryWeekTypeString[e_Day_Week_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryDungeonEnterString[e_DungeonEnterType_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryMiniTimeString[e_Mini_PlayTime_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryContinentString[e_ContinentType_Num][MEDIUM_STRING_LEN];
extern int g_aryServerCountByContinent[e_ContinentType_Num];
extern TCHAR g_aryServerString[e_ContinentType_Num][MAX_SERVER_COUNT][MEDIUM_STRING_LEN];
extern TCHAR g_aryPartyHuntType[e_PartyHunt_Type_Num][MEDIUM_STRING_LEN];
extern char g_aryContinentPattern[e_ContinentType_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryBuyPotionLevelString[e_PotionBuyType_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryRestRewardString[e_RestRewardType_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryHuntAreaString[e_HuntArea_Num][MEDIUM_STRING_LEN];
extern TCHAR g_aryCharacterJobString[e_JobType_Num][MEDIUM_STRING_LEN];
extern SKILL_NAME g_arySkillData[TOTAL_SKILL_COUNT];
extern TCHAR g_aryBuffItemNames[MAX_BUFF_ITEM_COUNT][MEDIUM_STRING_LEN];