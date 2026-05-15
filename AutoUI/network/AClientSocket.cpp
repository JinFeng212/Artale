#include "stdafx.h"
#include "../../common/sockStruct.h"
#include "AClientSocket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CAClientSocket::CAClientSocket(CWnd* pMainWnd)
{
	m_pMainWnd = pMainWnd;
	m_pPacketParser = new CPacketParser;
	
	m_nMaxSize = MAX_PACKET_SIZE;
	m_pRecvBuffer = new char[m_nMaxSize];
	m_bConnected = FALSE;
}


CAClientSocket::~CAClientSocket()
{
	Close();

	if (m_pPacketParser != NULL)
	{
		delete m_pPacketParser;
		m_pPacketParser = NULL;
	}

	if (m_pRecvBuffer != NULL)
	{
		delete[] m_pRecvBuffer;
		m_pRecvBuffer = NULL;
	}
}

void CAClientSocket::OnConnect(int nErrorCode)
{
	if (nErrorCode == NO_ERROR)
	{
		if (m_pMainWnd != NULL)
		{
			m_pMainWnd->PostMessage(NET_MSG_CONNECT_EMULATOR_SOCKET, (WPARAM)this, (LPARAM)0);
		}

		m_bConnected = TRUE;
	}

	CAsyncSocket::OnConnect(nErrorCode);
}

void CAClientSocket::OnReceive(int nErrorCode)
{
	memset(m_pRecvBuffer, 0, m_nMaxSize);
	DWORD nRecvSize = Receive(m_pRecvBuffer, m_nMaxSize);

	if (nRecvSize > 0 && m_pPacketParser != NULL)
	{
		BasePacket* pProtocal = NULL;
		do
		{
			pProtocal = m_pPacketParser->SetBinary(m_pRecvBuffer, nRecvSize);
			if (pProtocal != NULL && m_pMainWnd != NULL)
			{
				m_pMainWnd->PostMessage(NET_MSG_RECEIVE_EMULATOR_SOCKET, (WPARAM)this, (LPARAM)pProtocal);
			}
			nRecvSize = 0;

		} while (pProtocal != NULL);
	}

	CAsyncSocket::OnReceive(nErrorCode);
}

void CAClientSocket::OnClose(int nErrorCode)
{
	if (m_pMainWnd != NULL)
	{
		m_pMainWnd->PostMessage(NET_MSG_CLOSE_EMULATOR_SOCKET, (WPARAM)this, (LPARAM)0);
	}

	m_bConnected = FALSE;

	CAsyncSocket::OnClose(nErrorCode);
}

void CAClientSocket::Close()
{
	if (m_hSocket != INVALID_SOCKET)
	{
		AsyncSelect(0);
	}

	CAsyncSocket::Close();
}

BOOL CAClientSocket::Write(BasePacket* pPacket, int nSize)
{
	BOOL bSend = FALSE;

	int nSendSize = Send((char*)pPacket, nSize);

	if (nSendSize == nSize)
		bSend = TRUE;

	return bSend;
}

BOOL CAClientSocket::IsConnected()
{
	return m_bConnected;
}
