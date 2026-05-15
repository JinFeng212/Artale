//******************************************************************************/
//*  Program : CryString.h
//*  Purpose : 		 					
//*  Compile : Microsoft Visual C++ 2005											
//*  Version : 01.00.00															
//* -----------------------------------------------------------------------------
//*	Change History																
//*	Rev		Date			Reason												
//*	Rev.01	2016-02-23		New			PGH
//*				문자렬을 바이너리에서 보이지 않게 하기 위한 발악....																
//*																				
//******************************************************************************/

#pragma once
#include "StringDefine.h"
/*******************************************************************************/
/*                                                                            */
/*******************************************************************************/
//:=*===================*===============*=======================================

#define		LD_MIN_CRYSTR_SIZE		32
#define		LD_CRYSTR_PREFIX_SIZE	3
#define		LD_CRYSTR_SUBFIX_SIZE	4

#define		LD_SIZE_FIELD_MASK		0x9AC3
#define		LD_STR_FIELD_MASK		0x19841016

#define		gCryString(x)		CCryString	g_str##x(x);


class CCryString
{
public:

	CCryString();
	CCryString(PVOID lpFunc);
	~CCryString();
	
public:
	//. 연산자의 다중정의.
	operator LPCTSTR() const
	{
		return (const TCHAR*)m_pData;
	}

	operator char*() const
	{
		return m_pData;
	}

public:

#ifdef _STANDALONE_
	virtual CString	CryptPlanString(char* pSrc, int nSize);
#endif

private:
	virtual void	init();
	virtual void	free();
	virtual bool	parsing();

private:
	char*	m_pEncPtr;
	char*	m_pData;
	char	m_Prefix[LD_CRYSTR_PREFIX_SIZE];
	char	m_Subfix[LD_CRYSTR_SUBFIX_SIZE];

	WORD	m_wSizeMask;
	int		m_nStrMask;	

};

