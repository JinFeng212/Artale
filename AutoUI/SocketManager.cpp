#include "stdafx.h"
#include "SocketManager.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "AutoManager.h"
#include "../common/define.h"
#include "network/AServerSocket.h"
#include "network/AClientSocket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CSocketManager::CSocketManager()
{
	m_pServerSocket = NULL;
}


CSocketManager::~CSocketManager()
{
	Stop();
}

BOOL CSocketManager::Start()
{
	Stop();

	m_pServerSocket = new CAServerSocket((CWnd*)theMainDlg);
	if (m_pServerSocket->Create(HOST_SOCKET_PORT))
	{
		m_pServerSocket->Listen();
		return TRUE;
	}
	else
		return FALSE;
}

BOOL CSocketManager::Stop()
{
	if (m_pServerSocket != NULL)
	{
		m_pServerSocket->Close();
		delete m_pServerSocket;
		m_pServerSocket = NULL;
	}

	return FALSE;
}

BOOL CSocketManager::SendEventPacket(CAClientSocket* pSocket, int nEmulNo, E_PACKET_OPCODE nOpcode, DWORD dwAdditionalData/*=0*/, QWORD qwAdditionalData2/*=0*/)
{
	_VM_BEGIN_("SendEventPacket");
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		BasePacket stPacket;
		memset(&stPacket, 0, sizeof(stPacket));

		stPacket.nOpcode = nOpcode;
		stPacket.nEmulNo = nEmulNo;
		stPacket.dwLen = sizeof(stPacket);
		stPacket.dwAdditonalData = dwAdditionalData;
		stPacket.qwAddtionalData2 = qwAdditionalData2;

		bSend = pSocket->Write(&stPacket, sizeof(stPacket));
	}
	return bSend;
	_VM_END_;
}

BOOL CSocketManager::SendPongPacket(CAClientSocket* pSocket, int nEmulNo)
{
	_VM_BEGIN_("SendPongPacket");
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		CheckSumBundlePacket stChecksumPacket;
		memset(&stChecksumPacket, 0, sizeof(stChecksumPacket));

		BYTE aryCheckSumResult[MD5_RESULT_LEN] = { 0, };
		theMainDlg->GetAutoManager()->GetExeFileCheckSum((BYTE*)aryCheckSumResult);
		memcpy(stChecksumPacket.pbyExeFileChecksum, aryCheckSumResult, MD5_RESULT_LEN);

		memset(aryCheckSumResult, 0, MD5_RESULT_LEN);
		theMainDlg->GetAutoManager()->GetAuthFileCheckSum((BYTE*)aryCheckSumResult);
		memcpy(stChecksumPacket.pbyAuthFileChecksum, aryCheckSumResult, MD5_RESULT_LEN);

		memset(aryCheckSumResult, 0, MD5_RESULT_LEN);
		theMainDlg->GetAutoManager()->GetExeCheckSum((BYTE*)aryCheckSumResult);
		memcpy(stChecksumPacket.pbyExeMemoryChecksum, aryCheckSumResult, MD5_RESULT_LEN);

		memset(aryCheckSumResult, 0, MD5_RESULT_LEN);
		theMainDlg->GetAutoManager()->GetAuthModuleCheckSum((BYTE*)aryCheckSumResult);
		memcpy(stChecksumPacket.pbyAuthMemoryChecksum, aryCheckSumResult, MD5_RESULT_LEN);

		stChecksumPacket.nOpcode = e_UI_SO_Pong;
		stChecksumPacket.nEmulNo = nEmulNo;
		stChecksumPacket.dwLen = sizeof(stChecksumPacket);

		bSend = pSocket->Write(&stChecksumPacket, sizeof(stChecksumPacket));
	}
	return bSend;
	_VM_END_;
}

BOOL CSocketManager::SendStartAuto(CAClientSocket* pSocket, StartAutoPacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(StartAutoPacket));
	}
	return bSend;
}

BOOL CSocketManager::SendLookupResult(CAClientSocket* pSocket, UserLookupPacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(UserLookupPacket));
	}
	return bSend;
}

BOOL CSocketManager::SendCaptcha(CAClientSocket* pSocket, CaptchaPacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(CaptchaPacket));
	}
	return bSend;
}

BOOL CSocketManager::SendNewCharName(CAClientSocket* pSocket, NewCharNamePacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(NewCharNamePacket));
	}
	return bSend;
}

BOOL CSocketManager::SendRegistSellPacket(CAClientSocket* pSocket, RegistSellPacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(RegistSellPacket));
	}
	return bSend;
}

BOOL CSocketManager::SendTest(CAClientSocket* pSocket, TestPacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, sizeof(TestPacket));
	}
	return bSend;
}

BOOL CSocketManager::SendPacket(CAClientSocket* pSocket, BasePacket* pPacket)
{
	BOOL bSend = FALSE;
	if (pSocket != NULL)
	{
		bSend = pSocket->Write(pPacket, pPacket->dwLen);
	}
	return bSend;
}

BOOL CSocketManager::SendStringPacket(int nEmulNo, WCHAR* wszString, E_PACKET_OPCODE nOpcode)
{
	DWORD dwSocket = theMainDlg->GetAutoManager()->GetSocket(nEmulNo);
	if (dwSocket == 0)
		return FALSE;
	LogPacket stSettingPacket;
	memset(&stSettingPacket, 0, sizeof(stSettingPacket));

	stSettingPacket.dwLen = sizeof(stSettingPacket);
	stSettingPacket.nOpcode = nOpcode;
	stSettingPacket.nEmulNo = nEmulNo;

	wcscpy_s(stSettingPacket.wszLog, MAX_STRING_LEN, wszString);

	SendPacket((CAClientSocket*)dwSocket, &stSettingPacket);
	return TRUE;
}