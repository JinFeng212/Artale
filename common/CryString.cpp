//******************************************************************************/
//*  Program : CryString.cpp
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

#include	"stdafx.h"
#include	"CryString.h"
#include	<strsafe.h>
#include	"StringDefine.h"
////////////////////////////////////////////////////////////////////////////////
//.
//:=*===================*===============*=======================================

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CCryString::CCryString()
{
	init();
}

CCryString::CCryString(PVOID lpFunc)
{
	init();

	m_pEncPtr = (char*)lpFunc;

	//.Debug 에서는 함수들이 jmp direct 로 바뀐다.
	int nTmp = memcmp(m_pEncPtr, m_Prefix, LD_CRYSTR_PREFIX_SIZE);
	if (nTmp != 0)
	{
		int nOffset = *(int*)(m_pEncPtr + 1);
		m_pEncPtr = m_pEncPtr + nOffset + 5;
	}

	bool bOK = parsing();
	if (bOK == true)
	{

	}
}

CCryString::~CCryString()
{
	free();
}

void CCryString::init()
{
	m_pData = new char[LD_MIN_CRYSTR_SIZE];
	memset(m_pData, 0 , LD_MIN_CRYSTR_SIZE);

	m_Prefix[0] = (char)0x55; m_Prefix[1] = (char)0x8B; m_Prefix[2] = (char)0xEC;
	m_Subfix[0] = (char)0x8B; m_Subfix[1] = (char)0xE5; m_Subfix[2] = (char)0x5D; m_Subfix[3] = (char)0xC3;

	m_wSizeMask = LD_SIZE_FIELD_MASK;
	m_nStrMask = LD_STR_FIELD_MASK;
}

void CCryString::free()
{
	if (m_pData != NULL)
		delete[] m_pData;
	m_pData = NULL;
}

bool CCryString::parsing()
{
	_VM_BEGIN_("parsing");

	bool bRet = false;

	__try
	{
		int nTmp = memcmp(m_pEncPtr, m_Prefix, LD_CRYSTR_PREFIX_SIZE);
		if (nTmp == 0)
		{
			WORD nSize = *(WORD*)(m_pEncPtr + LD_CRYSTR_PREFIX_SIZE);
			nSize ^= m_wSizeMask;

			char* pSubfix = m_pEncPtr + LD_CRYSTR_PREFIX_SIZE + nSize + sizeof(WORD);
			nTmp = memcmp(pSubfix, m_Subfix, LD_CRYSTR_SUBFIX_SIZE);
			if (nTmp == 0)
			{
				char* pStart = m_pEncPtr + LD_CRYSTR_PREFIX_SIZE + sizeof(WORD);

				free();
				m_pData = new char[nSize+2];
				memset(m_pData,0, nSize+2);
				memcpy(m_pData, pStart, nSize);

				for (int i = 0; i < nSize - 4; i += 4)
				{
					*(int*)(m_pData + i) ^= m_nStrMask;
				}

				bRet = true;
			}
		}
	}
	__except( EXCEPTION_EXECUTE_HANDLER )
	{

	}

	_VM_END_;

	return bRet;
}


#ifdef _STANDALONE_
//. 패턴발생을 위한 함수.
CString	CCryString::CryptPlanString(char* pSrc, int nTextLen)
{
	if (nTextLen <= 0)
	{
		return CString(_T(""));
	}

	int nTotalSize = nTextLen + LD_CRYSTR_PREFIX_SIZE + LD_CRYSTR_SUBFIX_SIZE + sizeof(WORD);
	char* pTmpBuff = new char[nTotalSize];
	memset(pTmpBuff, 0, nTotalSize);

	memcpy(pTmpBuff, m_Prefix, LD_CRYSTR_PREFIX_SIZE);	//. 앞붙이.
	memcpy(pTmpBuff + LD_CRYSTR_PREFIX_SIZE + sizeof(WORD) + nTextLen, m_Subfix, LD_CRYSTR_SUBFIX_SIZE);	//. 뒤붙이
	memcpy(pTmpBuff + LD_CRYSTR_PREFIX_SIZE + sizeof(WORD), pSrc, nTextLen);	//. 텍스트를 복사한다.
	WORD wSize = (WORD)nTextLen;
	wSize ^= m_wSizeMask;
	memcpy(pTmpBuff + LD_CRYSTR_PREFIX_SIZE, &wSize, sizeof(WORD));	//. 크기를 넣는다.

	//. 간단한 부호화를 한다.
	char* pStart = pTmpBuff + LD_CRYSTR_PREFIX_SIZE + sizeof(WORD);
	for (int i = 0; i < nTextLen - 4; i += 4)
	{
		*(int*)(pStart + i) ^= m_nStrMask;
	}

	//. 문자렬을 합성한다.
	CString strRet;
	CString strBody;

	for (int i = 0; i < nTotalSize; i++)
	{
		CString strOp;
		strOp.Format(_T("__asm {__emit 0x%x};"), (unsigned char)pTmpBuff[i]);

		strBody += strOp;
		if (i % 5 == 4)
		{
			strBody += _T("\r\n");
		}
	}

	strRet.Format(_T("__declspec(naked, noinline)\r\nvoid	CryStrFunc()\r\n{\r\n	%s\r\n}"), strBody);

	delete[] pTmpBuff;

	return strRet;
}

#endif

//EOF