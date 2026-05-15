#pragma once

#include "../common/sockStruct.h"

class CAServerSocket;
class CAClientSocket;

class CSocketManager
{
public:
	CSocketManager();
	~CSocketManager();

public:
	BOOL Start();
	BOOL Stop();
	virtual _declspec(noinline) BOOL SendEventPacket(CAClientSocket* pSocket, int nEmulNo, E_PACKET_OPCODE nOpcode, DWORD dwAdditionalData = 0, QWORD qwAdditionalData2 = 0);
	BOOL SendPongPacket(CAClientSocket* pSocket, int nEmulNo);
	BOOL SendStartAuto(CAClientSocket* pSocket, StartAutoPacket* pPacket);
	BOOL SendLookupResult(CAClientSocket* pSocket, UserLookupPacket* pPacket);
	BOOL SendCaptcha(CAClientSocket* pSocket, CaptchaPacket* pPacket);
	BOOL SendNewCharName(CAClientSocket* pSocket, NewCharNamePacket* pPacket);
	BOOL SendRegistSellPacket(CAClientSocket* pSocket, RegistSellPacket* pPacket);
	BOOL SendTest(CAClientSocket* pSocket, TestPacket* pPacket);
	BOOL SendPacket(CAClientSocket* pSocket, BasePacket* pPacket);
	BOOL SendStringPacket(int nEmulNo, WCHAR* wszString, E_PACKET_OPCODE nOpcode);
private:
	CAServerSocket*	m_pServerSocket;
};

