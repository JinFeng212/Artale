#include "stdafx.h"
#include "NameManager.h"
#include "../common/SF_StrConv.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CNameManager::CNameManager()
{
	srand(GetTickCount());
}


CNameManager::~CNameManager()
{
	m_aryCharNames.RemoveAll();
	m_aryMemoList.RemoveAll();
}

#define MAX_NAME_FILE_SIZE 10 * 1024 * 1024

void CNameManager::ReadFile(CString sFileName)
{
	CStdioFile file;
	CString sLine;
	if (file.Open(sFileName, CFile::modeRead | CFile::typeBinary) == TRUE)
	{
		DWORD dwSize = (DWORD)file.GetLength() < MAX_NAME_FILE_SIZE ? (DWORD)file.GetLength() : MAX_NAME_FILE_SIZE;
		BYTE *aryContent = new BYTE[dwSize + 1];
		memset(aryContent, 0, dwSize + 1);

		file.Read((void*)aryContent, dwSize);
		TCHAR *tszBuff = NULL;
		if (aryContent[0] == 0xEF && aryContent[1] == 0xBB && aryContent[2] == 0xBF) // Unicode
		{
			tszBuff = (TCHAR*)new BYTE[dwSize + 1];
			memset(tszBuff, 0, dwSize + 1);
			char* aryReal = (char*)aryContent;
			aryReal[dwSize] = '\0';
			aryReal = aryReal + 3;
			SF_Utf8ToUnicode(tszBuff, aryReal);
		}
		else if (aryContent[0] == 0xFF && aryContent[1] == 0xFE) // Unicode
		{
			tszBuff = (TCHAR*)new BYTE[dwSize + 1];
			memset(tszBuff, 0, dwSize + 1);
			memcpy(tszBuff, aryContent, dwSize);
		}
		else
		{
			/*tszBuff = new TCHAR[dwSize + 1];
			memset(tszBuff, 0, sizeof(TCHAR) * (dwSize + 1));
			char* aryReal = (char*)aryContent;
			aryReal[dwSize] = '\0';
			aryReal = aryReal + 2;
			SF_MultiByteToWChar(tszBuff, (LPSTR)aryContent);*/
			tszBuff = (TCHAR*)new BYTE[dwSize + 1];
			memset(tszBuff, 0, dwSize + 1);
			char* aryReal = (char*)aryContent;
			aryReal[dwSize] = '\0';
			aryReal = aryReal;
			SF_Utf8ToUnicode(tszBuff, aryReal);
		}
		if (tszBuff != NULL)
		{
			CString strBuff = tszBuff;
			int nTokenPos = 0;
			CString strToken = strBuff.Tokenize(_T("\r\n"), nTokenPos);

			if (!strToken.IsEmpty())
			{
				m_aryCharNames.Add(strToken);
				while (!strToken.IsEmpty())
				{
					strToken = strBuff.Tokenize(_T("\r\n"), nTokenPos);
					m_aryCharNames.Add(strToken);
				}
			}
			
			delete[]tszBuff;
		}
		if (aryContent)
			delete[]aryContent;

		file.Close();
	}
}

/*
char* CNameManager::GetRamdomMemo()
{
	char* szRamdomMemo = NULL;
	int nCount = sizeof(g_aryMemoSampleString) / MEDIUM_STRING_LEN;
	if (nCount > 0)
	{
		int nRandVal = (rand() & 0xFFF) | (rand() << 12);
		int nIndex = nRandVal % nCount;
		szRamdomMemo = g_aryMemoSampleString[nIndex];
	}
	return szRamdomMemo;
}*/

CString CNameManager::CreateRandomCharacterName()
{
	WCHAR szAlphaBet[] = L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
	int nNameLen = rand() % 6 + 5;
	CString strRandomString = _T("");
	CString strTemp;
	strTemp.Format(_T("%c"), szAlphaBet[rand() % 52]);
	strRandomString.Append(strTemp);
	for (int i = 0; i < nNameLen; i++)
	{
		strTemp.Format(_T("%c"), szAlphaBet[rand() % 62]);
		strRandomString.Append(strTemp);
	}
	return strRandomString;
}

CString CNameManager::GetCharName()
{
	CString sCharName = _T("");
	int nCount = m_aryCharNames.GetCount();
	if (nCount > 0)
	{
		int nRandVal = (rand() & 0xFFF) | (rand() << 12);
		int nIndex = nRandVal % nCount;
		sCharName = m_aryCharNames.GetAt(nIndex);
	}
	else
	{
		sCharName = CreateRandomCharacterName();
	}
	return sCharName;
}
