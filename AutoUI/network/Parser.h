#pragma once
#include "../../common/sockStruct.h"

#define LD_SIZE_OFFSET				0
#define LD_PROTOCAL_TYPE_OFFSET		4

class CPacketParser
{
public:
	CPacketParser();
	~CPacketParser();

public:
	BasePacket* SetBinary(char* pBuffer, int nSize);

private:
	BasePacket* CreateProtocal();

private:
	char*	m_pBuffer;
	DWORD	m_dwSeek;
	DWORD	m_dwMaxSize;
};
