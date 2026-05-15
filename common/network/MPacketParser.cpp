#include "StdAfx.h"
#include "MPacketParser.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define LD_SIZE_OFFSET				0
#define LD_PROTOCAL_TYPE_OFFSET		4


CMPacketParser::CMPacketParser()
{
	m_dwSeek = 0;
	m_dwMaxSize = MANAGER_MAX_PACKET_SIZE * 2;
	m_pBuffer = new char[m_dwMaxSize];
	memset(m_pBuffer, 0, m_dwMaxSize);
}

CMPacketParser::~CMPacketParser()
{
	if (m_pBuffer != NULL)
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
}

MPacket* CMPacketParser::SetBinary(char* pBuffer, int nSize)
{
	MPacket* pProtocal = NULL;

	// nSize < m_nMaxSize 이여야 한다.
	if (nSize > 0)
	{
		//////////////////////////////////////////////////////////////////////////
		// 례외처리
		if (m_dwSeek + nSize > m_dwMaxSize)
		{
			memset(m_pBuffer, 0, m_dwMaxSize);
			m_dwSeek = 0;
		}

		memcpy(m_pBuffer + m_dwSeek, pBuffer, nSize);
		m_dwSeek += nSize;
	}

	DWORD nHeaderSize = *(DWORD*)(m_pBuffer + LD_SIZE_OFFSET);

	if (nHeaderSize <= m_dwSeek)
		pProtocal = CreateProtocal();

	return pProtocal;
}

MPacket* CMPacketParser::CreateProtocal()
{
	MPacket* pPacket = NULL;
	int nSize = 0;
	MPacket* pTempPacket = (MPacket*)m_pBuffer;

	if (pTempPacket->dwLen > 0 && pTempPacket->dwLen <= m_dwSeek)
	{
		switch (pTempPacket->nOpcode)
		{
		case e_MPacketOpcode_Info:
		{
			MInfoPacket* pNewPacket = new MInfoPacket;
			nSize = sizeof(MInfoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		default:
			break;
		}
	}

	if (nSize > 0)
	{
		memmove(m_pBuffer, m_pBuffer + nSize, m_dwSeek - nSize);
		m_dwSeek -= nSize;
	}

	return pPacket;
}