#include "stdafx.h"
#include "CreateCharacter.h"
#include "SettingInfo.h"
#include "../core/general.h"
#include "../core/GameLogin.h"
#include "../core/core.h"
#include "../core/asmfunc.h"

DWORD g_aryBodyIndex[e_RaceType_Num] = {
	0x0001,	// Explorer
	0x0001,	// Cygnus
	0x000B,	// Aran
	0x000C,	// Mercedes
	0x0001,	// Evan
	0x0001,	// Luminous
	0x0001,	// Phantom
	0x0001,	// Eunwol
	0x0001,	// Resistance
	0x000D,	// Demon
	0x0001,	// Xenon
};

/*
0x0001,	// Explorer Male		Blue Muffler Outfit(M)
0x0002,	// Explorer Male		Purple Muffler Outfit(M)
0x000E,	// Explorer Male		Red Muffler Outfit(M)
0x0003,	// Explorer Female		Blue Muffler Outfit(F)
0x0004,	// Explorer Female		Purple Muffler Outfit(F)
0x000D,	// Explorer Female		Yellow Muffler Outfit(F)
0x000F,	// Cygnus Male			Noblesse Robe(M)
0x0010,	// Cygnus Male			Noblesse Robe(F)
0x0000,	// Aran
0x0007,	// Mercedes Male		Elven Crystal Suit
0x0008,	// Mercedes Female		Elven Crystal Suit
0x0000,	// Evan
*/
#define LD_CLOTH_COUNT 3
DWORD g_aryClothIndex[e_RaceType_Num][e_CharacterGender_Num][LD_CLOTH_COUNT] =
{
	{ 
		{ 0x0001, 0x0002, 0x000E },
		{ 0x0003, 0x0004, 0x000D } 
	},
	{ 
		{ 0x000F, 0x000F, 0x000F },
		{ 0x0010, 0x0010, 0x0010 }
	},
	{
		{ 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000 } 
	},
	{ 
		{ 0x0007, 0x0007, 0x0007 },
		{ 0x0008, 0x0008, 0x0008 }
	},
	{
		{ 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000 }
	},
	{
		{ 0x000C, 0x000C, 0x000C },
		{ 0x000C, 0x000C, 0x000C }
	},
	{
		{ 0x0011, 0x0011, 0x0011 },
		{ 0x0012, 0x0012, 0x0012 }
	},
	{
		{ 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000 }
	},
	{
		{ 0x0001, 0x0001, 0x0001 },
		{ 0x0003, 0x0003, 0x0003 }
	},
	{
		{ 0x0016, 0x0016, 0x0016 },
		{ 0x0017, 0x0017, 0x0017 }
	},
	{
		{ 0x001A, 0x001A, 0x001A },
		{ 0x001B, 0x001B, 0x001B }
	},
};

/*
0x00D7,	// Explorer Male		Defiant Face
0x00D8,	// Explorer Male		Confident Face
0x00D9,	// Explorer Male		Prudent Face
0x0132,	// Explorer Male		Vibrant Explorer Face
0x0133,	// Explorer Male		Brave Explorer Face
0x00E4,	// Explorer Female		Defiant Face
0x00E5,	// Explorer Female		Prudent Face
0x00E6,	// Explorer Female		Intelligent Face
0x017E,	// Explorer Female		Gentle Explorer Face
0x017F,	// Explorer Female		Exceptional Explorer Face
0x012A,	// Cygnus				Noblesse Face
0x018B,	// Aran Male			Heartless Face(M)
0x018C,	// Aran Female			Heartless Face(F)
0x010F,	// Mercedes Male		Gentle Elf Face
0x010A,	// Mercedes Male		Cool Elf Face
0x015D,	// Mercedes Female		Gentle Elf Face
0x0158,	// Mercedes Female		Cool Elf Face
0x0191,	// Evan Male			Vacant Face
0x0192,	// Evan Female			Vacant Face
*/
#define LD_FACE_COUNT	5
DWORD g_aryFaceIndex[e_RaceType_Num][e_CharacterGender_Num][LD_FACE_COUNT] = 
{
	{
		{ 0x00D7, 0x00D8, 0x00D9, 0x0132, 0x0133 },
		{ 0x00E4, 0x00E5, 0x00E6, 0x017E, 0x017F }
	},
	{
		{ 0x012A, 0x012A, 0x012A, 0x012A, 0x012A },
		{ 0x0178, 0x0178, 0x0178, 0x0178, 0x0178 }
	},
	{
		{ 0x018B, 0x018B, 0x018B, 0x018B, 0x018B },
		{ 0x018C, 0x018C, 0x018C, 0x018C, 0x018C }
	},
	{
		{ 0x010F, 0x010A, 0x010F, 0x010A, 0x010F },
		{ 0x015D, 0x0158, 0x015D, 0x0158, 0x015D }
	},
	{
		{ 0x0191, 0x0191, 0x0191, 0x0191, 0x0191 },
		{ 0x018C, 0x018C, 0x018C, 0x018C, 0x018C }
	},
	{
		{ 0x011D, 0x011D, 0x011D, 0x011D, 0x011D },
		{ 0x0168, 0x0168, 0x0168, 0x0168, 0x0168 }
	},
	{
		{ 0x0110, 0x0110, 0x0110, 0x0110, 0x0110 },
		{ 0x015E, 0x015E, 0x015E, 0x015E, 0x015E }
	},
	{
		{ 0x013B, 0x013B, 0x013B, 0x013B, 0x013B },
		{ 0x0187, 0x0187, 0x0187, 0x0187, 0x0187 }
	},
	{
		{ 0x022F, 0x022F, 0x022F, 0x022F, 0x022F },
		{ 0x0231, 0x0231, 0x0231, 0x0231, 0x0231 }
	},
	{
		{ 0x0109, 0x0109, 0x0109, 0x0109, 0x0109 },
		{ 0x0157, 0x0157, 0x0157, 0x0157, 0x0157 }
	},
	{
		{ 0x0126, 0x0126, 0x0126, 0x0126, 0x0126 },
		{ 0x0174, 0x0174, 0x0174, 0x0174, 0x0174 }
	},
};

/*
0x00E9,	// Explorer Male,		Toben
0x00EA,	// Explorer Male,		Rebel
0x00EB,	// Explorer Male,		Buzz
0x01CD,	// Explorer Male,		Perion Hair
0x01CE,	// Explorer Male,		Kerning City Hair
0x00F7,	// Explorer Female,		Sammy
0x00FC,	// Explorer Female,		Rockstar
0x029C,	// Explorer Female,		Ellinia Hair
0x029E,	// Explorer Female,		Nautilus Hair
0x01B8,	// Cygnus,				Noblesse Hair
0x02BF,	// Aran Male,			Smoky Wild Hair(M)
0x02C0,	// Aran Female,			Smoky Wild Hair(M)
0x0160,	// Mercedes Male,		Highlight
0x023B,	// Mercedes Female,		Highlight
0x02C3,	// Evan Male,			Pageby Hair
0x02C4,	// Evan Female,			Pageby Hair
*/
#define LD_HAIR_COUNT	5
DWORD g_aryHairIndex[e_RaceType_Num][e_CharacterGender_Num][LD_HAIR_COUNT] = {
	{
		{ 0x00E9, 0x00EA, 0x00EB, 0x01CD, 0x01CE },
		{ 0x00F7, 0x00FC, 0x029C, 0x029E, 0x0000 }
	},
	{
		{ 0x01BB, 0x01BB, 0x01BB, 0x01BB, 0x01BB },
		{ 0x028B, 0x028B, 0x028B, 0x028B, 0x028B }
	},
	{
		{ 0x02BF, 0x02BF, 0x02BF, 0x02BF, 0x02BF },
		{ 0x02C0, 0x02C0, 0x02C0, 0x02C0, 0x02C0 }
	},
	{
		{ 0x0160, 0x0160, 0x0160, 0x0160, 0x0160 },
		{ 0x023B, 0x023B, 0x023B, 0x023B, 0x023B }
	},
	{
		{ 0x02C3, 0x02C3, 0x02C3, 0x02C3, 0x02C3 },
		{ 0x02C4, 0x02C4, 0x02C4, 0x02C4, 0x02C4 }
	},
	{
		{ 0x01A4, 0x01A4, 0x01A4, 0x01A4, 0x01A4 },
		{ 0x026E, 0x026E, 0x026E, 0x026E, 0x026E }
	},
	{
		{ 0x0176, 0x0176, 0x0176, 0x0176, 0x0176 },
		{ 0x0252, 0x0252, 0x0252, 0x0252, 0x0252 }
	},
	{
		{ 0x0190, 0x0190, 0x0190, 0x0190, 0x0190 },
		{ 0x02B9, 0x02B9, 0x02B9, 0x02B9, 0x02B9 }
	},
	{
		{ 0x036B, 0x036B, 0x036B, 0x036B, 0x036B },
		{ 0x036D, 0x036D, 0x036D, 0x036D, 0x036D }
	},
	{
		{ 0x0166, 0x0166, 0x0166, 0x0166, 0x0166 },
		{ 0x023A, 0x023A, 0x023A, 0x023A, 0x023A }
	},
	{
		{ 0x01B6, 0x01B6, 0x01B6, 0x01B6, 0x01B6 },
		{ 0x0285, 0x0285, 0x0285, 0x0285, 0x0285 }
	},
};

/*
0x0001,	// Explorer		Black
0x0002,	// Explorer		Red
0x0003,	// Explorer 	Orange
0x0004,	// Explorer 	Yellow
0x0005,	// Explorer 	Green
0x0006,	// Explorer 	Blue
0x0007,	// Explorer 	Purple
0x0008,	// Explorer 	Brown
0x0001,	// Cygnus
0x0001,	// Aran
0x0004,	// Mercedes
0x0008,	// Evan
*/
#define LD_HAIR_COLOR_COUNT 8
DWORD g_aryHairColorIndex[e_RaceType_Num][LD_HAIR_COLOR_COUNT] = {
	{ 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 },
	{ 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004 },
	{ 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 },
	{ 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 },
	{ 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002 },
	{ 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001 }
};

DWORD g_aryTopIndex[e_RaceType_Num] = {
	0x0000,	// Explorer
	0x0000,	// Cygnus
	0x0005,	// Aran		Simple Warrior Top
	0x0000,	// Mercedes
	0x0009,	// Evan		Checkered Shirt
	0x0000,	// Luminos
	0x0000,	// phantom	Checkered Shirt
	0x0013,	// Eunwol
	0x0000,	// Resistance
	0x0000,	// Demon
	0x0000,	// Xenon
};

/*
0x0000,	// Explorer
0x0000,	// Cygnus
0x0006,	// Aran			Simple Warrior Pants
0x0000,	// Mercedes
0x000A,	// Evan Male	Denim Shorts (M)
0x000B,	// Evan Female	Denim Shorts (F)
*/
DWORD g_aryBottomIndex[e_RaceType_Num][e_CharacterGender_Num] = {
	{ 0x0000, 0x0000},
	{ 0x0000, 0x0000 },
	{ 0x0006, 0x0006 },
	{ 0x0000, 0x0000 },
	{ 0x000A, 0x000B },
	{ 0x0000, 0x0000 },
	{ 0x0000, 0x0000 },
	{ 0x0014, 0x0015 },
	{ 0x0000, 0x0000 },
	{ 0x0000, 0x0000 },
	{ 0x0000, 0x0000 },
};

/*
0x0001,	// Explorer		Yello Adventure Shoes
0x0002,	// Explorer		Purple Adventure Shoes
0x0007,	// Cygnus
0x0003,	// Aran			Musashi Shoes
0x0004,	// Mercedes		Elven Crystal Shoes
0x0005,	// Evan			Black Boots
*/
#define LD_SHOES_COUNT 2
DWORD g_aryShoesIndex[e_RaceType_Num][LD_SHOES_COUNT] = {
	{ 0x0001, 0x0002 },
	{ 0x0007, 0x0007 },
	{ 0x0003, 0x0003 },
	{ 0x0004, 0x0004 },
	{ 0x0005, 0x0005 },
	{ 0x0006, 0x0006 },
	{ 0x0008, 0x0009 },
	{ 0x000A, 0x000A },
	{ 0x0001, 0x0001 },
	{ 0x000B, 0x000B },
	{ 0x000D, 0x000D },
};

DWORD g_aryLensColorIndex[e_RaceType_Num] = {
	0x0001,	// Explorer
	0x0006,	// Cygnus
	0x0002,	// Aran
	0x0002,	// Mercedes
	0x0001,	// Evan
	0x0002,	// Luminous
	0x0007,	// Phantom
	0x0001,	// Eunwol
	0x0001,	// Resistance
	0x0003,	// Demon
	0x0002,	// Xenon
};

DWORD g_aryEarIndex[e_RaceType_Num] = {
	0x0001, // Explorer
	0x0001, // Cygnus
	0x0001, // Aran
	0x0002,	// Mercedes
	0x0001, // Evan
	0x0001,	// Luminous
	0x0001, // Phantom
	0x0001, // Eunwol
	0x0001, // Resistance
	0x0001, // Demon
	0x0001, // Xenon
};

DWORD g_aryCapeIndex[e_RaceType_Num] = {
	0x0000, // Explorer
	0x0003,	// Cygnus
	0x0000,	// Aran
	0x0000,	// Mercedes
	0x0000,	// Evan
	0x0000,	// Luminous
	0x0001,	// Phantom
	0x0002,	// Eunwol
	0x0000,	// Resistance
	0x0000,	// Demon
	0x0000,	// Xenon
};

CCreateCharacter g_CreateCharacter;

CCreateCharacter::CCreateCharacter()
{
}

CCreateCharacter::~CCreateCharacter()
{
}

BOOL CCreateCharacter::IsOpenExistNickName()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby != 0)
		{
			UINT_PTR dwLobbyPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_LOBBY_GET_LOBBY_POPUP), dwLobby);
			if (dwLobbyPopup != 0)
			{
				UINT_PTR dwLobbyPopupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_LOBBY_POPUP_GET_CONTROL), dwLobbyPopup);
				if (dwLobbyPopupControl != 0)
				{
					UINT_PTR dwExistNickPopup = __QWORD(dwLobbyPopupControl + OFFSET_EXIST_NICK_POPUP);
					if (dwExistNickPopup != 0)
					{
						bOpen = GetGameObjectActiveSelf(dwExistNickPopup);
					}
				}
			}
		}
	}
	return bOpen;
}

void CCreateCharacter::CloseLobbyPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_LOBBY_POPUP_CLOSE));
}

void CCreateCharacter::CreateCharacter(E_JobType nJobType, WCHAR* szCharName)
{
	int nNameLen = (int)wcslen(szCharName);
	QWORD dwCharName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STRING_INTERNAL_ALLOCATE_STR), nNameLen);

	if (dwCharName != 0)
	{
		int nRand = rand();
		E_RaceType nRaceType = GetRaceType(nJobType);
		int nGenderIndex = 0;
		if (g_SettingInfo.GetMajor()->bCreateOnlyMale + g_SettingInfo.GetMajor()->bCreateOnlyFemale == 1)
		{
			if (g_SettingInfo.GetMajor()->bCreateOnlyMale)
				nGenderIndex = 0;
			else if (g_SettingInfo.GetMajor()->bCreateOnlyFemale)
				nGenderIndex = 1;
		}
		else
			nGenderIndex = nRand % (e_CharacterGender_Num - 1);
		DWORD dwJobIndex = nJobType;
		DWORD dwGenderIndex = nGenderIndex + 1;

		wcscpy((WCHAR*)(dwCharName + 0x14), szCharName);

		DWORD dwBodyIndex = g_aryBodyIndex[nRaceType];
		if (nRaceType == e_RaceType_Demon && dwGenderIndex == 1)
			dwBodyIndex = 1;
		DWORD dwClothIndex = g_aryClothIndex[nRaceType][nGenderIndex][nRand % LD_CLOTH_COUNT];
		DWORD dwFaceIndex = g_aryFaceIndex[nRaceType][nGenderIndex][nRand % LD_FACE_COUNT];
		DWORD dwHairIndex = g_aryHairIndex[nRaceType][nGenderIndex][nRand % LD_HAIR_COUNT];
		DWORD dwHairColorIndex = g_aryHairColorIndex[nRaceType][nRand % LD_HAIR_COLOR_COUNT];
		DWORD dwTopIndex = g_aryTopIndex[nRaceType];
		DWORD dwBottomIndex = g_aryBottomIndex[nRaceType][nGenderIndex];
		DWORD dwShoesIndex = g_aryShoesIndex[nRaceType][nRand % LD_SHOES_COUNT];
		DWORD dwLensColorIndex = g_aryLensColorIndex[nRaceType];
		DWORD dwEarIndex = g_aryEarIndex[nRaceType];
		DWORD dwBurningEventIndex = 0x0000;
		DWORD dwCapeIndex = g_aryCapeIndex[nRaceType];
		QWORD dwIllegalReportNo = 0x0000;
		DWORD dwCapIndex = 0;
		if (nRaceType == e_RaceType_Xenon)
			dwCapIndex = 1;
		
		UINT_PTR dwActive = FALSE;// (UINT_PTR)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BURNING_CHARACTER_GET_ACTIVE));
#if 1
		BOOL bCreateAsBurn = FALSE;
		/*if (g_SettingInfo.GetMajor()->bMakeBurningCharacterAll)
			bCreateAsBurn = TRUE;
		else
		{*/
		/*}*/
		if (g_SettingInfo.GetMajor()->bMakeAsBurningCharacter && g_GameLogin.GetBurningCharacterExist() == FALSE)
			bCreateAsBurn = TRUE;

		if (dwActive && bCreateAsBurn)
		{
			DWORD dwBurningEvent = __WORD(dwActive + OFFSET_BURNING_EVENT_INDEX);
			/*if (dwBurningEvent)
				dwBurningEventIndex = _Index_Get_Value(dwBurningEvent);*/
		}
		DEBUG_PRINT(dwBurningEventIndex);
#endif
		FnCallwith19Param(dwJobIndex, dwGenderIndex, dwCharName, dwBodyIndex, dwClothIndex, dwFaceIndex, dwHairIndex, dwHairColorIndex, dwTopIndex, dwBottomIndex, dwShoesIndex, dwLensColorIndex, dwEarIndex, dwBurningEventIndex, dwCapeIndex, dwCapIndex, 0, 0, 0, Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_CREATE_CHARACTER_SEND));
	}
}

void CCreateCharacter::ClickCreateCharacter()
{
	UINT_PTR dwLobbyCtrl = g_GameLogin.GetLobbyCharacControl();
	if (dwLobbyCtrl)
	{
		UINT_PTR dwCreateBtn = __QWORD(dwLobbyCtrl + OFFSET_CREATECHARACTER_BTN);
		if (dwCreateBtn)
		{
			XMsg(L"[CreateCharacterBtn] <<<<<<<<<<<<<<<<<<<< UIInsertTable (%X)", dwCreateBtn);
			CUIButtonTouch(dwCreateBtn);
		}
	}
}

UINT_PTR GetRaceCreateCharacterBtn()
{
	UINT_PTR dwCreateBtn = 0;
	/*UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby != 0)
		{
			UINT_PTR dwRaceSelect = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_LOBBY_GET_RACE_SELECT), dwLobby);
			if (dwRaceSelect != 0)
			{
				UINT_PTR dwRaceSelectControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_RACE_SELECT_GET_CONTROL), dwRaceSelect);
				if (dwRaceSelectControl != 0)
					dwCreateBtn = __QWORD(dwRaceSelectControl + OFFSET_RACESELECT_CREATE);
			}
		}
	}*/
	return dwCreateBtn;
}

UINT_PTR GetRaceSelectControl()
{
	UINT_PTR dwRaceSelectControl = 0;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby != 0)
		{
			UINT_PTR dwRaceSelect = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_LOBBY_GET_RACE_SELECT), dwLobby);
			if (dwRaceSelect != 0)
				dwRaceSelectControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_RACE_SELECT_GET_CONTROL), dwRaceSelect);
		}
	}

	return dwRaceSelectControl;
}

UINT_PTR GetRaceSelectItem(E_RaceType nType)
{
	UINT_PTR dwRaceFlyweight = 0;
	UINT_PTR dwCtrl = GetRaceSelectControl();
	DEBUG_PRINT(dwCtrl);
	if (dwCtrl)
	{
		UINT_PTR dwRaceList = __QWORD(dwCtrl + OFFSET_RACE_LIST);
		DEBUG_PRINT(dwRaceList);
		if (dwRaceList)
		{
			for (int i = 0; i < _CUIListNew_get_Count(dwRaceList); i++)
			{
				UINT_PTR dwRaceItem = _CUIListNew_get_ListItem(dwRaceList, i);
				XMsg(L"RaceList Item:%d -> %X", i + 1, dwRaceItem);
				if (dwRaceItem)
				{
					UINT_PTR dwFlyweight = __QWORD(dwRaceItem + OFFSET_RACE_FLYWEIGHT);
					DEBUG_PRINT(dwFlyweight);
					if (dwFlyweight)
					{
						DWORD dwRaceIndex = __WORD(dwFlyweight + OFFSET_RACE_INDEX);
						/*DEBUG_PRINT(dwIndex);
						if (dwIndex)
						{
							 = _Integer_get_Value(dwIndex);*/
							DEBUG_PRINT(dwRaceIndex);
							if (dwRaceIndex == nType)
							{
								XMsg(L"Found Race item,RaceType:%d => ItemPtr:%X", nType, dwFlyweight);
								dwRaceFlyweight = dwFlyweight;
								break;
							}
						//}
					}
				}
			}
		}
	}

	return dwRaceFlyweight;
}

UINT_PTR CCreateCharacter::GetRaceCreateReturnBtn()
{
	UINT_PTR dwCreateBtn = 0;
	UINT_PTR dwRaceSelectControl = GetRaceSelectControl();
	if (dwRaceSelectControl != 0)
		dwCreateBtn = __QWORD(dwRaceSelectControl + OFFSET_RACESELECT_RETURN);
	return dwCreateBtn;
}

BOOL CCreateCharacter::IsOpenRaceSelect()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwReturnBtn = GetRaceCreateReturnBtn();
	if (dwReturnBtn != 0)
		bOpen = GetGameCtrlActiveHierarchy(dwReturnBtn);

	return bOpen;
}

void CCreateCharacter::CloseRaceSelect()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_RACE_SELECT_CLOSE));
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_CHARACTER_SELECT_OPEN));
}

void CCreateCharacter::SelectRace(E_JobType nJobType)
{
	E_RaceType nRaceType = GetRaceType(nJobType);
	XMsg(L"[CharacterCreate] Select race : (%d) -> (%d)", nJobType, nRaceType + 1);
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_RACE_SELECT_CHANGE_RACE), nRaceType, 0);
}

void SelectRaceByRaceType(E_RaceType nRaceType)
{
	UINT_PTR dwTemp[16] = { 0, };
	dwTemp[2] = GetRaceSelectItem(nRaceType);
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_RACE_SELECT_RACE_ONUP), (UINT_PTR)dwTemp);
}

void CCreateCharacter::CheckRecaptchaCharacterCreate()
{
	//CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHECK_RECAPTCHA_CHARACTER_CREATE_SEND));
	/*DWORD dwRaceCreateCharacBtn = GetRaceCreateCharacterBtn();
	if (dwRaceCreateCharacBtn)
	{
		XMsg(L"[RaceCreateCharacterBtn] <<<<<<<<<<<<<<<<<<<< UIInsertTable (%X)", dwRaceCreateCharacBtn);
		SetClickButtonWithHandle(dwRaceCreateCharacBtn);
	}*/
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANGE_TO_CREATE_CHARACTER), 0, 0, 0);
}

E_RaceType CCreateCharacter::GetRaceType(E_JobType nJobType)
{
	E_RaceType nRaceType = e_RaceType_Adventurer;

	if (nJobType == e_JobType_DarkKnight ||
		nJobType == e_JobType_BowMaster ||
		nJobType == e_JobType_NightLord ||
		nJobType == e_JobType_Bishop ||
		nJobType == e_JobType_Corsair ||
		nJobType == e_JobType_Hero ||
		nJobType == e_JobType_Shadower ||
		nJobType == e_JobType_Paladin ||
		nJobType == e_JobType_ArchMage ||
		nJobType == e_JobType_buccaneer ||
		nJobType == e_JobType_Marksman ||
		nJobType == e_JobType_ArchMage_Fire)
		nRaceType = e_RaceType_Adventurer;
	else if (nJobType == e_JobType_DawnWarrior ||
		nJobType == e_JobType_WindArcher ||
		nJobType == e_JobType_NightWalker ||
		nJobType == e_JobType_BlazeWizard ||
		nJobType == e_JobType_ThunderBreaker)
		nRaceType = e_RaceType_Cygnus;
	else if (nJobType == e_JobType_Aran)
		nRaceType = e_RaceType_Aran;
	else if (nJobType == e_JobType_Mercedes)
		nRaceType = e_RaceType_Mercedes;
	else if (nJobType == e_JobType_Evan)
		nRaceType = e_RaceType_Evan;
	else if (nJobType == e_JobType_Phantom)
		nRaceType = e_RaceType_Phantom;
	else if (nJobType == e_JobType_Luminous)
		nRaceType = e_RaceType_Luminous;
	else if (nJobType == e_JobType_EunWol)
		nRaceType = e_RaceType_Eunwol;
	else if (nJobType == e_JobType_BattleMage ||
		nJobType == e_JobType_Mechanic ||
		nJobType == e_JobType_WildHunter ||
		nJobType == e_JobType_Blaster)
		nRaceType = e_RaceType_Resistance;
	else if (nJobType == e_JobType_DemonSlayer || nJobType == e_JobType_DemonAvenger)
		nRaceType = e_RaceType_Demon;
	else if (nJobType == e_JobType_Xenon)
		nRaceType = e_RaceType_Xenon;
	else if (nJobType == e_JobType_Kaiser)
		nRaceType = e_RaceType_Kaiser;
	else if (nJobType == e_JobType_AngelicBuster)
		nRaceType = e_RaceType_AngelicBuster;
	else if (nJobType == e_JobType_DualBlade)
		nRaceType = e_RaceType_DualBlade;
	else if (nJobType == e_JobType_PathFinder)
		nRaceType = e_RaceType_PathFinder;
	else if (nJobType == e_JobType_Cannoneer)
		nRaceType = e_RaceType_Cannoneer;
	else if (nJobType == e_JobType_Kinesis)
		nRaceType = e_RaceType_Kinesis;
	else if (nJobType == e_JobType_Ark)
		nRaceType = e_RaceType_Ark;
	else if (nJobType == e_JobType_SiaAstelle)
		nRaceType = e_RaceType_SiaAstelle;
	else if (nJobType == e_JobType_Kanna)
		nRaceType = e_RaceType_Kanna;
	else if (nJobType == e_JobType_Hoyoung)
		nRaceType = e_RaceType_Hoyoung;
	else if (nJobType == e_JobType_Hayato)
		nRaceType = e_RaceType_Hayato;
	else if (nJobType == e_JobType_Erel)
		nRaceType = e_RaceType_Erel;
	else if (nJobType == e_JobType_Lynn)
		nRaceType = e_RaceType_Lynn;
	else if (nJobType == e_JobType_Lel)
		nRaceType = e_RaceType_Lel;
	else if (nJobType == e_JobType_Kain)
		nRaceType = e_RaceType_Kain;

	return nRaceType;
}

UINT_PTR CCreateCharacter::GetBurningCharacterPopup()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwLobby = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_LOBBY), dwStatic);
		if (dwLobby)
		{
			UINT_PTR dwPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BURNING_EVENT_POPUP), dwLobby);
			if (dwPopup)
				dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BURNING_POPUP_CTRL), dwPopup);
		}
	}

	return dwCtrl;
}

void CCreateCharacter::ConfirmBurningCharacter()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BURNING_CHARACTER_OK_ONUP));
}

void CCreateCharacter::CancelBurningCharacter()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_BUNRING_CHARACTER_CANCEL_ONUP));
}

///////////////////////////////////////////////////// Screen Mode
int CCreateCharacter::GetRaceUIIndexByRaceType(E_RaceType nRaceType)
{
	int nIdx = -1;
	switch (nRaceType)
	{
	case e_RaceType_Adventurer:
		nIdx = 9;
		break;
	case e_RaceType_Cygnus:
		nIdx = 14;
		break;
	case e_RaceType_Aran:
		nIdx = 13;
		break;
	case e_RaceType_Mercedes:
		nIdx = 11;
		break;
	case e_RaceType_Evan:
		nIdx = 12;
		break;
	case e_RaceType_Luminous:
		nIdx = 8;
		break;
	case e_RaceType_Phantom:
		nIdx = 10;
		break;
	case e_RaceType_Eunwol:
		nIdx = 7;
		break;
	case e_RaceType_Resistance:
		nIdx = 6;
		break;
	case e_RaceType_Demon:
		nIdx = 5;
		break;
	case e_RaceType_Xenon:
		nIdx = 4;
		break;
	case e_RaceType_Kaiser:
		nIdx = 3;
		break;
	case e_RaceType_AngelicBuster:
		nIdx = 2;
		break;
	case e_RaceType_DualBlade:
		nIdx = 1;
		break;
	case e_RaceType_PathFinder:
		nIdx = 0;
		break;
	default:
		break;
	}

	return nIdx;
}

int CCreateCharacter::GetJobPageIndex(E_JobType nJobType)
{
	int nIdx = 0;
	switch (nJobType)
	{
	case e_JobType_None:
		break;
	case e_JobType_Bishop:
		nIdx = 1;
		break;
	case e_JobType_ArchMage_Fire:
		nIdx = 1;
		break;
	case e_JobType_NightLord:
		nIdx = 1;
		break;
	case e_JobType_buccaneer:
		nIdx = 2;
		break;
	case e_JobType_Corsair:
		nIdx = 2;
		break;
	case e_JobType_Shadower:
		nIdx = 1;
		break;
	case e_JobType_ArchMage:
		nIdx = 1;
		break;
	default:
		break;
	}

	return nIdx;
}

GamePos CCreateCharacter::GetJobPosInPage(E_JobType nJobType)
{
	GamePos stPos;

	switch (nJobType)
	{
	case e_JobType_None:
		break;
	case e_JobType_DarkKnight:
	{
		stPos.x = 300;
		stPos.y = 480;
	}
		break;
	case e_JobType_BowMaster:
	{
		stPos.x = 570;
		stPos.y = 480;
	}
		break;
	case e_JobType_NightLord:
	{
		stPos.x = 300;
		stPos.y = 480;
	}
		break;
	case e_JobType_Bishop:
	{
		stPos.x = 480;
		stPos.y = 480;
	}
		break;
	case e_JobType_Corsair:
	{
		stPos.x = 300;
		stPos.y = 480;
	}
		break;
	case e_JobType_DawnWarrior:
	{
		stPos.x = 300;
		stPos.y = 480;
	}
		break;
	case e_JobType_WindArcher:
	{
		stPos.x = 390;
		stPos.y = 480;
	}
		break;
	case e_JobType_NightWalker:
	{
		stPos.x = 480;
		stPos.y = 480;
	}
		break;
	case e_JobType_BlazeWizard:
	{
		stPos.x = 570;
		stPos.y = 480;
	}
		break;
	case e_JobType_ThunderBreaker:
	{
		stPos.x = 660;
		stPos.y = 480;
	}
		break;
	case e_JobType_Hero:
	{
		stPos.x = 390;
		stPos.y = 480;
	}
		break;
	case e_JobType_Marksman:
	{
		stPos.x = 660;
		stPos.y = 480;
	}
		break;
	case e_JobType_Shadower:
	{
		stPos.x = 390;
		stPos.y = 480;
	}
		break;
	case e_JobType_Paladin:
	{
		stPos.x = 480;
		stPos.y = 480;
	}
		break;
	case e_JobType_ArchMage:
	{
		stPos.x = 573;
		stPos.y = 480;
	}
		break;
	case e_JobType_buccaneer:
	{
		stPos.x = 390;
		stPos.y = 480;
	}
		break;
	case e_JobType_BattleMage:
	{
		stPos.x = 573;
		stPos.y = 480;
	}
		break;
	case e_JobType_Mechanic:
	{
		stPos.x = 480;
		stPos.y = 480;
	}
		break;
	case e_JobType_WildHunter:
	{
		stPos.x = 390;
		stPos.y = 480;
	}
		break;
	case e_JobType_ArchMage_Fire:
	{
		stPos.x = 660;
		stPos.y = 480;
	}
		break;
	case e_JobType_DemonSlayer:
	{
		stPos.x = 523;
		stPos.y = 480;
	}
		break;
	case e_JobType_DemonAvenger:
	{
		stPos.x = 436;
		stPos.y = 480;
	}
	break;
	case e_JobType_PathFinder:
	{
		stPos.x = 480;
		stPos.y = 480;
	}
	break;
	default:
		break;
	}

	return stPos;
}

void CCreateCharacter::SelectRaceByUI(E_RaceType nRaceType)
{
	GamePos stPos;
	stPos.y = 467;
	int nIndex = GetRaceUIIndexByRaceType(nRaceType);
	if (nIndex <= 5)
		stPos.x = 123 + 135 * nIndex;
	else if (nIndex == 6)
		stPos.x = 890;
	else if (nIndex == 8)
		stPos.x = 70;
	else if (nIndex >= 9)
		stPos.x = 170 + 135 * (nIndex - 9);
	else
		SelectRaceByRaceType(nRaceType);

	ScreenTouch(stPos.x, stPos.y);
}

void CCreateCharacter::MakeRandomCostume()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARACTER_RANDOM_CUSTOMIZE_ONUP));
}

void CCreateCharacter::MoveJobPage()
{
	ScreenTouch(720, 480);
}

void CCreateCharacter::CreateCharacterBtnClick()
{
	ScreenTouch(863, 387);
}

void CCreateCharacter::ConfirmCreateCharacter(E_RaceType nType)
{
	if (nType == e_RaceType_DualBlade)
		ScreenTouch(836, 428);
	else if (nType == e_RaceType_AngelicBuster)
		ScreenTouch(870, 476);
	else if (nType == e_RaceType_Kaiser)
		ScreenTouch(870, 476);
	else if (nType == e_RaceType_Kinesis)
		ScreenTouch(870, 476);
	else if (nType == e_RaceType_Xenon)
		ScreenTouch(839, 454);
	else if (nType == e_RaceType_Demon)
		ScreenTouch(816, 459);
	else if (nType == e_RaceType_Resistance)
		ScreenTouch(869, 440);
	else if (nType == e_RaceType_Eunwol)
		ScreenTouch(872, 460);
	else if (nType == e_RaceType_Luminous)
		ScreenTouch(841, 451);
	else if (nType == e_RaceType_Adventurer)
		ScreenTouch(860, 383);
	else if (nType == e_RaceType_Phantom)
		ScreenTouch(830, 474);
	else if (nType == e_RaceType_Mercedes)
		ScreenTouch(820, 419);
	else if (nType == e_RaceType_Evan || nType == e_RaceType_Kanna)
		ScreenTouch(854, 474);
	else if (nType == e_RaceType_Aran)
		ScreenTouch(851, 401);
	else if (nType == e_RaceType_Cygnus)
		ScreenTouch(876, 386);
	else if (nType == e_RaceType_Cannoneer)
		ScreenTouch(860, 385);
	else if (nType == e_RaceType_Ark)
		ScreenTouch(877, 482);
	else if (nType == e_RaceType_SiaAstelle)
		ScreenTouch(841, 463);
}

void CCreateCharacter::CreateCharacterAfterNickName(E_RaceType nType)
{
	if (nType == e_RaceType_DualBlade)
		ScreenTouch(864, 420);
	else if (nType == e_RaceType_AngelicBuster)
		ScreenTouch(869, 382);
	else if (nType == e_RaceType_Kaiser)
		ScreenTouch(869, 382);
	else if (nType == e_RaceType_Xenon)
		ScreenTouch(870, 424);
	else if (nType == e_RaceType_Demon)
		ScreenTouch(846, 424);
	else if (nType == e_RaceType_Resistance)
		ScreenTouch(870, 348);
	else if (nType == e_RaceType_Eunwol)
		ScreenTouch(871, 384);
	else if (nType == e_RaceType_Luminous)
		ScreenTouch(845, 395);
	else if (nType == e_RaceType_Adventurer || nType == e_RaceType_Cannoneer)
		ScreenTouch(861, 237);
	else if (nType == e_RaceType_Phantom)
		ScreenTouch(861, 394);
	else if (nType == e_RaceType_Mercedes)
		ScreenTouch(822, 352);
	else if (nType == e_RaceType_Evan)
		ScreenTouch(854, 394);
	else if (nType == e_RaceType_Aran)
		ScreenTouch(848, 319);
	else if (nType == e_RaceType_Cygnus)
		ScreenTouch(877, 284);
	else if (nType == e_RaceType_Kinesis)
		ScreenTouch(877, 441);
	else if (nType == e_RaceType_SiaAstelle)
		ScreenTouch(843, 415);
	else if (nType == e_RaceType_Ark)
		ScreenTouch(879, 326);
	else if (nType == e_RaceType_Kanna)
		ScreenTouch(876, 426);
}
