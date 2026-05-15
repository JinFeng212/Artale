#pragma once

class CMServerSocket : public CAsyncSocket
{
public:
	CMServerSocket(CWnd* pMainWnd);
	virtual ~CMServerSocket();

public:
	virtual void OnAccept(int nErrorCode);

private:
	CWnd*			m_pMainWnd;
};

