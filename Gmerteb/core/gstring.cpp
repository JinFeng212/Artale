#include "stdafx.h"
#include <stdio.h>  
#include "gstring.h"
#include "../func.h"
#include "general.h"

GString::GString()
{
	m_pBuffer = NULL;
	m_nLength = 0;
}

GString::GString(QWORD dwBuffer)
{
	m_pBuffer = NULL;
	m_nLength = 0;
	SetBuffer(dwBuffer);
}

GString::~GString()
{
	if (m_pBuffer != NULL)
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
	m_nLength = 0;
}

void GString::SetBuffer(QWORD qwBuffer)
{
	if (qwBuffer != 0)
	{
		m_nLength = __DWORD(qwBuffer + 0x10);
		if (m_nLength > 0)
		{
			m_pBuffer = new WCHAR[m_nLength + 1];
			int nSize = sizeof(WCHAR) * (m_nLength + 1);
			memset(m_pBuffer, 0, nSize);
			memcpy(m_pBuffer, (void*)(qwBuffer + 0x14), nSize);
		}
	}
}

WCHAR* GString::GetString()
{
	return m_pBuffer;
}

int GString::GetString(WCHAR* szBuffer)
{
	if (m_pBuffer != NULL && m_nLength > 0)
	{
		int nSize = sizeof(WCHAR) * (m_nLength + 1);
		memcpy(szBuffer, m_pBuffer, nSize);
	}
	return m_nLength;
}

int GString::GetLength()
{
	return m_nLength;
}

QWORD GString::GetStringHandle(WCHAR* szValue)
{
	int nLen = (int)wcslen(szValue);
	int nSize = (nLen + 1) * sizeof(WCHAR) + 0x14;
	char* pBuffer = new char[nSize];
	__QWORD(pBuffer) = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GAME_STRING_TYPE_INFO));
	__DWORD(pBuffer + 0x10) = nLen;
	memcpy(pBuffer + 0x14, szValue, nLen * sizeof(WCHAR));
	return (QWORD)pBuffer;
}

QWORD GString::GetStringHandle(char* szValue)
{
	WCHAR wszValue[MEDIUM_STRING_LEN] = { 0, };
	SF_MultiByteToWChar(wszValue, szValue);
	int nLen = (int)strlen(szValue);
	int nSize = (nLen + 1) * sizeof(WCHAR) + 12;
	char* pBuffer = new char[nSize];
	memset(pBuffer, 0, nSize);
	__QWORD(pBuffer) = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_GAME_STRING_TYPE_INFO));
	__QWORD(pBuffer + 0x10) = nLen;
	memcpy(pBuffer + 0x14, wszValue, nLen * sizeof(WCHAR));
	pBuffer[nLen * sizeof(WCHAR) + 0x14] = '\0';
	return (QWORD)pBuffer;
}

QWORD GString::CreateStringFromCharArray(const WCHAR* szValue)
{
	return CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_GAME_CREATE_STRING), 0, (QWORD)szValue);
}

int GString::GetAnsiString(char* szBuffer)
{
	int nLength = 0;
	if (m_pBuffer)
		nLength = SF_WCharToMultiByte(szBuffer, m_pBuffer);
	return nLength;
}
