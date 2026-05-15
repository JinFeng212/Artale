#pragma once
#include "shared.h"

class CComUIManager
{
public:
	CComUIManager(void);
	~CComUIManager(void);

public:
	void		SetUIWindowInfo(HWND hGameWnd, HWND hUIWnd, DWORD64 qwProcessID);
	void		SendEventPacketToUI(E_PACKET_OPCODE nOpcode, DWORD dwAddData1 = 0, QWORD dwAddData2 = 0);
	void		SendPacket(char * szBuf, int nLength);
	int			SendLogToUI(const WCHAR * pcFormatString, ...);
	int			SendLogToUIOnce(const WCHAR * pcFormatString, ...);

	void HandleProtocal(BasePacket* pPacket);

	void SendConfigBufferPacket();

	void SendDStringPacket(E_PACKET_OPCODE nOpcode, DWORD dwAdditional, WCHAR* wszString);
	void SendDDStringPacket(E_PACKET_OPCODE nOpcode, DWORD dwAdditional1, QWORD dwAdditional2, WCHAR* wszString);

	void SendInvenItemToUI();

	void SendSkillInfoToUI();

	void SendPingToUI();

	void SendCharInfoToUI();

	void SendNPTokenData(E_PACKET_OPCODE nOpCode, WCHAR* wszNPSN, WCHAR* wszNPToken);

	void SendRegistSellInfo(RegistSellInfo* pPacketInfo);

	void SendBuyTradeItem(AuctionItem* pAuctionItem);

	void SendAuctionItemRegistLog(WCHAR* szItemName, WCHAR* szEnName, BOOL bIsBuyer, DWORD dwRegistType, QWORD qwItemCost);

	void SendDungeonCount(E_PACKET_OPCODE nOpcode, DWORD dwCount);

	QWORD GetPongTime();
	static void RunTestCode(PBasePacket pPacket);

public:
private:
	/*HWND		m_hHakunaWnd;
	HWND		m_hLin2MGameWnd;
	DWORD64		m_qwHakunaProcessID;*/
	DWORD64		m_qwPongTime;

};

extern CComUIManager g_ComUIManager;

#define _SendMailName   g_ComUIManager.SendMailRecieverName
#define _SendLog    g_ComUIManager.SendLogToUI
#define _SendLogOnce    g_ComUIManager.SendLogToUIOnce
#define _IamGood	g_ComUIManager.SendIamGood

#if _TEST_LOG
#define _TSendLog    g_ComUIManager.SendTestLogToUI
#else
#define _TSendLog
#endif

