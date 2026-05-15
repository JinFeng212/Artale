#pragma once

#include "MPacketParser.h"

#define NET_MSG_ACCEPT_CLIENT		(WM_USER + 0x5000)
#define NET_MSG_CONNECT_SOCKET		(WM_USER + 0x5001)
#define NET_MSG_RECEIVE_SOCKET		(WM_USER + 0x5002)
#define NET_MSG_CLOSE_SOCKET		(WM_USER + 0x5003)

class CMClientSocket : public CAsyncSocket
{
public:
	CMClientSocket(CWnd* pMainWnd);
	virtual ~CMClientSocket();

public:
	virtual void OnConnect(int nErrorCode);
	virtual void OnReceive(int nErrorCode);
	virtual void OnClose(int nErrorCode);
	virtual void Close();
	BOOL Write(MPacket* pPacket, int nSize);

	BOOL IsConnected();

private:
	CWnd*				m_pMainWnd;
	CMPacketParser*		m_pPacketParser;
	int					m_nMaxSize;
	char*				m_pRecvBuffer;
	BOOL				m_bConnected;
};