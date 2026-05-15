// dllmain.cpp : Defines the entry point for the DLL application.
#include "stdafx.h"
#include <tchar.h>
#include "AutoManager.h"
#include "../common/SF_StrConv.h"
#include "ComUIManager.h"
#include <winsock2.h>
#include "core/core.h"
#include "AutoEngine.h"
//#include "../common/Authority.h"
#include "../common/globalvariable.h"
#include "../common/sockStruct.h"
#include "BpManager.h"
#pragma comment(lib, "ws2_32")

HANDLE g_RecvThread;
char	m_szRecvBuff[PACKET_BUFF_LEN * 10];
char	m_szPacketBuff[MAX_GAME_PACKET_LEN];
char* m_pSeek;
int		m_nBytes;
HMODULE g_module = NULL;

extern "C"
DWORD WINAPI wjajfflehdgoqkek(DWORD dwProtect)
{
	QWORD dwTick = GetTickCount64();
	if (dwTick % 2)
		return 1;
	return 0;
}

///*
BOOL PushPacket(char* pBuffer, int nBytes)
{
	XMsg(L"PushPacket");
	BOOL bNoError = TRUE;
	if (m_nBytes + nBytes > MAX_GAME_PACKET_LEN)
	{
		m_pSeek = m_szPacketBuff;
		m_nBytes = 0;
		bNoError = FALSE;
	}

	memcpy(m_pSeek, pBuffer, nBytes);
	m_pSeek = m_pSeek + nBytes;
	m_nBytes += nBytes;
	return bNoError;
}

PBasePacket ParsePacket()
{
	PBasePacket pPacket = NULL;
	int nPacketLen = 0;
	nPacketLen = *(DWORD*)m_szPacketBuff;
	if (nPacketLen < 0)
	{
		g_ComUIManager.SendLogToUI(L"发包长度 [2]![packet size <= 0]");
		XMsg(L"[Engine DllMain]Packet Length [2]![packet size <= 0]");
		HANDLE hProc = GetCurrentProcess();
		KillMe();

		return NULL;
	}
	if (m_nBytes > 0 && m_nBytes >= nPacketLen)
	{
		DWORD dwOpcode = *(DWORD*)(m_szPacketBuff + 4);

		//XMsg(L"[Engine DllMain]Received A Message from Socket Server, Packet Opcode: [%d]Length: [%d]", dwOpcode, nPacketLen);
		if (dwOpcode > e_PacketOpcode_None && dwOpcode < e_PacketOpcode_Num)
		{
			PBasePacket pBasePacket = (PBasePacket)new BYTE[nPacketLen]; // Delete when parsing
			memcpy(pBasePacket, m_szPacketBuff, nPacketLen);
			pPacket = pBasePacket;

			m_nBytes -= nPacketLen;
			int nBuffSize = (int)(m_pSeek - m_szPacketBuff);
			memmove(m_szPacketBuff, m_szPacketBuff + nPacketLen, nBuffSize - nPacketLen);
			m_pSeek -= nPacketLen;
		}
	}
	return pPacket;
}

void* RecvUICmdThread(void* socket_desc)
{
	int hSocket = g_nSocketClientFd;
	memset(m_szRecvBuff, 0, sizeof(m_szRecvBuff));
	if (!hSocket)
	{
		XMsg(L"[Engine DllMain]Socket Create Failed\n");
		KillMe();

		return NULL;
	}

	memset(m_szPacketBuff, 0, sizeof(m_szPacketBuff));
	m_pSeek = m_szPacketBuff;
	m_nBytes = 0;
	while (1)
	{
		int nReadBytes = 0;
		nReadBytes = recv(hSocket, m_szRecvBuff, PACKET_BUFF_LEN * 10, 0);
		if (nReadBytes <= 0)
		{
			XMsg(L"engine recv return 0, socket closed");
			_SendLog(L"读取UI指令失败");
			closesocket(hSocket);
			KillMe();

			return NULL;
		}
		int nPacketLen = *(int*)m_szRecvBuff;
		if (nPacketLen <= 0)
		{
			_SendLog(L"【通信錯誤】"); // 错误 [packet size <= 0]
			KillMe();
			return NULL;
			//continue;
		}
		PushPacket(m_szRecvBuff, nReadBytes);

		while (TRUE)
		{
			PBasePacket pPacket = ParsePacket();
			if (pPacket == NULL)
				break;
			//g_mutexEngine.lock();
			g_ComUIManager.HandleProtocal(pPacket);
			//g_mutexEngine.unlock();
		}
	}
	return 0;
}
//*/


int ConnectToServer(int nClient_fd, WCHAR* wszServAddress, int nPort)
{
	struct sockaddr_in client_addr;
	CHAR szServAddress[MAX_PATH] = { 0, };
	memset(szServAddress, 0, MAX_PATH);
	SF_WCharToMultiByte(szServAddress,(LPTSTR)wszServAddress);
	XMsg(L"[Engine DllMain]Connect to socket server<%s>", wszServAddress);

	client_addr.sin_addr.s_addr = inet_addr(szServAddress);
	client_addr.sin_family = AF_INET;
	client_addr.sin_port = htons(nPort);
	XMsg(L"[Engine DllMain] DLL ConnectToServer");
	int nStatus = connect(nClient_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));

	AUTO_THREAD_CREATE(RecvUICmdThread, NULL, g_RecvThread);
	if (!g_RecvThread)
	{
		XMsg("[MAIN DLL]g_RecvThread create error");
		KillMe();
	}
	else
	{
		XMsg("[MAIN DLL]Socket Communication Thread Run Success");
	}

	return nStatus;
}


BOOL Startup()
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		XMsg(L"WSAStartup Failed");
		return FALSE;
	}
	g_nSocketClientFd = (int)socket(AF_INET, SOCK_STREAM, 0);
	if (g_nSocketClientFd == -1)
	{
		return FALSE;
	}
	XMsg(L"Get in main with Socket:%d, baseAddr: %llX", g_nSocketClientFd, g_qwMapleAddress);
	int nStatus = ConnectToServer(g_nSocketClientFd, HOST_IP_ADDR, HOST_SOCKET_PORT);
	if (nStatus < 0) return FALSE;
	g_AutoManager.StartEngineAction();

	return TRUE;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
					 )
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
	{
		DWORD processID = GetCurrentProcessId();
		WCHAR szAppPath[MAX_PATH];
		memset(szAppPath, 0, sizeof(szAppPath));
		GetModuleFileName(NULL, szAppPath, MAX_PATH);
		XMsg(L"Inject Module Name[%d][%s]", processID, szAppPath);

		if (wcsstr(szAppPath, L"MapleSt") != NULL && wcsstr(szAppPath, L".exe") != NULL)
		{
			XMsg("MapleStoryM found, thread start------------------------");
			Startup();
		}

		g_module = hModule;

		break;
	}
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
	}
	return TRUE;
}