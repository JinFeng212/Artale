#pragma once
#include "MProtocal.h"

class CMPacketParser
{
public:
	CMPacketParser();
	~CMPacketParser();

public:
	MPacket* SetBinary(char* pBuffer, int nSize);

private:
	MPacket* CreateProtocal();

private:
	char*	m_pBuffer;
	DWORD	m_dwSeek;
	DWORD	m_dwMaxSize;
};
