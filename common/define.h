#pragma once

#include "dbg.h"
#include "config.h"
#include <intsafe.h>
#include "struct.h"


#define GD_PRODUCT_VERSION		"1.3.5.3"
#define GD_GAME_VERSION			_T("2.380.5531")

// Memory, File
#define GD_SO_FILE_HASH			0x1210025A3C5B51D9
#define GD_MPROBASE_IMAGE_BASE			0x10000000

#define GD_USE_WEB_SERVER		0
#define GD_TIMER_MAIN_TIMER		1100
#define GD_TIMER_SEND_MANAGER	1101
#define GD_TIMER_AUTO_TRADE		1102
#define GD_TIMER_RECONNECT_TIMER	1103
#define ID_TIMER_UPDATE_ACCOUNT		1104
#define GD_SEND_MANAGER_INTERVAL 5000	
#define GD_MANAGER_TOOL_IP_ADDRESS	"192.168.1.100"
#define MAX_SERIAL_NO_LEN		32

#define GD_ACCOUNT_LIST_COL_NO			1
#define GD_ACCOUNT_LIST_COL_ACCOUNT		2
#define GD_ACCOUNT_LIST_COL_PWD			3
#define GD_ACCOUNT_LIST_COL_GAMEACCOUNT 4
#define GD_ACCOUNT_LIST_COL_REGION		5
#define GD_ACCOUNT_LIST_COL_SERVER		6
#define GD_ACCOUNT_LIST_COL_PARTY		7
#define GD_ACCOUNT_LIST_COL_PARTY_NO	8
#define GD_ACCOUNT_LIST_COL_CHANNEL_1	9
#define GD_ACCOUNT_LIST_COL_CHANNEL_2	10
#define GD_ACCOUNT_LIST_COL_STATUS		11

enum E_SETTING_TYPE
{
	e_Setting_All,
	e_Setting_Major,
	e_Setting_Dungeon,
	e_Setting_Hunt,
	e_Setting_World_Hunt,

	e_Setting_Item,
	e_Setting_Schedule,
	e_Setting_Auction,
	e_Setting_Forge,
	e_Setting_Skill,
	e_Setting_Type_Num
};

//******************************************************************************/

#define _ANALYZE_MODE	0
#define _LOG_TEST		0
#define ENGINE_LOG		0

#define SET_CHECK(nID, nCheck)								((CButton*)GetDlgItem(nID))->SetCheck(nCheck? 1:0)
#define SHOW_WND(nID, bShow)								GetDlgItem(nID)->ShowWindow(bShow == TRUE? SW_SHOW : SW_HIDE)
#define GET_CHECK(nID)										(BOOL)((CButton*)GetDlgItem(nID))->GetCheck()
#define SET_WND_INT(nID, nValue)							SetDlgItemInt(nID, nValue)
#define GET_WND_INT(nID)									GetDlgItemInt(nID)
#define ENABLE_WINDOW(nID, nEnable)							GetDlgItem(nID)->EnableWindow(nEnable)
#define SET_WND_STRING(nID, lpStr)							SetDlgItemText(nID, lpStr)
#define GET_WND_STRING(nID, lpStr)							GetDlgItemText(nID, lpStr, sizeof(lpStr) / sizeof(TCHAR))
#define GET_CUR_SEL(nID)									((CComboBox*)GetDlgItem(nID))->GetCurSel()
#define SET_CUR_SEL(nID, nValue)							((CComboBox*)GetDlgItem(nID))->SetCurSel(nValue)
#define SELECT_COMBO_STRING(nID, lpStr)						((CComboBox*)GetDlgItem(nID))->SetCurSel(((CComboBox*)GetDlgItem(nID))->FindStringExact(0, lpStr))

#define  DEBUG_PRINT(val)		XMsg( L"[CK] %s ==>[0x%llX]", L#val, val )

#define __WORD(x)		(*(WORD*)(x))
#define __BYTE(x)		(*(BYTE*)(x))
#define __DWORD(x)		(*(DWORD*)(x))
#define __DWORD64(x)	(*(DWORD64*)(x))
#define __FLOAT(x)		(*(float*)(x))	
#define __DOUBLE(x)		(*(double*)(x))	
#define	__QWORD(x)		(*(UINT_PTR*)(x))


#define clear_list(list) {	POSITION pos = (list).GetHeadPosition();\
							while(pos)\
							{\
								delete (list).GetNext(pos);\
							}\
							(list).RemoveAll();\
						 }

#define		NEW_SERVER

#define		WM_MAIN_THREAD_COMMAND		WM_USER + 1994

#define COMM_DATA_LEN		(512 * 512)
// #define HAKUNA_FILE_MAPPING_NAME				L"HAKUNA_LEGEND_PRO_COM_MAP" //¿ÀÅä¿£Áø°ú ¿ÀÅä´ë¸éºÎ»çÀÌÅë½ÅÀ» À§ÇÑ ÆÄÀÏ¸Ê
// #define EVENT_NAME_FROM_DLL_TO_UI				L"ENJOY_HAKUNA_LEGEND_DLL_UI"//¿ÀÅäÇÁ·Î±×¶÷ÀÌ ¸®¿ëÇÏ´Â »ç°Ç¿ÀºêÁ§Æ®ÀÌ¸§
// #define EVENT_NAME_FROM_UI_TO_DLL				L"ENJOY_HAKUNA_LEGEND_UI_DLL"//°ÔÀÓ¿ÀÅäDLLÀÌ ¸®¿ëÇÏ´Â »ç°Ç¿ÀºêÁ§Æ®ÀÌ¸§

#define CREATE_EVENT(NAME, VAL) swprintf_s(g_szEvent, NAME); \
	if ( VAL ) CloseHandle( VAL );     \
	VAL = CreateEvent(0, 0, 0, g_szEvent);

#define CLOSE_EVENT(VAL) if ( VAL ) CloseHandle( VAL );\
	VAL = NULL;

#define OPEN_EVENT(NAME, VAL) swprintf_s(g_szEvent, NAME);\
	if (VAL) CloseHandle(VAL);\
	VAL = OpenEventW(EVENT_ALL_ACCESS, TRUE, g_szEvent);


//ÆÄ¶ó¸ÞÅÍ¿¡¼­ ÇÔ¼ö FUNC¸¦ Ã¢Á¶ÇÏ¿© º¯¼ö VAL¿¡ º¸°üÇÏ´Â ¸¶Å©·Î
#define AUTO_THREAD_CREATE(FUNC, PARAM, VAL)  if (VAL != NULL)\
											{\
											TerminateThread(VAL, 0);\
											VAL = NULL;	\
											}\
											VAL = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)FUNC, PARAM, NULL, NULL);

//½º·¹µåÆÄ±«¸¶Å©·Î. VAL·Î ÁöÁ¤ÇÑ ½º·¹µåÇÚµé°ªÀ» °Ë»çÇÏ¿© ½º·¹µå¸¦ ÆÄ±«ÇÑ´Ù.
#define AUTO_THREAD_DESTROY(VAL) if (VAL != NULL)\
											{\
											TerminateThread(VAL, 0);\
											CloseHandle(VAL);\
											VAL = NULL;	\
											}

// ¸ÅÅ©·ÎÇÔ¼öÁ¤ÀÇ
#define	IS_INVALID_ID(dwID)					( dwID == 0x0 || dwID == (DWORD)-1 )
#define	IS_INVALID_OBJECT(dwID)				( dwID == 0x0 || dwID == (DWORD)-1 )
#define DELETE_MEMORY(pBuffer)				{ if (pBuffer != NULL) { delete pBuffer; pBuffer = NULL;} }

#define		MAX_PATH			260
#define		MAX_SAVE_LOG_COUNT	1000
#define		MAX_BUF_LEN			260

#define		MAX_GAME_PACKET_LEN		1024 * 1024
#define		GD_GAME_THREAD_INTERVAL		50//	300
#define		GD_GAME_REFRESH_WIDGET_INTERVAL		60*1000

#define		CCT								(+8)
#define		GMT								(+9)
#define		GAMEDAY5						(+9-5)





//////////////////// Custom game message ////////////////////////////////////
#define WM_TEST_RUN_COMMAND			(WM_USER + 1990)

/////////////////////////////////////////////////////////////////////////////


#define GET_CHECK(nID)										(BOOL)((CButton*)GetDlgItem(nID))->GetCheck()

#define		MAX_CLIENT_COUNT			30
#define		MAX_GHOST_EYE_COUNT			50
#define WM_ACCEPT_CLIENT_SOCKET		(WM_USER + 0x1953)
#define WM_SETTING_WND_CLOSE		(WM_USER + 0x1954)
#define WM_RECEIVE_CLIENT_SOCKET	(WM_USER + 0x1955)
#define WM_SAVE_SETTING_NAME		(WM_USER + 0x1956)
#define WM_RESET_AUTO_SETTING		(WM_USER + 0x1957)
#define WM_CHANGE_AUTO_SETTING		(WM_USER + 0x1958)
#define WM_RECEIVE_INVEN_ITEM		(WM_USER + 0x1959)
#define WM_DEV_CHANGE_PATH			(WM_USER + 0x1960)
#define WM_RECEIVE_LEARN_SKILL		(WM_USER + 0x1961)
#define GD_MSG_NEW_EMULATOR_NO		(WM_USER + 0x1962)
#define WM_MSG_SAVE_AUTO_SETTING	(WM_USER + 0x1963)


#define		DEFAULT_WND_WIDTH		1280
#define		DEFAULT_WND_HEIGHT		720

#define GD_TIMER_MAIN_ID			1996
#define GD_TIMER_MAIN_INTERVAL		4000
#define _VERSION_BJ								L"9.6.7" 

#define GD_AUTHORITY_INTERVAL				150 * 1000//
#define GD_MAX_AUTH_FAIL_COUNT						15

#define GD_REALTIME_LOGIN_TIMER_ID					1997
#define GD_REALTIME_CHECK_MODULE_TIMER_ID			1998
#define GD_TIMER_NOTE_INFO_ID						1999
#define GD_TIMER_CHECK_VER_ID						2000
#define GD_REALTIME_CHECK_MODULE_TIMER_INTERVAL		1 * 60 * 1000
#ifndef _DEBUG2
#define GD_CHECK_VER_TIMER_INTERVAL					30 * 60 * 1000
#else
#define GD_CHECK_VER_TIMER_INTERVAL					15 * 1000
#endif 
#define GD_TIMER_NOTE_INFORMATION					10 * 60 * 1000 
#define GD_REALTIME_LOGIN_TIMER_INTERVAL			5 * 1000
#define GD_REALTIME_LOGIN_TIMER_INTERVALTIME		12 * 60 * 1000  //2 * 60 * 1000//
#define GD_REALTIME_LOGIN_ERROR_TIME				1000 * 60 * 21
#define GD_REALTIME_LOGIN_DLL_TIMEINTERVAL			1000 * 60 * 19
#define GD_REALTIME_MONEY_TIMEINTERVAL				1000 * 60 * 20 // °æÇè°ªÀÌ 20ºÐµ¿¾È¾øÀ¸¸é ¿ÀÅäÀç±âµ¿ ½ÃÅ²´Ù.
#define GD_REALTIME_NOLEVEL_TIMEINTERVAL			1000 * 60 * 5 // ·¹º§ 0À¸·Î 5ºÐ ÀÖÀ¸¸é Àç±âµ¿½ÃÅ²´Ù
#ifndef _DEBUG
#define _VERSION_CS								L"2501000" 
#else
#define _VERSION_CS								L"test"
#endif


#define SIMPLE_MODE						0		
#define COMPLEX_MODE					1
//#define AUTO_MODE						SIMPLE_MODE

#define Driver_Mode						1

#define GD_CHECK_IS_UI_ALIVE_INTERVAL	(6 * 60 * 1000)
#define GD_ALLOW_DIS_COMMUNICATE_COUNT	(3)

#define MAX_SAVE_LOG_COUNT					1000

#define HOST_IP_ADDR				L"127.0.0.1"
#define GD_MAX_NAME_LIST_COUNT		150000
#define GD_CHARACTER_NAME_LEN		16

#define FTP_UPDATE_SERVER_IP		"222.186.133.210"
#define FTP_UPDATE_SERVER_PORT		21
#define FTP_UPDATE_SERVER_ID		"dybala"
#define FTP_UPDATE_SERVER_PWD		"prosoccer$#@!1234"

#define GD_RETURN_SETTING_COUNT		1
#define GD_SHOP_BUY_SETTING_COUNT	10

#define GD_FANBASE_IMAGE_BASE		0x80000000
#define GD_CODE_SECTION				".text"
#define MD5_RESULT_LEN				16
#define SERVER_DOMAIN					L""

#define GET_MY_IP_ADDR				L"http://ip.json-json.com/"


#define EXTERNALIP_FINDER_URL		"http://checkip.dyndns.org/"
#define TITLE_PARSER				"<body>Current IP Address: "
//.EOF





#define ScreenTouch