#pragma once

#include "../../common/SF_StrConv.h"
#include "../../common/define.h"

class GString
{
public:
	GString();
	GString(QWORD dwBuffer);
	~GString();

public:
	void SetBuffer(QWORD dwBuffer);
	WCHAR* GetString();
	int		GetString(WCHAR* szBuffer);
	int		GetLength();

	static QWORD GetStringHandle(WCHAR* szValue);
	static QWORD GetStringHandle(char* szValue);
	static QWORD CreateStringFromCharArray(const WCHAR* szValue);
	int GetAnsiString(char* szBuffer);
private:
	WCHAR*	m_pBuffer;
	int			m_nLength;
};