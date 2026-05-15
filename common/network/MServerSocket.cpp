#include "stdafx.h"
#include "MServerSocket.h"
#include "MClientSocket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMServerSocket::CMServerSocket(CWnd* pMainWnd)
{
	m_pMainWnd = pMainWnd;
}


CMServerSocket::~CMServerSocket()
{
	Close();
}

void CMServerSocket::OnAccept(int nErrorCode)
{
	if (m_pMainWnd != NULL)
	{
		CMClientSocket* pNewClient = new CMClientSocket(m_pMainWnd);

		if (Accept(*pNewClient) == TRUE)
		{
			m_pMainWnd->PostMessage(NET_MSG_ACCEPT_CLIENT, (WPARAM)pNewClient, 0);
		}
		else
		{
			delete pNewClient;
		}
	}

	CAsyncSocket::OnAccept(nErrorCode);
}
