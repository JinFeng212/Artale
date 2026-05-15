//******************************************************************************/
//*  Program : SF_StrConv.h															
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

#if	!defined(__SF_StrConv_H__)
#define	__SF_StrConv_H__

#ifndef LOG_TIME_LEN
#define		LOG_TIME_LEN		24						//. Time Length	
#endif
//*=============================================================================
//*
//:=*===================*===============*=======================================
int SF_WCharToMultiByte( LPSTR p_str, PWSTR p_pWstr );
int SF_MultiByteToWChar( PWSTR p_pwstr, LPSTR p_pstr );
int SF_Utf8ToUnicode(PWSTR p_pwstr, LPSTR p_pstr);
int SF_UnicodeToUtf8(char* strUtf8, PWSTR p_pwstr);
#endif
