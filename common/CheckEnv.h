//******************************************************************************/
//*  Program : CheckEnv.h
//*  Purpose : 프로그람의 실행환경을 체크한다.
//*				Good Luck!!!
//*  Compile : Microsoft Visual C++ 2008										
//*  Version : 01.00.00															
//* -----------------------------------------------------------------------------
//*	Change History																
//*	Rev		Date			Reason												
//*	Rev.01	2016-02-24		New				PGH
//*							불량한 경우로 리용되는가를 판단한다.
//*																				
//*																				
//******************************************************************************/

#pragma once

#include <Winhttp.h>





class CCheckEnv
{
public:
	CCheckEnv(void);
	~CCheckEnv(void);

public:
	virtual BOOL	InitClass();

public:
	virtual BOOL	FindWickedFiles();
	virtual BOOL	ValidUserAccount();
	virtual BOOL	HasFirstLogon();
	virtual BOOL	FindDebuggerWindow();
	virtual BOOL	IsDebugging();
	virtual BOOL	IsCalledHttpConnect();

public:
	//. 일부 연산들.
	//. AntiDebugging 과 관련된 함수들.
	virtual  void	HideThread(HANDLE	hThread = NULL);
	
public:
	int		m_nCalledHttpConnect;

	
};

extern CCheckEnv&		GetCheckEnv();

//.EOF
