#pragma once
#include "../../common/addrpatch.h"
#include "../../common/addroffset.h"
#include "core.h"
#include "../../common/define.h"
#include "gstring.h"

#define THIS_CLASS_MEMBER(x)		__QWORD((UINT_PTR)this + (x))
#define OBJECT_CLASS_MEMBER(x, y)	__QWORD((UINT_PTR)x + (y))
#define DECLARE_DWORD_THIS			UINT_PTR dwThis = (UINT_PTR)this;

#define __Field(x) GetFieldMemberInstance(Ida2Real_MemoryAddr(x))
#define __IsValidField(x) __Field(x) != 0

UINT_PTR GetEntityObject();
UINT_PTR _GetEntityUserInfo(UINT_PTR dwEntityInfo);
UINT_PTR GetEntityUserInfo();
UINT_PTR GetEntityUserProperty();
UINT_PTR GetGuilderGuild();
UINT_PTR GetUserPropertyWorld();
UINT_PTR GetEntityAccount();
//DWORD _Index_Get_Value(DWORD dwObject);
UINT_PTR _Static_get_Field();
UINT_PTR GetFieldMemberInstance(UINT_PTR qwFuncAddr);
//DWORD _Integer_get_Value(DWORD dwPtr);
BOOL GetGameObjectActiveSelf(UINT_PTR dwGameObject);
Vector3 GetComponentPosition(UINT_PTR dwComponent);
Vector3 GetComponentLocalPosition(UINT_PTR dwComponent);
BOOL IsCUIButtonEnabled(UINT_PTR dwButton);
BOOL GetGameObjectActiveInHierarchy(UINT_PTR dwGameObject);
DWORD GetGameCtrlActive(UINT_PTR dwControlPtr);
QWORD Component_Get_GameObject(UINT_PTR dwBehavior);
DWORD GetGameCtrlActiveHierarchy(UINT_PTR dwControlPtr);
int _CUIListNew_get_Count(UINT_PTR dwListNewCtrl);
DWORD _CUIMultiList_get_Count(UINT_PTR dwMultiList);
QWORD _CUIListNew_get_ListItem(UINT_PTR dwListNewCtrl, int nIdx);
//DWORD _ListItem_get_Item(DWORD dwPtr);
UINT_PTR _List_1_get_Item_FromCtrl(UINT_PTR dwListNewCtrl, int nIdx);
UINT_PTR MainInterface_get_Control();
void _Dictionary_GetEnumerator(UINT_PTR dwTree, UINT_PTR* dwEnumerator, DWORD dwSize);
UINT_PTR _ConvertEn2Kr(UINT_PTR dwEnName);
QWORD _Static_Get_Instance();
QWORD _Static_Get_Global();
//DWORD GetTutorialPopupCtrl();
//void SkipSystemTutorial();	
DWORD DateTime_get_Year(UINT_PTR dwTime);
DWORD DateTime_get_Month(UINT_PTR dwTime);
DWORD DateTime_get_Day(UINT_PTR dwTime);
DWORD DateTime_get_Hour(UINT_PTR dwTime);
DWORD DateTime_get_Minute(UINT_PTR dwTime);
DWORD DateTime_get_Second(UINT_PTR dwTime);
UINT_PTR DateTime_get_Now();
UINT_PTR DateTime_get_UtcNow();
DWORD GetCurrentDayOfWeek(DWORD dwContinent);
DWORD GetCurrentHour();
DWORD GetCurrentMinute();
DWORD GetCurrentSecond();
void _Static_set_Temp(UINT_PTR dwTemp);
UINT_PTR _Static_get_Instance();
UINT_PTR _Property_get_Control();
UINT_PTR GetUserWorldFlyweight();
BOOL IsAutoPlayAvailable();
BOOL IsAutoPlayPopup_IsFreeTime();
BOOL IsShowAutoPlayPopup();
void CloseAutoPlayPopup();
void ChargeFreeAutoPlayTime();
DWORD GetAutoPlayTime();
BOOL IsAutoPlaying();
void StartAutoPlay(BOOL bStart);
void ReviveReturnSend();
void ReviveDirect();
BOOL StartDirectMove();
void DirectMoveCancel();
void NavigationStopManualMove();
BOOL IsDirectMoving();
BOOL IsDisconnected();
BOOL IsLoadingScene();
BOOL IsDie();
BOOL IsRide();
UINT_PTR GetPlayer(UINT_PTR dwUserProperty);
UINT_PTR GetPlayerName(UINT_PTR dwPlayer, WCHAR* szPlayerName);
UINT_PTR GetActor(UINT_PTR dwUserProperty);
UINT_PTR GetActorHealth64(UINT_PTR dwActor);
DWORD GetActorMana(UINT_PTR dwActor);
UINT_PTR GetAgentActionNew(UINT_PTR dwAgent);
UINT_PTR GetWalkerCell(UINT_PTR dwWalker);
UINT_PTR SetWalkerCell(UINT_PTR dwWalker, UINT_PTR dwCell);
UINT_PTR GetAgentCell(UINT_PTR dwAgent);
UINT_PTR SetAgentCell(UINT_PTR dwAgent, UINT_PTR dwCell);
UINT_PTR GetPlayerAgent();
BOOL IsBeginerTutorial();
BOOL IsTutorialPopupOpen();
void EndNewTutorialPopup();
UINT_PTR SkipBeginerTutorial();
BOOL IsEasyMoviePlayPopup();
BOOL SkipEasyMoviePlay();
BOOL _CUIText_GetText(UINT_PTR dwHandle, WCHAR* szName);
DWORD GetResolutionWidth();
DWORD GetResolutionHeight();
UINT_PTR GetPlayerCharNo(UINT_PTR dwPlayer);
BOOL IsInAnyDungeon(BOOL bNoMini = FALSE);
UINT_PTR CUIButton_Get_Handler(UINT_PTR dwButton);
BOOL CUIButton_Is_Active(UINT_PTR dwButton);
void SetClickButtonWithHandle(UINT_PTR dwActiveButton);
void SetClickButtonWithoutHandle();
Vector2 getWalkerAbsolute(UINT_PTR dwWalker);
void SetWalkerAbsolute(UINT_PTR dwWalker, Vector2 stVector);
void Define_SetEnable(DWORD dwType);
//DWORD GetPotionSlotStretegyID(BOOL bMpPotionSlot = FALSE);
void SetQuickSlotPotion(DWORD dwSlotIdx, DWORD dwStrategyID);
BOOL IsTimeOver(DWORD dwTimeVal, DWORD dwContinent);
UINT_PTR GetWifiWarningPopupControl();
BOOL IsOpenDownloadPopup();
void ConfirmDownloadResource();
BOOL IsBlockedAccount();
void CheckRestartPopupDisplayed();
Vector2 GetBoxColliderSize(UINT_PTR dwAgent);
void CUIButtonDownProcess(UINT_PTR dwButton, float xPos, float yPos);
void CUIButtonUpProcess(UINT_PTR dwButton);
void CUIButtonTouch(UINT_PTR dwButton, float xPos = 0, float yPos = 0);
DWORD GetBattlePoint(UINT_PTR dwUserResult);
BOOL IsInTimePeriod(DWORD dwContinent, int nFrom, int nTo);
BOOL IsInTimePeriod(DWORD dwContinent, int nFromHour, int nFromMin, int nToHour, int nToMin);
UINT_PTR GetExitPopup();
UINT_PTR GetExitPopupCtrl();
BOOL EnableShowToday(BOOL bEnable);
BOOL EnableShowPromotion(BOOL bEnable);
void OpenMainMenu();
void CloseMainMenu();
BOOL IsMainMenuOpen();
void PrintTopWidgetInfo(DWORD dwDepthLayer);
UINT_PTR GetContentOpenPopupControl();
BOOL IsMainInterfaceBackground();
UINT_PTR GetUPanelWithName(const char* szPanelName, BOOL bSame = FALSE);
UINT_PTR GetIControlWithName(const char* szPanelName, BOOL bSame = FALSE);
void RefreshTopPanel(BOOL bPrint = FALSE, BOOL bAll = FALSE);
BOOL IsNowTopWidget(const WCHAR* szWidgetName, const WCHAR* szButtonName, BOOL bPrint = FALSE, UINT_PTR* pButtonPtr = NULL, UINT_PTR* pControlPtr = NULL);
BOOL IsMainBackGround();
void InputKeyEscape();
UINT_PTR Get_Module_SidePanel();
DWORD GetSidePanelKind();
BOOL GetCtrlObjectName(UINT_PTR dwIControl, char* szName);
UINT_PTR Get_ConfirmPopupCtrl();
BOOL ConfirmConfirmPopup();
BOOL ConfirmDiasassemUnsetPopup();
int List_Get_Count(UINT_PTR qwList);
UINT_PTR List_Get_Item(UINT_PTR qwList, int nIdx);
int mmList_Get_Count(UINT_PTR dwList);
UINT_PTR mmList_Get_Item(UINT_PTR dwList, int nIdx);
WORD List_Get_Item_Short(UINT_PTR dwList, int nIdx);
DWORD List_Get_Item_int(UINT_PTR dwList, int nIdx);
int Dictionary_Get_Count(UINT_PTR dwTree);
int ArrayDictionary_GetCount(UINT_PTR dwDict);
int GameArray_GetGount(UINT_PTR qwArray);
UINT_PTR GameArray_GetItem(UINT_PTR qwArray, int nIndex);

UINT_PTR QuestTheme_Dictionary_Get_Item(UINT_PTR dwTree, int nIdx);
DWORD Duty_Dictionary_Get_DutyID(UINT_PTR dwTree, int nIdx);

UINT_PTR Dictionary_Get_Item(UINT_PTR dwTree, int nIdx);
UINT_PTR Dictionary_Get_ItemKey(UINT_PTR dwTree, int nIdx);
DWORD Dictionary_Get_ItemDWORDKey(UINT_PTR dwTree, int nIdx);


UINT_PTR _Il2Cpp_Thread_Attach();
BOOL OnAutoHuntResultCloseProc();
BOOL OnGuildSubPopupCloseProc();
BOOL OnCloseEventDailyPopup();
BOOL OnCloseRandomBoxMultipleResultPopup();
BOOL OnCloseCustomWebViewProc();
BOOL OnCloseTopWidgetProc();
BOOL PatchMemoryBinary(UINT_PTR qwAddress, BYTE* aryBytes, int nLen);

int GetCurTimeInfo(DWORD dwContinent, int& dwCurHour, int& dwCurMinute);
int GetLocalTimeInfo(int& dwCurHour, int& dwCurMinute);
int GetTimeDiff();
UINT_PTR GetDateTimeDiff(UINT_PTR qwDateTime, UINT_PTR qwDate);
void KillMe();
void CheckNetworkError();
UINT_PTR GetInitialPopup();
void ConfirmInitialPopup();