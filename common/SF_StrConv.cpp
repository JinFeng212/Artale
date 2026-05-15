//******************************************************************************/
//*  Program : SF_StrConv.cpp															
//*  Purpose : 		 					
//*  Compile : C/C++ or Microsoft Visual C++ 6.0											
//*  Version : 01.00.00															
//* -----------------------------------------------------------------------------
//*	Change History																
//*	Rev		Date			Reason												
//*	Rev.01	2007-04-08		New													
//*																				
//*																				
//******************************************************************************/

#include	"stdafx.h"			//.
#include	"SF_StrConv.h"
#include	<Shlwapi.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

////////////////////////////////////////////////////////////////////////////////
//.UNICODE
//.=====0=======1=======2=======3=======4=======5=======6=======7=======8=======9.
//.-*---+-------+-------*-------+-------*-------+-------+-------+-------+-------+.
int
SF_WCharToMultiByte(
	LPSTR				p_str
,	PWSTR				p_pWstr
){
	int					w_len			= 0;

	w_len = WideCharToMultiByte(CP_ACP,0,p_pWstr,-1,NULL,0,NULL,NULL);
	w_len = WideCharToMultiByte(
								  CP_ACP,				//.
								  0,					//.
								  p_pWstr,				//.
								  -1,					//.
								  p_str,				//.
								  w_len,				//.
								  NULL,					//.
								  NULL					//.
							);

	return w_len;
}
////////////////////////////////////////////////////////////////////////////////
//.
//.=====0=======1=======2=======3=======4=======5=======6=======7=======8=======9.
//.-*---+-------+-------*-------+-------*-------+-------+-------+-------+-------+.
int
SF_MultiByteToWChar(
	PWSTR				p_pwstr
,	LPSTR				p_pstr
){
	int					w_len			= 0;

	// 
    w_len = MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,p_pstr,-1,NULL,0);
    
	w_len = MultiByteToWideChar(
								CP_ACP,            // 
								MB_PRECOMPOSED,    // 
								p_pstr,            // 
								-1,                //
								p_pwstr,           // 
								w_len);

	return w_len;
}

int
SF_Utf8ToUnicode(PWSTR p_pwstr, LPSTR p_pstr)
{
	memset(p_pwstr, 0, sizeof(260));
	int nLen = MultiByteToWideChar(CP_UTF8, 0, p_pstr, (int)strlen(p_pstr), NULL, NULL);
	MultiByteToWideChar(CP_UTF8, 0, p_pstr, (int)strlen(p_pstr), p_pwstr, nLen);
	return nLen;
}

int
SF_UnicodeToUtf8(char* strUtf8, PWSTR p_pwstr)
{
	int nLen = WideCharToMultiByte(CP_UTF8, 0, p_pwstr, (int)lstrlenW(p_pwstr), NULL, 0, NULL, NULL);
	WideCharToMultiByte (CP_UTF8, 0, p_pwstr, (int)lstrlenW(p_pwstr), strUtf8, nLen, NULL, NULL);
	return nLen;
}

//. EOF
