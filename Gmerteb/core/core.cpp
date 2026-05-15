#include "stdafx.h"
#include "general.h"
#include "gstring.h"
#include "../../common/globalvariable.h"
#include "Cell.h"
#include "DailyDungeon.h"
#include "MulungDungeon.h"
#include "MiniDungeon.h"
#include "MonsterDungeon.h"
#include "PyramidDungeon.h"
#include "EvolvingSystem.h"
#include "EliteDungeon.h"
#include "EpisodeDungeon.h"
#include "ExpeditionDungeon.h"
#include "CookingDungeon.h"
#include "PirateDungeon.h"
#include "DimensionInvade.h"
#include "MonsterPark.h"
#include "ExpTimeDungeon.h"
#include "AdventureYard.h"
#include "MTowerDungeon.h"
#include "../proc/SettingInfo.h"
#include "Character.h"
#include "core.h"
#include "../ComUIManager.h"

UINT_PTR GetEntityObject()
{
	//Static_get_Entity_m1194910881
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ENTITY_OBJECT));
}

UINT_PTR _GetEntityUserInfo(UINT_PTR dwEntityInfo)
{
	//Entity_get_User_m3569638499
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ENTITY_USER), dwEntityInfo);
}

void _Static_set_Temp(UINT_PTR dwTemp)
{
	UINT_PTR dwStaticInstance = _Static_get_Instance();
	// Static_set_Temp_m439374143
	if (dwStaticInstance)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_SET_TEMP), dwStaticInstance, dwTemp);
}

UINT_PTR GetEntityUserInfo()
{
	UINT_PTR dwUserInfo = 0;
	UINT_PTR dwEntityObject = GetEntityObject();
	if (dwEntityObject)
		dwUserInfo = _GetEntityUserInfo(dwEntityObject);

	return dwUserInfo;
}

UINT_PTR GetEntityUserProperty()
{
	UINT_PTR dwUserProperty = 0;

	UINT_PTR dwUserInfo = GetEntityUserInfo();
	if (dwUserInfo)
	{
		dwUserProperty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_USER_PROPERTY), dwUserInfo);
	}

	return dwUserProperty;
}

UINT_PTR GetGuilder()
{
	UINT_PTR dwGuilder = 0;

	UINT_PTR dwUserProperty = GetEntityUserProperty();
	if (dwUserProperty)
		dwGuilder = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY_GET_GUILDER), dwUserProperty);

	return dwGuilder;
}

UINT_PTR GetGuilderGuild()
{
	UINT_PTR dwGuild = 0;
	UINT_PTR dwGuilder = GetGuilder();
	if (dwGuilder)
		dwGuild = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GUILDER_GET_GUILD), dwGuilder);

	return dwGuild;
}

UINT_PTR GetUserPropertyWorld()
{
	UINT_PTR dwPropertyWorld = 0;
	UINT_PTR dwUserProperty = GetEntityUserProperty();
	if (dwUserProperty)
	{
		dwPropertyWorld = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROERTY_GET_WORLD), dwUserProperty);
	}
	return dwPropertyWorld;
}

void _Dictionary_GetEnumerator(UINT_PTR dwTree, UINT_PTR* dwEnumerator, DWORD dwSize)
{
	// 0x3594D6B	Dictionary_2_GetEnumerator_m1750807656_gshared 
	
	// Pending...
	/*
	memset(dwEnumerator, 0, sizeof(DWORD) * dwSize);
	dwEnumerator[0] = dwTree;
	dwEnumerator[2] = __DWORD(dwTree + 0x30);
	*/
}

UINT_PTR _ConvertEn2Kr(UINT_PTR dwEnName)
{
	UINT_PTR dwKrName = 0;
	//FuncNoParam fn_StaticGetInstance = 
	UINT_PTR dwStaticInstance = __QWORD(__QWORD(__QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_NAME_STATIC_GET_INSTANCE)) + 0xB8));

	if (dwStaticInstance != 0)
	{
		dwKrName = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_NAME_GET_STRING), dwStaticInstance, dwEnName);
	}

	return dwKrName;
}

UINT_PTR _Static_Get_Instance()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE)); // Static_get_Instance_m3066653761
}

UINT_PTR _Static_Get_Global()
{
	UINT_PTR dwGlobal = 0;
	UINT_PTR dwInstance = _Static_Get_Instance();
	if(dwInstance)
		dwGlobal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_GLOBAL), dwInstance);
	return dwGlobal;
}

UINT_PTR _Static_get_Field()
{
	UINT_PTR dwField = 0;

	UINT_PTR dwInstance = _Static_Get_Instance();
	if (dwInstance)
		dwField = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_FIELD), dwInstance); // Static_get_Field_m4072645370

	return dwField;
}

UINT_PTR GetFieldMemberInstance(UINT_PTR qwFuncAddr)
{
	UINT_PTR qwInst = 0;
	UINT_PTR qwField = _Static_get_Field();
	if (qwField)
		qwInst = CallParam1Func(qwFuncAddr, qwField);
	return qwInst;
}

int _CUIListNew_get_Count(UINT_PTR dwListNewCtrl)
{
	// CUIListNew_get_Count_m1003683670
	int nListNewGetCount = 0;
	if (dwListNewCtrl)
	{
		nListNewGetCount = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LISTNEW_CTRL_GET_COUNT), dwListNewCtrl);
	}

	return nListNewGetCount;
}

DWORD _CUIMultiList_get_Count(UINT_PTR dwMultiList)
{
	// CUIListNew_get_Count_m1003683670
	int nListNewGetCount = 0;
	if (dwMultiList)
	{
		nListNewGetCount = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUIMILTILIST_GET_COUNT), dwMultiList);
	}

	return nListNewGetCount;
}

UINT_PTR _List_1_get_Item_FromCtrl(UINT_PTR dwListNewCtrl, int nIdx)
{
	// List_1_get_Item_m2287542950_gshared
	UINT_PTR dwListElementInfo = 0;
	if (dwListNewCtrl)
	{
		dwListElementInfo = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_LISTNEW_SEARCH), dwListNewCtrl, nIdx);
	}
	return dwListElementInfo;
}

UINT_PTR _CUIListNew_get_ListItem(UINT_PTR dwListNewCtrl, int nIdx)
{
	UINT_PTR dwListItem = 0;
	UINT_PTR dwListItemCtrl = _List_1_get_Item_FromCtrl(dwListNewCtrl, nIdx);
	if (dwListItemCtrl)
		dwListItem = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LIST_ITEM_GET_ITEM), dwListItemCtrl);
	return dwListItem;
}

UINT_PTR MainInterface_get_Control()
{
	UINT_PTR dwMainInterfaceCtrl = 0;
	UINT_PTR dwMainInterface = __Field(ADDR_FIELD_GET_MAININTERFACE);
	if (dwMainInterface)
		dwMainInterfaceCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_GET_CTRL_MAININTERFACE), dwMainInterface); // MainInterface_get_Control_m2106499055
	return dwMainInterfaceCtrl;
}

DWORD GetGameCtrlActive(UINT_PTR dwControlPtr)
{
	DWORD dwIsEnabled = 0;

	if (dwControlPtr)
	{
		UINT_PTR dwGameObject = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwControlPtr);
		if (dwGameObject)
			dwIsEnabled = GetGameObjectActiveSelf(dwGameObject);
	}
	return dwIsEnabled;
}

UINT_PTR Component_Get_GameObject(UINT_PTR dwBehavior)
{
	//return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MONOBEHAVIOR_GET_GAMEOBJECT), dwBehavior);
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwBehavior);
}

DWORD GetGameCtrlActiveHierarchy(UINT_PTR dwControlPtr)
{
	DWORD dwEnabled = 0;

	if (dwControlPtr)
	{
		UINT_PTR dwGameObject = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_GAME_OBJECT), dwControlPtr);
		if (dwGameObject)
			dwEnabled = GetGameObjectActiveInHierarchy(dwGameObject);
	}
	return dwEnabled;
}

BOOL GetGameObjectActiveSelf(UINT_PTR dwGameObject)
{
	BOOL dwVisible = 0;
	if (dwGameObject)
	{
		dwVisible = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAMEOBJ_GET_ACTIVE_SELF), dwGameObject) & 0xFF);
	}
	return dwVisible;
}

Vector3 GetComponentPosition(UINT_PTR dwComponent)
{
	Vector3 stVector;
	memset(&stVector, 0, sizeof(Vector3));
	UINT_PTR dwGameObject = Component_Get_GameObject(dwComponent);
	if (dwGameObject)
	{
		UINT_PTR dwTransform = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_TRANSFORM), dwGameObject);

		if (dwTransform)
		{
			UINT_PTR dwVector = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TRANSFORM_GET_POSITION), dwTransform);
			DEBUG_PRINT(dwVector);
			//memcpy(&stVector, (void*)dwVector, 0xC);
		}
	}

	return stVector;
}

Vector3 GetComponentLocalPosition(UINT_PTR dwComponent)
{
	Vector3 stVector;
	memset(&stVector, 0, sizeof(Vector3));
	UINT_PTR dwGameObject = Component_Get_GameObject(dwComponent);
	if (dwGameObject)
	{
		UINT_PTR dwTransform = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_TRANSFORM), dwGameObject);

		if (dwTransform)
		{
			UINT_PTR dwVector = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TRANSFORM_GET_LOCAL_POSITION), dwTransform);
			DEBUG_PRINT(dwVector);
			//memcpy(&stVector, (void*)dwVector, 0xC);
		}
	}

	return stVector;
}

BOOL IsCUIButtonEnabled(UINT_PTR dwButton)
{
	BOOL bEnabled = FALSE;
	if(dwButton)
		bEnabled = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUIBUTTON_GET_ACTIVE), dwButton) & 0xFF);
	return bEnabled;
}

BOOL GetGameObjectActiveInHierarchy(UINT_PTR dwGameObject)
{
	BOOL dwVisible = 0;
	if (dwGameObject)
	{
		dwVisible = (BOOL)(CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_ACTIVE_IN_HIERARCHY), dwGameObject) & 0xFF);
	}
	return dwVisible;
}

UINT_PTR GetEntityAccount()
{
	UINT_PTR dwAccountInfo = 0;

	UINT_PTR dwStaticData = GetEntityObject();
	if (dwStaticData)
	{
		dwAccountInfo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ENTITY_ACCOUNT), dwStaticData);
	}
	return dwAccountInfo;
}

DWORD DateTime_get_Year(UINT_PTR dwTime)
{
	DWORD dwYear = 0;

	if (dwTime != 0)
	{
		dwYear = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_YEAR), (UINT_PTR)&dwTime);
	}
	return dwYear;
}

DWORD DateTime_get_Month(UINT_PTR dwTime)
{
	DWORD dwMonth = 0;

	if (dwTime != 0)
	{
		dwMonth = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MONTH), (UINT_PTR)&dwTime);
	}
	return dwMonth;
}

DWORD DateTime_get_Day(UINT_PTR dwTime)
{
	DWORD dwDay = 0;

	if (dwTime != 0)
	{
		dwDay = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DAY), (UINT_PTR)&dwTime);
	}
	return dwDay;
}

DWORD DateTime_get_Hour(UINT_PTR dwTime)
{
	DWORD dwHour = 0;

	if (dwTime != 0)
	{
		dwHour = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_HOUR), (UINT_PTR)&dwTime);
	}
	return dwHour;
}

DWORD DateTime_get_Minute(UINT_PTR dwTime)
{
	DWORD dwMinute = 0;

	if (dwTime != 0)
	{
		dwMinute = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MINUTE), (UINT_PTR)&dwTime);
	}
	return dwMinute;
}

DWORD DateTime_get_Second(UINT_PTR dwTime)
{
	DWORD dwSecond = 0;

	if (dwTime != 0)
	{
		dwSecond = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SECOND), (UINT_PTR)&dwTime);
	}
	return dwSecond;
}

UINT_PTR DateTime_get_Now()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DATETIME_GET_NOW));
}

UINT_PTR DateTime_get_UtcNow()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_DATETIME_GET_UTC_NOW));
}

DWORD GetCurrentDayOfWeek(DWORD dwContinent)
{
#if 1
	time_t rawtime;
	tm* timeinfo;
	time(&rawtime);
	UINT_PTR nHour = 0;
	if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
		nHour = 8;
	else if (dwContinent == e_ContinentType_America)
		nHour = -8;
	else if (dwContinent == e_ContinentType_Europe)
		nHour = 2;

	rawtime += nHour * 3600;
	timeinfo = localtime(&rawtime);
	int wday = timeinfo->tm_wday;
	return wday;
#else
	DWORD dwDayValue = 0;

	UINT_PTR qwTick = DateTime_get_UtcNow();

	UINT_PTR nHour = 0;
	if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
		nHour = 8;
	else if (dwContinent == e_ContinentType_America)
		nHour = -8;
	else if (dwContinent == e_ContinentType_Europe)
		nHour = 2;

	UINT_PTR qwNewTick = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DATE_TIME_ADDHOURS), (UINT_PTR)&qwTick, nHour);

	if (qwNewTick)
	{
		dwDayValue = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DAYOFWEEK), (UINT_PTR)&qwNewTick);
	}
	XMsg(L"Time Value <%lld> week<%d>", qwTick, dwDayValue);
	return dwDayValue;
#endif
}

DWORD GetCurrentHour()
{
	DWORD dwHour = 0;

	UINT_PTR qwTick = DateTime_get_Now();

	if (qwTick)
	{
		dwHour = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_HOUR), (UINT_PTR)&qwTick);
	}
	return dwHour;
}

DWORD GetCurrentMinute()
{
	DWORD dwMinute = 0;

	UINT_PTR qwTick = DateTime_get_Now();

	if (qwTick)
	{
		dwMinute = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MINUTE), (UINT_PTR)&qwTick);
	}
	//XMsg(L"Time Value <%lld> Minute <%d>", qwTick, dwMinute);
	return dwMinute;
}

DWORD GetCurrentSecond()
{
	DWORD dwSecond = 0;

	UINT_PTR qwTick = DateTime_get_Now();

	if (qwTick)
	{
		dwSecond = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SECOND), (UINT_PTR)&qwTick);
	}
	XMsg(L"Time Value <%lld> Second <%d>", qwTick, dwSecond);
	return dwSecond;
}

UINT_PTR _Static_get_Instance()
{
	// Static_get_Instance_m2159079833
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_GET_QUEST_INSTANCE));
}

UINT_PTR _Property_get_Control()
{
	//Property_get_Control_m2664215090
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwUserProperty = GetEntityUserProperty();

	if (dwUserProperty)
	{
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY_GET_CTRL), dwUserProperty);
	}
	return dwCtrl;
}

UINT_PTR GetUserWorldFlyweight()
{
	// Submit_OnUp_m2857553762 참고
	UINT_PTR dwWorldFlyWeight = 0;
	UINT_PTR dwPropertyWorld = GetUserPropertyWorld();
	if (dwPropertyWorld)
	{
		dwWorldFlyWeight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_GET_FLYWEIGHT), dwPropertyWorld);
	}
	return dwWorldFlyWeight;
}

BYTE IsGameAutoPlayable()
{
	// Submit_OnUp_m2857553762 참고
	BOOL bAvailable = FALSE;
	UINT_PTR dwWorldInfo = GetUserWorldFlyweight();
	if (dwWorldInfo && !IsBadReadPtr((void*)(dwWorldInfo + OFFSET_AUTO_PLAY_AVAILABLE_1), 4))
	{
		bAvailable = __BYTE(dwWorldInfo + OFFSET_AUTO_PLAY_AVAILABLE_1);
	}
	return bAvailable;
}

BOOL IsAutoPlayAvailable()
{
#ifdef  NO_AUTOPLAY_TEST
	return FALSE;
#else
	if (IsPartyAutoPlayAvailable() == FALSE)
		return FALSE;

	return IsGameAutoPlayable();
#endif
}

BOOL IsAutoPlayPopup_IsFreeTime()
{
#ifdef  NO_AUTOPLAY_TEST
	return FALSE;
#else
	BOOL bExist = FALSE;
	DWORD dwIsFreeTime = (DWORD)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUTO_PLAY_IS_FREE_TIME));
	if ((dwIsFreeTime & 0xFF) == 1)
		bExist = TRUE;
	return bExist;
#endif
}

BOOL IsShowAutoPlayPopup()
{
	return __IsValidField(ADDR_FUNC_GET_AUTOPLAY_POPUP);
}

void CloseAutoPlayPopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_AUTO_PLAY_POPUP_CLOSE));
}

void ChargeFreeAutoPlayTime()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CHARGE_AUTO_PLAY_FREE_TIME));
}

DWORD GetAutoPlayTime()
{
#ifdef  NO_AUTOPLAY_TEST
	return 0;
#else
	return (DWORD)CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_AUTOPLAY_TIME));
#endif
}

BOOL IsAutoPlaying()
{
	BOOL bAvailable = FALSE;
	UINT_PTR dwPropertyCtrl = _Property_get_Control();
	if (dwPropertyCtrl)
	{
		bAvailable = (BOOL)__BYTE(dwPropertyCtrl + 0x11);
	}

	return bAvailable;
}

void StartAutoPlay(BOOL bStart)
{
	if (bStart)
	{
		g_Character.PigRideLeave();
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_CN_ENABLECONTRL_SEND), 1, 0, 0, 0, 0, -1);
	}
	else
	{
		CallParam6Func(Ida2Real_MemoryAddr(ADDR_FUNC_CN_ENABLECONTRL_SEND), 0, 0, 0, 0, 0, -1);
	}
}

void ReviveReturnSend()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_REVIVE_CHARACTER_ON_UP));
}

void ReviveDirect()
{
	UINT_PTR dwPcField = GetPlayerAgent();
	if (dwPcField != 0)
	{
		UINT_PTR dwNewAction = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_GET_ACTION_NEW), dwPcField);
		if (dwNewAction != 0)
		{
			UINT_PTR dwWalker = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_WALKER), dwNewAction);
			if (dwWalker != 0)
			{
				UINT_PTR dwWalkerTerrain = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_GET_TERRAIN), dwWalker);
				if (dwWalkerTerrain != 0)
				{
					UINT_PTR dwTerrainIndex = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TERRAIN_GET_INDEX), dwWalkerTerrain);
					UINT_PTR dwBaseDirection = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_BASE_DIRECTION), dwNewAction);

					UINT_PTR dwRevivePopupField = __Field(ADDR_FUNC_FIELD_GET_REVIVE_POPUP);
					if (dwRevivePopupField != 0)
					{
						UINT_PTR dwRevivePopupControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_REVIVE_POPUP_GET_CONTROL), dwRevivePopupField);
						if (dwRevivePopupControl != 0 && __QWORD(dwRevivePopupControl + OFFSET_CHECK_ICON_OBJ) != 0)
						{
							UINT_PTR dwActive = (CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_OBJECT_GET_ACTIVE_IN_HIERARCHY), __QWORD(dwRevivePopupControl + OFFSET_CHECK_ICON_OBJ)) & 0xFF);
							
							CallParam5Func(Ida2Real_MemoryAddr(ADDR_FUNC_REVIVE_ITEM_SEND), dwTerrainIndex, __QWORD(dwWalker + OFFSET_WALKER_ABSOLUTE), dwBaseDirection, dwActive, 0);
						}
					}
				}
			}
		}
	}
}

BOOL StartDirectMove()
{
	UINT_PTR dwMovingField = __Field(ADDR_FUNC_FIELD_GET_DIRECT_MOVE_POPUP);
	if (dwMovingField)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DIRECTMOVEPOPUP_CTRL), dwMovingField);
		if (dwCtrl)
		{
			UINT_PTR dwSelectAuto = __QWORD(dwCtrl + OFFSET_SELECT_AUTO);
			if (dwSelectAuto)
			{
				BOOL bMinimized = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_IS_MINIMIZED), dwSelectAuto) & 0xFF;
				if (bMinimized)
				{
					_SendLog(L"打开自动任务");
					UINT_PTR dwBtnUnFolding = __QWORD(dwSelectAuto + OFFSET_AUTO_UNFOLDING);
					if (dwBtnUnFolding)
						CUIButtonTouch(dwBtnUnFolding);
					return Proc_Return;
				}

				UINT_PTR dwToggle = __QWORD(dwSelectAuto + OFFSET_SELECTAUTO_TOGGLE);
				if (dwToggle && CUIButton_Is_Active(dwToggle) == FALSE)
				{
					_SendLog(L"勾选自动开始任务");
					CUIButtonTouch(dwToggle);
					return Proc_Return;
				}
			}
		}
	}

	return Proc_Continue;
}

void DirectMoveCancel()
{
	UINT_PTR dwNavigation = __Field(ADDR_FUNC_FIELD_GET_NAVIGATION);
	if (dwNavigation)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_NAVIGATION_STOP_AUTOMOVE), dwNavigation, 0);
}

void NavigationStopManualMove()
{
	UINT_PTR dwNavigation = __Field(ADDR_FUNC_FIELD_GET_NAVIGATION);
	if (dwNavigation)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_NAVIGATION_STOP_NAVIGATION), dwNavigation, 0);
}

BOOL IsDirectMoving()
{
	BOOL bMoving = FALSE;
	UINT_PTR dwMovingField = __Field(ADDR_FUNC_FIELD_GET_DIRECT_MOVE_POPUP);
	if (dwMovingField != 0)
	{
		bMoving = TRUE;
	}

	return bMoving;
}

BOOL IsDisconnected()
{
	BOOL bDisconnected = FALSE;

	UINT_PTR dwDisconnectField = __Field(ADDR_FUNC_GAME_FIELD_GET_DISCONNECT_POPUP);
	UINT_PTR dwReconnectField = __Field(ADDR_FUNC_GAME_FIELD_GET_RECONNECT_POPUP);
	if (dwDisconnectField != 0 || dwReconnectField != 0)
	{
		bDisconnected = TRUE;
	}

	return bDisconnected;
}

BOOL IsLoadingScene()
{
	BOOL bIsPending = FALSE;
	UINT_PTR dwInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_STATIC_GET_INSTANCE));
	if (dwInstance != 0)
	{
		UINT_PTR dwFader = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_STATIC_GET_FADER), dwInstance);
		if (dwFader != 0)
		{
			bIsPending = (BOOL)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PARTY_FADER_GET_IS_PENDING), dwFader);
		}
	}

	return bIsPending;
}

BOOL IsDie()
{
	BOOL bDie = FALSE;

	UINT_PTR dwReviveField = __Field(ADDR_FUNC_FIELD_GET_REVIVE_POPUP);
	UINT_PTR dwReviveNotifyField = __Field(ADDR_FUNC_FIELD_GET_REVIVE_NOTIFY_POPUP);

	if (dwReviveField != 0 || dwReviveNotifyField != 0)
	{
		bDie = TRUE;
	}

	return bDie;
}

BOOL IsRide()
{
	BOOL bRide = FALSE;
	UINT_PTR dwPcField = GetPlayerAgent();
	if (dwPcField != 0)
	{
		UINT_PTR dwNewAction = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_GET_ACTION_NEW), dwPcField);
		if (dwNewAction != 0)
		{
			UINT_PTR dwIsRide = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACTION_GET_IS_RIDE), dwNewAction);
			if (dwIsRide != 0)
			{
				bRide = TRUE;
			}
		}
	}

	return bRide;
}

UINT_PTR GetPlayer(UINT_PTR dwUserProperty)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_INFO), dwUserProperty);
}

UINT_PTR GetPlayerName(UINT_PTR dwPlayer, WCHAR* szPlayerName)
{
	UINT_PTR dwName = 0;
	if (dwPlayer != 0)
	{
		dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_NAME), dwPlayer);
		if (dwName != 0)
		{
			GString strName;
			strName.SetBuffer(dwName);
			strName.GetString(szPlayerName);
		}
	}
	return dwName;
}

UINT_PTR GetActor(UINT_PTR dwUserProperty)
{
	// Property_get_Actor_m1057792115
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_PROPERTY_GET_ACTOR), dwUserProperty);
}

UINT_PTR GetActorHealth64(UINT_PTR dwActor)
{
	// Actor_get_Health64_m3058527001
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CUR_HEALTH), dwActor);
}

DWORD GetActorMana(UINT_PTR dwActor)
{
	// Actor_get_Mana_m3171661227
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CUR_MANA), dwActor);
}

UINT_PTR GetAgentActionNew(UINT_PTR dwAgent)
{
	if (!dwAgent) return 0;
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_GET_ACTION_NEW), dwAgent);
}

UINT_PTR GetWalkerCell(UINT_PTR dwWalker)
{
	if (!dwWalker) return 0;
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_GET_CELL), dwWalker);
}

UINT_PTR SetWalkerCell(UINT_PTR dwWalker, UINT_PTR dwCell)
{
	if (!dwWalker) return 0;
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_SET_CELL), dwWalker, dwCell);
}

UINT_PTR GetAgentCell(UINT_PTR dwAgent)
{
	if (!dwAgent) return 0;
	Action* actionNew = (Action*)GetAgentActionNew(dwAgent);
	if (actionNew)
	{
		UINT_PTR dwWalker = actionNew->get_Walker();
		if (dwWalker != 0)
		{
			return GetWalkerCell(dwWalker);
		}
	}
	return 0;
}

UINT_PTR SetAgentCell(UINT_PTR dwAgent, UINT_PTR dwCell)
{
	if (!dwAgent) return 0;
	Action* actionNew = (Action*)GetAgentActionNew(dwAgent);
	if (actionNew)
	{
		UINT_PTR dwWalker = actionNew->get_Walker();
		if (dwWalker != 0)
		{
			return SetWalkerCell(dwWalker, dwCell);
		}
	}
	return 0;
}

UINT_PTR GetPlayerAgent()
{
	return __Field(ADDR_FUNC_GAME_FIELD_GET_PC);
}

BOOL IsBeginerTutorial()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_TUTORIAL_UI);
}

BOOL IsTutorialPopupOpen()
{
	return __IsValidField(ADDR_FUNC_GET_TUTORIAL_POPUP_CONTROL);
}

void EndNewTutorialPopup()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_TUTORIAL_POPUP), 1);
}

UINT_PTR SkipBeginerTutorial()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SKIP_BEGINER_TUTORIAL));
}

BOOL IsEasyMoviePlayPopup()
{
	return __IsValidField(ADDR_FUNC_FIELD_GET_EASY_MOVIE_PLAY_POPUP);
}

BOOL SkipEasyMoviePlay()
{
	BOOL bSkip = FALSE;
	if (IsEasyMoviePlayPopup() == TRUE)
	{
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_SKIP_EASY_MOVIE_PLAY));
		bSkip = TRUE;
	}
	return bSkip;
}

BOOL _CUIText_GetText(UINT_PTR dwHandle, WCHAR* szName)
{
	BOOL bGet = FALSE;

	if (dwHandle != 0)
	{
		UINT_PTR dwUILabel = __QWORD(dwHandle + OFFSET_CUITEXT_UILABEL);		// public void Append(int value)
		if (dwUILabel != 0)
		{
			UINT_PTR dwText = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_UILABEL_GET_TEXT), dwUILabel);
			if (dwText != 0)
			{
				GString strName;
				strName.SetBuffer(dwText);
				strName.GetString(szName);
				bGet = TRUE;
			}
		}
	}

	return bGet;
}

DWORD GetResolutionWidth()
{
	DWORD dwWidth = 0;
	BYTE dwResolution[128] = { 0, };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SCREEN_GET_CURRENT_RESOLUTION), (UINT_PTR)dwResolution);
	dwWidth = __DWORD((UINT_PTR)dwResolution);
	return dwWidth;
}

DWORD GetResolutionHeight()
{
	DWORD dwHeight = 0;
	DWORD dwResolution[8] = { 0, };
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SCREEN_GET_CURRENT_RESOLUTION), (UINT_PTR)dwResolution);
	dwHeight = __DWORD((UINT_PTR)dwResolution + 4);
	return dwHeight;
}

UINT_PTR GetPlayerCharNo(UINT_PTR dwPlayer)
{
	UINT_PTR dwCharNo = 0;
	if (dwPlayer != 0)
	{
		dwCharNo = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PLAYER_CHAR_NO), dwPlayer);
	}
	return dwCharNo;
}

BOOL IsInAnyDungeon(BOOL bNoMini/*=FALSE*/)
{
	return g_MonsterDungeon.IsInDungeon() ||
		g_MulungDungeon.IsInDungeon() ||
		g_DailyDungeon.IsInDungeon() ||
		(bNoMini == FALSE && g_MiniDungeon.IsInDungeon()) ||
		g_EliteDungeon.IsInDungeon() ||
		g_EvolvingSystem.IsInDungeon() ||
		g_PyramidDungeon.IsInDungeon() ||
		g_EpisodeDungeon.IsInDungeon() ||
		g_CookingDungeon.IsInDungeon() ||
		g_DimensionInvade.IsInDungeon() ||
		g_ExpeditionDungeon.IsInDungeon() ||
		g_MTowerDungeon.IsInDungeon() ||
		g_PirateDugeon.IsInDungeon() ||
		g_MonsterPark.IsInDungeon() ||
		g_ExpTimeDungeon.IsInDungeon();
		//g_AdventureYard.IsInDungeon();
}

UINT_PTR CUIButton_Get_Handler(UINT_PTR dwButton)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BTN_GET_HANDLER), dwButton);
}

BOOL CUIButton_Is_Active(UINT_PTR dwButton)
{
	return __BYTE(dwButton + OFFSET_BUTTON_ACTIVE);
}

void SetClickButtonWithHandle(UINT_PTR dwActiveButton)
{
}

void SetClickButtonWithoutHandle()
{
}

Vector2 getWalkerAbsolute(UINT_PTR dwWalker)
{
	Vector2 absPos; absPos.init();
	//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_GET_ABSOLUTE), (UINT_PTR)&absPos, dwWalker);
	absPos.x = __FLOAT(dwWalker + 0x4C);
	absPos.y = __FLOAT(dwWalker + 0x50);
	return absPos;
}

void SetWalkerAbsolute(UINT_PTR dwWalker, Vector2 stVector)
{
	//CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_WALKER_SET_ABSOLUTE), dwWalker, (DWORD)stVector.x, (DWORD)stVector.y);
	__FLOAT(dwWalker + 0x4C) = stVector.x;
	__FLOAT(dwWalker + 0x50) = stVector.y;
}

void Define_SetEnable(DWORD dwType)
{
	UINT_PTR dwStaticInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_INSTANCE_DEFINE));
	if (dwStaticInstance)
	{
		UINT_PTR dwDefine = __QWORD(dwStaticInstance + 0x10); // Static__get_Define
		if(dwDefine)
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DEFINE_SET_ENABLED), dwDefine, dwType);
	}
}

// public enum PotionSlot.SlotType
void SetQuickSlotPotion(DWORD dwSlotIdx, DWORD dwStrategyID)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_SET_QUICKSLOT_POTION_SEND), dwSlotIdx, dwStrategyID);
}

BOOL IsTimeOver(DWORD dwTimeVal, DWORD dwContinent)
{
	return TRUE;

	int dwBaseHour = LOWORD(dwTimeVal);
	int dwBaseMinute = HIWORD(dwTimeVal);

	
	int dwCurHour = 0;
	int dwCurMinute = 0;
	GetCurTimeInfo(dwContinent, dwCurHour, dwCurMinute);

	BOOL bOver = FALSE;
	if (dwCurHour > dwBaseHour)
		bOver = TRUE;
	else if (dwCurHour == dwBaseHour)
	{
		if (dwCurMinute > dwBaseMinute)
			bOver = TRUE;
	}

	return bOver;
}

UINT_PTR GetWifiWarningPopupControl()
{
	UINT_PTR dwWifiWarningControl = 0;
	UINT_PTR dwStatic = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_STATIC_GET_INSTANCE));
	if (dwStatic != 0)
	{
		UINT_PTR dwTitle = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_STATIC_GET_TITLE), dwStatic);
		if (dwTitle != 0)
		{
			UINT_PTR dwWifiWarningPopup = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_TITLE_GET_WIFI_WARNING_POPUP), dwTitle);
			if (dwWifiWarningPopup != 0)
				dwWifiWarningControl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_WIFI_WARNING_POPUP_GET_CONTROL), dwWifiWarningPopup);
		}
	}

	return dwWifiWarningControl;
}

BOOL IsOpenDownloadPopup()
{
	BOOL bOpen = FALSE;
	UINT_PTR dwWifiWarningControl = GetWifiWarningPopupControl();
	if (dwWifiWarningControl != 0)
		bOpen = (BOOL)GetGameCtrlActiveHierarchy(dwWifiWarningControl);

	return bOpen;
}

void ConfirmDownloadResource()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_LOGIN_OK_BUTTON_ON_UP));
}

BOOL IsBlockedAccount()
{
	BOOL bIsBlocked = FALSE;

	if (IsOpenDownloadPopup())
	{
		UINT_PTR dwWifiWarningControl = GetWifiWarningPopupControl();
		UINT_PTR dwTextDisc = __QWORD(dwWifiWarningControl + OFFSET_WIFIPOPUP_TEXTDISC);
		if (dwTextDisc)
		{
			WCHAR wszTextDisc[MAX_STRING_LEN] = { 0, };
			_CUIText_GetText(dwTextDisc, wszTextDisc);
			XMsg(L"NoticePopup Text:%s", wszTextDisc);

			if (wcsstr(wszTextDisc, (WCHAR*)L"非正常進行遊戲") != NULL || 
				(wcsstr(wszTextDisc, (WCHAR*)L"to the game has been") != NULL && wcsstr(wszTextDisc, (WCHAR*)L"restricted") != NULL) ||
				wcsstr(wszTextDisc, (WCHAR*)L"to the game has been restricted") != NULL ||
				wcsstr(wszTextDisc, (WCHAR*)L"永久受到限制") != NULL)
			{
				XMsg(L"Account is blocked");
				bIsBlocked = TRUE;
			}
		}
	}

	return bIsBlocked;
}

void CheckNetworkError()
{
	static QWORD qwConfirmTick = 0;
	static int nConfirmErroCnt = 0;
#if 0
	if (GetInitialPopup())
	{
		if (qwConfirmTick == 0 || GetTickCount64() - qwConfirmTick > 60 * 1000)
		{
			if (nConfirmErroCnt < 3)
			{
				XMsg(L"[CheckNetworkError] Confirm Network Error-%d", nConfirmErroCnt);
				ConfirmInitialPopup();
			}
			else
			{
				_SendLog(_T("遊戲遊戲網路異常，強制結束遊戲"));
				KillMe();
			}
			nConfirmErroCnt++;
			qwConfirmTick = GetTickCount64();
		}
	}
#else

	int nCnt = 3;
	int nInterval = 60;
	if (g_SettingInfo.GetShared()->bConfirmErrMsg)
	{
		nCnt = g_SettingInfo.GetShared()->dwConfirmErrCnt;
		nInterval = g_SettingInfo.GetShared()->dwConfirmErrInterval;
	}
	if (nConfirmErroCnt < nCnt)
	{
		if (GetInitialPopup())
		{
			if (qwConfirmTick == 0 || GetTickCount64() - qwConfirmTick > nInterval * 1000)
			{
				//XMsg(L"[CheckNetworkError] Confirm Network Error-%d", nConfirmErroCnt);
				_SendLog(L"點擊網路異常彈窗確認按鈕(%d)", nConfirmErroCnt + 1);
				ConfirmInitialPopup();
				nConfirmErroCnt++;
				qwConfirmTick = GetTickCount64();
			}
		}
	}
#endif
}

void CheckRestartPopupDisplayed()
{
	static UINT_PTR dwPopupShowTime = 0;
	if (dwPopupShowTime == 0)
	{
		if (IsOpenDownloadPopup())
		{
			UINT_PTR dwWifiWarningControl = GetWifiWarningPopupControl();
			UINT_PTR dwTextDisc = __QWORD(dwWifiWarningControl + OFFSET_WIFIPOPUP_TEXTDISC);
			if (dwTextDisc)
			{
				WCHAR wszTextDisc[MAX_STRING_LEN] = { 0, };
				_CUIText_GetText(dwTextDisc, wszTextDisc);

				XMsg(L"[CheckRestartPopupDisplayed] Popup Text:%s", wszTextDisc);

				if (wcsstr(wszTextDisc, (WCHAR*)L"更穩定的進行遊戲") != NULL || 
					wcsstr(wszTextDisc, (WCHAR*)L"目前伺服器維護") != NULL ||
					wcsstr(wszTextDisc, (WCHAR*)L"與伺服器連線失敗") != NULL ||
					wcsstr(wszTextDisc, (WCHAR*)L"more stable gameplay experience") != NULL)
					dwPopupShowTime = GetTickCount64();
			}
		}
	}
	else
	{
		if (GetTickCount64() - dwPopupShowTime > 10 * 1000)
		{
			XMsg(L"[ExitGameProcess]================<Exit Game Need By Restart Popup>==============");
			//GetNetwork()->SendEventPacketToUI(e_SO_UI_ExitEmulater_MySelf);
			dwPopupShowTime = GetTickCount64();
		}
	}
}

Vector2 GetBoxColliderSize(UINT_PTR dwAgent)
{
	Vector2 stVector; stVector.init();

	UINT_PTR dwCollider = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOX_COLLIDER), 0, dwAgent);
	//DEBUG_PRINT(dwCollider);
	if (dwCollider)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_BOX_COLLIDER_GET_SIZE), (UINT_PTR)&stVector, dwCollider);

	return stVector;
}

void CUIButtonDownProcess(UINT_PTR dwButton, float xPos, float yPos)
{
	UINT_PTR qwVector;
	qwVector = __DWORD((UINT_PTR)&xPos) + __DWORD((UINT_PTR)&yPos) << 32;
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUIBUTTON_DOWNPRESS), dwButton, qwVector, 1, 0);
}

void CUIButtonUpProcess(UINT_PTR dwButton)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CUIBUTTON_UPPRESS), dwButton, 1);
}

void CUIButtonTouch(UINT_PTR dwButton, float xPos/*=0*/, float yPos/*=0*/)
{
	if (xPos == 0)
		xPos = (float)(rand() % 30);
	if(yPos == 0)
		yPos = (float)(rand() % 30);
	CUIButtonDownProcess(dwButton, xPos, yPos);
	CUIButtonUpProcess(dwButton);
}

DWORD GetBattlePoint(UINT_PTR dwUserResult)
{
	// BattlerResult_get_BattlePoint_m1236339336
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BATTLE_POINT), dwUserResult);
}

BOOL IsInTimePeriod(DWORD dwContinent, int nFrom, int nTo)
{
	UINT_PTR dwCurUtcNow = DateTime_get_UtcNow();
	int dwCurHour = DateTime_get_Hour(dwCurUtcNow);
	int dwCurMinute = DateTime_get_Minute(dwCurUtcNow);
	//DEBUG_PRINT(dwCurHour);
	if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
		dwCurHour += 8;
	else if (dwContinent == e_ContinentType_America)
		dwCurHour -= 8;
	else if (dwContinent == e_ContinentType_Europe)
		dwCurHour += 2;

	if (dwCurHour >= 24)
		dwCurHour -= 24;
	else if (dwCurHour < 0)
		dwCurHour += 24;
	//XMsg(L"================Time by continet:%d", dwCurHour);

	if (dwCurHour >= nFrom && dwCurHour <= nTo)
		return TRUE;

	return FALSE;
}

BOOL IsInTimePeriod(DWORD dwContinent, int nFromHour, int nFromMin, int nToHour, int nToMin)
{
	UINT_PTR dwCurUtcNow = DateTime_get_UtcNow();
	int dwCurHour = DateTime_get_Hour(dwCurUtcNow);
	int dwCurMinute = DateTime_get_Minute(dwCurUtcNow);
	//DEBUG_PRINT(dwCurHour);
	if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
		dwCurHour += 8;
	else if (dwContinent == e_ContinentType_America)
		dwCurHour -= 8;
	else if (dwContinent == e_ContinentType_Europe)
		dwCurHour += 2;

	if (dwCurHour >= 24)
		dwCurHour -= 24;
	else if (dwCurHour < 0)
		dwCurHour += 24;
	//XMsg(L"================Time by continet:%d", dwCurHour);

	if ((dwCurHour > nFromHour || (dwCurHour == nFromHour && dwCurMinute >= nFromMin)) && 
		(dwCurHour < nToHour || (dwCurHour == nToHour && dwCurMinute <= nFromMin)))
		return TRUE;

	return FALSE;
}

UINT_PTR GetExitPopup()
{
	return __Field(ADDR_FUNC_GET_EXIT_POPUP);
}

UINT_PTR GetExitPopupCtrl()
{
	UINT_PTR dwExitCtrl = 0;
	UINT_PTR dwExitPopup = GetExitPopup();
	if(dwExitPopup)
		dwExitCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_EXIT_POPUP_CTRL), dwExitPopup);
	return dwExitCtrl;
}

void OnShowToday()
{
	XMsg(L"=================== On Show Today Called ===================");
}

void OnShowPromotion()
{
	XMsg(L"@@@@@@@@@@@@@@@@@@@@@@@@ Show Promotion Called @@@@@@@@@@@@@@@@@@@@@@@@");
}

UINT_PTR GetNPAToy()
{
	// private ToyClass <ToyListener>k__BackingField;
	UINT_PTR dwNPAToy = 0;
	XMsg(L"Enable Show Today Started ========1=========");
	if (__QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_TOY_OBJECT)) == 0)
		return 0;
	XMsg(L"Enable Show Today Started ========2=========");

	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_TOY_OBJECT));
	// NGameObject.NToy.Proxy.Toy$$ShowToday	
	UINT_PTR dwGlobalVal = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GET_TOY_OBJECT));
	DEBUG_PRINT(dwGlobalVal);
	if (dwGlobalVal == 0)
		return 0;
	XMsg(L"Enable Show Today Started ========3=========(%X)", dwGlobalVal);
	UINT_PTR dwGlobal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_SIGNLETON_INSTANCE), dwGlobalVal);
	DEBUG_PRINT(dwGlobal);
	UINT_PTR dwVal1 = __QWORD(dwGlobal + 0x20);
	DEBUG_PRINT(dwVal1);
	if (dwVal1)
	{
		UINT_PTR dwVal2 = __QWORD(dwVal1 + 0x20);
		DEBUG_PRINT(dwVal2);
		if (dwVal2)
		{
			// NPA.Toy$$ShowToday
			dwNPAToy = __QWORD(dwVal2 + 0x10);
		}
	}

	return dwNPAToy;
}

BOOL EnableShowToday(BOOL bEnable)
{
	// NPA.Toy$$ShowToday
	UINT_PTR dwVal3 = GetNPAToy();
	DEBUG_PRINT(dwVal3);
	if (dwVal3)
	{
		UINT_PTR dwOrgFunc = __QWORD(__QWORD(dwVal3) + 0xB28);
		XMsg(L"Org Toy Show Func(%llX,%llX)", dwOrgFunc, Real2Ida_MemoryAddr(dwOrgFunc));
		if (dwOrgFunc)
		{
			__QWORD(__QWORD(dwVal3) + 0xB28) = (UINT_PTR)OnShowToday;
			return TRUE;
		}
	}

	return FALSE;
}

BOOL EnableShowPromotion(BOOL bEnable)
{
	// NPA.Toy$$ShowPromotion
	XMsg(L"==========Set Promotion Show Functlion");
	UINT_PTR dwVal3 = GetNPAToy();
	DEBUG_PRINT(dwVal3);
	if (dwVal3)
	{
		UINT_PTR dwOrgFunc = __QWORD(__QWORD(dwVal3) + 0xAE8);
		XMsg(L"Org Promotion Show Func(%llX,%llX,%llX)", dwOrgFunc, Real2Ida_MemoryAddr(dwOrgFunc), (UINT_PTR)OnShowPromotion);
		if (dwOrgFunc != (UINT_PTR)OnShowPromotion)
		{
			__QWORD(__QWORD(dwVal3) + 0xAE8) = (UINT_PTR)OnShowPromotion;
			return TRUE;
		}
	}

	return FALSE;
}

void OpenMainMenu()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MAIN_MENU));
}

void CloseMainMenu()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MAIN_MENU));
}

BOOL IsMainMenuOpen()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_IS_MAINMENU_OPEN)) & 0xFF;
}

// public enum DepthManager.DepthLayer
void PrintTopWidgetInfo(DWORD dwDepthLayer)
{
	/*
	UINT_PTR dwUIMainInstance = CallNoParamFunc(Ida2Real_MemoryAddr(0x62F8A0C));	// public static UIMain get_Instance()
	if (dwUIMainInstance)
	{
		DWORD dwDepthManager = __DWORD(dwUIMainInstance + 0x20);
		if (dwDepthManager)
		{
			DWORD dwTopWidget = CallParam2Func(Ida2Real_MemoryAddr(0x62F10AC), dwDepthManager, dwDepthLayer); // public UIWidget GetTopWidget(DepthManager.DepthLayer targetLayer = 2000)
			if (dwTopWidget)
			{
				XMsg(L"============ Top Widget Layer(%d,%X) => %X", dwDepthLayer, dwDepthLayer, dwTopWidget);
				DWORD dwGameObject = Component_Get_GameObject(dwTopWidget);
				if (dwGameObject)
				{
					DWORD dwName = CallParam1Func(Ida2Real_MemoryAddr(0x3D938A0), dwGameObject); // public string get_name(), public class Object 
					if (dwName)
					{
						char szName[MEDIUM_STRING_LEN] = { 0, };
						GString strName;
						strName.SetBuffer(dwName);
						int dwLen = strName.GetAnsiString(szName);
						XMsg(L"Widget Name:%s", szName);
					}
				}
			}
		}
	}*/
}

UINT_PTR GetContentOpenPopupControl()
{
	return __Field(ADDR_FUNC_FIELD_GET_CONTENTS_POPUP);
}

BOOL IsMainInterfaceBackground()
{
	UINT_PTR dwUIMain = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_UIMAIN_GET_INSTANCE));	// public static UIMain get_Instance()
	char szTopWidgetName[MEDIUM_STRING_LEN] = { 0, };
	char szCloseBtnName[MEDIUM_STRING_LEN] = { 0, };
	if (dwUIMain)
	{
		UINT_PTR dwDepthManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEPTH_MANAGER), dwUIMain);	// public DepthManager get_DepthManager()
		if (dwDepthManager)
		{
			UINT_PTR dwButton = 0;
			UINT_PTR dwIControl = 0;
			DWORD dwType = (DWORD)CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_DEPTHMANAGER_GETBACK_BUTTON), dwDepthManager, (UINT_PTR)&dwButton, (UINT_PTR)&dwIControl); // public DepthManager.BackButtonProcessKind GetBackButton(out CUIButton button, out IControl ownerControl)
			if (dwType == 3)
				return TRUE;
		}
	}

	return FALSE;
}

UINT_PTR UIRect_Get_GameObject(UINT_PTR dwUIRect)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_UIRECT_GET_GAME_OBJECT), dwUIRect);
}

int g_nTopPanelCount;
UPanel g_aryTopPanelList[MAX_UPANEL_COUNT];
void RefreshTopPanel(BOOL bPrint/*=FALSE*/, BOOL bAll/*=FALSE*/)
{
	g_nTopPanelCount = 0;
	memset(g_aryTopPanelList, 0, sizeof(g_aryTopPanelList));

	UINT_PTR dwUIMainInstance = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_UIMAIN_GET_INSTANCE));	// public static UIMain get_Instance()
	//if(bPrint) DEBUG_PRINT(dwUIMainInstance);
	if (dwUIMainInstance)
	{
		UINT_PTR dwDepthManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEPTH_MANAGER), dwUIMainInstance);	// public DepthManager get_DepthManager()
		if (bPrint) DEBUG_PRINT(dwDepthManager);
		if (dwDepthManager)
		{
			UINT_PTR dwDict = __QWORD(dwDepthManager + 0x30);
			if (bPrint) DEBUG_PRINT(dwDict);
			if (dwDict)
			{
				int nCount = Dictionary_Get_Count(dwDict);
				if (bPrint) XMsg(L"Depth Count:%d", nCount);
				for (int i = 0; i < nCount; i++)
				{
					DWORD dwDepthLayer = (DWORD)Dictionary_Get_ItemDWORDKey(dwDict, i);
					UINT_PTR dwList = Dictionary_Get_Item(dwDict, i);
					if (bPrint) XMsg(L"DepthLayer:(%d) -> %d List:%X", i + 1, dwDepthLayer, dwList);
					if (bAll == FALSE && (dwDepthLayer == 550 || dwDepthLayer == 560 || dwDepthLayer == 570 || dwDepthLayer == 580
						|| dwDepthLayer == 600 || dwDepthLayer == 605 || dwDepthLayer == 610 || dwDepthLayer == 20000 || dwDepthLayer == 20500 || dwDepthLayer == 21000))
						continue;
					if (dwList)
					{
						int nListCnt = List_Get_Count(dwList);
						if (bPrint) XMsg(L"List Cnt:%d", nListCnt);
						if (i == 0 && nListCnt > 2)
							nListCnt = 2;
						if (bPrint) XMsg(L"List Cnt2:%d", nListCnt);
						for (int j = 0; j < nListCnt; j++)
						{
							UINT_PTR dwListItem = List_Get_Item(dwList, j);
							if (bPrint) XMsg(L"List Item:%d->%llX", j, dwListItem);
							if (dwListItem)
							{
								DWORD dwDepthLayer2 = __DWORD(dwListItem + 0x38);
								char szName[MEDIUM_STRING_LEN] = { 0, };
								UINT_PTR dwUIPanel = __QWORD(dwListItem + 0x20);
								if (bPrint) XMsg(L"Panel:%llX", dwUIPanel);
								if (bAll == FALSE && dwDepthLayer2 != 1900 && (__QWORD(dwUIPanel + 0x68) == 0 || __DWORD(dwUIPanel + 0x70) == 1)) continue;
								if (dwUIPanel)
								{
									UINT_PTR dwGameObject = UIRect_Get_GameObject(dwUIPanel);
									if (bPrint) XMsg(L"GameObject:%llX", dwGameObject);
									if (dwGameObject && GetGameObjectActiveSelf(dwGameObject))
									{
										UINT_PTR dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_GET_NAME), dwGameObject); // public string get_name(), public class Object 
										if (bPrint) XMsg(L"GameObject Name:%llX", dwName);
										if (dwName)
										{
											GString strName;
											strName.SetBuffer(dwName);
											if (bPrint) XMsg(L"GameObject Name2:%s", strName.GetString());
											strName.GetAnsiString(szName);
											if (szName[0])
											{
												g_aryTopPanelList[g_nTopPanelCount].dwUPanel = dwUIPanel;
												g_aryTopPanelList[g_nTopPanelCount].bIsNeedBackground = __DWORD(dwListItem + 0x18);
												strcpy(g_aryTopPanelList[g_nTopPanelCount].szPanelName, szName);
												g_aryTopPanelList[g_nTopPanelCount].nDepthLayer = dwDepthLayer2;
												UINT_PTR qwListCtrl = __QWORD(dwListItem + 0x40);
												if (qwListCtrl)
												{
													g_aryTopPanelList[g_nTopPanelCount].nControlCount = List_Get_Count(qwListCtrl);
													for (int i = 0; i < g_aryTopPanelList[g_nTopPanelCount].nControlCount; i++)
														g_aryTopPanelList[g_nTopPanelCount].aryControls[i] = List_Get_Item(qwListCtrl, i);
												}
												g_nTopPanelCount++;
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}


	if (bPrint)
	{
		XMsg(L"Panel Count:%d", g_nTopPanelCount);
		for (int i = 0; i < g_nTopPanelCount; i++)
		{
			XMsg("DepthInfo Item:%d -> UIPanel:%llX, Name:%s, IsNeedBackground:%d, DepthLayer:%d, ControlCount:%d",
				i, g_aryTopPanelList[i].dwUPanel, g_aryTopPanelList[i].szPanelName, g_aryTopPanelList[i].bIsNeedBackground, g_aryTopPanelList[i].nDepthLayer, g_aryTopPanelList[i].nControlCount);
			for (int j = 0; j < g_aryTopPanelList[i].nControlCount; j++)
				XMsg(L">>>> Control:%d->%llX", j, g_aryTopPanelList[i].aryControls[j]);
		}
	}
}

UINT_PTR GetUPanelWithName(const char* szPanelName, BOOL bSame/*=FALSE*/)
{
	UINT_PTR dwPanel = 0;
	for (int i = 0; i < g_nTopPanelCount; i++)
	{
		if (bSame)
		{
			if (strcmp(g_aryTopPanelList[i].szPanelName, szPanelName) != 0)
				continue;
		}
		else
		{
			if (strstr(g_aryTopPanelList[i].szPanelName, szPanelName) == NULL)
				continue;
		}
		dwPanel = g_aryTopPanelList[i].dwUPanel;
		break;
	}

	return dwPanel;
}

UINT_PTR GetIControlWithName(const char* szPanelName, BOOL bSame/*=FALSE*/)
{
	UINT_PTR dwICtrl = 0;
	for (int i = 0; i < g_nTopPanelCount; i++)
	{
		if (bSame)
		{
			if (strcmp(g_aryTopPanelList[i].szPanelName, szPanelName) != 0)
				continue;
		}
		else
		{
			if (strstr(g_aryTopPanelList[i].szPanelName, szPanelName) == NULL)
				continue;
		}
		if(g_aryTopPanelList[i].nControlCount > 0)
			dwICtrl = g_aryTopPanelList[i].aryControls[0];
		break;
	}

	return dwICtrl;
}

BOOL IsMainBackGround()
{
	UINT_PTR dwUIMain = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_UIMAIN_GET_INSTANCE));	// public static UIMain get_Instance()
	if (dwUIMain)
	{
		UINT_PTR dwDepthManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEPTH_MANAGER), dwUIMain);	// public DepthManager get_DepthManager()
		if (dwDepthManager)
		{
			UINT_PTR dwButton = 0;
			UINT_PTR dwIControl = 0;
			DWORD dwType = (DWORD)CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_DEPTHMANAGER_GETBACK_BUTTON), dwDepthManager, (UINT_PTR)&dwButton, (UINT_PTR)&dwIControl); // public DepthManager.BackButtonProcessKind GetBackButton(out CUIButton button, out IControl ownerControl)
			if (dwType == 3 && dwButton == 0 && dwIControl == 0)
				return TRUE;
		}
	}

	return FALSE;
}

BOOL IsNowTopWidget(const WCHAR *szWidgetName, const WCHAR* szButtonName, BOOL bPrint/*=FALSE*/, UINT_PTR* pButtonPtr/*=NULL*/, UINT_PTR* pControlPtr/*=NULL*/)
{
	UINT_PTR dwUIMain = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_UIMAIN_GET_INSTANCE));	// public static UIMain get_Instance()
	if(bPrint)
		DEBUG_PRINT(dwUIMain);
	WCHAR szTopWidgetName[MEDIUM_STRING_LEN] = { 0, };
	WCHAR szCloseBtnName[MEDIUM_STRING_LEN] = { 0, };
	if (dwUIMain)
	{
		UINT_PTR dwDepthManager = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DEPTH_MANAGER), dwUIMain);	// public DepthManager get_DepthManager()
		if (bPrint)
			DEBUG_PRINT(dwDepthManager);
		if (dwDepthManager)
		{
			UINT_PTR dwButton = 0;
			UINT_PTR dwIControl = 0;
			DWORD dwType = (DWORD)CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_DEPTHMANAGER_GETBACK_BUTTON), dwDepthManager, (UINT_PTR)&dwButton, (UINT_PTR)&dwIControl); // public DepthManager.BackButtonProcessKind GetBackButton(out CUIButton button, out IControl ownerControl)
			if (pButtonPtr != NULL)
				*pButtonPtr = dwButton;
			if (pControlPtr != NULL)
				*pControlPtr = dwIControl;
			if (bPrint)
				XMsg(L"Type:%d Button:%llX IControl:%llX", dwType, dwButton, dwIControl);
			if (dwIControl)
			{
				UINT_PTR dwObj = Component_Get_GameObject(dwIControl);
				if (bPrint)
					DEBUG_PRINT(dwObj);
				if (dwObj)
				{
					UINT_PTR dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_GET_NAME), dwObj);	// public class Object			public string get_name()
					if (bPrint)
						DEBUG_PRINT(dwName);
					if (dwName)
					{
						GString strName(dwName);
						wcscpy_s(szTopWidgetName, MEDIUM_STRING_LEN, strName.GetString());
						if (bPrint)
							XMsg(L"IControl Name:%s", strName.GetString());
					}
				}
			}
			if (dwButton)
			{
				UINT_PTR dwObj = Component_Get_GameObject(dwButton);
				//DEBUG_PRINT(dwObj);
				if (dwObj)
				{
					UINT_PTR dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_GET_NAME), dwObj);
					//DEBUG_PRINT(dwName);
					if (dwName)
					{
						GString strName(dwName);
						wcscpy_s(szCloseBtnName, MEDIUM_STRING_LEN, strName.GetString());
						if (bPrint)
							XMsg(L"Button Name:%s", szCloseBtnName);
					}
				}
			}
		}
	}

	int nRet = 0;
	if (szWidgetName == NULL || wcsstr(szTopWidgetName, szWidgetName) != NULL)
		nRet++;
	if (szButtonName == NULL || wcsstr(szCloseBtnName, szButtonName) != NULL)
		nRet++;

	return nRet == 2;
}

void InputKeyEscape()
{
	XMsg(L"*********Input Key Escape");
#if 1
	//GetNetwork()->SendEventPacketToUI(e_SO_UI_Input_KeyEvent, 4);
#else
	//system("input keyevent --longpress KEYCODE_BACK");
#endif
}

UINT_PTR Get_Module_SidePanel()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MAINHUDUI_GET_SIDEPANEL));
}

DWORD GetSidePanelKind()
{
	DWORD dwType = 0;
	UINT_PTR dwSidePanel = Get_Module_SidePanel();
	if (dwSidePanel)
		dwType = __DWORD(dwSidePanel + OFFSET_SIDEPANEL_KIND);

	return dwType;
}

BOOL GetCtrlObjectName(UINT_PTR dwIControl, char* szName)
{
	UINT_PTR dwObj = Component_Get_GameObject(dwIControl);
	if (dwObj)
	{
		UINT_PTR dwName = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OBJECT_GET_NAME), dwObj);	// public class Object			public string get_name()
		if (dwName)
		{
			GString strName;
			strName.SetBuffer(dwName);
			strName.GetAnsiString(szName);
			return TRUE;
		}
	}

	return FALSE;
}

UINT_PTR Get_ConfirmPopupCtrl()
{
	UINT_PTR dwPopupCtrl = 0;
	UINT_PTR dwConfirmPopup = __Field(ADDR_FUNC_FIELD_GET_COMMON_SIMPLECONFIRMPOPUP);
	if (dwConfirmPopup)
		dwPopupCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_POPUP_GET_CTRL), dwConfirmPopup);

	return dwPopupCtrl;
}

BOOL ConfirmConfirmPopup()
{
	UINT_PTR dwCtrl = Get_ConfirmPopupCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwConfirm = __QWORD(dwCtrl + OFFSET_POPUP_CONFORM);
		if (dwConfirm)
		{
			CUIButtonTouch(dwConfirm);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL ConfirmDiasassemUnsetPopup()
{
	UINT_PTR dwPopup = __Field(ADDR_FUNC_GET_DISSASSEM_WARNING_POPUP);
	if (dwPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DISSASSEM_WARNING_CTRL), dwPopup);
		if (dwCtrl)
		{
			UINT_PTR dwConfirm = __QWORD(dwCtrl + OFFSET_DISASSEMWARNING_CONFORM);
			if (dwConfirm)
			{
				CUIButtonTouch(dwConfirm);
				return TRUE;
			}
		}
	}

	dwPopup = __Field(ADDR_FUNC_FIELD_GET_DISASSEM_UNSET_POPUP);
	if (dwPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DISASSEM_UNSET_POPUP_GET_CTRL), dwPopup);
		if (dwCtrl)
		{
			UINT_PTR dwConfirm = __QWORD(dwCtrl + OFFSET_UNSETPOPUP_CONFORM);
			if (dwConfirm)
			{
				CUIButtonTouch(dwConfirm);
				return TRUE;
			}
		}
	}
	

	return FALSE;
}

int List_Get_Count(UINT_PTR dwList)
{
	return __DWORD(dwList + 0x18);
}

UINT_PTR List_Get_Item(UINT_PTR dwList, int nIdx)
{
	UINT_PTR dwListItem = 0;

	// List<UnionMapOptionData>.get_Item
	if (dwList)
	{
		int nCount = List_Get_Count(dwList);
		UINT_PTR dwListPtr = __QWORD(dwList + 0x10);
		if (dwListPtr)
		{
			UINT_PTR dwDetailPtr = dwListPtr + nIdx * 8 + 0x20;
			if (nIdx < nCount)
				dwListItem = __QWORD(dwDetailPtr);
		}
	}
	return dwListItem;
}

int mmList_Get_Count(UINT_PTR qwList)
{
	return __DWORD(qwList + 0x20);
}

UINT_PTR mmList_Get_Item(UINT_PTR dwList, int nIdx)
{
	UINT_PTR dwListItem = 0;

	// List<UnionMapOptionData>.get_Item
	if (dwList)
	{
		int nCount = mmList_Get_Count(dwList);
		UINT_PTR dwListPtr = __QWORD(dwList + 0x18);
		if (dwListPtr)
		{
			UINT_PTR dwDetailPtr = dwListPtr + nIdx * 8 + 0x20;
			if (nIdx < nCount)
				dwListItem = __QWORD(dwDetailPtr);
		}
	}
	return dwListItem;
}

WORD List_Get_Item_Short(UINT_PTR dwList, int nIdx)
{
	WORD dwListItem = 0;

	// List<UnionMapOptionData>.get_Item
	if (dwList)
	{
		int nCount = List_Get_Count(dwList);
		UINT_PTR dwListPtr = __QWORD(dwList + 0x10);
		if (dwListPtr)
		{
			UINT_PTR dwDetailPtr = dwListPtr + nIdx * 2 + 0x20;
			if (nIdx < nCount)
				dwListItem = __WORD(dwDetailPtr);
		}
	}
	return dwListItem;
}

DWORD List_Get_Item_int(UINT_PTR dwList, int nIdx)
{
	DWORD dwListItem = 0;

	// |-List<int>.get_Item
	if (dwList)
	{
		int nCount = List_Get_Count(dwList);
		UINT_PTR dwListPtr = __QWORD(dwList + 0x10);
		if (dwListPtr)
		{
			UINT_PTR dwDetailPtr = dwListPtr + nIdx * 4 + 0x20;
			if (nIdx < nCount)
				dwListItem = __DWORD(dwDetailPtr);
		}
	}
	return dwListItem;
}


int Dictionary_Get_Count(UINT_PTR dwTree)
{
	return __DWORD(dwTree + OFFSET_DICTIONARY_COUNT) - __DWORD(dwTree + OFFSET_DICTIONARY_COUNT + 8);
}

UINT_PTR QuestTheme_Dictionary_Get_Item(UINT_PTR dwTree, int nIdx)
{
	UINT_PTR dwTreeItem = 0;

	// Dictionary<int, Task.BinaryFlyweight>.get_Item
	if (dwTree)
	{
		UINT_PTR dwList = __QWORD(dwTree + OFFSET_DICTIONARY_LIST);
		if (dwList)
		{
			int nCount = Dictionary_Get_Count(dwTree);
			UINT_PTR dwDetailPtr = dwList + 0x28 + nIdx * 0x30;
			if (nIdx < nCount)
				dwTreeItem = __QWORD(dwDetailPtr);
		}
	}
	return dwTreeItem;
}

UINT_PTR Dictionary_Get_Item(UINT_PTR dwTree, int nIdx)
{
	UINT_PTR dwTreeItem = 0;

	// Dictionary<int, Task.BinaryFlyweight>.get_Item
	if (dwTree)
	{
		UINT_PTR dwList = __QWORD(dwTree + OFFSET_DICTIONARY_LIST);
		if (dwList)
		{
			int nCount = Dictionary_Get_Count(dwTree);
			UINT_PTR dwDetailPtr = dwList + 0x30 + nIdx * 0x18;
			if (nIdx < nCount)
				dwTreeItem = __QWORD(dwDetailPtr);
		}
	}
	return dwTreeItem;
}

UINT_PTR Dictionary_Get_ItemKey(UINT_PTR dwTree, int nIdx)
{
	UINT_PTR dwTreeItem = 0;

	// Dictionary<int, Task.BinaryFlyweight>.get_Item
	if (dwTree)
	{
		UINT_PTR dwList = __QWORD(dwTree + OFFSET_DICTIONARY_LIST);
		if (dwList)
		{
			int nCount = Dictionary_Get_Count(dwTree);
			UINT_PTR dwDetailPtr = dwList + 0x28 + nIdx * 0x18;
			if (nIdx < nCount)
				dwTreeItem = __QWORD(dwDetailPtr);
		}
	}
	return dwTreeItem;
}

DWORD Dictionary_Get_ItemDWORDKey(UINT_PTR dwTree, int nIdx)
{
	DWORD dwTreeItem = 0;

	// Dictionary<int, Task.BinaryFlyweight>.get_Item
	if (dwTree)
	{
		UINT_PTR dwList = __QWORD(dwTree + OFFSET_DICTIONARY_LIST);
		if (dwList)
		{
			int nCount = Dictionary_Get_Count(dwTree);
			UINT_PTR dwDetailPtr = dwList + 0x28 + nIdx * 0x18;
			if (nIdx < nCount)
				dwTreeItem = __DWORD(dwDetailPtr);
		}
	}
	return dwTreeItem;
}

DWORD Duty_Dictionary_Get_DutyID(UINT_PTR dwTree, int nIdx)
{
	DWORD dwDutyID = 0;

	// Dictionary<int, Task.BinaryFlyweight>.get_Item
	if (dwTree)
	{
		UINT_PTR dwList = __QWORD(dwTree + OFFSET_DICTIONARY_LIST);
		if (dwList)
		{
			int nCount = Dictionary_Get_Count(dwTree);
			UINT_PTR dwDetailPtr = dwList + 0x20 + nIdx * 0x18;
			if (nIdx < nCount)
				dwDutyID = __DWORD(dwDetailPtr);
		}
	}
	return dwDutyID;
}

int ArrayDictionary_GetCount(UINT_PTR dwDict)
{
	int nCount = 0;
	if (dwDict)
		nCount = __DWORD(dwDict + OFFSET_DICTIONARY_COUNT);

	return nCount;
}

int GameArray_GetGount(UINT_PTR qwArray)
{
	return __DWORD(qwArray + 0x18);
}

UINT_PTR GameArray_GetItem(UINT_PTR qwArray, int nIndex)
{
	return __QWORD(qwArray + nIndex * 8 + 0x20);
}

UINT_PTR _Il2Cpp_Thread_Attach()
{
	UINT_PTR dwRet = 0;

	HMODULE hAssembly = GetModuleHandle(L"GameAssembly.dll");
	if (hAssembly)
	{
		DEBUG_PRINT(hAssembly);
		void* pGetDomain = GetProcAddress(hAssembly, "il2cpp_domain_get");
		if (pGetDomain)
		{
			XMsg(L"Get Domain");
			UINT_PTR dwDomain = CallNoParamFunc((UINT_PTR)pGetDomain);
			DEBUG_PRINT(dwDomain);
			if (dwDomain)
			{
				void* pThreadAttach = GetProcAddress(hAssembly, "il2cpp_thread_attach");
				DEBUG_PRINT(pThreadAttach);
				if (pThreadAttach)
				{
					dwRet = CallParam1Func((UINT_PTR)pThreadAttach, dwDomain);
				}
			}
		}
	}

	return dwRet;
}



BOOL OnAutoHuntResultCloseProc()
{
	UINT_PTR dwFieldPopup = __Field(ADDR_FUNC_FIELD_GET_AUTOHUNT_RESULTPOPUP);
	if (dwFieldPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AUTOHUNT_RESULTPOPUP_GET_CONTROL), dwFieldPopup);
		if (dwCtrl)
		{
			XMsg(L"[OnAutoHuntResultCloseProc] Close autohunt result popup");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_AUTOHUNT_RESULT_POPUP));
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL OnGuildSubPopupCloseProc()
{
	UINT_PTR dwFieldPopup = __Field(ADDR_FUNC_FIELD_GET_GUILDSUBPOPUP);
	if (dwFieldPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GUILDSUBPOPUP_GET_CONTROL), dwFieldPopup);
		if (dwCtrl)
		{
			XMsg(L"[OnGuildSubPopupCloseProc] Close Guild Sub pop up");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GUILDSUBPOPUP_CLOSE_UP));
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL OnCloseEventDailyPopup()
{
	UINT_PTR dwGlobal = _Static_Get_Global();
	if (dwGlobal)
	{
		UINT_PTR dwPackagePortal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_STATIC_GET_PACKAGE_PORTAL), dwGlobal);
		if (dwPackagePortal)
		{
			XMsg(L"[PackagePortalFunc] Daily package popup opened");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PACKAGE_PORTAL_CLOSE));
			return Proc_Return;
		}
	}

	/*DWORD dwField = _Static_get_Field();
	if (dwField)
	{
		DWORD dwEventMultiDayAttend = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_FIELD_GET_EVENT_MULTIDAY_POPUP), dwField);
		if (dwEventMultiDayAttend)
		{
			XMsg(L"[EventMultiDayAttend] Event Multi Day popup opened");
			CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_MULTI_DAY_ATTEND_POPUP));
			SleepEngine(1500);
			return Proc_Return;
		}
	}*/
	return Proc_Continue;
}

BOOL OnCloseRandomBoxMultipleResultPopup()
{
	/*UINT_PTR dwPetPopup = __Field(ADDR_FUNC_GET_RANDOMBOX_MULTI_RES_POPUP);
	if (dwPetPopup)
	{
		XMsg(L"[RandomBoxMultipleResultPopup] Close Multiple Result RandomBox Popup");
		CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CONFIRM_RANDOM_MULTIRES_POPUP));
		return Proc_Return;
	}*/
	UINT_PTR dwCloseBtnPtr = 0;
	if (IsNowTopWidget(L"BoxItemOpenResultPopup(Clone)", L"BtnConfirm", FALSE, &dwCloseBtnPtr) == TRUE)
	{
		_SendLog(L"關閉獲取獎勵窗口");
		if (dwCloseBtnPtr != 0)
			CUIButtonTouch(dwCloseBtnPtr);
		return Proc_Return;
	}

	return Proc_Continue;
}

BOOL OnCloseCustomWebViewProc()
{
	BOOL bRet = Proc_Continue;

	UINT_PTR dwStatic = _Static_Get_Instance();
	if (dwStatic)
	{
		UINT_PTR dwCustomWebView = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_CUSTOM_WEBVIEW), dwStatic);
		if (dwCustomWebView)
		{
			UINT_PTR dwCtrl = __QWORD(dwCustomWebView + 0x10);
			if (dwCtrl)
			{
				CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_CUSTOM_WEBVIEW));
				bRet = Proc_Return;
			}
		}
	}

	return bRet;
}

BOOL OnCloseTopWidgetProc()
{
	UINT_PTR dwBtnPtr = 0;
	if (IsNowTopWidget(L"CombinedPackagePopup", L"ButtonPopupClose", FALSE, &dwBtnPtr))
	{
		CUIButtonTouch(dwBtnPtr);
		return Proc_Return;
	}

	return Proc_Continue;
}

BOOL PatchMemoryBinary(UINT_PTR qwAddress, BYTE* aryBytes, int nLen)
{
	BOOL bRet = FALSE;
	DWORD dwOldProtect;
	XMsg(L"[PatchMemory]===========Start============");

	VirtualProtectEx(g_hMyProc, (LPVOID)qwAddress, nLen, PAGE_EXECUTE_READWRITE, &dwOldProtect);
	if (!IsBadReadPtr((const char*)qwAddress, nLen) && !IsBadWritePtr((void*)qwAddress, nLen))
	{
		XMsg(L"[PatchMemory]===========%llX,%d============", qwAddress, nLen);
		for (int i = 0; i < nLen; i++)
		{
			__BYTE(qwAddress + i) = aryBytes[i];
		}
		bRet = TRUE;
	}
	VirtualProtectEx(g_hMyProc, (LPVOID)qwAddress, nLen, dwOldProtect, &dwOldProtect);
	XMsg(L"PatchMemory===========End(%d)============", bRet);

	return bRet;
}


int GetLocalTimeInfo(int& dwCurHour, int& dwCurMinute)
{
	UINT_PTR dwCurUtcNow = DateTime_get_Now();
	int dwCurDate = DateTime_get_Day(dwCurUtcNow);
	dwCurHour = DateTime_get_Hour(dwCurUtcNow);
	dwCurMinute = DateTime_get_Minute(dwCurUtcNow);

	return dwCurDate;
}

int GetCurTimeInfo(DWORD dwContinent, int& dwCurHour, int& dwCurMinute)
{
	UINT_PTR dwCurUtcNow = DateTime_get_UtcNow();
	int dwCurDate = DateTime_get_Day(dwCurUtcNow);
	dwCurHour = DateTime_get_Hour(dwCurUtcNow);
	dwCurMinute = DateTime_get_Minute(dwCurUtcNow);

	if (dwContinent == e_ContinentType_Asia1 || dwContinent == e_ContinentType_Asia2)
		dwCurHour += 8;
	else if (dwContinent == e_ContinentType_America)
		dwCurHour -= 8;
	else if (dwContinent == e_ContinentType_Europe)
		dwCurHour += 2;

	if (dwCurHour >= 24)
	{
		dwCurHour -= 24;
		dwCurDate += 1;
		if (dwCurDate > 31)
			dwCurDate -= 31;
	}
	else if (dwCurHour < 0)
	{
		dwCurHour += 24;
		dwCurDate -= 1;
	}

	return dwCurDate;
}

int GetTimeDiff()
{
	int nCurHour = 0;
	int nCurMin = 0;
	GetCurTimeInfo(g_SettingInfo.GetMajor()->dwContinent, nCurHour, nCurMin);
	int nRightTime = nCurHour * 60 + nCurMin;
	XMsg(L"Right Time:%d:%d", nCurHour, nCurMin);
	int nCurTVal = GetCurrentHour() * 60 + GetCurrentMinute();
	XMsg(L"Cur Time:%d:%d", GetCurrentHour(), GetCurrentMinute());
	return nRightTime - nCurTVal;
}

UINT_PTR GetDateTimeDiff(UINT_PTR qwDateTime, UINT_PTR qwDate)
{
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_OP_TIME_SUBSTRACTION), (UINT_PTR)&qwDateTime, qwDate);
}

void KillMe()
{
	XMsg(L"why kill me");
	closesocket(g_nSocketClientFd);
	typedef DWORD(CALLBACK* NTTERMINATEPROCESS)(HANDLE, UINT);
	NTTERMINATEPROCESS NtTerminateProcess;
	HMODULE hNtdll = NULL;
	hNtdll = LoadLibrary(L"ntdll.dll");
	NtTerminateProcess = (NTTERMINATEPROCESS)GetProcAddress(hNtdll, "NtTerminateProcess");
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, GetCurrentProcessId());
	if (hProcess)
		NtTerminateProcess(hProcess, 1);
	CloseHandle(hProcess);
}

UINT_PTR GetInitialPopup()
{
	UINT_PTR dwCtrl = 0;

	UINT_PTR dwInstance = _Static_Get_Instance();
	if (dwInstance)
	{
		UINT_PTR qwPopup = __QWORD(dwInstance + OFFSET_INITIAL_POPUP);
		if (qwPopup)
		{
			dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIAL_POPUP_GET_CONTROL), qwPopup);
		}
	}
	return dwCtrl;
}

void ConfirmInitialPopup()
{
	UINT_PTR qwPopup = GetInitialPopup();
	if (qwPopup)
	{
		UINT_PTR qwButton = __QWORD(qwPopup + OFFSET_VERSION_FAILBTN);
		if (qwButton)
		{
			BOOL bActive = GetGameCtrlActive(qwButton);
			if (bActive)
			{
				CUIButtonTouch(qwButton);
			}
		}
	}
}