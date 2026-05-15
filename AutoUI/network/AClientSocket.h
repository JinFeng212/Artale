#pragma once

#include "Parser.h"

#define NET_MSG_ACCEPT_EMULATOR_CLIENT		(WM_USER + 0x2000)
#define NET_MSG_CONNECT_EMULATOR_SOCKET		(WM_USER + 0x2001)
#define NET_MSG_RECEIVE_EMULATOR_SOCKET		(WM_USER + 0x2002)
#define NET_MSG_CLOSE_EMULATOR_SOCKET		(WM_USER + 0x2003)

class CAClientSocket : public CAsyncSocket
{
public:
	CAClientSocket(CWnd* pMainWnd);
	virtual ~CAClientSocket();

public:
	virtual void OnConnect(int nErrorCode);
	virtual void OnReceive(int nErrorCode);
	virtual void OnClose(int nErrorCode);
	virtual void Close();
	BOOL Write(BasePacket* pPacket, int nSize);

	BOOL IsConnected();

private:
	CWnd*				m_pMainWnd;
	CPacketParser*		m_pPacketParser;
	int					m_nMaxSize;
	char*				m_pRecvBuffer;
	BOOL				m_bConnected;
};

