#pragma once

class CAServerSocket : public CAsyncSocket
{
public:
	CAServerSocket(CWnd* pMainWnd);
	virtual ~CAServerSocket();

public:
	virtual void OnAccept(int nErrorCode);

private:
	CWnd*			m_pMainWnd;
};

