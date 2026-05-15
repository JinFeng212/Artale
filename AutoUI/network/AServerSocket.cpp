#include "stdafx.h"
#include "AServerSocket.h"
#include "AClientSocket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CAServerSocket::CAServerSocket(CWnd* pMainWnd)
{
	m_pMainWnd = pMainWnd;
}


CAServerSocket::~CAServerSocket()
{
	Close();
}

void CAServerSocket::OnAccept(int nErrorCode)
{
	if (m_pMainWnd != NULL)
	{
		CAClientSocket* pNewClient = new CAClientSocket(m_pMainWnd);

		if (Accept(*pNewClient) == TRUE)
		{
			m_pMainWnd->PostMessage(NET_MSG_ACCEPT_EMULATOR_CLIENT, (WPARAM)pNewClient, 0);
		}
		else
		{
			delete pNewClient;
		}
	}

	CAsyncSocket::OnAccept(nErrorCode);
}
