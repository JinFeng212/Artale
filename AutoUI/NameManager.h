#pragma once

class CNameManager
{
public:
	CNameManager();
	~CNameManager();

public:
	void ReadFile(CString sFileName);
	static CString CreateRandomCharacterName();
	CString GetCharName();
	//char* GetRamdomMemo();
private:
	CStringArray m_aryCharNames;
	CStringArray m_aryMemoList;
};

